// SPDX-License-Identifier: MIT
// V49 ponti_cinema (Andrea 13/12 sera: "ponti fatti un poco meglio, piu'
// cinematografici, con elementi ben distribuiti"): sul ponte alto le torri
// (drawPilone, ogni PILONE_OGNI_SEG segmenti) diventano un ponte sospeso. Da
// una torre all'altra, ai due lati, un cavo portante che scende verso il
// centro della campata e risale, acceso col colore del tema; da vicino i
// tiranti verticali fino all'impalcato e una luce in cima a ognuno. Tutto
// a passo fisso (un tirante ogni TIRANTE_OGNI_SEG segmenti = 1200 unita',
// oltre il doppio dello spostamento per frame alla punta): niente effetto
// "ruota di carro".
// Ordine di disegno: la campata che parte da una torre si disegna insieme
// alla torre (dal lontano al vicino, come il resto della strada); quella fra
// la telecamera e la prima torre davanti si disegna dopo l'ultima fetta.
// Chiave assente o false: drawRoad non chiama nulla di qui.
#include "render/renderer.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr i32 TIRANTE_OGNI_SEG = 6;          // un tirante ogni 6 segmenti (1200 unita')
constexpr f32 TIRANTI_VISTA_Z = 10000.0f;    // oltre, solo il cavo (tiranti e luci sarebbero un pettine)
constexpr f32 CAVO_ALTO = 0.92f;             // attacco del cavo: frazione dell'altezza della torre
constexpr f32 CAVO_BASSO = 0.10f;            // a meta' campata il cavo scende fin qui

// Segmento di retta (Bresenham), pixel fuori schermo scartati.
void linea(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1, u32 c) {
    const i32 dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    const i32 dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    // Tutto fuori dallo stesso lato: niente da fare.
    if ((x0 < 0 && x1 < 0) || (x0 >= Framebuffer::WIDTH && x1 >= Framebuffer::WIDTH) ||
        (y0 < 0 && y1 < 0) || (y0 >= Framebuffer::HEIGHT && y1 >= Framebuffer::HEIGHT)) return;
    i32 err = dx + dy;
    u32* px = fb.data();
    for (i32 passi = 0; passi < 2048; ++passi) {
        if (x0 >= 0 && x0 < Framebuffer::WIDTH && y0 >= 0 && y0 < Framebuffer::HEIGHT)
            px[(size_t)y0 * Framebuffer::WIDTH + (size_t)x0] = c;
        if (x0 == x1 && y0 == y1) break;
        const i32 e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

} // namespace

// Punto del cavo sul lato `lato` (-1/+1) alla fetta p, campata a frazione u.
static void puntoCavo(const Road::ProjectedSeg& p, f32 u, i32 lato, f32 sopra, f32 distanza, i32& x, i32& y) {
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const f32 m = 2.0f * u - 1.0f;
    const f32 h = sopra * (CAVO_BASSO + (CAVO_ALTO - CAVO_BASSO) * m * m);
    x = (i32)(p.screenX + (f32)lato * hw * distanza);
    y = (i32)(p.screenY - h * p.scale * 112.0f);
}

void Renderer::drawCampataPonte(size_t iTorre) {
    // drawPilone disegna la torre sulla fetta vicina del confine; il primo
    // campione del segmento della torre (indice multiplo di PILONE_OGNI_SEG)
    // e' quello dopo: li' la campata comincia (u = 0).
    const size_t i0 = iTorre + 1;
    if (i0 >= projs_.size()) return;
    const Road::ProjectedSeg& t = projs_[i0];
    if ((i32)t.acquaY <= (i32)t.screenY + 2) return; // ponte a filo d'acqua: niente torri, niente cavi
    const u32 cavo = tema_.rumbleAlt;
    i32 px[2] = {0, 0}, py[2] = {0, 0};
    bool primo = true;
    i32 idxPrec = -1;
    for (size_t j = i0; j < projs_.size(); ++j) {
        const Road::ProjectedSeg& p = projs_[j];
        if (!p.acqua) break;
        if ((i32)p.index == idxPrec) continue; // un punto per segmento
        const i32 nella = (i32)p.index % PILONE_OGNI_SEG;
        if (!primo && nella == 0) {
            // Torre dopo: il cavo arriva in cima e la campata finisce.
            for (i32 l = 0; l < 2; ++l) {
                i32 x, y;
                puntoCavo(p, 1.0f, l ? 1 : -1, TORRE_SOPRA, TORRE_DISTANZA, x, y);
                linea(fb_, px[l], py[l], x, y, cavo);
            }
            break;
        }
        idxPrec = (i32)p.index;
        const f32 u = (f32)nella / (f32)PILONE_OGNI_SEG;
        for (i32 l = 0; l < 2; ++l) {
            i32 x, y;
            puntoCavo(p, u, l ? 1 : -1, TORRE_SOPRA, TORRE_DISTANZA, x, y);
            if (!primo) linea(fb_, px[l], py[l], x, y, cavo);
            if (!primo && nella % TIRANTE_OGNI_SEG == 0 && p.worldZ < TIRANTI_VISTA_Z) drawTirante(p, l ? 1 : -1, x, y);
            px[l] = x; py[l] = y;
        }
        primo = false;
    }
}

void Renderer::drawCampataVicina() {
    // Fra la telecamera e la prima torre davanti: la campata comincia dietro.
    if (projs_.empty() || !projs_.front().acqua) return;
    size_t fine = 0;
    while (fine < projs_.size() && projs_[fine].acqua && (i32)projs_[fine].index % PILONE_OGNI_SEG != 0) ++fine;
    if (fine == 0) return;
    const Road::ProjectedSeg& t = projs_.front();
    if ((i32)t.acquaY <= (i32)t.screenY + 2) return;
    // La prima torre davanti e' ancora sotto il bordo dello schermo: drawRoad
    // non l'ha disegnata (base non visibile) e la sua campata manca. Si
    // disegna qui, prima di quella vicina (stessa condizione di drawRoad).
    if (fine < projs_.size() && fine - 1 < copertura_.size() &&
        !(projs_[fine - 1].screenY <= copertura_[fine - 1] + 1.0f))
        drawCampataPonte(fine - 1);
    const u32 cavo = tema_.rumbleAlt;
    i32 px[2] = {0, 0}, py[2] = {0, 0};
    bool primo = true;
    i32 idxPrec = -1;
    for (size_t j = 0; j <= fine && j < projs_.size(); ++j) {
        const Road::ProjectedSeg& p = projs_[j];
        if ((i32)p.index == idxPrec && j != fine) continue;
        if (p.worldZ < 40.0f) continue; // troppo vicino alla telecamera: proiezione che esplode
        idxPrec = (i32)p.index;
        const i32 nella = (i32)p.index % PILONE_OGNI_SEG;
        const f32 u = j == fine ? 1.0f : (f32)nella / (f32)PILONE_OGNI_SEG;
        for (i32 l = 0; l < 2; ++l) {
            i32 x, y;
            puntoCavo(p, u, l ? 1 : -1, TORRE_SOPRA, TORRE_DISTANZA, x, y);
            if (!primo) linea(fb_, px[l], py[l], x, y, cavo);
            if (j != fine && nella % TIRANTE_OGNI_SEG == 0 && p.worldZ > 300.0f && p.worldZ < TIRANTI_VISTA_Z)
                drawTirante(p, l ? 1 : -1, x, y);
            px[l] = x; py[l] = y;
        }
        primo = false;
    }
}

void Renderer::drawTirante(const Road::ProjectedSeg& p, i32 lato, i32 x, i32 y) {
    // Tirante dal cavo al bordo dell'impalcato e luce del tema in cima.
    const i32 deck = (i32)p.screenY;
    const i32 xd = (i32)(p.screenX + (f32)lato * p.scale * (Framebuffer::WIDTH / 2.0f) *
                                         Road::ROAD_HALF_WORLD * p.carr.fattore * 1.02f);
    linea(fb_, x, y, xd, deck, 0xFF4A4A5Au);
    drawLampada(x, y, p.worldZ < 6000.0f ? 2 : 1, tema_.rumbleAlt, true);
}

} // namespace sgl
