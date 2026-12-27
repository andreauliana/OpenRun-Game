// SPDX-License-Identifier: MIT
// V49 citta_viva (Andrea 13/12): "puoi modificare tu i tracciati legacy, a
// patto che siano sviluppati attorno ai bivi di incrocio [...] in alcune aree
// specifiche il tracciato si puo' complicare siccome sono in una citta' e le
// vie sono diverse, succedono cose, la gente si incontra, uno si fa un
// cannone" + "piu' variazioni cittadine nelle aree".
//
// Due cose, solo nei tratti che hanno gia' un incrocio (campo "incroci" di
// livello.json, nella citta' del livello):
//  - isolato: un incrocio in piu' nello stesso tratto. Road li distribuisce a
//    distanza uguale (un isolato di 22000-32000 unita' fra i due), con
//    semafori, cartello, traffico di traverso, pubblico e fondi di sempre;
//  - "cannone": da un capannello sul marciapiede prima dell'incrocio e da uno
//    dopo sale un filo di fumo che si allarga e si
//    dirada, con la brace che si accende. Solo con il pubblico_incroci
//    acceso (senza gente non c'e' chi fuma). Fumo disegnato dal codice.
// Curve, colline e lunghezze dei tratti non cambiano: il tracciato si
// complica solo attorno agli incroci che c'erano gia'.
// Chiave "citta_viva" assente o false: niente di tutto questo, resa identica.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr i32 ISOLATO_IN_PIU = 1;          // incroci aggiunti a ogni tratto che ne ha
constexpr i32 INCROCI_MAX = 4;             // come il clamp di livello.json
// Capannelli lungo il marciapiede (INC_INDIETRO_DA.. in pubblico_incroci.cpp):
// vicini al bordo, restano in vista piu' a lungo di quelli all'angolo.
constexpr f32 CAPANNELLO_DZ = Road::INCROCIO_ZONA + 400.0f + 1100.0f;
constexpr f32 CERCA_DZ = 1100.0f;          // tolleranza nella scelta del capannello
constexpr i32 SBUFFI = 6;                  // sbuffi in volo per sorgente
constexpr f32 SBUFFO_S = 2.4f;             // secondi di vita di uno sbuffo
constexpr f32 SALITA = 1.6f;               // quanto sale, in altezze del capannello
// Brace della sigaretta disegnata nei supporto_<a|b>_*.png (colonna e riga del
// pixel, uguali nelle tre pose): da li' parte il fumo. V. disegna_pubblico.py.
constexpr f32 BRACE_X[2] = {58.0f, 62.0f};
constexpr f32 BRACE_Y = 26.0f;
constexpr f32 FUMO_SCALA = 2.6f;           // scala degli sbuffi (il capannello: scalaPubblico)

constexpr u8 BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

Sprite sbuffo(i32 r, i32 soglia) {
    // Disco chiaro-verdognolo, piu' rado (Bayer) man mano che si allarga.
    Sprite s;
    s.width = s.height = 2 * r + 1;
    s.palette = {0x00000000u, 0xFFD4DECAu, 0xFF96A68Eu};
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

Sprite brace(bool accesa) {
    Sprite s;
    s.width = s.height = 1;
    s.palette = {0x00000000u, accesa ? 0xFFFFD040u : 0xFFE0502Au};
    s.pixels.assign(1, 1);
    return s;
}

f32 frazione(f32 v) { return v - std::floor(v); }

} // namespace

void Game::applicaCittaViva(std::vector<Road::SegmentDesc>& descs) const {
    if (!cittaViva_) return;
    for (Road::SegmentDesc& d : descs)
        if (d.incroci > 0) d.incroci = std::min(INCROCI_MAX, d.incroci + ISOLATO_IN_PIU);
}

void Game::preparaCittaViva() {
    fumoIncroci_.clear();
    if (!cittaViva_ || pubblicoIncrocio_.empty()) return;
    if (spriteCannone_.empty()) {
        static const i32 RAGGIO[4] = {2, 3, 4, 6};
        static const i32 SOGLIA[4] = {0, 3, 6, 10};
        for (i32 g = 0; g < 4; ++g) spriteCannone_.push_back(sbuffo(RAGGIO[g], SOGLIA[g]));
        spriteCannone_.push_back(brace(true));
        spriteCannone_.push_back(brace(false));
    }
    // Per ogni incrocio: un capannello sul marciapiede destro prima
    // dell'incrocio e uno sul sinistro dopo.
    auto cerca = [this](f32 z, f32 lato) -> const SpriteInstance* {
        const SpriteInstance* migliore = nullptr;
        f32 dMin = CERCA_DZ;
        for (const SpriteInstance& s : pubblicoIncrocio_) {
            if (s.worldX * lato <= 0.0f) continue;
            const f32 d = std::fabs(s.worldZ - z);
            if (d < dMin) { dMin = d; migliore = &s; }
        }
        return migliore;
    };
    for (const f32 zc : road_.incroci()) {
        const SpriteInstance* scelti[2] = {cerca(zc - CAPANNELLO_DZ, 1.0f), cerca(zc + CAPANNELLO_DZ, -1.0f)};
        for (const SpriteInstance* g : scelti)
            if (g && g->sprite) {
                // Gruppo a o b come lo sceglie aggiungiPubblicoIncroci (dall'indice).
                const size_t k = (size_t)(g - pubblicoIncrocio_.data());
                fumoIncroci_.push_back(*g);
                fumoIncroci_.back().sprite = &spriteSupporto_[((k / 2 + k) % 2) * 3];
            }
    }
    std::sort(fumoIncroci_.begin(), fumoIncroci_.end(),
              [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
    scenaSprites_.reserve(scenaSprites_.capacity() + fumoIncroci_.size() * (SBUFFI + 1)); // zero alloc per frame
}

void Game::aggiungiFumoIncroci() {
    if (fumoIncroci_.empty() || spriteCannone_.size() < 6) return;
    const f32 giro = (f32)road_.totalLength();
    const f32 vista = (f32)((Road::DRAW_DIST + 2) * Road::SEG_LEN);
    const f32 t = (f32)clock_.frame / (f32)frequenzaHz_;
    for (size_t k = 0; k < fumoIncroci_.size(); ++k) {
        const SpriteInstance& g = fumoIncroci_[k];
        f32 dz = g.worldZ - road_.playerZ;
        if (dz < 0.0f && giro > 0.0f && !road_.bivioAttivo()) dz += giro;
        if (dz <= 0.0f || dz >= vista) continue;
        const f32 unita = Renderer::SPRITE_WORLD_PX * g.scale;
        const f32 alto = (f32)g.sprite->height * unita;
        // Il fumo parte dalla brace di chi fuma e piega verso la strada.
        const f32 lato = g.worldX > 0.0f ? -1.0f : 1.0f;
        const f32 x0 = g.worldX + (BRACE_X[g.sprite == &spriteSupporto_[3] ? 1 : 0] + 0.5f - 0.5f * (f32)g.sprite->width) * unita;
        const f32 a0 = ((f32)g.sprite->height - 1.0f - BRACE_Y) * unita;
        auto metti = [&](const Sprite* sp, f32 x, f32 alza, f32 davanti, f32 scala) {
            SpriteInstance e;
            e.worldZ = g.worldZ - davanti; // appena davanti al capannello: sopra di lui
            e.worldX = x;
            e.scale = scala;
            e.sprite = sp;
            e.alza = alza;
            scenaSprites_.push_back(e);
        };
        // Brace: si accende quando parte uno sbuffo nuovo.
        const f32 tiro = frazione(t / (SBUFFO_S / (f32)SBUFFI) + 0.37f * (f32)k);
        metti(&spriteCannone_[tiro < 0.35f ? 4 : 5], x0, a0, 1.0f, g.scale);
        for (i32 j = 0; j < SBUFFI; ++j) {
            const f32 a = frazione(t / SBUFFO_S + (f32)j / (f32)SBUFFI + 0.37f * (f32)k);
            if (a > 0.92f) continue; // diradato
            const f32 onda = std::sin(6.2832f * (a * 0.9f + 0.21f * (f32)j + 0.5f * (f32)k));
            const f32 x = x0 + lato * a * 0.35f * alto + onda * 0.06f * alto * (0.3f + a);
            const i32 taglia = std::min(3, (i32)(a * 4.4f));
            metti(&spriteCannone_[(size_t)taglia], x, a0 + 0.05f * alto + a * SALITA * alto, 2.0f + (f32)j, FUMO_SCALA);
        }
    }
}

} // namespace sgl
