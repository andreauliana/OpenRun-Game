// SPDX-License-Identifier: MIT
// Notte (Andrea 20/12): "un livello piu' notturno, quello con gli alberi in
// sfondo", ispirato alle strade di Udine di notte (viale Monsignor Nogara):
// luci delle auto e dei lampioni, alberi radi sullo spartitraffico centrale.
// Si accende con il blocco "notte" di livello.json; toglierlo = giorno di
// sempre. Il disegno della notte e' in render/notte.cpp.
//
//   "notte": {
//     "lampioni_ogni": 8000,          passo dei lampioni (unita' mondo), 0 = niente
//     "colore_lampioni": "#FFA040",   luce al sodio
//     "fari": true,                   fari dell'auto del giocatore sull'asfalto
//     "spartitraffico_alberi_ogni": 9000   alberi radi in mezzo alla strada, 0 = niente
//   }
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
constexpr f32 LAMPIONE_PALO_X = Road::ROAD_HALF_WORLD + 260.0f; // palo oltre i paletti
constexpr f32 ALBERO_MEZZO_SCALA = 1.4f;
constexpr f32 PARTENZA_LIBERA_Z = 70000.0f; // inizio tappa libero, come sfoltisciIngressoTappa (INGRESSO_Z)
constexpr f32 ALBERO_MEZZO_LARGO = 220.0f; // meta' aiuola + meta' auto (urto, unita' mondo)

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

// Albero dello spartitraffico: l'albero del livello sopra un'aiuola bassa
// con il cordolo (cosi' si capisce che sta su un'isola, non in strada).
Sprite alberoSuAiuola(const Sprite& albero) {
    if (albero.width <= 0 || albero.height <= 0 || albero.palette.empty()) return Sprite{};
    constexpr i32 AIUOLA_H = 7;
    Sprite s;
    s.width = albero.width;
    s.height = albero.height + AIUOLA_H - 2; // le radici affondano un poco nell'aiuola
    s.palette = albero.palette;
    if (s.palette.size() > 252) s.palette.resize(252);
    const u8 cordolo = (u8)s.palette.size();
    s.palette.push_back(0xFFB8B8B0u);  // cordolo chiaro
    s.palette.push_back(0xFF6E6E68u);  // cordolo in ombra
    s.palette.push_back(0xFF1E3A1Eu);  // terra e erba dell'aiuola
    s.pixels.assign((size_t)s.width * s.height, 0);
    for (i32 y = 0; y < albero.height; ++y)
        for (i32 x = 0; x < albero.width; ++x) {
            const u8 c = albero.pixels[(size_t)y * albero.width + x];
            if (c != 0 && c < cordolo) s.pixels[(size_t)y * s.width + x] = c;
        }
    const i32 y0 = s.height - AIUOLA_H;
    const f32 cx = (f32)(s.width - 1) * 0.5f, rx = (f32)s.width * 0.48f, ry = (f32)AIUOLA_H * 0.5f;
    for (i32 y = y0; y < s.height; ++y)
        for (i32 x = 0; x < s.width; ++x) {
            const f32 dx = ((f32)x - cx) / rx, dy = ((f32)(y - y0) - ry + 0.5f) / ry;
            const f32 d = dx * dx + dy * dy;
            if (d > 1.0f) continue;
            u8& p = s.pixels[(size_t)y * s.width + x];
            if (d > 0.55f) p = (u8)(dy > 0.0f ? cordolo + 1 : cordolo);
            else if (p == 0 || y >= s.height - 3) p = (u8)(cordolo + 2);
        }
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
    notte_.spartitrafficoAlberiOgni = std::max(0.0f, numero(o, "spartitraffico_alberi_ogni", 0.0f));
    if (notte_.spartitrafficoAlberiOgni > 0.0f)
        notte_.spartitrafficoAlberiOgni = std::max(notte_.spartitrafficoAlberiOgni, 3000.0f);
}

void Game::preparaNotte(Sprite& skyline, const std::string& livelloId) {
    lampioni_.clear();
    lampioniZ_.clear();
    alberiMezzo_.clear();
    if (!notte_.attiva) return;
    // Skyline: alberi e colline in sagoma contro il cielo, luci accese.
    for (size_t i = 1; i < skyline.palette.size(); ++i)
        if ((skyline.palette[i] >> 24) != 0) skyline.palette[i] = Renderer::coloreSagoma(skyline.palette[i]);

    const f32 giro = (f32)road_.totalLength();
    const f32 fine = giro - (f32)((Road::BIVIO_SEG + Road::BIVIO_RETTILINEO_PRIMA) * Road::SEG_LEN);
    auto libero = [&](f32 z) {
        if (z >= fine || road_.galleriaAt(z)) return false;
        return std::fabs(road_.incrocioD(z)) > Road::INCROCIO_ZONA + 600.0f;
    };
    auto larghezzaExtra = [&](f32 z) { return (road_.larghezzaAt(z) - 1.0f) * Road::ROAD_HALF_WORLD; };

    if (notte_.lampioniOgni > 0.0f) {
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

    if (notte_.spartitrafficoAlberiOgni > 0.0f) {
        spriteAlberoMezzo_ = alberoSuAiuola(caricaSpriteRaw(
            percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + livelloId + "/albero.sglraw")));
        if (spriteAlberoMezzo_.width > 0) {
            // Radi e non a metronomo: ogni albero si sposta un poco (seme fisso).
            u32 h = seed_ ^ 0x4E4F5454u;
            for (f32 z = PARTENZA_LIBERA_Z; z < giro; z += notte_.spartitrafficoAlberiOgni) {
                h = h * 1664525u + 1013904223u;
                const f32 zz = z + (f32)((h >> 8) % 1000u) / 1000.0f * notte_.spartitrafficoAlberiOgni * 0.4f;
                if (!libero(zz) || !libero(zz + 1500.0f) || !libero(zz - 1500.0f)) continue;
                if (road_.larghezzaAt(zz) > 1.05f) continue; // strada larga: corsie in mezzo
                SpriteInstance s;
                s.worldZ = zz;
                s.worldX = 0.0f;
                s.scale = ALBERO_MEZZO_SCALA;
                s.sprite = &spriteAlberoMezzo_;
                lampioni_.push_back(s);
                alberiMezzo_.push_back(zz);
            }
        }
    }
    std::stable_sort(lampioni_.begin(), lampioni_.end(),
                     [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
    std::printf("notte %s: %zu lampioni, %zu alberi in mezzo\n", livelloId.c_str(),
                lampioni_.size() - alberiMezzo_.size(), alberiMezzo_.size());
}

bool Game::toccaAlberoMezzo() const {
    // Albero in mezzo: e' un ostacolo vero (Andrea 19/12, niente urti
    // invisibili ne' alberi attraversati). Stessa finestra degli urti con le
    // auto: dove a schermo c'e' il muso dell'auto.
    if (alberiMezzo_.empty() || std::fabs(player_.x) >= ALBERO_MEZZO_LARGO) return false;
    const f32 giro = (f32)road_.totalLength();
    if (giro <= 0.0f) return false;
    for (f32 z : alberiMezzo_) {
        f32 dz = std::fmod(z - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        if (dz > URTO_Z_MIN && dz < URTO_Z_MAX) return true;
    }
    return false;
}

void Game::aggiornaNotte(f32 dt) {
    // Albero dello spartitraffico preso in pieno: botta secca, si perde
    // velocita' e l'auto rimbalza nella corsia dal lato dove stava. Niente
    // ribaltamento: e' un ostacolo del viale, non una trappola.
    const bool tocca = toccaAlberoMezzo() && !playerFlipping_ && !arrivo_;
    if (tocca && !alberoToccato_) {
        ++urtiGara_;
        const i32 lato = player_.x >= 0.0f ? 1 : -1;
        segnaBotta(-lato);
        player_.speed *= 0.85f; // come la botta con un rivale (-15%)
        player_.x = (f32)lato * (ALBERO_MEZZO_LARGO + 40.0f);
        urtoTraffico_ = true;
        urtoEffettoDurataS_ = 0.55f;
        urtoEffettoS_ = urtoEffettoDurataS_;
        mixer_.suonaUrto(false);
    }
    alberoToccato_ = tocca;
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
    n.testaX = LAMPIONE_PALO_X - LAMPIONE_TESTA_DAL_PALO;
    n.testaY = LAMPIONE_TESTA_Y;
    n.coloreLampioni = notte_.coloreLampioni;
    n.fari = notte_.attiva && notte_.fari && !playerFlipping_ ? 1.0f : 0.0f;
    n.fariX = autoSchermoX_;
    n.fariFugaX = autoSchermoX_;
    ren_.applicaNotte(n);
}

} // namespace sgl
