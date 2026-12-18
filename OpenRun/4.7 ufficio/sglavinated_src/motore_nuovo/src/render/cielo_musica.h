// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "audio/mixer.h"

namespace sgl {

class Framebuffer;

// V49 V6 cielo_musica (Andrea 17/12): lo sfondo segue la musica.
// Due effetti, solo sopra l'orizzonte:
//  - una fascia di cielo che pulsa vicino all'orizzonte coi colori del tema
//    (battito + energia del brano che suona);
//  - le finestre dello skyline che si accendono dove suona la musica: ogni
//    canale accende le colonne intorno alla posizione della sua nota (bassi a
//    sinistra, acuti a destra), sul battito.
// Modulo nuovo, separato dal core: legge solo InfoMusica e disegna.
// Zero allocazioni, nessun orologio, nessuna dipendenza da SDL.
// Con la chiave config "cielo_musica" spenta Game non lo chiama: gioco identico.
class CieloMusica {
public:
    // Altezza della fascia che pulsa (righe sopra l'orizzonte).
    static constexpr i32 FASCIA_RIGHE = 20;

    // Stato dal brano che suona, dt in secondi. Smussa battito ed energia.
    void aggiorna(const InfoMusica& m, f32 dt);
    // Fascia che pulsa: si disegna dopo il cielo pieno e PRIMA dello skyline
    // (lo skyline resta davanti). Solo righe intere, raggruppate per colore.
    void disegnaFascia(Framebuffer& fb, i32 orizzonte, u32 cielo, u32 accento);
    // Finestre accese: si disegna DOPO lo skyline. Tocca solo i pixel in cui
    // c'e' gia' qualcosa (edificio), mai il cielo aperto.
    void disegnaFinestre(Framebuffer& fb, i32 orizzonte, u32 cielo, u32 accento);

private:
    InfoMusica m_;
    f32 battito_ = 0.0f; // battito smorzato 0..1
    f32 energia_ = 0.0f; // energia smorzata 0..1
    // Colore che la fascia dipinge alla riga r (0 = nessuno): usato sia per
    // disegnare la fascia sia per riconoscere gli edifici sotto di essa.
    u32 coloreFasciaRiga(i32 r, u32 cielo, u32 accento) const;
};

} // namespace sgl
