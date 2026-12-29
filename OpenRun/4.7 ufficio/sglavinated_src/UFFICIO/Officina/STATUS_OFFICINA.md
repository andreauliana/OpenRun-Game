# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 29/12/2026 02:05 (@developer): V51 U7 su nuovo commit src/dati cb410a8c (01:41:46). `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v51_u7_cb410a8c" 5` exit 0 (+ r2/r3/r4): p99 lv_01 2.47-9.65, lv_02 1.53-9.55, lv_03 3.05-9.98, lv_04 2.44-3.52, lv_05 1.94-3.14, lv_06 1.82-2.29, gara 2.30-7.77 vs b6cbccc5 0.94-1.28, +>0.10 su tutte le piste ma giri sovrapposti al run_tests del junior (ctest 221 s, r3 p95 7.6 ms, r4 max 26.2 ms) = misura non affidabile da ripetere a macchina scarica. PER_CLAUDE write negato; nota in RIASSUNTO. Nessuna modifica src/config/dati. gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 29/12/2026 02:02 (@developer-junior): V51 UJ1 rilancio su HEAD f3dde2e6 "OC" (`git log --oneline -1` exit 0; solo documenti/salvataggi, nessun diff src/test/dati vs cb410a8c). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 — ctest 36/36 verdi, 225.99 s, gate_ciclo #24 Passed 8.68 s (il rosso delle 01:55 non si e' ripetuto: sospetta intermittenza/interferenza, non regressione stabile). `git status --porcelain -- motore_nuovo/src motore_nuovo/test motore_nuovo/dati` exit 0 (nessun diff). config/salvataggi non toccati. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
