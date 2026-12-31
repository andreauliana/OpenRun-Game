// SPDX-License-Identifier: MIT
// Insegne al neon (Andrea 31/12: "prova hotel"). Il disegno resta fermo: due
// colori della scritta si scambiano di posto nella palette, come si faceva sul
// Mega Drive. Nessun colore nuovo e nessun fotogramma in piu'.
// livello.json "insegne": [{"oggetto": id del catalogo, "area": [x0, y0, x1, y1]
// in pixel del disegno, estremi compresi, "ogni_s": secondi fra due scambi}].
#include "game/game.h"
#include <algorithm>

namespace sgl {

void Game::leggiInsegne(const JsonValue* radice) {
    insegneVoci_.clear();
    JsonValue v;
    if (!radice || !jsonIsObject(*radice) || !jsonGet(jsonAsObject(*radice), "insegne", v) || !jsonIsArray(v)) return;
    for (const JsonValue& voce : jsonAsArray(v)) {
        if (!jsonIsObject(voce)) continue;
        const JsonObject& o = jsonAsObject(voce);
        JsonValue id, area, ogni;
        if (!jsonGet(o, "oggetto", id) || !jsonIsString(id)) continue;
        if (!jsonGet(o, "area", area) || !jsonIsArray(area) || jsonAsArray(area).size() != 4) continue;
        VoceInsegna n;
        n.oggetto = jsonAsString(id);
        bool numeri = true;
        for (size_t i = 0; i < 4; ++i) {
            const JsonValue& a = jsonAsArray(area)[i];
            if (jsonIsNumber(a)) n.area[i] = (i32)jsonAsNumber(a); else numeri = false;
        }
        if (!numeri) continue;
        if (jsonGet(o, "ogni_s", ogni) && jsonIsNumber(ogni)) n.ogniS = std::max(0.2f, (f32)jsonAsNumber(ogni));
        insegneVoci_.push_back(n);
    }
}

void Game::preparaInsegne() {
    // Dopo gli altri passi del caricamento: i colori del traffico si scelgono
    // dai disegni com'erano, quindi non cambiano.
    for (const VoceInsegna& v : insegneVoci_) {
        const auto it = oggettoPerNome_.find(v.oggetto.substr(v.oggetto.rfind('.') + 1)); // nome dopo l'ultimo punto
        if (it != oggettoPerNome_.end()) ren_.aggiungiInsegna(it->second, v.area, v.ogniS);
    }
}

} // namespace sgl
