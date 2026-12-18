// SPDX-License-Identifier: MIT
// V49 V1 pausa_menu (Andrea 17/12): menu pausa con CONTINUE/MENU.
// Spenta (chiave config): questo file non viene mai chiamato.
#include "game/pausa_menu.h"
#include "render/renderer.h"

namespace sgl {

PausaMenuAzione aggiornaPausaMenu(PausaMenuStato& st, const Pad& input) {
    // Su/giu' cambia voce (2 voci).
    if (input.pressed & (Pad::Up | Pad::Left)) st.scelta = (st.scelta + 1) % 2;   // 0<->1
    if (input.pressed & (Pad::Down | Pad::Right)) st.scelta = (st.scelta + 1) % 2;
    // Conferma: Start o gas (A). Start in pausa arriva come pressed qui.
    if (input.pressed & (Pad::Start | Pad::A)) {
        return (st.scelta == 0) ? PausaMenuAzione::Continua : PausaMenuAzione::VaiMenu;
    }
    return PausaMenuAzione::Nessuna;
}

void disegnaPausaMenu(Renderer& ren, const PausaMenuStato& st) {
    // Stesso font e colore della pausa di oggi (drawTitolo bianco, scala 2).
    const char* titolo = "PAUSE";
    ren.drawTitolo(160 - ren.larghezzaTitolo(titolo, 2) / 2, 84, titolo, 0xFFFFFFFFu, 2, true);
    const char* voci[2] = {"CONTINUE", "MENU"};
    for (int i = 0; i < 2; ++i) {
        const bool sel = (st.scelta == i);
        // Voce selezionata bianca piena, l'altra un po' spenta: stesso font/colore.
        const u32 colore = sel ? 0xFFFFFFFFu : 0xFF888888u;
        const char* testo = voci[i];
        const int y = 116 + i * 22;
        ren.drawTitolo(160 - ren.larghezzaTitolo(testo, 2) / 2, y, testo, colore, 2, true);
        if (sel) {
            // Cursore semplice a sinistra della voce selezionata.
            const int x = 160 - ren.larghezzaTitolo(testo, 2) / 2 - 18;
            ren.drawTitolo(x, y, ">", 0xFFFFFFFFu, 2, true);
        }
    }
}

} // namespace sgl
