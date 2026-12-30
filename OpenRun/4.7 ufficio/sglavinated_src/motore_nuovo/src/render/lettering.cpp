// SPDX-License-Identifier: MIT
// START, PAUSE e WINNER nel corsivo di Andrea (30/12). Il disegno sta in
// GRAFICA/ui/font/corsivo/corsivo.png: compilando, strumenti_py/
// corsivo_a_header.py lo porta in font_corsivo.h. Qui si disegna soltanto.
#include "render/font_corsivo.h"
#include "render/framebuffer.h"
#include "render/renderer.h"

namespace sgl {

namespace {
const char* const* righeDi(Renderer::Lettering quale) {
    if (quale == Renderer::Lettering::Start) return CORSIVO_START;
    return quale == Renderer::Lettering::Pause ? CORSIVO_PAUSE : CORSIVO_WINNER;
}
} // namespace

i32 Renderer::larghezzaLettering(Lettering quale, i32 scala) {
    const char* r = righeDi(quale)[0];
    i32 n = 0;
    while (r[n]) ++n;
    return n * scala;
}

i32 Renderer::lettereLettering(Lettering quale) {
    if (quale == Lettering::Start) return CORSIVO_START_LETTERE;
    return quale == Lettering::Pause ? CORSIVO_PAUSE_LETTERE : CORSIVO_WINNER_LETTERE;
}

void Renderer::drawLettering(Lettering quale, i32 cx, i32 y, u32 colore, i32 scala, i32 lettera) {
    const char* const* righe = righeDi(quale);
    const i32 colonne = larghezzaLettering(quale, 1);
    const i32 x = cx - colonne * scala / 2;
    // Solo i quadretti, senza bordo ne' ombra (Andrea 30/12).
    for (i32 r = 0; r < CORSIVO_RIGHE; ++r)
        for (i32 k = 0; k < colonne; ++k) {
            const char c = righe[r][k];
            if (c == '.' || (lettera >= 0 && c - '1' != lettera)) continue;
            const i32 px = x + k * scala, py = y + r * scala;
            fb_.fillRect(px, py, px + scala - 1, py + scala - 1, colore);
        }
}

} // namespace sgl
