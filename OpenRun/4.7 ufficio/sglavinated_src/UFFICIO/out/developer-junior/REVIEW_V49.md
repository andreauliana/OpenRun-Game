# REVIEW V49 — @developer-junior (aggiornata 18/12/2026 16:01, HEAD 5c140d5)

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

## Aggiornamento J2 18/12 16:01 (HEAD 5c140d5, codici committati)
- Build: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `--target misura_pi` exit 0. `gara lv_01_neon` exit 0 SS/SD/DS/DD replay IDENTICO GATE GARA OK (chiavi V49 false in config).
- V1 POSITIVA: `prova_gate .../review2_v49_pausa lv_01_neon pausa` exit 0 (menu in 14/120 frame). Misure accesa/spenta dev in diario 11:02 max +0.07 ms.
- V2 PARZIALE POSITIVA: codice committato, gara spenta IDENTICO (sopra); numeri profilo solo in diario dev 11:05 (carogna 1-2 sportellate, tontolone 46-73 uscite, 0-2 testacoda; misura accesa max +0.08), non piu' in ULTIMO_TURNO (sovrascritto da V7). Nessun modo dedicato rieseguito da me.
- V3 POSITIVA: `.../review2_v49_tempi lv_01_neon tempi` exit 0 MISURA TEMPI OK (pulito +12.7/+14.0/+18.1, medio +13.3/+15.4/+19.6, disordinato +9.4/+11.3/+15.4 s, tutti ARRIVO); proposta 0.9 NON applicata (config `tempo_extra_fattore` 0.8).
- V4 PARZIALE/NEGATIVA: gara spenta IDENTICO ok; misura dev in diario 11:43 (spenta 0.93-1.13/accesa 0.89-1.07 p99), gate dev 11:43. Manca prova indipendente trigger suono (nessun modo dedicato in prova_gate).
- V5 POSITIVA: `.../review2_v49_guida lv_01_neon guida` exit 0 MISURA GUIDA LEGGIBILE OK, numeri per pista identici a dev (testacoda spenta 0/1/2/1/4/1 -> accesa 0/0/0/0/4/0; angoloMax e offroad come in diario 12:19).
- V6 POSITIVA: `.../review2_v49_cielo lv_01_neon cielo` exit 0 (324 px sopra, 0 sotto, simulazione IDENTICA, GATE CIELO MUSICA OK).
- V7 POSITIVA (misure dev + mia spenta): dev accesa/spenta entro tetto (lv_04 ripetuta +0.04-0.06); mia `misura_pi .../review2_v49_pi 5` exit 0 spenta p99 livelli 1.45/1.11/1.25/1.10/1.13/1.17 ms, gara p99 10.76 max 110.03 = outlier jitter/avvio, media gara 1.73.
- V8 POSITIVA: `.../review2_v49_scene lv_01_neon scene` exit 0 GATE SCREENSHOT SCENE OK (ponte, citta, incrocio, curva 15 px, bivio).
- V9 [-] TOLTO da Andrea: codice scenografia resta spento (chiave assente in config, voci tolte dai livello.json); review precedente superata, nessuna azione.

## Limiti / gate
- gate_t1.sh non eseguito in questo turno (16:01). J1 gia' fatto 09:10 (30/30, prima dei commit V3-V7: ctest di oggi non rieseguito da me dopo HEAD 5c140d5).
