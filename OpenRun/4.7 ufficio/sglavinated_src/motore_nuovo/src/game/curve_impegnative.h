// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <algorithm>

// Curve impegnative (Andrea 29/12: "anche durante il ponte e' difficile che il
// veicolo vada fuori strada, basta schiacciare il tasto avanti"). Chiave config
// "curve_impegnative": moltiplica la spinta verso l'esterno (CURVA_SPINTA_V2).
//
// Prima lo sterzo pieno teneva quasi ogni curva alla punta, quindi il piede non
// si alzava mai. Regola del pareggio: con 1550 una curva 0.5 si tiene giusta
// giusta alla punta, una 0.85 solo fino a ~78%; sopra si va larghi.
//  - larghe: dove la strada e' doppia c'e' il triplo dello spazio e la curva non
//    si sentiva; la spinta cresce con la larghezza.
//  - rampa e discesa del ponte: in alto si e' piu' leggeri, spinta +30%.
//    L'impalcato e' dritto e resta com'e'.
namespace sgl {

constexpr f32 CURVE_IMP_BASE = 1550.0f / 1200.0f;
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

} // namespace sgl
