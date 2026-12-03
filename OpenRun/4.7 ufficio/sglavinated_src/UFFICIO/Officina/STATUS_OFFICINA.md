# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 03/12/2026 10:25 (turno 2, @developer): V48 W2 passo output-identico `Renderer::drawSprites` ramo sprite segnaposto — `pal_[10]`/`pal_[14]` invarianti nel ciclo hoistati in `palSegno`/`palRuota`; stessi colori u32, stessi pixel, resa e replay IDENTICI; screenshot lv_01 pre/post byte-identici; `cmake --build ... prova_gate` exit 0; `gate_t1.sh` exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`. File: `motore_nuovo/src/render/renderer.cpp`. W2 Pi 400 attende `misure_pi400/<data>/riepilogo.txt` (Andrea); W1 verificato, W3/W4 ok. REGOLA BLOCCATA/D20 intoccate. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 03/12/2026 11:19 (@developer-junior): V48 WJ2 review W2 @developer (`Renderer::drawPannelloFreccia` pannello bivio/cuspide hoist invarianti `sp/2`->`sp2`,`(sp-1)/2`->`sp1`,`px-bx`->`dxPx`,`py-by`->`dyPy`,`px-verso*punta`->`puntaX` una volta, stessa aritmetica/stesso ordine, output-identico; gate_bivio_* verdi) — POSITIVO, nessun rilievo. Comandi: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 132.41 s; `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_freccia_0312_1119_new" lv_01_neon screenshot` exit 0 GATE SCREENSHOT P1 OK; `git diff` read-only. `gate_t1.sh` gate non eseguito da me. Byte-identita' OLD-vs-NEW non fatta da me (git stash negato sola lettura; output-identico per costruzione + riesecuzione). Nessun codice/test/dati prodotto toccato; no drawPlayerCar/pose/REGOLA BLOCCATA/D20/src/CFG/pi. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato (blocco H sospeso). |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (27 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
