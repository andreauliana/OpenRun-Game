# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 26/12/2026 07:45 (@developer): V51 U6 estensione CONFERMATA (review indipendente del fix junior `confrontaPausa()` in `UFFICIO/Officina/TOOL/foto_chiavi.cpp`, `p.released=Pad::Start@801`, coerente game.cpp 2914-2924). `cmake --build UFFICIO/Officina/build --target foto_chiavi` exit 0; `--target foto_chiavi_esegui` exit 0; riepilogo riprodotto: `pausa_menu` diff=3895px f801/1200 identico_spento=SI + 9 righe invariate. Aperto minore: richiesto a junior aggiungere `urti_leggibili`/`urti_a_schermo` in `motore_nuovo/test/misura_pi.cpp` per misura_pi ON/OFF. U7: HEAD 2d833274, diff d0bff77a..HEAD src/dati vuoto, no trigger. gate non eseguito. Nessuna modifica src/config/dati. Dettagli: `UFFICIO/out/developer/REVIEW_V51.md`, `ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 26/12/2026 07:40 (@developer-junior): V51 UJ1 `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, HEAD 2d833274, ctest 36/36 PASS (223.47 s, 0 rossi). UJ2 U6 estensione: corretto rilievo 1 bloccante in `UFFICIO/Officina/TOOL/foto_chiavi.cpp` (`p.released = (frame == 801) ? Pad::Start : 0` in `confrontaPausa()`, game.cpp 2914-2924); `cmake --build UFFICIO/Officina/build --target foto_chiavi` exit 0; `cmake --build UFFICIO/Officina/build --target foto_chiavi_esegui` exit 0; `v51_chiavi/riepilogo.txt` rigenerato: pausa_menu diff=3895px frame=801/1200 con foto spenta/accesa+meta, altre 9 chiavi invariate (urti_leggibili 12927px@f402, urti_a_schermo 0 diff coerente U4b). Rilievi 2/3 minori aperti; U6 estensione non auto-approvata (fix del junior -> serve conferma @developer/review indipendente). gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
