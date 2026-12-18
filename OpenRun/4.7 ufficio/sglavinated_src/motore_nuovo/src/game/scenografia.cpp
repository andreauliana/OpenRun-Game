// SPDX-License-Identifier: MIT
// V49 V9 scenografia (Andrea 17/12): oggetti di scenario in piu' nelle zone
// vuote, da un campo nuovo di livello.json, solo con la chiave "scenografia"
// accesa. Chiave spenta o campo assente: il paesaggio di oggi, intatto.
#include "game/scenografia.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {
// Stessi numeri del posizionamento del paesaggio (game.cpp): fascia bordo
// strada 250..900 unita' oltre il bordo, scala per l'altezza degli oggetti.
constexpr f32 SCENOGRAFIA_BORDO_MIN = 250.0f;
constexpr f32 SCENOGRAFIA_BORDO_MAX = 900.0f;
constexpr f32 SCENOGRAFIA_ALTEZZA_MONDO = 1280.0f;
constexpr size_t SCENOGRAFIA_MAX_VOCI = 128;
constexpr i32 SCENOGRAFIA_QUANTI_MAX = 32;

i32 latoDaNome(const std::string& s) {
    if (s == "destro" || s == "dx" || s == "dritto") return 1;
    if (s == "sinistro" || s == "sx") return -1;
    if (s == "entrambi" || s == "both") return 0;
    return 1; // default: lato destro
}
} // namespace

bool leggiScenografia(const JsonValue* radice, std::vector<VoceScenografia>& out) {
    out.clear();
    if (!radice || !jsonIsObject(*radice)) return false;
    JsonValue campo;
    if (!jsonGet(jsonAsObject(*radice), "scenografia", campo) || !jsonIsArray(campo)) return false;
    for (const JsonValue& v : jsonAsArray(campo)) {
        if (out.size() >= SCENOGRAFIA_MAX_VOCI) break;
        if (!jsonIsObject(v)) continue;
        const JsonObject& o = jsonAsObject(v);
        VoceScenografia voce;
        JsonValue c;
        if (!jsonGet(o, "oggetto", c) || !jsonIsString(c)) continue;
        voce.oggetto = jsonAsString(c);
        if (voce.oggetto.empty()) continue;
        if (jsonGet(o, "lato", c) && jsonIsString(c)) voce.lato = latoDaNome(jsonAsString(c));
        if (jsonGet(o, "segmento", c) && jsonIsNumber(c))
            voce.segmento = std::clamp((i32)jsonAsNumber(c), 0, 1000000);
        if (jsonGet(o, "quanti", c) && jsonIsNumber(c))
            voce.quanti = std::clamp((i32)jsonAsNumber(c), 1, SCENOGRAFIA_QUANTI_MAX);
        if (jsonGet(o, "ogni", c) && jsonIsNumber(c))
            voce.ogni = std::clamp((i32)jsonAsNumber(c), 1, 1000);
        if (jsonGet(o, "distanza", c) && jsonIsNumber(c))
            voce.distanza = std::clamp((f32)jsonAsNumber(c), 0.0f, 8.0f);
        out.push_back(std::move(voce));
    }
    return !out.empty();
}

i32 disponiScenografia(const Road& road, const std::vector<VoceScenografia>& voci,
                       const std::vector<i32>& idxSprite, const Renderer& ren,
                       std::vector<SpriteInstance>& out) {
    const i32 giro = road.totalLength();
    if (giro <= 0) return 0;
    const f32 bordo = Road::ROAD_WIDTH * 0.5f;
    const f32 giroF = (f32)giro;
    const f32 bivioZ = road.bivioInizioZ();
    i32 aggiunti = 0;
    for (size_t v = 0; v < voci.size(); ++v) {
        const VoceScenografia& voce = voci[v];
        const i32 idx = v < idxSprite.size() ? idxSprite[v] : -1;
        if (idx < 0) continue;
        const Sprite* sprite = ren.oggettoSprite(idx);
        if (!sprite || sprite->width <= 0 || sprite->height <= 0) continue;
        // Stessa scala del paesaggio: gli oggetti alti arrivano a ~2 auto.
        const f32 scala = std::clamp(
            SCENOGRAFIA_ALTEZZA_MONDO / ((f32)sprite->height * Renderer::SPRITE_WORLD_PX), 1.0f, 4.0f);
        const f32 metaLarghezza = 0.5f * (f32)sprite->width * Renderer::SPRITE_WORLD_PX * scala;
        // Sempre oltre il bordo strada: |x| >= 1200 + 250 > 900, mai raggiungibile.
        const f32 distanza = SCENOGRAFIA_BORDO_MIN +
                             voce.distanza * (SCENOGRAFIA_BORDO_MAX - SCENOGRAFIA_BORDO_MIN);
        const i32 primo = voce.lato == 0 ? -1 : voce.lato;
        const i32 ultimo = voce.lato == 0 ? 1 : voce.lato;
        for (i32 lato = primo; lato <= ultimo; lato += (voce.lato == 0 ? 2 : 1)) {
            for (i32 q = 0; q < voce.quanti; ++q) {
                const i32 seg = voce.segmento + q * voce.ogni;
                f32 z = std::fmod((f32)seg * (f32)Road::SEG_LEN, giroF);
                if (z < 0.0f) z += giroF;
                if (road.sospesoAt(z) || road.galleriaAt(z)) continue;
                SpriteInstance o;
                o.worldZ = z;
                f32 x = bordo + distanza + metaLarghezza;
                // Al bivio la strada si apre: stesso margine dal bordo esterno dei rami.
                if (bivioZ > 0.0f && bivioZ < giroF && z >= bivioZ) x += Road::BIVIO_DIST;
                o.worldX = (f32)lato * x;
                if (std::fabs(o.worldX) <= 900.0f) continue; // regola del blocco: mai raggiungibile
                o.scale = scala;
                o.sprite = sprite;
                o.paletteBase = 0;
                out.push_back(o);
                ++aggiunti;
            }
        }
    }
    return aggiunti;
}

} // namespace sgl
