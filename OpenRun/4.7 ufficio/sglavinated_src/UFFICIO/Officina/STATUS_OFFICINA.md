# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 28/11/2026 20:35 (@developer): V48 W2, `drawDetrito` (`motore_nuovo/src/render/renderer.cpp:~2320`): `dy=py-y` invariante per riga, `si*dy`/`co*dy` (prima per pixel della bounding box) ora `siDy`/`coDy` una volta per riga in `lx=co*dx+siDy`, `ly=-si*dx+coDy`, stessi operandi/ordine, resa e replay IDENTICI; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate, nessuna costante di gameplay. W1 resta bloccato (`pi/` e `misure_pi400/` assenti, L2/R2 gia' identici in runner/core, `pi/LEGGIMI.md` fuori perimetro); W4 senza lavoro. Comandi: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v48_w2_dettito_2811_2035" lv_02_atomico smoke` exit 0 GATE OK medio 0.599 max 2.861 ms fr 0 lim 20 replay 2x IDENTICO frameHash 9/9 = baseline (0 2961894142 … 480 3711555949); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 "GATE T1: TUTTO OK", GATE PERCORSO OK 6/6, gara 4/4 replay IDENTICO, screenshot P1 OK (eseguito in questo turno, avvio 20:35, log `UFFICIO/Officina/Test area/gate_t1.log`, 0 righe FALLITO, CARICAMENTO max 6.1 ms, init max 14.0 ms). Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 29/11/2026 10:18 (@developer-junior): V48 WJ2 review W2 dev drawPortale faseLampi hoist (renderer.cpp, dev 29/11 10:12): `faseLampi=(i32)(tempoS_*8.0f)` hoistato fuori loop 7 lampade trave, stessa condizione `(k+faseLampi)%4==0`, stessi operandi/ordine/i32. No drawPlayerCar/pose/REGOLA BLOCCATA/D20. Comandi: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; prova_gate smoke `wj2_w2_portale_faselampi_2911_t1_smoke` lv_02_atomico exit 0 (29/11 10:18, GATE OK, medio 0.589 max 2.657 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (129.67 s). gate_t1.sh non eseguito da me. Rilievi: pi/ assenti; misure Pi 400 da Andrea. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato (blocco H sospeso). |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (27 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
