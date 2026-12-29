// SPDX-License-Identifier: MIT
// Toni secondari come sul Mega Drive (Andrea 29/12: "Lontananza e ombre"): ogni
// colore ha pochi gradini fissi, a passi uguali di chiarezza L* (Color FAQ di
// Poynton). Il tono e' il piu' vicino dei 512 della console; se cambierebbe
// tinta resta quello calcolato. Funzioni pure con una piccola memoria.
#pragma once
#include "core/types.h"

namespace sgl {
// Luce continua (su 256) -> gradino d'ombra 0 (piena) .. 3.
constexpr i32 gradinoOmbra(u32 luce) { return luce >= 230u ? 0 : luce >= 179u ? 1 : luce >= 128u ? 2 : 3; }
// Colore in ombra: un quinto di L* in meno a gradino.
u32 tonoOmbra(u32 c, i32 gradino);
// Colore in lontananza: un quinto di strada a gradino verso il colore dell'orizzonte.
u32 tonoLontano(u32 c, u32 orizzonte, i32 gradino);
} // namespace sgl
