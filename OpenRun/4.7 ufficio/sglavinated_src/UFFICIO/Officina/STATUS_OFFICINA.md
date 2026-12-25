# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 25/12/2026 17:49 (@developer): V51 U6 ancora bloccato (binari negati). Modifica: `UFFICIO/Officina/TOOL/foto_chiavi.cpp` (output compatto diff/frame/totale/path). `cmake --build UFFICIO/Officina/build --target foto_chiavi` exit 0. Cmd ESATTO negato: `./UFFICIO/Officina/build/foto_chiavi "UFFICIO/Officina/Test area/v51_chiavi"` (permission denied). U7: HEAD d0bff77a, nessun src/dati (no trigger). gate non eseguito; misure non eseguite. Nessuna modifica src/dati/config. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 25/12/2026 17:19 (@developer-junior): V51 UJ4 tempi giro intero (dopo dicembre, lv_03 rotatorie/viale). `prova_gate .../v51_uj4_tempi lv_01_neon tempi SS/SD/DS/DD` exit 0 (4/4 MISURA TEMPI OK). 12/12 ARRIVO, nessun TIME UP; margini min (disordinato) SS +9.4/+10.9/+14.0 SD +9.4/+12.2/+12.6 DS +9.0/+14.1/+12.0 DD +9.0/+13.6/+17.5. UJ2 U6 foto_chiavi ancora IN ATTESA (permesso negato). Nessun file codice/test/dati modificato. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
