// SPDX-License-Identifier: MIT
// V49 effetti_rivali (Andrea 13/12: "impatto con altri concorrenti con
// scintille direi assolutamente di si'"). Le botte e gli incidenti dei rivali
// si vedono:
//  - scintille dal lato colpito a ogni sportellata (0,25 s), dal paraurti
//    dietro nel tamponamento;
//  - fumo grigio dal cofano dalla 2a botta, nero nel KO;
//  - nuvola di polvere e piccolo rimbalzo quando l'incidente atterra;
//  - fumo bianco dalle gomme quando il rivale sbaglia una curva.
// Solo disegno: legge lo stato del rivale che c'e' gia' (urti, koS,
// incidenteS, erroreS) e aggiunge sprite generati qui (pochi colori, trama
// Bayer) alla scena, appena davanti al rivale. Nessuna regola di gioco
// cambia. Chiave "effetti_rivali" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 SCINTILLE_S = 0.25f;
constexpr f32 RIMBALZO_S = 0.25f;     // rimbalzo dopo l'atterraggio dell'incidente
constexpr f32 RIMBALZO_ALZA = 70.0f;  // unita' mondo
constexpr f32 POLVERE_S = 0.7f;
constexpr f32 INCIDENTE_S = 2.6f;     // = RIVALE_INCIDENTE_S (game.cpp)
constexpr f32 INCIDENTE_GIRO_S = 0.8f; // = RIVALE_INCIDENTE_GIRO_S (game.cpp)

// Bayer 4x4 (0..15): trama per sfumare il fumo che si allarga.
constexpr u8 BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

Sprite sbuffo(i32 r, i32 soglia, u32 chiaro, u32 scuro) {
    // Disco di raggio r: meta' in alto a sinistra chiara, il resto scura;
    // i pixel con Bayer < soglia restano vuoti (fumo che si dirada).
    Sprite s;
    s.width = s.height = 2 * r + 1;
    s.palette = {0x00000000u, chiaro, scuro};
    s.pixels.assign((size_t)(s.width * s.height), 0);
    for (i32 y = 0; y < s.height; ++y)
        for (i32 x = 0; x < s.width; ++x) {
            const i32 dx = x - r, dy = y - r;
            if (dx * dx + dy * dy > r * r + r / 2) continue;
            if (BAYER[y & 3][x & 3] < soglia) continue;
            s.pixels[(size_t)(y * s.width + x)] = (dx + dy < 0) ? 1 : 2;
        }
    return s;
}

Sprite scintille(i32 fotogramma) {
    // Raggi dal punto d'urto (in basso al centro) verso l'alto e di lato.
    Sprite s;
    s.width = 15;
    s.height = 10;
    s.palette = {0x00000000u, 0xFFFFFFFFu, 0xFFFFE04Au, 0xFFFF8C1Eu, 0xFFD8401Au};
    s.pixels.assign((size_t)(s.width * s.height), 0);
    const i32 cx = 7, cy = 9;
    auto metti = [&s](i32 x, i32 y, u8 c) {
        if (x >= 0 && x < s.width && y >= 0 && y < s.height) s.pixels[(size_t)(y * s.width + x)] = c;
    };
    static const f32 ANGOLI[6] = {-1.35f, -0.8f, -0.3f, 0.25f, 0.75f, 1.3f};
    const i32 da = fotogramma == 0 ? 0 : (fotogramma == 1 ? 2 : 5);
    const i32 a = fotogramma == 0 ? 4 : (fotogramma == 1 ? 7 : 9);
    for (i32 k = 0; k < 6; ++k) {
        const f32 sx = std::sin(ANGOLI[k]), sy = -std::cos(ANGOLI[k]);
        const i32 lung = a - (k & 1); // raggi di lunghezza diversa
        for (i32 d = da; d <= lung; ++d) {
            if (fotogramma == 2 && ((d + k) & 1)) continue; // ultime faville sparse
            const u8 c = fotogramma == 0 ? (d < 2 ? 1 : 2)
                       : fotogramma == 1 ? (d < 4 ? 2 : 3)
                                         : (d < 7 ? 3 : 4);
            metti(cx + (i32)std::lround(sx * (f32)d), cy + (i32)std::lround(sy * (f32)d), c);
        }
    }
    if (fotogramma == 0)
        for (i32 y = cy - 1; y <= cy; ++y)
            for (i32 x = cx - 1; x <= cx + 1; ++x) metti(x, y, 1);
    return s;
}

f32 frazione(f32 v) { return v - std::floor(v); }

} // namespace

void Game::preparaEffettiRivali() {
    if (!effettiRivali_ || !spriteScintille_.empty()) return;
    for (i32 f = 0; f < 3; ++f) spriteScintille_.push_back(scintille(f));
    // 4 tinte x 4 taglie: grigio (danni), nero (KO), polvere, gomme.
    static const u32 TINTE[4][2] = {{0xFFB8B8B8u, 0xFF808080u}, {0xFF4A4A4Au, 0xFF242424u},
                                    {0xFFCDB68Au, 0xFF9C845Cu}, {0xFFF0F0F0u, 0xFFC0C0C0u}};
    static const i32 RAGGIO[4] = {2, 3, 4, 5};
    static const i32 SOGLIA[4] = {0, 0, 4, 9};
    for (i32 t = 0; t < 4; ++t)
        for (i32 g = 0; g < 4; ++g) spriteFumo_.push_back(sbuffo(RAGGIO[g], SOGLIA[g], TINTE[t][0], TINTE[t][1]));
    scintilleRiv_.fill(ScintilleRivale{});
}

void Game::segnaScintilleRivale(i32 rivale, i32 lato) {
    if (!effettiRivali_ || rivale < 0 || rivale >= RIVALI) return;
    scintilleRiv_[(size_t)rivale].t0 = tempoGiocoS_;
    scintilleRiv_[(size_t)rivale].lato = lato;
}

void Game::aggiungiEffettiRivali() {
    if (spriteScintille_.empty() || spriteFumo_.empty()) return;
    const size_t n = std::min(sprites_.size(), spritesFonte_.size());
    const f32 t = tempoGiocoS_;
    auto fumo = [this](i32 tinta, i32 taglia) { return &spriteFumo_[(size_t)(tinta * 4 + std::clamp(taglia, 0, 3))]; };
    for (size_t k = 0; k < n; ++k) {
        const i32 i = spritesFonte_[k];
        if (i < 0 || i >= RIVALI || k >= scenaSprites_.size()) continue;
        SpriteInstance& auto_ = scenaSprites_[k]; // copia di sprites_[k] nella scena
        if (!auto_.sprite) continue;
        const Rivale& r = rivali_[(size_t)i];
        const f32 unita = Renderer::SPRITE_WORLD_PX * auto_.scale; // unita' mondo per pixel sprite
        const f32 mezza = 0.4f * (f32)auto_.sprite->width * unita;
        const f32 alta = (f32)auto_.sprite->height * unita;
        auto aggiungi = [&](const Sprite* sp, f32 dx, f32 alza, f32 davanti, bool specchia, f32 grande = 1.0f) {
            SpriteInstance e;
            e.worldZ = auto_.worldZ - davanti; // appena davanti al rivale: disegnato sopra
            e.worldX = auto_.worldX + dx;
            e.scale = auto_.scale * grande;
            e.sprite = sp;
            e.alza = std::max(0.0f, auto_.alza + alza);
            e.specchia = specchia;
            scenaSprites_.push_back(e);
        };
        // Incidente: piccolo rimbalzo e polvere all'atterraggio.
        if (r.incidenteS > 0.0f) {
            const f32 ti = INCIDENTE_S - r.incidenteS - INCIDENTE_GIRO_S;
            if (ti >= 0.0f && ti < RIMBALZO_S)
                auto_.alza = RIMBALZO_ALZA * std::sin(3.14159f * ti / RIMBALZO_S);
            if (ti >= 0.0f && ti < POLVERE_S) {
                const f32 a = ti / POLVERE_S;
                const i32 taglia = (i32)(a * 4.0f);
                for (const f32 lato : {-1.0f, 1.0f}) {
                    // Ai lati, all'altezza delle ruote, davanti all'auto; dietro
                    // l'auto una nuvola piu' alta che spunta sopra il tetto.
                    aggiungi(fumo(2, taglia), lato * mezza * (1.0f + 1.0f * a), alta * 0.05f * a, 2.0f, false, 2.2f);
                    aggiungi(fumo(2, taglia - 1), lato * mezza * (0.3f + 0.5f * a), alta * (0.35f + 0.4f * a), -3.0f, false, 2.2f);
                }
            }
        }
        // Fumo dal cofano: grigio dalla 2a botta, nero nel KO.
        // urti_rivali (Andrea 28/12: "e' bello quando gli avversari emanano
        // fumo in seguito alla collisione"): fumo gia' dalla prima botta.
        if (urtiRivali_) {
            const f32 eta = r.dallaBottaS;
            // Sbuffo dal punto colpito, si allarga verso chi segue.
            if (eta >= 0.0f && eta < 0.8f) {
                const f32 a = eta / 0.8f;
                for (i32 p = 0; p < 3; ++p) {
                    const f32 dx = r.latoBotta == 0 ? ((f32)p - 1.0f) * mezza * (0.5f + 0.6f * a)
                                                    : (f32)r.latoBotta * mezza * (0.9f + (0.25f + 0.3f * (f32)p) * a);
                    aggiungi(fumo(p == 1 ? 0 : 3, (i32)(a * 4.0f)), dx, alta * (0.1f + 0.22f * (f32)p) * (0.4f + a), 5.0f + (f32)p, false, 2.0f);
                }
            }
            // Gomme che strisciano finche' scodinzola.
            if (eta >= 0.0f && eta < 1.3f && r.erroreS <= 0.0f && r.incidenteS <= 0.0f)
                for (i32 p = 0; p < 2; ++p) {
                    const f32 a = frazione(t * 2.5f + 0.5f * (f32)p);
                    const f32 lato = p == 0 ? -1.0f : 1.0f;
                    aggiungi(fumo(3, (i32)(a * 4.0f)), lato * mezza * (0.8f + 0.4f * a), alta * 0.25f * a, 2.0f, false, 1.6f);
                }
            // Pennacchio dal cofano: 1a botta grigio per 6 s, 2a grigio fisso,
            // 3a piu' fitto e sporco, KO o incidente atterrato nero.
            const bool nero = r.koS > 0.0f || (r.incidenteS > 0.0f && r.incidenteS <= INCIDENTE_S - INCIDENTE_GIRO_S);
            const bool recente = eta >= 0.0f && eta < 6.0f;
            const i32 sbuffi = nero ? 7 : r.urti >= 3 ? 6 : r.urti == 2 ? 5 : (r.urti == 1 && recente) ? (eta < 3.0f ? 4 : 2) : 0;
            for (i32 p = 0; p < sbuffi; ++p) {
                const f32 a = frazione(t * 0.8f + (f32)p / (f32)sbuffi + 0.13f * (f32)i);
                const f32 deriva = 0.3f * mezza * std::sin(6.2832f * (a + 0.37f * (f32)p));
                const i32 tinta = nero ? 1 : (r.urti >= 3 && (p & 1)) ? 1 : 0;
                aggiungi(fumo(tinta, (i32)(a * 3.6f)), deriva, alta * (0.5f + (nero ? 1.3f : 1.0f) * a), 8.0f + (f32)p, false,
                         (nero ? 1.7f : 1.4f) + 0.5f * a);
            }
        }
        else if (r.koS > 0.0f || r.urti >= 2) {
            const i32 tinta = r.koS > 0.0f ? 1 : 0;
            const i32 sbuffi = 4;
            for (i32 p = 0; p < sbuffi; ++p) {
                // Colonna corta e fitta: nasce sul cofano, sale di poco piu'
                // di mezza auto, si allarga e si dirada salendo.
                const f32 a = frazione(t * 0.8f + (f32)p / (f32)sbuffi + 0.13f * (f32)i);
                const f32 deriva = 0.2f * mezza * std::sin(6.2832f * (a + 0.37f * (f32)p));
                aggiungi(fumo(tinta, (i32)(a * 3.6f)), deriva, alta * (0.45f + 0.75f * a), 4.0f + (f32)p, false, 1.3f);
            }
        }
        // Curva sbagliata: fumo bianco dalle gomme dietro.
        if (r.erroreS > 0.0f) {
            for (i32 p = 0; p < 2; ++p) {
                const f32 a = frazione(t * 2.5f + 0.5f * (f32)p);
                const f32 lato = p == 0 ? -1.0f : 1.0f;
                aggiungi(fumo(3, (i32)(a * 3.0f)), lato * mezza * (0.8f + 0.3f * a), alta * 0.2f * a, 2.0f, false, 1.4f);
            }
        }
        // Scintille dal lato colpito.
        const ScintilleRivale& sc = scintilleRiv_[(size_t)i];
        const f32 eta = t - sc.t0;
        if (sc.t0 >= 0.0f && eta >= 0.0f && eta < SCINTILLE_S) {
            const i32 f = std::min(2, (i32)(eta / SCINTILLE_S * 3.0f));
            const f32 dx = sc.lato == 0 ? 0.0f : (f32)sc.lato * mezza;
            aggiungi(&spriteScintille_[(size_t)f], dx, alta * 0.2f, 6.0f, sc.lato < 0);
            if (sc.lato == 0) aggiungi(&spriteScintille_[(size_t)f], -0.5f * mezza, alta * 0.15f, 7.0f, true);
        }
    }
}

} // namespace sgl
