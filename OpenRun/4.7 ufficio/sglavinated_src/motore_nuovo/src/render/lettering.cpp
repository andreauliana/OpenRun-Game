// SPDX-License-Identifier: MIT
// Lettering START e PAUSE disegnati a mano da Andrea (30/12) su carta a
// quadretti: inclinati, alti 5 quadretti. Un '#' = un quadretto pieno.
// Le lettere sono come nel foglio (le A delle due parole sono diverse). Nel
// foglio START si ferma a STAR: la T finale e' la stessa T della seconda lettera.
// Fra la prima T e la A c'e' un quadretto in meno del foglio (Andrea 30/12).
#include "render/renderer.h"
#include "render/framebuffer.h"

namespace sgl {

namespace {
constexpr i32 RIGHE = 5;
constexpr const char* START[RIGHE] = {
    "...####.#####...##.....##..#####",
    "..#.......#....#..#...#..#...#..",
    ".#####...#.....#..#...#.#...#...",
    "....#....#....#####..#.#....#...",
    "####....#....#....#.#...##.#....",
};
constexpr const char* PAUSE[RIGHE] = {
    "...##...##...#..#...####..####",
    "..#..#.#..#..#..#..#.....#....",
    ".#..#..#..#.#...#.#####..##...",
    ".###..####..#..#.....#..#.....",
    "#....#...#.####..####..#####..",
};
// WINNER (Andrea 30/12: "magari elabora"): E e R sono di Andrea, W, I e N sono
// ricavate da Claude con la stessa inclinazione.
constexpr const char* WINNER[RIGHE] = {
    "..#..#..#..#..##...#..##...#...####...##.",
    "..#..#..#..#..#.#..#..#.#..#..#......#..#",
    ".#..#..#..#..#..#.#..#..#.#...##.....#.#.",
    ".#..#..#..#..#...##..#...##..#......#.#..",
    "#######..#..#....#..#....#..#####..#...##",
};
const char* const* righeDi(Renderer::Lettering quale) {
    if (quale == Renderer::Lettering::Start) return START;
    return quale == Renderer::Lettering::Pause ? PAUSE : WINNER;
}
} // namespace

i32 Renderer::larghezzaLettering(Lettering quale, i32 scala) {
    const char* r = righeDi(quale)[0];
    i32 n = 0;
    while (r[n]) ++n;
    return n * scala;
}

void Renderer::drawLettering(Lettering quale, i32 cx, i32 y, u32 colore, i32 scala) {
    const char* const* righe = righeDi(quale);
    const i32 colonne = larghezzaLettering(quale, 1);
    const i32 x = cx - colonne * scala / 2;
    // Solo i quadretti, senza bordo ne' ombra (Andrea 30/12).
    for (i32 r = 0; r < RIGHE; ++r)
        for (i32 k = 0; k < colonne; ++k) {
            if (righe[r][k] != '#') continue;
            const i32 px = x + k * scala, py = y + r * scala;
            fb_.fillRect(px, py, px + scala - 1, py + scala - 1, colore);
        }
}

} // namespace sgl
