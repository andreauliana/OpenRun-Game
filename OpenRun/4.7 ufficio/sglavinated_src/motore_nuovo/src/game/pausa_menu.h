// SPDX-License-Identifier: MIT
// V49 V1 pausa_menu (Andrea 17/12): menu pausa con CONTINUE/MENU.
// Modulo nuovo: la logica sta qui, Game chiama queste funzioni solo
// quando la chiave config "pausa_menu" e' accesa.
#pragma once
#include "input/pad.h"

namespace sgl {

class Renderer;

enum class PausaMenuAzione { Nessuna, Continua, VaiMenu };

struct PausaMenuStato {
    int scelta = 0; // 0 = CONTINUE, 1 = MENU
};

// Aggiorna la selezione/azione del menu pausa. Ritorna l'azione confermata.
PausaMenuAzione aggiornaPausaMenu(PausaMenuStato& st, const Pad& input);

// Disegna la pausa: scritta PAUSE + le due voci (font/colore della pausa di oggi).
void disegnaPausaMenu(Renderer& ren, const PausaMenuStato& st);

} // namespace sgl
