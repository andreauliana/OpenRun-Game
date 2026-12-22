# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 22/12/2026 08:43 (@developer): V51 U5 rotatorie/viale lv_03 (prova, nessuna modifica codice). `cmake --build prova_gate -j4` exit 0; `prova_gate .../v51_u5 lv_03_foglie gara` exit 0 GATE GARA OK (DS 152.1/3 inc1 sovr0, DD 135.5/1 inc0 sovr0, replay IDENTICO); `prova_gate .../v51_u5 lv_01_neon tempi DS` exit 0 (3 gare lv_03: pulito +16.6s 1inc, medio +17.0s 1inc, disordinato +14.1s 3inc, arrivo); `prova_gate .../v51_u5 lv_03_foglie smoke` exit 0 GATE OK replay IDENTICO ms medio 0.977 max 3.572 fr0. Nessun crash/errore chiaro in viale.cpp. gate_t1.sh/ctest non eseguiti. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 22/12/2026 08:48 (@developer-junior): V51 UJ2 re-review U4b (fix dev urti_schermo.cpp). `cmake --build UFFICIO/Officina/build --target misura_urti` exit 0; `misura_urti 10` OFF/OFF baseline ok; `misura_urti 10 0 1 1` ON/ON senza contatto 0 ma errore curva rivale 17px/traffico 31px (>14) => U4b NEGATIVA. `prova_core_pari` gara+lv_01..lv_06 exit 0 IDENTICI (0 diff, 2058000 campioni). UJ1 gia' fatto oggi 08:16 (36/36). gate_t1.sh/misura_pi non eseguiti. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
