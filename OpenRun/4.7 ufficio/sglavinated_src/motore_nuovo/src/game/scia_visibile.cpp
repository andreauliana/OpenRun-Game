// SPDX-License-Identifier: MIT
// V49 scia_visibile (Andrea 13/12, verifica: "la scia c'e' ma non si vede e
// non si sente"). Quando la scia e' attiva (sciaS_ >= 1 s dietro un'auto):
// righe d'aria corte ai lati dello schermo, nel colore del tema schiarito e
// a trama, che scorrono verso i bordi; all'entrata in scia un soffio leggero
// (Mixer::suonaScia). La scia in se' (spinta fino al 102%) non cambia.
// Chiave "scia_visibile" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr i32 RIGHE = 16;
constexpr f32 SCIA_V_MIN = 0.5f;  // sotto meta' della punta niente righe ne' soffio: l'aria non si vede
constexpr f32 VITA_S = 0.28f;      // una riga attraversa il suo tratto in questo tempo
constexpr f32 ENTRATA_S = 0.3f;    // le righe compaiono in questo tempo
constexpr i32 Y_ALTO = 120, Y_BASSO = 214;

u32 mescola(u32 a, u32 b, i32 pesoB256) {
    const i32 pa = 256 - pesoB256;
    const u32 r = (((a >> 16) & 255u) * (u32)pa + ((b >> 16) & 255u) * (u32)pesoB256) >> 8;
    const u32 g = (((a >> 8) & 255u) * (u32)pa + ((b >> 8) & 255u) * (u32)pesoB256) >> 8;
    const u32 bl = ((a & 255u) * (u32)pa + (b & 255u) * (u32)pesoB256) >> 8;
    return 0xFF000000u | (r << 16) | (g << 8) | bl;
}

} // namespace

void Game::segnaScia() {
    const bool attiva = sciaS_ >= 1.0f && !player_.offroad && player_.speed >= SCIA_V_MIN * player_.maxSpeed();
    if (attiva && !sciaSentita_) mixer_.suonaScia();
    sciaSentita_ = attiva;
}

void Game::disegnaScia() {
    if (!gara_ || arrivo_ || playerFlipping_ || player_.offroad || sciaS_ < 1.0f) return;
    if (player_.speed < SCIA_V_MIN * player_.maxSpeed()) return;
    const f32 k = std::min(1.0f, (sciaS_ - 1.0f) / ENTRATA_S);
    const i32 attive = std::max(1, (i32)std::lround(k * (f32)RIGHE));
    const u32 testa = mescola(0xFFFFFFFFu, ren_.tema().rumbleAlt, 40);
    const u32 coda = mescola(0xFFFFFFFFu, ren_.tema().rumbleAlt, 120);
    u32* d = fb_.data();
    const i32 W = Framebuffer::WIDTH;
    const f32 t = tempoGiocoS_;
    for (i32 j = 0; j < attive; ++j) {
        // Ogni riga ha la sua quota e il suo ritmo (fissi, niente RNG).
        const i32 y = Y_ALTO + (i32)((u32)(j * 37 + 11) % (u32)(Y_BASSO - Y_ALTO));
        const bool sinistra = (j & 1) == 0;
        const f32 u = std::fmod(t / VITA_S + 0.37f * (f32)j, 1.0f);
        const f32 vicino = (f32)(y - Y_ALTO) / (f32)(Y_BASSO - Y_ALTO); // in basso = piu' vicino = piu' lunga
        const i32 lung = (i32)((9.0f + 26.0f * vicino) * (0.6f + 0.8f * u));
        // Dal margine della strada verso il bordo dello schermo, accelerando.
        const f32 parte = 112.0f - 40.0f * vicino;
        const i32 xTesta = (i32)(parte * (1.0f - u * u));
        for (i32 s = 0; s < lung; ++s) {
            const i32 xs = xTesta + s; // la coda resta verso il centro
            const i32 x = sinistra ? xs : W - 1 - xs;
            if (x < 0 || x >= W) continue;
            if (s > 3 && ((x + y) & 1)) continue; // coda a trama
            d[y * W + x] = s <= 3 ? testa : coda;
        }
    }
}

} // namespace sgl
