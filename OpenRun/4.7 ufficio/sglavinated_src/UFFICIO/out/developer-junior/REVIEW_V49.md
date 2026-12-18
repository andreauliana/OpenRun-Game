# REVIEW V49 — @developer-junior (aggiornata 18/12/2026 13:58)

## J1 (ctest completo)
- 18/12 09:10: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 — ctest -j1 30/30 PASSED (161.82 s). Non rieseguito oggi.

## J2 (review passi dev)

### V1 `pausa_menu` (worktree) — NEGATIVA (non committato)
- 18/12 11:34: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `prova_gate .../review_v1_jr_pausa lv_01_neon pausa` exit 0 ("menu raggiunto in 14 frame su 120", GATE PAUSA OK). Fix ok ma non committato.

### V2 `carattere_rivali` (1674d3f..1fd1565) — PARZIALE POSITIVA codice, NEGATIVA su Fine V2
- 18/12 11:15: fix committati ok (Carogna lato, nuvoletta rilassato, cap passo, `percorsoDati`, config false). Manca: numeri 3 gare/profilo in `UFFICIO/out/developer/ULTIMO_TURNO.md`.

### V3
- 18/12 13:07: nessuna consegna rilevata -> review non applicabile.

### V4 `curva_pulita` (worktree) — NEGATIVA (non committato/misurato)
- 18/12 11:57: build+`prova_gate .../review_v4_jr_gara lv_01_neon gara` exit 0 (SS/SD/DS/DD IDENTICO, GATE GARA OK, chiave spenta). Mancano: commit, prova trigger suono, `misura_pi` prima/dopo.

### V5 `guida_leggibile` (worktree) — NEGATIVA (non committato/misurato)
- 18/12 12:35: build+gara+curve exit 0 (IDENTICO chiave spenta); `misura_pi` chiave spenta exit 0 p99 1.24/1.27/1.39/1.35/1.30/1.35/1.42(gara) ms. Mancano: commit, misura chiave ACCESA+prima/dopo, numeri per pista, prova comportamento.

### V6 `cielo_musica` (worktree) — NEGATIVA (non committato/misurato completo)
- 18/12 13:07: build+`prova_gate .../review_v6_jr_cielo lv_01_neon cielo` exit 0 (musica attiva, 324 px sopra orizzonte, 0 sotto, simulazione IDENTICA); gara exit 0 IDENTICO; `misura_pi` chiave spenta exit 0 p99 0.90/0.90/0.93/1.13/0.93/0.91/1.00(gara) ms. Mancano: commit, misura chiave ACCESA+prima/dopo.

### V7, V8
- 18/12 13:07: nessuna consegna dev committata rilevata -> review non applicabile.

### V9 `scenografia` (worktree non committato, chiave `scenografia`) — NEGATIVA (non consegnato/misurato completo)
- 18/12 13:58: nuovi `game/scenografia.cpp/.h` + wiring gated (config default false, letto solo con chiave; assente/no-op). `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0. `prova_gate "UFFICIO/Officina/Test area/review_v9_jr_scenografia" lv_01_neon scenografia` exit 0 (2 voci lette, 4 oggetti disposti, |x| minimo 2095 > 900, simulazione IDENTICA, GATE SCENOGRAFIA OK). Mancano: commit; `gara`/`misura_pi` prima/dopo chiave spenta+accesa; screenshot prima/dopo punti (V8/G5); nessun dato reale `livello.json` ancora (G5).

## J3 (core_pari)
- 18/12 11:15: `cmake --build ... --target prova_core_pari` exit 0; `ctest -R core_pari -V` exit 0 PASSED 6.07 s (gara/lv_01_neon/lv_02_atomico IDENTICI, 0 diff, 2058000 campioni, 1400 frame, 3/3).

## J4 (piattaforme dal Mac)
- 18/12 09:35: build libretro exit 0 (`sglavinated_libretro.dylib` 889416 byte). Browser e Pi: provati da GitHub.

## Limiti / gate
- gate_t1.sh non eseguito questo turno. J1 gia' fatto 09:10. Worktree uncommitted (dev/grafico/capo) non modificato da me.
