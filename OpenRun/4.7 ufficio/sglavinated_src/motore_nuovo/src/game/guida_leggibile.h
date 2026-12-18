// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"

namespace sgl {

// V49 V5 guida_leggibile (Andrea 17/12): la guida si legge meglio.
// Accesa: lo stridio delle gomme c'e' solo vicino al limite con lo sterzo a
// fondo; oltre il limite l'auto prima si allarga e il testacoda arriva solo
// insistendo con sterzo e gas. Peso, sovrasterzo e controsterzo restano.
// Modulo nuovo, separato dal core: non dipende da SDL, nessuna allocazione,
// nessun orologio. Con la chiave config "guida_leggibile" spenta Game non lo
// chiama: gioco identico.
struct GuidaLeggibileIngresso {
    bool guida = true;    // in corsa, senza partenza/arrivo/incidente/bivio/testacoda
    bool offroad = false;
    bool oltreLimite = false; // carico sopra il limite di aderenza del gioco
    f32 sterzo = 0.0f;    // comando -1..1
    f32 curva = 0.0f;     // curva del tratto (segno, -1..1)
    bool gas = false;
};

struct GuidaLeggibileStato {
    f32 insistenzaS = 0.0f; // secondi di sterzo dentro + gas oltre il limite
};

struct GuidaLeggibileUscita {
    f32 limiteAngolo = 1.0f; // tetto a |sovrasterzo| (1 = nessun tetto)
};

// Aggiorna lo stato e ritorna il tetto all'angolo della coda: sotto il tetto
// l'auto si allarga (il muso tira meno dentro), il testacoda (angolo 1) arriva
// solo dopo aver insistito.
GuidaLeggibileUscita aggiornaGuidaLeggibile(GuidaLeggibileStato& stato,
                                           const GuidaLeggibileIngresso& in, f32 dt);

// Stridio delle gomme (volume per il mixer) con la chiave accesa: quello della
// curva solo vicino al limite (avviso > 0, cioe' sterzo a fondo); la derapata
// vera e il pattinamento restano.
f32 stridioGuidaLeggibile(f32 curva, f32 avviso, f32 derapata, f32 pattinamento,
                          bool flipping);

} // namespace sgl
