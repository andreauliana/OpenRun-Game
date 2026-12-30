# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 30/12/2026 13:20 (@developer): V53 D0 ok (Da correggere nessuno). D1 botta_piena passo curva/lato650 (NON committato): `motore_nuovo/src/game/urti_rivali.cpp` bottaPiena() `verso` + `dxw*sterzo` (disaccordo schermo/mondo in curva) e crossing margin 2.5->3.0*larghezzaUrto() (copre dx 650). `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0. `misura_gara fianco 9-12 +botta_piena` exit 2 (83% colpi, 4 travers; lato650 73%/21% mancate/4 trav; curva 71%/23%/4; invariato vs 12:54). `misura_gara corsa 4` spenta exit 0 (109/119/117/106, anomalie nessuna). `misura_gara corsa 4 +botta_piena` exit 0 (16/16 arrivi, 115/127/122/113, anomalie nessuna). D1 aperto (target 9-24 >=88% <10 travers non raggiunto). gate_t1.sh/ctest non eseguiti. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 30/12/2026 15:43 (@developer-junior): V53 C7 core pari 6/6 COMPLETO. `cmake --build UFFICIO/Officina/build --target prova_core_pari` exit 0; `sh UFFICIO/Officina/TOOL/prova_core_pari.sh lv_06_desktop "UFFICIO/Officina/Test area/v53"` exit 0 — immagine IDENTICA (0 frame diversi), audio IDENTICO (0 frame diversi, 2058000 campioni), frame 1400, hash eebfb46a, 1/1. `Da correggere: nessuno`, `Controlli a vuoto di fila: 12`. Nessun file codice/test/dati. gate non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V53.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
