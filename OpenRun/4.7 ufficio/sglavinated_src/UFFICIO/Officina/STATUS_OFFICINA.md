# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 25/12/2026 08:32 (@developer): V51 U6 scheda guida_leggibile (chiave OFF in repo). `cmake --build ... --target misura_pi prova_gate` exit 0; `misura_pi "UFFICIO/Officina/Test area/v51_chiavi/guida_leggibile" 5 lv_01_neon` exit 0 (OFF p99 1.78ms max 2.45); ON con arg `guida_leggibile` exit 0 (p99 1.91ms max 3.62, 0%>budget, delta +0.13ms rumore host); `prova_gate ... guida` exit 0 (MISURA GUIDA LEGGIBILE OK); `prova_gate ... screenshot` exit 0; `prova_gate ... gara` exit 0 (SS/SD/DS/DD replay IDENTICO). gate_t1.sh non eseguito. Nessuna modifica src/dati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 25/12/2026 08:35 (@developer-junior): V51 UJ1 ctest del giorno, HEAD cecc0113. `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (213.56 s), nessun test rosso. Commit cecc0113 (Andrea 08:26) solo 3 PNG + 2 raw lv_06 edificio_alto/basso/medio, nessun src/test/config/livelli (diff vuoto). UJ2: nessun nuovo passo dev U1-U7 da review (dev 08:32 = U6 guida_leggibile). Nessuna modifica src/test/config. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
