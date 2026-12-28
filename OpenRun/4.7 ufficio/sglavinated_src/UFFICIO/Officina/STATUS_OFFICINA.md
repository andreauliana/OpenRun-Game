# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 27/12/2026 22:01 (@developer): V51 U5 rotatorie/viale lv_03. `cmake --build UFFICIO/Officina/build --target misura_urti` exit 0; `./UFFICIO/Officina/build/misura_urti 1` exit 0 (4 gare, DS/DD passano da lv_03, nessuna riga isola). `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u5_rotatorie_27dic/gara" lv_01_neon gara` exit 0 (GATE GARA OK: SS 137.3 pos2 inc1 sovr0, SD 149.7 pos5 inc1 sovr1, DS 152.1 pos3 inc1 sovr0, DD 135.5 pos1 inc0 sovr0, replay IDENTICO 4/4). Nessun errore chiaro, nessuna modifica src/config/dati. gate_t1.sh non eseguito. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 28/12/2026 22:41 (@developer-junior): V51 UJ2 review di U7 (misura_pi post-commit @developer, HEAD 62d54156): POSITIVA. `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; 2 giri `misura_pi "UFFICIO/Officina/Test area/v51_uj2_u7_a|_b" 5` exit 0 — p99 a 1.85/1.70/2.41/1.94/1.88/1.69 gara 6.55, b 1.73/1.85/7.13/8.34/7.85/1.95 gara 1.79 (rumore host carico); giro pulito supera +0.10 vs baseline a0ec0628 su tutti i livelli -> direzione U7 confermata. `cmake --build --target prova_gate` exit 0 (binario stale sponsor 0/21); `prova_gate ".../v51_uj2_u7_gara_b" lv_01_neon gara` exit 0 — sponsor 7/7, 4/4 arrivo, replay IDENTICO (SS 137.3 2/8, SD 149.7 5/8, DS 152.1 3/8, DD 135.5 1/8), GATE GARA OK. Nessun diff src/test/dati, config non toccato. gate_t1 non eseguito. Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md`, `ULTIMO_TURNO.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato sul Pi. `misura_pi` permesso a developer e junior (Claude 13/12); su Linux p99 0,65-1,23 ms. |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (28 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
