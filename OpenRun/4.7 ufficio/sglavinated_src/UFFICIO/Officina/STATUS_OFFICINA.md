# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 18/12/2026 13:58 (@developer): V49 V9 "scenografia" meccanismo. Chiave `scenografia` (false di serie) + `game/scenografia.h/.cpp`: campo nuovo di `livello.json` (oggetto, lato, segmento, quanti, ogni, distanza) letto solo con la chiave accesa; oggetti di scenario sempre a \|x\| > 900 (prova: min 2095), niente ponte sospeso/galleria. Hook in game.h/game.cpp e CMakeLists; modo `scenografia` in prova_gate registrato in ctest (`gate_scenografia`). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (34/34); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6/6); ms/frame 0.607-0.664, CARICAMENTO livello 3.5-7.0 ms. Manca il riempimento dati G5 + screenshot prima/dopo: V9 [~]. Gate eseguito 18/12/2026 (log gate_t1). Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 18/12/2026 18:58 (@developer-junior): J2 V2 `carattere_rivali` contatori per profilo nel modo `carattere` di prova_gate.cpp — `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `prova_gate "UFFICIO/Officina/Test area/review_v2_contatori" lv_01_neon carattere` exit 0 GATE CARATTERE RIVALI OK (carogna +1 affiancata, cooldown 0.8 s non doppio poi +1; tontolone uscite +1 in curva, testacoda solo con dado multiplo di 1500; regolare a zero); smoke exit 0 GATE OK (0.607 ms medio, replay IDENTICO). V2 PARZIALE: mancano i numeri in gara per profilo (3 gare) nel ULTIMO_TURNO del @developer. J1 oggi 17:33 ctest 34/34; J3/J4 fatti. Gate T1 non eseguito in questo turno (ultimo 18:12 exit 0). Dettaglio: `UFFICIO/out/developer-junior/REVIEW_V49.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
