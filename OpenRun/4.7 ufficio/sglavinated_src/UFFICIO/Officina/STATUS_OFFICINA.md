# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 18/12/2026 09:00 (@developer): V49 V1 `pausa_menu` (default false) implementato additivo (`motore_nuovo/src/game/pausa_menu.h/.cpp`, hook minimi game.h/game.cpp/fasi.cpp/CMakeLists.txt, config.json). Chiave spenta = pausa identica; accesa = CONTINUE/MENU in pausa, MENU torna al menu con dissolvenza. Misura_pi 5s 6liv+gara: spenta p99 1.45-1.70 (gara 1.62) / accesa p99 1.43-3.77 (gara 2.71, jitter OS), menu pausa non eseguito durante misura. `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (ctest 30/30). Prova scriptata pausa->MENU non automatizzata. REGOLA BLOCCATA/D20 intatti. Gate non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 18/12/2026 09:35 (@developer-junior): V49 J3 nuovo `motore_nuovo/test/prova_core_pari.cpp` (diretto vs core `retro_run`, pixel+audio per frame, 2 livelli+gara, stessi tasti) — `clang++ -std=c++17 -fsyntax-only -Wall -Wextra -I motore_nuovo/src motore_nuovo/test/prova_core_pari.cpp` exit 0; esecuzione ctest demandata alla registrazione del @developer. J4 `cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` exit 0 + `cmake --build UFFICIO/Officina/build_libretro` exit 0 (`sglavinated_libretro.dylib` 889416 byte). J1 (09:10) run_tests.sh exit 0 ctest 30/30; J2 V1 (55ba014) NEGATIVA (2 rilievi). Browser e Pi: provati da GitHub. gate_t1/misura_pi non eseguiti. Dettaglio: `UFFICIO/out/developer-junior/REVIEW_V49.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
