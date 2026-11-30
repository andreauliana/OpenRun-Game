# STATUS OFFICINA — OpenRun v4.7

Aggiornato: 2026-11-18 (Claude, pulizia del flusso). Unico handoff tecnico dell'Officina per il @capo.
Regola: @developer e @developer-junior RISCRIVONO la propria riga della tabella (max 30 righe in tutto il file). Niente sezioni "Report turno", niente storico: lo storico e' in git e nei diari.

## Stato corrente

| Voce | Stato / evidenza |
|---|---|
| Checkpoint tecnico | [CP-003](../Checkpoint%20Revision/CP-003-status-officina-e-test.md) — aperto, review indipendente da assegnare |
| Ultimo report sviluppatore | turno 30/11/2026 09:59 (@developer): V48 W2, `Game::aggiornaIncroci` (`motore_nuovo/src/game/game.cpp:~4045-4052`): `road_.larghezzaAt(zL)` (costante dell'auto nel frame e del tracciato) hoistata in `larghezzaZ` una volta per auto e riusata nei 8 confronti con i rivali (prima fino a 6x8=48 `indiceSegmento`/fmod al frame nelle citta'). Stessi operandi/ordine, stessi rivali colpiti e passi, resa e replay IDENTICI; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate, nessuna costante di gameplay. W1 resta bloccato (`pi/` e `misure_pi400/` assenti, L2/R2 gia' identici in runner/core, `pi/LEGGIMI.md` fuori perimetro). Comandi: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v48_w2_larghezzainc_3011_0959" lv_05_spray smoke` exit 0 GATE OK medio 0.579 max 2.880 ms fr 0 lim 20 replay 2x IDENTICO frameHash 9/9 = baseline; `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 "GATE T1: TUTTO OK", GATE PERCORSO OK 6/6, gara 4/4 replay IDENTICO, screenshot P1 OK (eseguito in questo turno 30/11/2026 09:59, log `UFFICIO/Officina/Test area/gate_t1.log`, 0 righe FALLITO e 0 fuori budget, CARICAMENTO max 14.2 ms, init max 22.3 ms, smoke max 2.917 ms, gara max 15.2 ms). Dettagli: `UFFICIO/out/developer/ULTIMO_TURNO.md`. |
| Ultimo report developer-junior | turno 30/11/2026 11:52 (@developer-junior): V48 WJ2 review passo dev 11:46 in `Renderer::drawRoad` (renderer.cpp:293-330,396-410): tre `(lontano.index % 60/12/3)` sostituiti da resti incrementali con wrap; equivalenti per indice -1, ma al giunto 0->nSeg-1 il decremento e' corretto solo se nSeg e' multiplo del modulo. nSeg da tratti.json: lv_01 4540, lv_02 5200, lv_03 5240, lv_04 4840, lv_06 4840 non multipli (lv_05 5640 ok): piloni/pile/luci slittano di 20/8/2 segmenti in coda di giro, giunto attraversato ogni tappa (game.cpp:2693,3148). REVIEW NEGATIVA con rilievo di resa: correzione al dev e nuova review. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay. Comandi (11:52): `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; prova_gate smoke `wj2_w2_resti_modulo_3011_1152_smoke` lv_02_atomico exit 0 (GATE OK, 500 fr, medio 0.598 max 2.804 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline); prova_gate gara `wj2_w2_resti_modulo_3011_1152_gara` lv_01_neon exit 0 (4 gare baseline, replay IDENTICO); `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (131.39 s). gate_t1.sh non eseguito da me (dev exit 0 11:46). WJ1 `misura_pi` ancora negata (permission denied, nessun exit code); misure Pi 400 da Andrea. |
| Gate | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (build + tutte le prove, log in `UFFICIO/Officina/Test area/gate_t1.log`). Riportare solo se eseguito nel turno, con data, ora ed exit code. |
| Ultimo exit code dichiarato (agenti) | vedi le due righe sopra (prova_gate exit 0, ctest 27/27 il 13/11). |
| Performance | Mac: limite 8 ms/frame per livello (V9). Pi 400: limite 12 ms, non ancora misurato (blocco H sospeso). |
| Test | `sh UFFICIO/Officina/TOOL/run_tests.sh` = build + ctest (27 test). Eseguire ctest in serie: i test smoke scrivono nella stessa cartella. |

## Strumenti dell'Officina (`TOOL/`)

- `run_tests.sh` build Release + ctest; `gate_t1.sh` (anche `gate_t1.sh soak`) prove integrate; `check_sdl_init.sh` controllo del runner SDL; `build_libretro.sh` core libretro (V6); `prepara_build.sh` usato dagli altri script.
- Build in `UFFICIO/Officina/build/` (fuori da git); log e screenshot in `UFFICIO/Officina/Test area/` (fuori da git).
- Lo status lungo fino al 18/11 resta nella storia di git di questo file.
