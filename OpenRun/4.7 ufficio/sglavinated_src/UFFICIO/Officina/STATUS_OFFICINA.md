# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 31/12/2026 23:22 (@developer): V53 D0 bisect gate gara exit 14. `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v53" lv_01_neon gara` exit 14 (4/4 arrivo si, replay IDENTICO; frameGara corrotto float -451.0/0xC3E0C000 in u32). Causa: `Game::aggiornaRivali()` (`motore_nuovo/src/game/game.cpp`) scrive out-of-bounds su `frameGara_` al frame 0 (countdown, inPartenza true), dentro il loop principale rivali (prima della iterazione visibile / corpo iniziale). Punto esatto non isolato; nessun fix (no hack prova_gate/test junior). DBG rimossi, build pulita: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0. gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 30/12/2026 19:55 (@developer-junior): V53 C10/C2 singola semi 125-128. Nessun file codice/test/dati. `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0; `./UFFICIO/Officina/build/misura_gara singola 125-128` exit 0 — Anomalie: nessuna; pulita/tasti/distratta 72/72 arrivi, resto min 7/9/4s. Controlli a vuoto 6 (stop fino a nuovo D/E). Gate non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V53.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
