// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <algorithm>

namespace sgl {

// Un colore che passa da `da` ad `a` un canale alla volta, come le palette
// del Mega Drive (Andrea 29/12): prima il blu, poi il verde, poi il rosso, un
// terzo del tempo ciascuno. t = 0 da `da`, t = 1 ad `a`; percorsa al contrario
// spegne prima il rosso e per ultimo il blu. La usano lo sfondo al cambio
// tappa e PRESS START nella demo; lo schermo intero e' in game/fasi.cpp.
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
