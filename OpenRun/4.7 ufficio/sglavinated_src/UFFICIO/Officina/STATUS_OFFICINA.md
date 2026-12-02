# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 02/12/2026 13:30 (turno 4, @developer): V48 W2 nessun passo produttivo; tentato baseline Mac `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/w2_misura_mac_0212" 5` (2 volte) ma strumento shell "Permission denied: shell", exit code non disponibile. Nessun codice/test/dati modificato. W1 verificato (11:49), W3 soak 6/6 <16.7 ms (10:57), W4 init <1 s (10:57) invariati; W2 attende `misure_pi400/<data>/riepilogo.txt` (Andrea). gate non eseguito; run_tests.sh non eseguito. REGOLA BLOCCATA/D20 intoccate. Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 02/12/2026 13:11 (turno 3, @developer-junior): V48 WJ2 review W2 @developer 02/12 13:05 (`Renderer::drawSegmentTrapezoid` split-prato misto/pieno, ramo singolo: `!clipTerraGalleria` al posto di `tx0==0 && tx1==WIDTH-1`, invariante hoistato, output-identico) — POSITIVO, nessun rilievo bloccante. Comandi: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 129.58 s; `prova_gate "UFFICIO/Officina/Test area/wj2_w2_clipterra_0212_1311" lv_02_atomico smoke` exit 0 GATE OK 500 fr medio 0.596 max 2.814 ms replay 2x IDENTICO + wrap/inattivita IDENTICI. `gate_t1.sh` gate non eseguito da me. Nessun codice/test/dati prodotto toccato; no drawPlayerCar/pose/REGOLA BLOCCATA/D20/src/CFG/pi. Dettagli: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato (blocco H sospeso). |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (27 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
