# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 01/01/2027 12:24 (@developer): V54 P1 micro-clean `motore_nuovo/src/render/renderer.cpp` (drawTerraSospesa tolte graffe ridondanti early-out owner-riga; pixel identici). `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v54" 60` exit 0. Impronte identiche (3f11c14b/9048572d/6cd8a637/15aeaa25/7eadf016/617e484e/6f38622c). Ponte 0.544/0.510/0.539ms lv_01/04/06 (1 run). Baseline 5x5 C1 manca (-30% non confermato). Gate non eseguito. Log: `UFFICIO/Officina/Test area/v54/misura.txt`. |
| Ultimo report developer-junior | turno 02/01/2027 10:08 (@developer-junior): V54 C3 a lista finita (P1 annullato da dev 09:55). `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0; `./UFFICIO/Officina/build/misura_gara corsa 201-204` exit 0 (48/48 arrivi pulita/tasti/distratta, tempo 107-125 s, resto min 13 s, Anomalie: nessuna); `./UFFICIO/Officina/build/misura_gara singola 201-204` exit 0 (72/72 arrivi pulita/tasti/distratta, resto min 4 s distratta lv_06, 9 s pulita lv_03, Anomalie: nessuna). C3 OK. Gate/run_tests.sh non eseguiti (no commit). Dettagli: `UFFICIO/out/developer-junior/REVIEW_V54.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
