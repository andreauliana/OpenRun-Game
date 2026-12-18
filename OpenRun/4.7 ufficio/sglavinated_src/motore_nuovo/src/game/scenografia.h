// SPDX-License-Identifier: MIT
#pragma once
#include "core/json_mini.h"
#include "core/types.h"
#include "render/renderer.h"
#include "road/road.h"
#include <string>
#include <vector>

namespace sgl {

// V49 V9 scenografia (Andrea 17/12): oggetti di scenario in piu' nelle zone
// vuote del percorso, dichiarati in un campo nuovo di livello.json e messi in
// gioco SOLO con la chiave config "scenografia" accesa. Campo assente o chiave
// spenta = esattamente il paesaggio di oggi.
// Solo oggetti di scenario (obj_*): mai cartelloni sponsor, auto o personaggi.
// Nessun oggetto raggiungibile dall'auto: |worldX| sempre > 900 (in pratica
// oltre il bordo della carreggiata, come gli oggetti del paesaggio).
struct VoceScenografia {
    std::string oggetto; // id del catalogo (es. "oggetto.lv_01_neon.albero")
    i32 lato = 1;        // +1 destro, -1 sinistro, 0 entrambi
    i32 segmento = 0;    // segmento di partenza (0 = inizio tappa)
    i32 quanti = 1;      // oggetti per lato
    i32 ogni = 8;        // segmenti fra un oggetto e il successivo
    f32 distanza = 1.0f; // 0 = appena fuori strada, 1 = fascia esterna
};

// Legge il campo "scenografia" di livello.json:
// "scenografia": [
//   {"oggetto": "oggetto.lv_01_neon.cespuglio", "lato": "destro",
//    "segmento": 2384, "quanti": 3, "ogni": 12, "distanza": 0.5}
// ]
// Campo assente o non array: out vuoto, false. Le voci non valide (id non
// stringa o vuoto, numeri fuori scala) vengono scartate silenziosamente.
// Lato accettato: "destro"/"dx", "sinistro"/"sx", "entrambi" (default destro).
bool leggiScenografia(const JsonValue* radice, std::vector<VoceScenografia>& out);

// Posiziona gli oggetti delle voci lungo la strada (z del segmento, lato),
// saltando ponte sospeso e galleria (stesse regole del paesaggio). Gli sprite
// vanno registrati prima nel Renderer: idxSprite[i] e' l'indice della voce i
// (-1 = sprite mancante, voce saltata). Nessuna allocazione dopo l'init.
// Restituisce quante istanze sono state aggiunte a out.
i32 disponiScenografia(const Road& road, const std::vector<VoceScenografia>& voci,
                       const std::vector<i32>& idxSprite, const Renderer& ren,
                       std::vector<SpriteInstance>& out);

} // namespace sgl
