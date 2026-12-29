// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <algorithm>
#include <cmath>

namespace sgl {

// Dissolvenze a canali (Andrea 29/12): prima il blu, poi il verde, poi il
// rosso, come le palette dei giochi a 8 e 16 bit. Il ritmo segue l'occhio, con
// le formule della Color FAQ di Poynton:
//   luminanza   Y  = 0.2125 R + 0.7154 G + 0.0721 B   (luce lineare)
//   chiarezza   L* = 116 Y^(1/3) - 16   (903.3 Y sotto 0.008856)
//   segnale     V  = 1.099 x^0.45 - 0.099   (4.5 x sotto 0.018)  <- Rec. 709
// I pesi valgono sulla luce, non sui valori dei pixel, che sono gia' corretti
// in gamma: per questo si passa da L* a Y e poi al segnale. Cosi' il bianco
// sale di chiarezza a passi uguali; il blu prende circa il 32% del tempo, il
// verde il 59%, il rosso il 9%.
struct LivelliCanali { i32 r, g, b; }; // 0 = spento, 256 = pieno

// t = 0 nero, t = 1 immagine piena. In uscita si percorre al contrario.
inline LivelliCanali livelliPercettivi(f32 t) {
    constexpr f32 YR = 0.2125f, YG = 0.7154f, YB = 0.0721f;
    const f32 chiarezza = std::clamp(t, 0.0f, 1.0f) * 100.0f;
    const f32 c = (chiarezza + 16.0f) / 116.0f;
    const f32 y = chiarezza <= 8.0f ? chiarezza / 903.3f : c * c * c;
    const auto segnale = [](f32 luce) {
        const f32 x = std::clamp(luce, 0.0f, 1.0f);
        const f32 v = x <= 0.018f ? 4.5f * x : 1.099f * std::pow(x, 0.45f) - 0.099f;
        return (i32)(v * 256.0f + 0.5f);
    };
    return { segnale((y - YB - YG) / YR), segnale((y - YB) / YG), segnale(y / YB) };
}

// Un colore che passa da `da` ad `a` un canale alla volta, un terzo del tempo
// ciascuno. Per lo sfondo al cambio tappa: li' non si parte dal nero e il
// cielo non deve scattare durante la guida (gate tema_transizione).
inline u32 coloreACanali(u32 da, u32 a, f32 t) {
    i32 passo = (i32)(std::clamp(t, 0.0f, 1.0f) * 768.0f + 0.5f); // 256 per canale
    u32 c = 0xFF000000u;
    for (i32 shift = 0; shift <= 16; shift += 8) {
        const i32 n = std::min(passo, 256);
        const i32 x = (i32)((da >> shift) & 0xFFu), y = (i32)((a >> shift) & 0xFFu);
        c |= (u32)(x + (y - x) * n / 256) << shift;
        passo -= n;
    }
    return c;
}

} // namespace sgl
