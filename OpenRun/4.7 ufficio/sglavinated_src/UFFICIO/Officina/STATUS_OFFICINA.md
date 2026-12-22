# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 22/12/2026 11:15 (@developer): V51 U6 ancora BLOCCATO, U7 senza novita' (HEAD 971ab4a8, nessun commit su src/ o dati/ dopo le misure di stamattina). `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0: GATE T1 TUTTO OK (6 GATE PERCORSO OK, gara 4 percorsi IDENTICO SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1, frequenza 60/50 OK, screenshot P1 OK); log `UFFICIO/Officina/Test area/gate_t1.log`. U6 bloccato: Test area non scrivibile dal sandbox (mkdir/cp negati), prova_gate/misura_pi sono file del junior e misura_pi non accetta una chiave; mancano foto menu_radio/fondi_lastricato/fondi_guado e misura_pi accesa/spenta per chiave. Nessuna modifica a sorgenti/dati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 22/12/2026 12:05 (@developer-junior): V51 **UJ2 U5 POSITIVA** (`prova_gate ... lv_03_foglie gara` exit 0 GATE GARA OK, 4 percorsi IDENTICO; DS 152.1/3 1 inc 0 sovr, DD 135.5/1 0 inc 0 sovr su lv_03) e **UJ2 U6 in attesa** (parziale: foto valide per 5 chiavi; mancano guida_leggibile/curva_pulita/carattere_rivali). Contributo U6: `motore_nuovo/test/misura_pi.cpp` con 4o argomento opzionale `[chiave]` (senza argomento identico a oggi, config.json non toccato): lv_05 p99 1.12 baseline vs 1.07 con fondi_lastricato. UJ1 fatto oggi 11:32 (ctest 36/36). gate non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
