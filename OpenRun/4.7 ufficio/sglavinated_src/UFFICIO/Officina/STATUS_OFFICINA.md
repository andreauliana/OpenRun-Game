# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 23/12/2026 08:38 (@developer): V51 verifica residuo U5. `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u5" lv_03_foglie screenshot` exit 12 FALLITO (P1 incompleti: curva frame -1 scarto 0 px; sponsor frame 1 71467 px ok; personaggio+fumetto frame 387 ok), caricamento 13.8 ms / init 40.6 ms, viale 1674 oggetti 107 lampioni 3 rotatorie. U4a/U4b in codice con chiavi spente e review junior POSITIVA; U6 completata (residuo misura_pi `carattere_rivali` al junior); U7 senza nuovi commit src/dati (ultima misura p99 max 1.56 ms, 0% oltre budget). gate_t1.sh non eseguito questo turno (ultimo exit 0 il 23/12 08:27, log `UFFICIO/Officina/Test area/gate_t1.log`). Nessuna modifica a sorgenti/dati; D20/REGOLA BLOCCATA intoccati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 23/12/2026 08:58 (@developer-junior): V51 UJ4 tempi 4 percorsi (3 stili) — `prova_gate ... tempi SS/SD/DS/DD` tutti exit 0 (MISURA TEMPI OK, ARRIVO, nessun TIME UP); margini min disordinato SS +9.4s SD +9.4s DS +9.0s DD +9.0s (lv_03 ok). UJ1 gia' fatto 08:02 (ctest 36/36). File codice/test non modificati questo turno. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
