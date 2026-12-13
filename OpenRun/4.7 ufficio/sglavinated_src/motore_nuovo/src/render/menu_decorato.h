// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <string>
#include <vector>

// V49 menu_decorato (Andrea 13/12: "il menu farlo un attimino meglio,
// inserire il logo, magari un piccolo pattern, qualcosa di decorativo, in
// linea con i paesaggi che ho fatto"). Sfondo di splash e menu fatto solo con
// i disegni di Andrea: lo skyline della route scelta in basso, a scala 1 e
// che scorre piano, e sopra un cielo a dithering nei colori dello skyline
// stesso. Dietro le voci una fascia scurita (si leggono sopra i palazzi),
// in basso una striscia che scorre con la radio. Niente disegni inventati.
// Chiave spenta: questo file non viene mai usato.

namespace sgl {

class Renderer;
class Framebuffer;

class SfondoMenu {
public:
    // Legge gli skyline .sglraw (RGBA, uno per route). Una volta sola.
    void carica(const std::vector<std::string>& percorsi);
    bool pronto() const { return !voci_.empty(); }
    i32 numero() const { return (i32)voci_.size(); }

    // route: indice nella lista caricata; t: secondi (scorrimento).
    // pannello: riquadro scurito dietro le voci, x0..x1 / y0..y1 (x1 < x0 =
    // nessuno); ai lati lo skyline resta pieno.
    // ticker: testo che scorre in basso (nullptr = niente striscia).
    struct Pannello { i32 x0 = 0, y0 = 0, x1 = -1, y1 = -1; };
    void disegna(Renderer& ren, Framebuffer& fb, i32 route, f32 t,
                 const Pannello& pannello, const char* ticker) const;

    static constexpr i32 CIELO_H = 96;          // lo skyline (128 px) va da 96 a 223
    static constexpr f32 SCORRE_PX_S = 6.0f;    // lento: si vede, non distrae
    static constexpr f32 TICKER_PX_S = 30.0f;
    static constexpr i32 TICKER_Y = 210;        // linea d'accento; testo sotto

private:
    struct Skyline {
        std::vector<u32> px;    // ARGB, 0 = trasparente
        i32 w = 0, h = 0;
        u32 cieloAlto = 0;      // colore in cima allo skyline (fine del gradiente)
        u32 cieloScuro = 0;     // cima dello schermo
        u32 accento = 0;        // il colore piu' acceso del disegno (linee)
    };
    std::vector<Skyline> voci_;
    // Cielo a dithering della route in uso, calcolato una volta (poi si copia).
    mutable std::vector<u32> cieloCache_;
    mutable i32 cieloRoute_ = -1;
};

} // namespace sgl
