# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 21/12/2026 (@developer): V51 U3 ripetuto su `applicaNotte` (`render/notte.cpp`, commit 0fb3985e): profilato il render di lv_03 (viale 0,027 ms, notte 0,192 ms, resto ~0,55 ms); luce dei fari solo dentro i coni e cache per colore delle 4 varianti. Soak lv_03_foglie 30000 frame x2 exit 0 GATE OK replay 2x IDENTICO, log byte-identico al baseline (500/500 frameHash); `prova_gate ... gara` exit 0 GATE GARA OK, 4 percorsi replay IDENTICO pos 2/5/3/1. `misura_pi` 5 s: render 0,78 ms (p99 1,30/1,31) vs 0,76/0,78 prima (p99 1,23/1,47) = rumore host, nessun p99 dimostrabilmente piu' basso. Prossimo: drawSprites/scenario. gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 21/12/2026 10:20 (@developer-junior): V51 UJ2 review del passo dev U3 ripetuto (`render/notte.cpp`, commit 0fb3985e) NEGATIVA sulla resa ma corretta: soak lv_03 exit 0 GATE OK replay 2x IDENTICO, log + 3 PPM byte-identici al baseline 1b1ad38c (`git diff --no-index --stat` senza output), `prova_gate ... gara` exit 0 GATE GARA OK (4 percorsi replay IDENTICO pos 2/5/3/1), `misura_pi` 5 s lv_03 x2 render 0,85/0,83 p99 1,73/1,69 (host rumoroso: nessun p99 piu' basso dimostrabile). ctest non rieseguito (ultimo 36/36 alle 08:57). gate_t1 non eseguito in questo turno. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
