# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 21/12/2026 (@developer): V51 U2 completato. `misura_pi` 5 s, sandbox in `UFFICIO/Officina/build/v51_u2/` (dati veri collegati, solo config.json copiato; repo mai toccato), 13 chiavi x 7 piste + lv_03 senza notte/viale: nessuna chiave sopra il rumore host (baseline p99 varia fino a 0,9 ms); lv_03 senza notte/viale render 0,60 vs 0,81-0,86 ms. U7: exit 0, p99 1,27-1,94 ms. Nessuna modifica codice/dati; CMakeLists ripristinato. gate non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 21/12/2026 08:57 (@developer-junior): V51 UJ1 `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 su HEAD 96999e36, ctest -j1 36/36 PASSED (216.27 s), 0 rossi. UJ3: `prova_core_pari` con livello opzionale (ctest core_pari exit 0, 3/3 IDENTICI); lanci lv_03..lv_06 negati dalla permission. UJ4: `prova_gate ... tempi` SS/SD/DS/DD exit 0 x4, tutti ARRIVO, margine min +9,0 s. UJ5: `cmake --build UFFICIO/Officina/build_libretro` exit 0 (core libretro); `build_libretro.sh` negato. gate_t1 non eseguito in questo turno. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
