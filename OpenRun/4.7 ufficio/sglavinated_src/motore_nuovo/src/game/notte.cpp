// SPDX-License-Identifier: MIT
// Notte (Andrea 20/12): "un livello piu' notturno, quello con gli alberi in
// sfondo", ispirato alle strade di Udine di notte (viale Monsignor Nogara):
// luci delle auto e dei lampioni. Spartitraffico, alberi e rotatoria sono
// nel blocco "viale" (game/viale.cpp).
// Si accende con il blocco "notte" di livello.json; toglierlo = giorno di
// sempre. Il disegno della notte e' in render/notte.cpp.
//
//   "notte": {
//     "lampioni_ogni": 8000,          passo dei lampioni (unita' mondo), 0 = niente
//     "colore_lampioni": "#FFA040",   luce al sodio
//     "fari": true                    fari dell'auto del giocatore sull'asfalto
//   }
// Con il blocco "viale" i lampioni sono quelli a Y dello spartitraffico.
#include "game/game.h"
#include "core/json_mini.h"
#include "render/sprite_raw.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sgl {
namespace {

constexpr f32 NOTTE_TRANSIZIONE_S = 2.0f;  // come transizione_tema_s: la notte arriva col tema
constexpr f32 LAMPIONE_SCALA = 2.0f;
// Lampada rispetto al palo e a terra (sprite 40x120: palo a x 34, vetro a y 17).
constexpr f32 LAMPIONE_TESTA_DAL_PALO = 25.5f * Renderer::SPRITE_WORLD_PX * LAMPIONE_SCALA;
constexpr f32 LAMPIONE_TESTA_Y = 102.0f * Renderer::SPRITE_WORLD_PX * LAMPIONE_SCALA;
// Lampione a Y del viale (obj_viale_lampione_y.png 72x150, alto 3300 come in
// game/viale.cpp): lampade a 34 px dal palo, 135 px da terra.
constexpr f32 VIALE_PX = 3300.0f / 150.0f;
constexpr f32 VIALE_BRACCIO = 34.0f * VIALE_PX;
constexpr f32 VIALE_TESTA_Y = 135.0f * VIALE_PX;
constexpr f32 LAMPIONE_PALO_X = Road::ROAD_HALF_WORLD + 260.0f; // palo oltre i paletti

f32 numero(const JsonObject& o, const char* k, f32 def) {
    JsonValue v;
    return jsonGet(o, k, v) && jsonIsNumber(v) ? (f32)jsonAsNumber(v) : def;
}

bool coloreHex(const JsonObject& o, const char* k, u32& out) {
    JsonValue v;
    if (!jsonGet(o, k, v) || !jsonIsString(v)) return false;
    const std::string& t = jsonAsString(v);
    if (t.size() != 7 || t[0] != '#') return false;
    u32 c = 0;
    for (size_t i = 1; i < 7; ++i) {
        const char ch = t[i];
        u32 n;
        if (ch >= '0' && ch <= '9') n = (u32)(ch - '0');
        else if (ch >= 'a' && ch <= 'f') n = (u32)(ch - 'a' + 10);
        else if (ch >= 'A' && ch <= 'F') n = (u32)(ch - 'A' + 10);
        else return false;
        c = c * 16 + n;
    }
    out = 0xFF000000u | c;
    return true;
}

u32 scala(u32 c, i32 percento) {
    const i32 r = (i32)((c >> 16) & 0xFF) * percento / 100, g = (i32)((c >> 8) & 0xFF) * percento / 100,
              b = (i32)(c & 0xFF) * percento / 100;
    return 0xFF000000u | ((u32)std::min(r, 255) << 16) | ((u32)std::min(g, 255) << 8) | (u32)std::min(b, 255);
}

// Lampione a braccio, disegnato in codice (pochi colori): palo a destra
// dello sprite, braccio verso sinistra (la strada), lampada al sodio.
Sprite disegnaLampione(u32 sodio, bool specchia) {
    constexpr i32 W = 40, H = 120;
    Sprite s;
    s.width = W;
    s.height = H;
    s.pixels.assign((size_t)W * H, 0);
    s.palette = {0x00000000u, 0xFF3C4048u, 0xFF60656Fu, 0xFF26262Eu, sodio,
                 0xFFFFD890u, scala(sodio, 80)};
    auto px = [&](i32 x, i32 y, u8 c) {
        if (x < 0 || x >= W || y < 0 || y >= H) return;
        s.pixels[(size_t)y * W + (size_t)(specchia ? W - 1 - x : x)] = c;
    };
    // Palo con un filo di luce sul lato strada.
    for (i32 y = 20; y < H; ++y) { px(33, y, 2); px(34, y, 1); px(35, y, 1); }
    for (i32 y = H - 7; y < H; ++y) for (i32 x = 31; x <= 37; ++x) px(x, y, x == 31 ? 2 : 1);
    // Braccio: curva in cima al palo, poi dritto verso la strada.
    for (i32 x = 10; x <= 31; ++x) { px(x, 14, 1); px(x, 15, 1); }
    px(32, 15, 1); px(32, 16, 1); px(33, 16, 1); px(33, 17, 1); px(34, 17, 1);
    for (i32 y = 17; y <= 20; ++y) { px(34, y, 1); px(35, y, 1); }
    // Lampada: cappello scuro, vetro acceso, alone a scacchi sotto.
    for (i32 x = 2; x <= 15; ++x) { px(x, 15, 3); px(x, 16, 3); }
    for (i32 x = 3; x <= 14; ++x) px(x, 17, 4);
    for (i32 x = 5; x <= 12; ++x) px(x, 18, 5);
    for (i32 x = 4; x <= 13; ++x) px(x, 18, x >= 5 && x <= 12 ? 5 : 4);
    for (i32 y = 19; y <= 21; ++y)
        for (i32 x = 4 + (y - 19); x <= 13 - (y - 19); ++x)
            if (((x + y) & 1) == 0) px(x, y, 6);
    return s;
}

} // namespace

void Game::leggiNotte(const JsonValue* radice) {
    notte_ = Notte{};
    if (!radice || !jsonIsObject(*radice)) return;
    JsonValue blocco;
    if (!jsonGet(jsonAsObject(*radice), "notte", blocco) || !jsonIsObject(blocco)) return;
    const JsonObject& o = jsonAsObject(blocco);
    notte_.attiva = true;
    notte_.lampioniOgni = std::max(0.0f, numero(o, "lampioni_ogni", 8000.0f));
    if (notte_.lampioniOgni > 0.0f) notte_.lampioniOgni = std::max(notte_.lampioniOgni, 2000.0f);
    coloreHex(o, "colore_lampioni", notte_.coloreLampioni);
    JsonValue f;
    if (jsonGet(o, "fari", f) && std::holds_alternative<bool>(f.v)) notte_.fari = std::get<bool>(f.v);
}

void Game::preparaNotte(Sprite& skyline, const std::string& livelloId) {
    lampioni_.clear();
    lampioniZ_.clear();
    if (!notte_.attiva) return;
    // Skyline: alberi e colline in sagoma contro il cielo, luci accese.
    for (size_t i = 1; i < skyline.palette.size(); ++i)
        if ((skyline.palette[i] >> 24) != 0) skyline.palette[i] = Renderer::coloreSagoma(skyline.palette[i]);
    if (viale_.attivo) skylineUdine(skyline);

    const f32 giro = (f32)road_.totalLength();
    const f32 fine = giro - (f32)((Road::BIVIO_SEG + Road::BIVIO_RETTILINEO_PRIMA) * Road::SEG_LEN);
    auto libero = [&](f32 z) {
        if (z >= fine || road_.galleriaAt(z)) return false;
        return std::fabs(road_.incrocioD(z)) > Road::INCROCIO_ZONA + 600.0f;
    };
    auto larghezzaExtra = [&](f32 z) { return (road_.larghezzaAt(z) - 1.0f) * Road::ROAD_HALF_WORLD; };

    if (notte_.lampioniOgni > 0.0f && !viale_.attivo) { // col viale: lampioni a Y (game/viale.cpp)
        spriteLampione_[0] = disegnaLampione(notte_.coloreLampioni, false);
        spriteLampione_[1] = disegnaLampione(notte_.coloreLampioni, true);
        // Centro dello sprite -> palo: 14.5 px a destra (lampione di destra).
        const f32 paloDalCentro = 14.5f * Renderer::SPRITE_WORLD_PX * LAMPIONE_SCALA;
        for (f32 z = notte_.lampioniOgni * 0.5f; z < giro; z += notte_.lampioniOgni) {
            if (!libero(z)) continue;
            const f32 x = LAMPIONE_PALO_X + larghezzaExtra(z) - paloDalCentro;
            lampioniZ_.push_back(z);
            for (i32 lato : {1, -1}) {
                SpriteInstance s;
                s.worldZ = z;
                s.worldX = (f32)lato * x;
                s.scale = LAMPIONE_SCALA;
                s.sprite = &spriteLampione_[lato > 0 ? 0 : 1];
                lampioni_.push_back(s);
            }
        }
    }

    std::stable_sort(lampioni_.begin(), lampioni_.end(),
                     [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
    std::printf("notte %s: %zu lampioni ai lati\n", livelloId.c_str(), lampioni_.size());
}

void Game::aggiornaNotte(f32 dt) {
    if (viale_.attivo) aggiornaViale(); // isola della rotatoria (game/viale.cpp)
    const f32 obiettivo = notte_.attiva ? 1.0f : 0.0f;
    const f32 passo = dt / NOTTE_TRANSIZIONE_S;
    if (notteForza_ < obiettivo) notteForza_ = std::min(obiettivo, notteForza_ + passo);
    else if (notteForza_ > obiettivo) notteForza_ = std::max(obiettivo, notteForza_ - passo);
}

void Game::disegnaNotte() {
    if (notteForza_ <= 0.0f) return;
    Renderer::NotteFrame n;
    n.forza = notteForza_;
    n.playerZ = road_.playerZ;
    if (notte_.attiva && !lampioniZ_.empty()) {
        n.lampioniZ = lampioniZ_.data();
        n.nLampioni = (i32)lampioniZ_.size();
    }
    if (viale_.attivo) {
        // Lampione a Y al centro dello spartitraffico: una lampada sopra la
        // nostra carreggiata, una sopra quella opposta.
        const f32 xSpart = -(Road::ROAD_HALF_WORLD + viale_.spartitraffico * 0.5f);
        n.teste[0] = xSpart + VIALE_BRACCIO;
        n.teste[1] = xSpart - VIALE_BRACCIO;
        n.testaY = VIALE_TESTA_Y;
        n.controMano = viale_.opposta > 0.0f;
        n.controManoDa = vialePienoDa_;
        n.controManoFino = vialePienoFino_;
        n.xControMano = -(Road::ROAD_HALF_WORLD + viale_.spartitraffico + viale_.opposta * 0.3f);
    } else {
        n.teste[0] = LAMPIONE_PALO_X - LAMPIONE_TESTA_DAL_PALO;
        n.teste[1] = -n.teste[0];
        n.testaY = LAMPIONE_TESTA_Y;
    }
    n.coloreLampioni = notte_.coloreLampioni;
    n.fari = notte_.attiva && notte_.fari && !playerFlipping_ ? 1.0f : 0.0f;
    n.fariX = autoSchermoX_;
    n.fariFugaX = autoSchermoX_;
    // Andrea 20/12 sera ("the lights react to the turning of the car"): i coni
    // seguono la posa mostrata dell'auto (-4..4) e la coda in derapata.
    n.fariSterzo = std::clamp(posaLivello_ / 4.0f + sovrasterzo_ * 0.5f, -1.0f, 1.0f);
    n.tempo = tempoGiocoS_;
    ren_.applicaNotte(n);
}

} // namespace sgl

namespace sgl {

void Game::skylineUdine(Sprite& s) {
    // Andrea 20/12: gli alberi dello sfondo erano troppo grandi e troppo alti
    // rispetto alle altre grafiche: a meta' misura, appoggiati all'orizzonte
    // (ripetuti due volte, cosi' il giro dello skyline resta senza giunte).
    // A destra il colle con il castello di Udine, scuro, con poche finestre
    // accese. Solo in memoria: il PNG di Andrea non si tocca.
    const i32 W = s.width, H = s.height;
    if (W < 64 || H < 32 || (W & 1) || (H & 1) || s.pixels.size() != (size_t)W * H || s.palette.empty()) return;
    // Colori del cielo = quelli delle prime righe (stelle e fondo).
    std::vector<bool> cielo(256, false);
    const i32 righeCielo = H / 4;
    for (i32 y = 0; y < righeCielo; ++y)
        for (i32 x = 0; x < W; ++x) cielo[s.pixels[(size_t)y * W + x]] = true;
    cielo[0] = true;
    std::vector<u8> nuovo(s.pixels.size());
    for (i32 y = 0; y < H; ++y)
        for (i32 x = 0; x < W; ++x) {
            u8 idx = 0;
            if (y >= H / 2) idx = s.pixels[(size_t)((y - H / 2) * 2) * W + (size_t)((x * 2) % W)];
            if (cielo[idx]) {
                // Fondo: il cielo originale qui, o (dove c'erano gli alberi grandi) quello piu' in alto.
                const u8 qui = s.pixels[(size_t)y * W + x];
                idx = cielo[qui] ? qui : s.pixels[(size_t)(y % righeCielo) * W + x];
            }
            nuovo[(size_t)y * W + x] = idx;
        }
    s.pixels.swap(nuovo);
    // Colori nuovi in coda alla palette (se c'e' posto).
    if (s.palette.size() + 4 > 256) return;
    const u8 COLLE = (u8)s.palette.size(), CASTELLO = (u8)(COLLE + 1), LUCE = (u8)(COLLE + 2), ORO_S = (u8)(COLLE + 3);
    s.palette.push_back(0xFF262A3Cu);
    s.palette.push_back(0xFF14162Au);
    s.palette.push_back(0xFFFFC850u);
    s.palette.push_back(0xFFB0802Cu);
    auto metti = [&](i32 x, i32 y, u8 c) {
        if (x >= 0 && x < W && y >= 0 && y < H) s.pixels[(size_t)y * W + x] = c;
    };
    // Base: la riga piu' alta del terreno sotto gli alberi (fascia in fondo).
    const i32 base = H - 6;
    const i32 cx = W * 70 / 100, mezzo = W * 15 / 100, alto = H * 16 / 100;
    for (i32 x = cx - mezzo; x <= cx + mezzo; ++x) {
        const f32 t = (f32)(x - cx) / (f32)mezzo;
        const i32 cima = base - (i32)((f32)alto * (1.0f - t * t * (0.6f + 0.4f * t * t)));
        for (i32 y = cima; y < base; ++y) // dietro agli alberi: solo dove c'e' cielo
            if (y >= 0 && cielo[s.pixels[(size_t)y * W + x]]) metti(x, y, COLLE);
    }
    // Castello: corpo lungo e basso sulla cima, tetto spiovente, campanile a sinistra.
    const i32 cima = base - alto;
    const i32 c0 = cx - mezzo * 45 / 100, c1 = cx + mezzo * 40 / 100;
    for (i32 y = cima - 7; y <= cima + 1; ++y)
        for (i32 x = c0; x <= c1; ++x) metti(x, y, CASTELLO);
    for (i32 k = 0; k < 3; ++k)
        for (i32 x = c0 + k; x <= c1 - k; ++x) metti(x, cima - 8 - k, CASTELLO);
    const i32 tx = c0 - 4;
    for (i32 y = cima - 16; y <= cima + 1; ++y)
        for (i32 x = tx; x < tx + 3; ++x) metti(x, y, CASTELLO);
    metti(tx + 1, cima - 17, CASTELLO);
    metti(tx + 1, cima - 18, CASTELLO);
    // L'angelo del castello (Andrea 20/12 sera: "put an angel on top of a
    // tower pointing"): figura dorata sulla guglia, ali aperte, braccio teso
    // che indica verso il viale. Oro illuminato, ali in ombra.
    {
        const i32 ax = tx + 1, ay = cima - 19; // piedi sulla guglia
        static constexpr const char* ANGELO[] = {
            "..G....",   // testa
            "WWG....",   // ala sinistra alzata
            ".WGGGGG",   // ala, corpo, braccio teso che indica
            "..G....",   // veste
            ".GGG...",   // orlo della veste
        };
        for (i32 r = 0; r < 5; ++r)
            for (i32 c = 0; c < 7; ++c) {
                const char k = ANGELO[r][c];
                if (k == '.') continue;
                metti(ax - 2 + c, ay - 4 + r, k == 'G' ? LUCE : ORO_S);
            }
    }
    // Finestre accese, poche e a caso ma fisse.
    for (i32 x = c0 + 3; x < c1 - 2; x += 5)
        if (((x * 7) % 3) != 0) metti(x, cima - 4, LUCE);
    // Mura e rampa del colle.
    for (i32 x = c1 + 1; x < c1 + mezzo * 30 / 100; ++x) metti(x, cima + 2 + (x - c1) / 3, CASTELLO);
}

} // namespace sgl
