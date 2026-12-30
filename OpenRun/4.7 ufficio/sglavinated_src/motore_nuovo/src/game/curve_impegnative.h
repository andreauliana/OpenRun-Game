// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <algorithm>
#include <cmath>

// Curve impegnative (Andrea 29/12: "anche durante il ponte e' difficile che il
// veicolo vada fuori strada, basta schiacciare il tasto avanti"). Chiave config
// "curve_impegnative": moltiplica la spinta verso l'esterno (CURVA_SPINTA_V2).
//
// Prima lo sterzo pieno teneva quasi ogni curva alla punta, quindi il piede non
// si alzava mai. Regola del pareggio: con 1400 una curva 0.55 si tiene giusta
// giusta alla punta, una 0.85 solo fino a ~80%; sopra si va larghi.
// (Era 1550 fino al 30/12: "prima la parte delle curve forse era meglio".)
//  - larghe: dove la strada e' doppia c'e' il triplo dello spazio e la curva non
//    si sentiva; la spinta cresce con la larghezza.
//  - rampa e discesa del ponte: in alto si e' piu' leggeri, spinta +30%.
//    L'impalcato e' dritto e resta com'e'.
namespace sgl {

constexpr f32 CURVE_IMP_BASE = 1400.0f / 1200.0f;
constexpr f32 CURVE_IMP_LARGA = 0.5f;  // per ogni unita' di larghezza in piu'
constexpr f32 CURVE_IMP_PONTE = 1.3f;
// Alzando il piede si arriva meno spesso al 98% della punta, quindi l'auto non si
// sollevava piu' e prendeva quelle che attraversano (+50% di incidenti agli
// incroci in 32 gare simulate). Con la soglia al 96% tornano quanti erano prima.
constexpr f32 CURVE_IMP_SOLLEVAMENTO_V = 0.96f;

inline f32 fattoreCurveImpegnative(f32 larghezza, bool sospeso) {
    return CURVE_IMP_BASE * (1.0f + CURVE_IMP_LARGA * std::max(0.0f, larghezza - 1.0f)) *
           (sospeso ? CURVE_IMP_PONTE : 1.0f);
}

// Curve che non si correggono da sole (Andrea 30/12: "se schiaccio il tasto in
// avanti, le curve le corregge da solo"). Con il solo gas 11 curve su 38 si
// facevano senza uscire: la spinta cala col quadrato della velocita', quindi
// dopo ogni rallentamento la curva non si sentiva, e il ciglio rimandava dentro.
//  - sterzo mollato in curva: in CURVE_IMP_SCIOLTO_S la spinta sale a
//    CURVE_IMP_SCIOLTO_SPINTA * v^1.5. Chi sterza dentro, anche a colpetti, non
//    la sente.
//  - ciglio esterno con lo sterzo mollato: nessun rimbalzo verso la strada, si
//    finisce nell'erba (vedi Game::toccaCiglio).
// Al bivio resta zero: scegliere destra o sinistra non cambia.
constexpr f32 CURVE_IMP_SCIOLTO_S = 1.2f;       // secondi per arrivare al pieno
constexpr f32 CURVE_IMP_SCIOLTO_TORNA_S = 0.15f; // appena si sterza dentro sparisce
constexpr f32 CURVE_IMP_SCIOLTO_SPINTA = 1.6f;
constexpr f32 CURVE_IMP_SCIOLTO_CURVA = 0.1f;   // |curva| sotto cui e' rettilineo

// Stato 0..1; "tiene" e' quanto lo sterzo tiene la curva (0 = mollato, 1 = tenuta).
inline f32 aggiornaSciolto(f32 sciolto, f32 curva, f32 tiene, bool attivo, f32 dt) {
    const f32 obiettivo = attivo && std::abs(curva) > CURVE_IMP_SCIOLTO_CURVA ? 1.0f - tiene : 0.0f;
    return obiettivo > sciolto ? std::min(obiettivo, sciolto + dt / CURVE_IMP_SCIOLTO_S)
                               : std::max(obiettivo, sciolto - dt / CURVE_IMP_SCIOLTO_TORNA_S);
}

// Quanto la velocita' (0..1) pesa sulla spinta: v^2 di norma, di piu' da sciolti.
inline f32 pesoVelocitaCurva(f32 vRel, f32 sciolto) {
    const f32 v2 = vRel * vRel;
    if (sciolto <= 0.0f) return v2;
    return v2 + (CURVE_IMP_SCIOLTO_SPINTA * vRel * std::sqrt(vRel) - v2) * sciolto;
}

} // namespace sgl
