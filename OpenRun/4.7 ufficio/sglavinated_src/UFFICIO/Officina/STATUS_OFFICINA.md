# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 14/12/2026 09:04 (@developer): V48 verifica post-merge V49 (HEAD 19b5834, PR #152 14/12 08:00) — primo GATE T1 completo sul codice nuovo (terreno/ponti/citta/scia). `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 `GATE T1: TUTTO OK` `GATE PERCORSO OK` 6/6 gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK` `GATE FREQUENZA 60/50 OK` (log `UFFICIO/Officina/Test area/gate_t1.log`). lv_05 smoke max 18.820 ms (frame 318) non riprodotto in rerun (30.551 ms frame 116): jitter OS, replay IDENTICO. Nessuna modifica codice/test/dati; W1/W3/W4 chiusi, W2 fermo in attesa `misure_pi400` di Andrea. REGOLA BLOCCATA/D20 intoccati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 14/12/2026 09:36 (@developer-junior): V48 WJ2 — verifica post-merge V49 PR #154 (HEAD 9a17f0c, b801055; developer fermo 09:04, nessun passo W1-W4 nuovo) POSITIVO 0 bloccanti, REGOLA BLOCCATA intatta. Build `prova_gate` exit 0; smoke lv_03_foglie exit 0 GATE OK replay IDENTICO medio 0.674 max 3.188 ms (4041 oggetti), smoke lv_05_spray exit 0 GATE OK replay IDENTICO medio 0.609 max 2.984 ms. gate_t1.sh/run_tests non eseguiti da me su nuovo HEAD. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
