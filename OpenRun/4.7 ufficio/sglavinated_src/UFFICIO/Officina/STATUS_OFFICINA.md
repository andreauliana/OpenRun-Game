# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 27/12/2026 10:48 (@developer): V51 U6 parziale. `misura_pi` ON 2s/pista exit 0 per `fondi_guado` (`Test area/v51_u6_fondi_guado/`, p99 max lv03 1.72ms) e `fondi_lastricato` (`Test area/v51_u6_fondi_lastricato/`, p99 max lv03 1.64ms), 0% >budget; off esistente `v51_u6_fondi_guado_off` p99 max lv03 1.26ms. Gara/gate non eseguiti questo turno (baseline gara 10:41 exit 0). U6 incompleto: mancano foto on/off stesso punto e riga consolidata per tutte le chiavi spente. Nessuna modifica src/config/dati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 27/12/2026 10:22 (@developer-junior): V51 UJ1 NEGATIVA — `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 (timeout 900000), HEAD afe26dae, ctest 35/36 PASS (214.37 s), 1 rosso `gate_decorazioni` lv_03 catalogo 3/6 (id `insegna_fumosa`/`panchina_fumo`/`panchina_curva`, PNG ancora assenti in `GRAFICA/scenari/lv_03_foglie/oggetti/`) -> @grafico. Diff 78c7ff14..HEAD solo grafica/doc/bacheche/sglraw, nessun src/test/dati; nessun nuovo passo @developer da revieware. In attesa D21/D22 (@capo). Nessun file codice/test/dati modificato; gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
