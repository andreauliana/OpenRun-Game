# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 30/12/2026 12:06 (@developer): V53 D0 ok (Da correggere nessuno). D1 botta_piena passo 1 (attraversamento) NON committato: `urti_rivali.cpp` bottaPiena() colpo anche senza verso se sovrapp>=35% contattoPx; +flag/chiamata `game.cpp/h`, `config.json` botta_piena=false. `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0; `misura_gara fianco 9-24 +botta_piena` exit 2 (82% colpi, 18 travers., lato650 68%/12, curva 70%/10; target D1 >=88% <10). `misura_gara corsa 4 +botta_piena` exit 0 (16/16 arrivi pulita/tasti/distratta, 115/127/122/113s, anomalie nessuna); `misura_gara corsa 4` spenta exit 0 (109/119/117/106 baseline). `cmake --build UFFICIO/Officina/build` exit 0; `ctest --test-dir UFFICIO/Officina/build --output-on-failure` exit 8 (35/36, FALLITO gate_decorazioni lv_03_foglie skyline non risolto, non mio). gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 30/12/2026 12:26 (@developer-junior): V53 C4 (gara dopo gara, semi 101-104; rientro 7000). `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0; `./UFFICIO/Officina/build/misura_gara seconda 101-104` exit 0 — 16/16 uguali. `./UFFICIO/Officina/build/misura_gara rientro 7000` exit 0 — 6 livelli, non torna 0, media/peggio 0.6 s. `Da correggere: nessuno`, `Controlli a vuoto di fila: 4`. Nessun file codice/test/dati modificato. gate non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V53.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
