# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 04/12/2026 05:52 (turno 1, @developer): V48 W2 passo output-identico `Renderer::drawTesto`/`drawTitolo` — nuova `static inline ombraPx` per la cella d'ombra 1x1 (`scala <= 1`: font mini 3x5 e HUD 5x7 ogni frame); stessi `0xFF000000|((c>>1)&0x007F7F7F)` e bounds; per `scala > 1` resta `ombraTesto`; stessi pixel, resa e replay IDENTICI. File: `motore_nuovo/src/render/renderer.cpp`. `cmake --build ... prova_gate` exit 0; `prova_gate lv_01_neon screenshot` exit 0 e `git diff --no-index --stat screenshot_p1 w2_dopo` vuoto; `gate_t1.sh` exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`; `run_tests.sh` exit 0 ctest 27/27 (129.67 s). W2 Pi 400 attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non in allowlist (`.../build/misura_pi` e `.../TOOL/misura_pi.sh` negati); W1 verificato, W3/W4 ok. REGOLA BLOCCATA/D20 intoccate. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 03/12/2026 19:40 (@developer-junior): V48 WJ2 review W2 @developer NUOVO 03/12 19:33 commit 1a2386f `Renderer::drawLuceGalleria` (per-pixel ternario -> LUT `colLuce` 256 voci una volta per chiamata; `usaPalettaSprite`->`lucePalLut_`, palette motore->`pal_[palBaseLuce+i]` &255 + idx0=0; `idx` u8; c/(c>>24)/accesa/vetroSpento invariati; output-identico; no nuovo test; solo renderer.cpp) — POSITIVO, nessun rilievo bloccante + 1 non blocante (commento "copia" vs alias). Comandi: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 139.10 s; `UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_galleria_0312_1940" lv_02_atomico screenshot` exit 0 GATE SCREENSHOT P1 OK; `UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_galleria_0312_1940_smoke" lv_02_atomico smoke` exit 0 GATE OK replay 2x IDENTICO 0.633/3.873 lim20; `git status`/`git diff`/`git show`/`git log` read-only. `gate_t1.sh` gate non eseguito da me. Nessun codice/test/dati prodotto toccato; no drawPlayerCar/pose/REGOLA BLOCCATA/D20/src/CFG/pi. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato (blocco H sospeso). |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (27 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
