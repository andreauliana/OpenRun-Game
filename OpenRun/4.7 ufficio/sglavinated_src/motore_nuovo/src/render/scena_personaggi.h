// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "gameplay/disegno_show.h"

namespace sgl {

class Framebuffer;
class Renderer;
struct Sprite;

// V49 personaggi_fumetti (Andrea 13/12: "e' ora di implementare i personaggi
// e i fumetti"): disegna la scena dello show calcolata da DisegnoShow
// (gameplay/disegno_show.h), nell'ordine personaggio poi fumetto.
//
// - Personaggio: la posa disegnata da Andrea se c'e' (sprite_raw/personaggi/
//   <gianni|gesu>/pose_NN.sglraw, indice 0 trasparente), appoggiata in basso
//   al centro del suo riquadro. Senza posa, il segnaposto dichiarato: il
//   cubetto del segnale (verde Gianni, blu Gesu') all'altezza della testa.
// - Fumetto: scatola bianca col bordo scuro e la coda verso la testa, testo
//   di dati/frasi.json col font dell'HUD (6x8), righe centrate.
// Disegno puro: nessuna allocazione, nessun stato, deterministico.
void disegnaScenaPersonaggi(Renderer& ren, Framebuffer& fb, const gameplay::ScenaShow& sc,
                            const Sprite* posa);

} // namespace sgl
