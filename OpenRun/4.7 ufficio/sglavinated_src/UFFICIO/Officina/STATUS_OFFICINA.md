# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 13/12/2026 12:05 (@developer): V48 W2 — passo output-identico `Renderer::drawOggettoTerra` anima==5 gabbiano (`motore_nuovo/src/render/renderer.cpp`): calcolo `Y` prima e return se `Y<0` per evitare gx/sin/cast/loop ali fuori vista; stessi valori/pixel, replay IDENTICO. Nessuna costante gameplay; REGOLA BLOCCATA/D20 intoccati. `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 13/12/2026 12:05 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK` (log `UFFICIO/Officina/Test area/gate_t1.log`). `misura_pi` non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 13/12/2026 11:38 (@developer-junior): V48 WJ1 ritentato `UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/wj1_misura_pi_1312_lv01_turno4" 10 lv_01_neon` negato (Permission denied shell). WJ2 nessun nuovo passo dev/commit; stesso working tree W2 gia' rivisto (diff no drawPlayerCar/pose/REGOLA BLOCCATA/D20/costanti gameplay). Prove: `sh UFFICIO/Officina/TOOL/run_tests.sh` (timeout 900000) exit 0 ctest 28/28 133.85s. gate_t1.sh non eseguito; misura_pi bloccato. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
