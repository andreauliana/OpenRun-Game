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

// "sole": {"lato": "sinistra" | "destra", "ombra": 0..0.5, "lunghezza": 0.3..2}
void Game::leggiSole(const JsonValue* radice) {
    Renderer::Sole sole;
    JsonValue blocco;
    if (radice && jsonIsObject(*radice) && jsonGet(jsonAsObject(*radice), "sole", blocco) && jsonIsObject(blocco)) {
        const JsonObject& o = jsonAsObject(blocco);
        JsonValue lato;
        const bool destra = jsonGet(o, "lato", lato) && std::holds_alternative<std::string>(lato.v) &&
                            std::get<std::string>(lato.v) == "destra";
        sole.lato = destra ? 1 : -1;
        sole.ombra = std::clamp(numero(o, "ombra", 0.2f), 0.0f, 0.5f);
        sole.lunghezza = std::clamp(numero(o, "lunghezza", 1.0f), 0.3f, 2.0f);
    }
    ren_.impostaSole(sole);
}

void Game::preparaNotte(const std::string& livelloId) {
    lampioni_.clear();
    lampioniZ_.clear();
    if (!notte_.attiva) return;

    const f32 giro = (f32)road_.totalLength();
    const f32 fine = giro - (f32)((road_.bivioSeg() + Road::BIVIO_RETTILINEO_PRIMA) * Road::SEG_LEN);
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
    // Verso la tappa nuova la notte cambia insieme al cielo, prima del checkpoint.
    const Notte& meta = sfondoAnticipato_ && prossima_ ? prossima_->notte_ : notte_;
    const f32 obiettivo = meta.attiva ? 1.0f : 0.0f;
    if (meta.attiva) fariNotte_ = meta.fari;
    const f32 passo = dt / NOTTE_TRANSIZIONE_S;
    if (notteForza_ < obiettivo) notteForza_ = std::min(obiettivo, notteForza_ + passo);
    else if (notteForza_ > obiettivo) notteForza_ = std::max(obiettivo, notteForza_ - passo);
}

Renderer::NotteFrame Game::fotogrammaNotte() const {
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
    n.fari = fariNotte_ && !playerFlipping_ ? 1.0f : 0.0f;
    n.fariX = autoSchermoX_;
    n.fariFugaX = autoSchermoX_;
    // Andrea 20/12 sera ("the lights react to the turning of the car"): i coni
    // seguono la posa mostrata dell'auto (-4..4) e la coda in derapata.
    n.fariSterzo = std::clamp(posaLivello_ / 4.0f + sovrasterzo_ * 0.5f, -1.0f, 1.0f);
    n.tempo = tempoGiocoS_;
    return n;
}

void Game::raccogliLuciNotte() {
    if (notteForza_ > 0.0f) ren_.raccogliLuciNotte(fotogrammaNotte());
}

void Game::disegnaNotte() {
    if (notteForza_ > 0.0f) ren_.applicaNotte(fotogrammaNotte());
}

} // namespace sgl
