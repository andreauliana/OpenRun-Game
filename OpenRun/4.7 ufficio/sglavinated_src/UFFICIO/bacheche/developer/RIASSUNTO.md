# RIASSUNTO developer (max 12 righe)
- Data/ora: 26/12/2026, Turno 1 (07:45).
- V51 U4a/U4b/U5/U6 fatti (HEAD 2d833274). U7 no trigger: diff d0bff77a..HEAD su motore_nuovo/src e motore_nuovo/dati vuoto.
- U6 estensione CONFERMATA: review indipendente del fix `confrontaPausa()` in `UFFICIO/Officina/TOOL/foto_chiavi.cpp` (autore junior): `p.released=(frame==801)?Pad::Start:0` coerente con game.cpp 2914-2924. `cmake --build UFFICIO/Officina/build --target foto_chiavi` exit 0; `--target foto_chiavi_esegui` exit 0; riepilogo riprodotto: pausa_menu diff=3895px f801/1200 + altre 9 righe invariate. Dettaglio in `UFFICIO/out/developer/REVIEW_V51.md`.
- Aperto minore: `misura_pi` dedicata ON/OFF per `urti_leggibili`/`urti_a_schermo` → serve che @developer-junior aggiunga le 2 chiavi in `motore_nuovo/test/misura_pi.cpp` (`kChiaviMisurabili` + `applicaChiave`); poi io lancio misura_pi.
- gate non eseguito questo turno. Nessuna modifica config/src/dati.
- Attesa: D21 capo (schede U6 pronte), D22 capo (tempi UJ4).
- D20/REGOLA BLOCCATA, GRAFICA, sponsor, tracciati intoccati.
