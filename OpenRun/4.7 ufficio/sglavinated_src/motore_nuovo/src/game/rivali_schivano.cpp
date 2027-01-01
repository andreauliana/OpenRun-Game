// SPDX-License-Identifier: MIT
// V54 P3 (rivali_schivano): riduce i casi in cui un rivale attraversa il traffico.
// Chiave spenta = comportamento identico. Solo rallentamento anticipato (nessun
// salto laterale): crea spazio longitudinale quando il nudge laterale e' al cap.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {

void Game::frenaPerTraffico(Rivale& r, const Veicolo& v, f32 dz, f32 dx) const {
    if (!rivaliSchivano_) return;
    constexpr f32 SCHIVA_LAT = 330.0f; // stessa soglia di RIVALE_SCHIVA_LATERALE in game.cpp
    // Molto vicino e quasi allineato: spingi l'obiettivo piu' lontano dal
    // veicolo e frena un po' per dare tempo allo schiva di aprire varco.
    // (Il nudge laterale e' al cap 60/frame: serve un target piu' lontano.)
    if (dz < 900.0f && std::abs(dx) < 250.0f) {
        const f32 lato = (dx >= 0.0f) ? 1.0f : -1.0f;
        r.xObiettivo = std::clamp(r.xObiettivo + lato * 120.0f, -2100.0f, 2100.0f);
        r.passo = std::min(r.passo, v.passo * 0.85f);
    } else if (dz < 1400.0f && std::abs(dx) < SCHIVA_LAT) {
        r.passo = std::min(r.passo, v.passo * 0.92f);
    }
}

} // namespace sgl
