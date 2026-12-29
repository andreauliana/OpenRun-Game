// SPDX-License-Identifier: MIT
// Ritocchi di Andrea sulla mappa dei percorsi (29/12: oggetti spostati, tolti
// e aggiunti sul PDF). Il motore dispone oggetti e cartelloni a caso dal seme;
// se il livello ha un ritocchi.json, nel tratto che copre valgono invece le
// posizioni scritte li'. Fuori dal tratto, e senza il file, resta tutto com'era.
//
// dati/livelli/<id>/ritocchi.json:
//   "segmenti": 5200        lunghezza della tappa per cui e' stato scritto: se
//                           il tracciato cambia, il file non vale piu' e si salta
//   "da_segmento", "a_segmento"
//   "oggetti": {"cespuglio": [[z, x, larghezza], ...],      sprite del livello
//               "comuni/freccia_curva_dx": [...],           sprite comuni
//               "viale_siepe": [...],                       viale (lv_03)
//               "sponsor/brinis_udine": [[z, x], ...]}      cartelloni
//   "terra": true           anche gli oggetti sotto il ponte e le sue rampe (mare,
//                           spiaggia, prato) sono scritti qui: valgono al posto
//                           di quelli a caso. Senza, sotto il ponte non cambia nulla
// z, x e larghezza in unita' mondo, x dal centro della strada. I ciuffi d'erba
// non sono sulla mappa: restano quelli del paesaggio.
#include "game/game.h"
#include "core/json_mini.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sgl {

namespace {
std::string leggiFileTesto(const std::string& path) { // come in game.cpp
    std::string testo;
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return testo;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) testo.append(buf, n);
    std::fclose(f);
    return testo;
}
} // namespace

void Game::applicaRitocchi(const std::string& livelloId) {
    ritocchiDa_ = ritocchiA_ = 0.0f;
    JsonReader file(leggiFileTesto(percorsoDati("motore_nuovo/dati/livelli/" + livelloId + "/ritocchi.json")));
    if (!file.parse() || !jsonIsObject(file.valore())) return;
    const JsonObject& radice = jsonAsObject(file.valore());
    auto numero = [&radice](const char* k) {
        JsonValue v;
        return jsonGet(radice, k, v) && jsonIsNumber(v) ? (i32)jsonAsNumber(v) : 0;
    };
    const i32 nSeg = (i32)road_.segments().size();
    if (numero("segmenti") != nSeg) {
        std::printf("ritocchi %s: scritti per %d segmenti, la tappa ne ha %d: saltati\n", livelloId.c_str(), numero("segmenti"), nSeg);
        return;
    }
    JsonValue oggetti;
    if (!jsonGet(radice, "oggetti", oggetti) || !jsonIsObject(oggetti)) return;
    const f32 da = (f32)(numero("da_segmento") * Road::SEG_LEN), a = (f32)(numero("a_segmento") * Road::SEG_LEN);
    if (a <= da) return;
    JsonValue terra;
    const bool conTerra = jsonGet(radice, "terra", terra) && std::get_if<bool>(&terra.v) && std::get<bool>(terra.v);
    ritocchiDa_ = da;
    ritocchiA_ = a;

    // Via le posizioni a caso del tratto, tranne i ciuffi d'erba.
    std::vector<const Sprite*> ciuffi;
    for (const std::string& nome : pezziPerRuolo(0)) ciuffi.push_back(spriteOggetto(nome));
    const std::vector<std::string> edifici = pezziPerRuolo(3);
    auto nelTratto = [da, a](const SpriteInstance& o) { return o.worldZ >= da && o.worldZ < a; };
    auto togli = [&](std::vector<SpriteInstance>& v) {
        v.erase(std::remove_if(v.begin(), v.end(), [&](const SpriteInstance& o) {
            return nelTratto(o) && std::find(ciuffi.begin(), ciuffi.end(), o.sprite) == ciuffi.end();
        }), v.end());
    };
    togli(oggettiStrada_);
    togli(cartelloni_);
    if (conTerra) { // restano i ciuffi e cio' che disegna il codice (gabbiani, pesci)
        oggettiTerra_.erase(std::remove_if(oggettiTerra_.begin(), oggettiTerra_.end(), [&](const SpriteInstance& o) {
            return o.sprite && nelTratto(o) && std::find(ciuffi.begin(), ciuffi.end(), o.sprite) == ciuffi.end();
        }), oggettiTerra_.end());
    }
    if (viale_.attivo) {
        togli(lampioni_);
        lampioniZ_.erase(std::remove_if(lampioniZ_.begin(), lampioniZ_.end(),
                                        [da, a](f32 z) { return z >= da && z < a; }), lampioniZ_.end());
    }

    i32 messi = 0, ignoti = 0;
    for (const auto& voce : jsonAsObject(oggetti)) {
        const std::string& nome = voce.first;
        if (!jsonIsArray(voce.second)) continue;
        const bool sponsor = nome.rfind("sponsor/", 0) == 0;
        const bool delViale = viale_.attivo && nome.rfind("viale_", 0) == 0;
        const Sprite* s = nullptr;
        if (sponsor) {
            const i32 idx = risolviSponsorSprite(nome.substr(8));
            s = idx >= 0 ? ren_.sponsorSprite(sponsorSpriteIdx_[(size_t)idx]) : nullptr;
        } else {
            s = delViale ? spriteViale(nome.substr(6)) : spriteOggetto(nome);
        }
        if (!s || s->width <= 0) { ++ignoti; continue; }
        // Movimento dei pezzi del mare, come in disponiTerraPonte.
        const u8 anima = nome == "comuni/barca" ? 1 : nome == "comuni/motoscafo" ? 2 : nome == "comuni/boa" ? 3
                       : nome == "comuni/faro" ? 4 : 0;
        const bool palazzo = delViale ? vialeCasa(nome.substr(6))
                                      : std::find(edifici.begin(), edifici.end(), nome) != edifici.end();
        for (const JsonValue& riga : jsonAsArray(voce.second)) {
            if (!jsonIsArray(riga)) continue;
            const JsonArray& r = jsonAsArray(riga);
            if (r.size() < (sponsor ? 2u : 3u)) continue;
            SpriteInstance o;
            o.worldZ = (f32)jsonAsNumber(r[0]);
            o.worldX = (f32)jsonAsNumber(r[1]);
            if (!nelTratto(o)) continue;
            o.sprite = s;
            if (!sponsor) o.scale = (f32)jsonAsNumber(r[2]) / ((f32)s->width * Renderer::SPRITE_WORLD_PX);
            o.palazzo = palazzo;
            if (delViale && palazzo) { // come metti() in viale.cpp
                o.profondita = 0.33f * (f32)jsonAsNumber(r[2]);
                o.fiancoPiatto = true;
            }
            if (conTerra && !sponsor && !delViale && road_.sospesoAt(o.worldZ)) {
                // Sotto il ponte: sul terreno basso, lo disegna drawRoad.
                o.palazzo = false;
                o.anima = anima;
                o.fase = std::fmod(o.worldZ * 0.0137f + std::fabs(o.worldX) * 0.0071f, 6.28f); // non tutte insieme
                oggettiTerra_.push_back(o);
                ++messi;
                continue;
            }
            (sponsor ? cartelloni_ : delViale ? lampioni_ : oggettiStrada_).push_back(o);
            ++messi;
            // La luce a terra segue i lampioni a Y dello spartitraffico.
            const f32 xSpart = -(Road::ROAD_HALF_WORLD * road_.larghezzaAt(o.worldZ) + viale_.spartitraffico * 0.5f);
            if (delViale && nome == "viale_lampione_y" && std::fabs(o.worldX - xSpart) < 150.0f)
                lampioniZ_.push_back(o.worldZ);
        }
    }
    std::sort(lampioniZ_.begin(), lampioniZ_.end());
    std::stable_sort(lampioni_.begin(), lampioni_.end(),
                     [](const SpriteInstance& p, const SpriteInstance& q) { return p.worldZ < q.worldZ; });
    std::printf("ritocchi %s: %d fra oggetti e cartelloni, %d nomi sconosciuti\n", livelloId.c_str(), messi, ignoti);
}

const Sprite* Game::spriteOggetto(const std::string& nome) const {
    const auto it = oggettoPerNome_.find(nome);
    return it != oggettoPerNome_.end() ? ren_.oggettoSprite(it->second) : nullptr;
}

} // namespace sgl
