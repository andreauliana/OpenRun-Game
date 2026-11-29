// SPDX-License-Identifier: MIT
#include "render/framebuffer.h"
#include <algorithm> // std::fill: stessa scrittura u32 del loop, ma vettorizzabile
#include <cstddef>
#include <utility>

namespace sgl {

void Framebuffer::clear(u32 color) {
    buf_.fill(color);
}

u32 Framebuffer::get(i32 x, i32 y) const {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return 0;
    return buf_[y * WIDTH + x];
}

void Framebuffer::put(i32 x, i32 y, u32 color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    buf_[y * WIDTH + x] = color;
}

void Framebuffer::hline(i32 x0, i32 x1, i32 y, u32 color) {
    if (y < 0 || y >= HEIGHT) return;
    if (x0 > x1) std::swap(x0, x1);
    if (x0 < 0) x0 = 0;
    if (x1 >= WIDTH) x1 = WIDTH - 1;
    // V48 W2 (28/11): hline e' il primitivo piu' usato dal renderer (strada,
    // cordoli, pareti, linee, cielo/erba a tutta larghezza): centinaia di
    // chiamate per frame. std::fill scrive esattamente gli stessi u32 di
    // `riga[x] = color` per x in [x0,x1], ma il compilatore puo' vettorizzarlo
    // (SIMD su Mac ARM e su Pi 400) invece di un ciclo scalare. Guard x0>x1:
    // dopo il clamp puo' capitare x1<0 (fuori schermo a sinistra); il loop
    // originale in quel caso non scriveva nulla, std::fill con first>last e'
    // UB, quindi il guard preserva esattamente il comportamento. Stessi pixel,
    // resa e replay IDENTICI. Anche il fillRect dell'ombra in drawPlayerCar
    // scrive gli stessi u32: auto del giocatore e D20 intoccati nei risultati.
    if (x0 > x1) return;
    u32* riga = buf_.data() + (size_t)y * WIDTH;
    std::fill(riga + x0, riga + x1 + 1, color);
}

void Framebuffer::fillRect(i32 x0, i32 y0, i32 x1, i32 y1, u32 color) {
    if (x0 > x1) std::swap(x0, x1);
    if (y0 > y1) std::swap(y0, y1);
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 >= WIDTH) x1 = WIDTH - 1;
    if (y1 >= HEIGHT) y1 = HEIGHT - 1;
    // V48 W2 (28/11): come hline, std::fill scrive gli stessi u32 del loop
    // annidato sulle righe visibili (cielo e terra di drawRoad, rettangoli di
    // sprite/UI): vettorizzabile su Mac ARM e Pi 400. I guard dopo il clamp
    // preservano il caso fuori schermo in cui i loop originali non scrivevano
    // nulla (evitando first>last in std::fill). Stessi pixel, resa e replay
    // IDENTICI.
    if (x0 > x1 || y0 > y1) return;
    for (i32 y = y0; y <= y1; ++y) {
        u32* riga = buf_.data() + (size_t)y * WIDTH; // V9 lv_01_neon turno30
        std::fill(riga + x0, riga + x1 + 1, color);
    }
}

} // namespace sgl
