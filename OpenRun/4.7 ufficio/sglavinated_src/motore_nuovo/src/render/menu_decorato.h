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
// stesso. Dietro le voci una finestra piena col bordo, come nei giochi a 16
// bit (Andrea 29/12: quella trasparente era "una soluzione un po' moderna").
// Niente disegni inventati. La striscia della radio in basso e' stata tolta
// il 14/12 (Andrea: "rimuovere linea inferiore").
// Chiave spenta: questo file non viene mai usato.

namespace sgl {

class Renderer;
class Framebuffer;

// Colori di menu e classifiche (Andrea 29/12): viola scuro, l'opposto del lime
// sulla ruota dei colori, sui gradini Mega Drive delle palette dei livelli
// (0 52 87 116 144 172 206 255). Bianco sul fondo: contrasto almeno 16 a 1.
constexpr u32 TONO_SCURO  = 0xFF000034u; // contorni, caselle, fondo in basso
constexpr u32 TONO_FONDO  = 0xFF340057u; // fondo in alto
constexpr u32 TONO_MEDIO  = 0xFF573474u; // riga in evidenza, bordo in ombra
constexpr u32 TONO_CHIARO = 0xFF9074ACu; // bordo in luce, linee, scritte spente
constexpr u32 TONO_TESTO  = 0xFFCEACFFu; // scritte non scelte
constexpr u32 TONO_LIME   = 0xFFACFF34u; // accento

// Sfumatura retinata da TONO_FONDO (alto) a TONO_SCURO (basso), con la stessa
// trama dei cieli: due colori soli, niente trasparenze.
void fondoRetinato(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1);

// Finestra dei menu e delle classifiche: filo scuro, bordo in rilievo, fondo
// retinato (x0..x1 / y0..y1 compresi; il contenuto parte da 2 px dentro).
void finestraPiena(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1);

class SfondoMenu {
public:
    // Legge gli skyline .sglraw (RGBA, uno per route). Una volta sola.
    void carica(const std::vector<std::string>& percorsi);
    bool pronto() const { return !voci_.empty(); }
    i32 numero() const { return (i32)voci_.size(); }

    // route: indice nella lista caricata; t: secondi (scorrimento).
    // pannello: finestra piena dietro le voci, x0..x1 / y0..y1 bordo compreso
    // (x1 < x0 = nessuna); intorno lo skyline resta pieno.
    struct Pannello { i32 x0 = 0, y0 = 0, x1 = -1, y1 = -1; };
    void disegna(Renderer& ren, Framebuffer& fb, i32 route, f32 t,
                 const Pannello& pannello) const;

    static constexpr i32 CIELO_H = 96;          // lo skyline (128 px) va da 96 a 223
    static constexpr f32 SCORRE_PX_S = 6.0f;    // lento: si vede, non distrae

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
