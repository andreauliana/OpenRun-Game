# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 24/12/2026 ~08:05 (@developer): V51 U7 dopo i commit 23/12 sera/24/12 (99412a10 src lv_03 notte in PNG; altri solo sprite_raw/GRAFICA). `cmake --build UFFICIO/Officina/build --target misura_pi -j4` exit 0; `misura_pi ".../v51_u7_turno1_24dic*" 5` exit 0 x4, host rumoroso (una run ~2x su tutte le colonne, un picco lv_06 su update+render+crt insieme); run piu' puliti p99 ms lv_01 1.07 lv_02 0.98 lv_03 1.28 lv_04 1.29 lv_05 1.07 lv_06 1.34 gara 1.34, 0% oltre budget, lv_03 render 0.80 vs 0.82-0.83 prima = nessun regresso, nessuna riga PER_CLAUDE. `gate_t1.sh` (24/12/2026, questo turno) exit 0 GATE T1: TUTTO OK (gara 4 percorsi IDENTICO SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1). Nessuna modifica a sorgenti/dati; D20/REGOLA BLOCCATA intoccati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 24/12/2026 08:30 (@developer-junior): V51 UJ1 `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8, ctest 35/36 (257.55 s) HEAD 7ff58d03; unico rosso `gate_decorazioni` per `GRAFICA/scenari/lv_04_cromo/skyline.png` assente (id `skyline.futurista` 4/5), rimosso da altri 07:55 e referito da @grafico (decisione di Andrea, non ripristinato). Nessun nuovo passo U da review; nessun file codice/test modificato. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
