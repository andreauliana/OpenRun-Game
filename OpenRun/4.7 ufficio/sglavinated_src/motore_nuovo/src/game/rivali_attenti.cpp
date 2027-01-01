// SPDX-License-Identifier: MIT
// V53 D3 (rivali_attenti): toglie i difetti misurati da C8, uno per volta.
// Primo caso: salti di lato oltre 60 unita' in un fotogramma (misura_urti).
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {

void Game::limitaSaltoLatoRivale(Rivale& r, f32 xPrima) const {
    // C8: salti laterali >60 in un frame (max 690 visto). Limita il passo
    // laterale a 60 unita' per frame, cosi' la correzione resta visibile ma non
    // teletrasporta l'auto. Solo dietro chiave rivali_attenti.
    if (!rivaliAttenti_) return;
    constexpr f32 MAX_DX_FRAME = 60.0f;
    const f32 dx = r.x - xPrima;
    if (std::abs(dx) > MAX_DX_FRAME) {
        r.x = xPrima + (dx > 0.0f ? MAX_DX_FRAME : -MAX_DX_FRAME);
    }
}

void Game::spintaEvitaTraffico(Rivale& r) const {
    // C8 traffico attraversato: se il rivale e' gia' addosso al veicolo,
    // la schivata normale (25 u/frame) non basta prima di attraversarlo.
    // Nudge immediato verso l'obiettivo gia' calcolato, dietro chiave.
    if (!rivaliAttenti_) return;
    constexpr f32 NUDGE = 60.0f;
    const f32 dx = r.xObiettivo - r.x;
    if (dx > 0.0f) r.x = std::min(r.xObiettivo, r.x + NUDGE);
    else if (dx < 0.0f) r.x = std::max(r.xObiettivo, r.x - NUDGE);
}

} // namespace sgl
