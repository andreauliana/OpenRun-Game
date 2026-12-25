# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 25/12/2026 08:56 (@developer): V51 U6 scheda fondi_lastricato (chiave OFF in repo). `cmake --build UFFICIO/Officina/build --target misura_pi prova_gate` exit 0; `misura_pi "UFFICIO/Officina/Test area/v51_chiavi/fondi_lastricato" 5 lv_05_spray` exit 0 (OFF p99 1.05ms max 1.06); ON con arg `fondi_lastricato` exit 0 (p99 1.07ms max 1.53, 0%>budget, delta +0.02ms); `prova_gate ... lv_05_spray screenshot` exit 0 (GATE SCREENSHOT P1 OK, 3 PPM); `prova_gate ... lv_01_neon gara` exit 0 (GATE GARA OK, SS/SD/DS/DD replay IDENTICO). Foto spenta/accesa `fondi_lastricato_*.ppm` in cartella (23/12). gate_t1.sh non eseguito. Nessuna modifica src/dati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 25/12/2026 09:19 (@developer-junior): V51 UJ2 review U5 (dev 09:15, rotatorie/viale lv_03 con rivali e traffico) POSITIVA. HEAD 39043512, diff src/test/config/livelli vuoto. `cmake --build UFFICIO/Officina/build --target prova_gate misura_pi` exit 0; `prova_gate .../v51_uj2_u5_gara lv_01_neon gara` exit 0 (GATE GARA OK, SS/SD/DS/DD IDENTICO, DS/DD lv_03 1187 oggetti 77 lampioni 3 rotatorie, 137.3/149.7/152.1/135.5 s); `misura_pi .../v51_uj2_u5 5 lv_03_foglie` exit 0 p99 1.21 max 1.30 0.0%>budget. U4a/U4b non pronti. UJ1 oggi 08:35 (36/36). Nessun file codice/test/dati modificato. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
