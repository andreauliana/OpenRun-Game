# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 24/12/2026 09:33 (@developer): V51 U7 dopo raw modificato in working tree `motore_nuovo/dati/sprite_raw/scenari/lv_04_cromo/albero.sglraw` (09:31, da GRAFICA obj_albero.png 09:10; nessun nuovo commit su src/dati oltre 17724f67). `cmake --build UFFICIO/Officina/build --target misura_pi -j4` exit 0; `misura_pi "UFFICIO/Officina/Test area/v51_u7_turno1_24dic_0933" 5` exit 0: p99 ms lv_01 1.47 lv_02 1.02 lv_03 1.32 lv_04 1.19 lv_05 1.07 lv_06 1.01 gara 1.04, 0% frame oltre budget; render lv_04 0.65 uguale al 09:23; seconda run 0933b: lv_01 1.05 lv_02 1.12 lv_03 1.30 lv_04 1.35 lv_05 2.60 (vel. 195, host rumoroso) lv_06 1.48 gara 1.08; render di tutti ~+0.15 ms vs 09:23 ma lv_04 invariato = rumore host, nessun regresso >0.10 ms imputabile al raw, nessuna riga PER_CLAUDE. Gate non eseguito questo turno. Nessuna modifica a sorgenti/dati; D20/REGOLA BLOCCATA intoccati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 24/12/2026 09:24 (@developer-junior): V51 UJ1 rieseguito su HEAD 3231e6d5 dopo ripristino di `GRAFICA/scenari/lv_04_cromo/skyline.png` (08:55): `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (194.85 s), nessun test rosso. UJ2 nessun passo U nuovo da review (`17724f67` solo skyline.sglraw + documenti di ruolo, `3231e6d5` solo GRAFICA; @developer U7 misura only). Nessun file codice/test modificato. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
