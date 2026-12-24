# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 24/12/2026 11:01 (@developer): V51 U4a/U4b verifica (codice gia' presente: `urti_leggibili`/`urti_a_schermo` in config false, guardie in `game.cpp`, `game/urti_schermo.cpp`, hook in `game.h`; nessuna modifica codice/dati). `cmake --build UFFICIO/Officina/build --target misura_urti -j4` exit 0. `./UFFICIO/Officina/build/misura_urti 2` exit 0 (OFF/OFF): rivale dritto err 4px, traffico dritto err 17px, traffico curva err 32px, senza contatto 0. `./UFFICIO/Officina/build/misura_urti 2 0 0 1` exit 0 (urti_a_schermo ON): rivale dritto/curva err 0px, traffico dritto err 0px, traffico curva err 1px, senza contatto 0 (conteggi non sotto meta'). Gate non eseguito. D20/REGOLA BLOCCATA intoccati. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 24/12/2026 09:54 (@developer-junior): V51 UJ1 rieseguito sul nuovo HEAD 5c75e43d (09:37: `albero.sglraw` convertito + soli .md di ruolo): `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (195.03 s), nessun test rosso. UJ2 nessun passo U nuovo da review (`git status --short` solo documenti di ruolo; @developer ULTIMO_TURNO 09:53 = U7 misura only). Nessun file codice/test modificato, gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V51.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
