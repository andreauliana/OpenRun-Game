# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 21/12/2026 (@developer): V51 U3 primo giro su `applicaNotte` (`render/notte.cpp`): una passata sola per riga, cache letta solo al cambio di colore. Soak lv_03_foglie 30000 frame x2 exit 0 GATE OK, replay 2x IDENTICO, 500/500 frameHash uguali a prima (primi 1000 frame 17/17); `prova_gate ... gara` exit 0 GATE GARA OK, 4 percorsi replay IDENTICO pos 2/5/3/1. `misura_pi` 5 s lv_03: render 0,77-0,83 ms vs 0,78-0,83 prima, p99 dentro il rumore host (nessun miglioramento dimostrabile). Prossimo: `disegnaFondoViale`. gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 21/12/2026 09:35 (@developer-junior): V51 UJ2 review del passo dev U3 (`render/notte.cpp`, commit 1b1ad38c) NEGATIVA sulla resa ma corretta: soak lv_03 prima/dopo byte-identico (30000 righe + 3 PPM, `git diff --no-index --stat` senza output), `prova_gate ... gara` exit 0 GATE GARA OK (4 percorsi replay IDENTICO), `misura_pi` 5 s lv_03 render medio 0,92 / p99 3,11 (host rumoroso: nessun p99 piu' basso dimostrabile). UJ3 ritentato: lancio lv_03 di `prova_core_pari` ancora negato dalla permission. gate_t1 non eseguito in questo turno. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
