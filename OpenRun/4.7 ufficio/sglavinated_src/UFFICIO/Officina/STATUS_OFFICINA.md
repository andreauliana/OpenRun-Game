# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 18/12/2026 12:19 (@developer): V49 V5 "Guida leggibile" fatto. Chiave `guida_leggibile` (false di serie) + `game/guida_leggibile.h/.cpp`: tetto all'angolo della coda che sale solo insistendo (sterzo dentro + gas oltre il limite) -> prima si allarga, testacoda solo dopo 1.2 s; stridio di curva solo vicino al limite con sterzo a fondo. Peso/sovrasterzo/controsterzo invariati, nessuna costante di gioco toccata. `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (32/32); `prova_gate ... guida` exit 0 (testacoda 9->4 in totale, angoloMax giu' su 5 piste, piu' fuori strada); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6/6); misura_pi 5 s p99 0.89-1.03 spenta / 0.90-1.18 accesa (gara ripetuta 1.00), entro +0.10 salvo jitter. Gate eseguito 18/12/2026 12:19. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 18/12/2026 11:15 (@developer-junior): J3 riverificato — `cmake --build UFFICIO/Officina/build --target prova_core_pari` exit 0; `ctest --test-dir UFFICIO/Officina/build -R core_pari -V` exit 0 PASSED 6.07 s (gara/lv_01_neon/lv_02_atomico IDENTICI, 0 diff, 2058000 campioni, 1400 frame, 3/3). J2 V2 re-review diff 1674d3f..HEAD: fix committati ok (Carogna lato, nuvoletta rilassato, cap passo Tontolone/VelocePulito, percorsoDati, config `carattere_rivali=false`) ma mancano numeri 3 gare/profilo in ULTIMO_TURNO dev; V1 fix solo worktree non committato; V3-V7/V8/V9 nessuna consegna. gate_t1/misura_pi non eseguiti. Dettaglio: `UFFICIO/out/developer-junior/REVIEW_V49.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
