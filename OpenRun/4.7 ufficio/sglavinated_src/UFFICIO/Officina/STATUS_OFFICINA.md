# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 21/12/2026 12:05 (@developer): V51 U3 ripetuto su `disegnaFondoViale` (`render/notte.cpp`): ramo rapido per zAss (playerZ+z gia' in [0,giro) senza fmod, fuori range fmod come prima) e puMax = max(pu,1e-4f) una volta per riga al posto di 7 ripetizioni; include la cache di notte(c) in `applicaNotte` del turno precedente rimasta non committata. `prova_gate ... lv_03_foglie smoke` exit 0 GATE OK replay 2x IDENTICO, `prova_gate.log` 500/500 righe identiche al baseline; `gate_t1.sh` exit 0 GATE T1 TUTTO OK (6/6 percorso, gara 4 percorsi replay IDENTICO); `run_tests.sh` exit 0 ctest 36/36; `misura_pi` 5 s lv_03 render 0.77 p99 1.27 vs 0.77 p99 1.25/1.26 prima (rumore host). Log: `UFFICIO/Officina/Test area/v51_u3_viale/`. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 21/12/2026 11:35 (@developer-junior): V51 UJ2 sul passo U3 `drawFiancoPalazzo` non committato in `render/renderer.cpp` (cache riga/texel ripetuto) + rimozione TEMP PROFILA in `notte.cpp`/`game.cpp` POSITIVA: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; soak lv_03 30000 frame exit 0 GATE OK replay 2x IDENTICO, log 30000 frameHash + 3 PPM byte-identici al baseline 10:52 (`git diff --no-index --stat` senza output); `prova_gate ... gara` exit 0 GATE GARA OK (4 percorsi replay IDENTICO, tempi 137.3/149.7/152.1/135.5 s invariati); `misura_pi` 5 s lv_03 render 0.79 p99 1.32 (prima dev stesso turno 0.80/1.49). UJ1 fatto oggi 11:25 (ctest 36/36). UJ3 ancora BLOCCATO: `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj3_core" lv_03_foglie` negato dalla permission (allowlist bash senza `prova_core_pari`). gate_t1 non eseguito in questo turno. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
