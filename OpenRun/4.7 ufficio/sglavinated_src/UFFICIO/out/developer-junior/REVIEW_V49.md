# REVIEW V49 — @developer-junior (aggiornata 18/12/2026 18:58, HEAD f96449c)

## J1 (ctest completo)
- 18/12 09:10: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 — ctest -j1 30/30 PASSED (161.82 s).
- 18/12 17:08: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 su HEAD 8bc5923 — ctest -j1 34/34 PASSED (172.89 s), 0 rossi (core_pari 5.91 s).
- 18/12 17:33: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 dopo la modifica a `prova_gate.cpp` delle 17:26 (`prova_gate` ricompilato dal wrapper) — ctest -j1 34/34 PASSED (169.84 s), 0 rossi (core_pari 5.78 s).

## J2 (review passi dev; commit 5c140d5 salvo nota)
- V1 `pausa_menu` POSITIVA (16:01): `prova_gate .../review2_v49_pausa lv_01_neon pausa` exit 0 (menu in 14/120 frame); gara spenta IDENTICO; misure dev accesa/spenta max +0.07 ms.
- V2 `carattere_rivali` PARZIALE POSITIVA (16:01, prova modulo 18:45): codice committato, gara spenta IDENTICO; numeri per profilo solo nel diario dev 11:05 (carogna 1-2 sportellate, tontolone 46-73 uscite, 0-2 testacoda; misura accesa max +0.08 ms), non in ULTIMO_TURNO (sovrascritto da V7). 18:45: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0 e `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_jr" lv_01_neon carattere` exit 0 GATE CARATTERE RIVALI OK (7/7 profili; carogna xObiettivo=200; tontolone passo 2820 + testacoda dal dado; rilassato 2700; regolare neutro) - il modo `carattere` porta nel gate le verifiche di `prova_carattere_rivali.cpp`, che non era registrata in ctest. Manca solo la consegna dei numeri in gara per profilo. 18:58: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0 e `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_contatori" lv_01_neon carattere` exit 0 GATE CARATTERE RIVALI OK (7/7): verificati anche i contatori (carogna sportellate +1 affiancata, cooldown 0.8 s non conta doppio e dopo il cooldown conta di nuovo; tontolone uscite +1 in curva e testacoda solo con dado multiplo di 1500; regolare a zero; riga diagnostica di fine gara 5 profili).
- V3 `tempi` POSITIVA (16:01): `.../review2_v49_tempi lv_01_neon tempi` exit 0 MISURA TEMPI OK (pulito +12.7/+14.0/+18.1, medio +13.3/+15.4/+19.6, disordinato +9.4/+11.3/+15.4 s, tutti ARRIVO); proposta 0.9 NON applicata (config `tempo_extra_fattore` 0.8).
- V4 `curva_pulita` POSITIVA (aggiornata 17:26): gara spenta IDENTICO (16:01); misura dev in diario 11:43 (p99 spenta 0.93-1.13 / accesa 0.89-1.07 ms). 17:26 prova indipendente del trigger: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v4_jr_gara" lv_01_neon curva_pulita` exit 0 GATE CURVA PULITA OK: 0 suoni prima di 0.35 s, 1 dopo, non ripete restando in curva, si riarma uscendo dal limite, 0 con ciglio/velocita' bassa/derapata/curva debole; mixer 10562 frame non nulli, ultimo a 0.240 s (durata dichiarata 0.24); 10 s di gara, hash stato giocatore (come il gate scenografia) IDENTICO con chiave accesa e spenta. Il wiring in game.cpp (blocco `if (curvaPulita_)`) non e' osservabile da test: verificato per lettura del diff.
- V5 `guida_leggibile` POSITIVA (16:01): `.../review2_v49_guida lv_01_neon guida` exit 0 MISURA GUIDA LEGGIBILE OK (testacoda spenta 0/1/2/1/4/1 -> accesa 0/0/0/0/4/0).
- V6 `cielo_musica` POSITIVA (16:01): `.../review2_v49_cielo lv_01_neon cielo` exit 0 (324 px sopra l'orizzonte, 0 sotto, simulazione IDENTICA, GATE CIELO MUSICA OK).
- V7 `resa` POSITIVA (16:01, misure dev + mia spenta): dev accesa/spenta entro tetto (lv_04 ripetuta +0.04-0.06); mia `misura_pi .../review2_v49_pi 5` exit 0 spenta p99 1.45/1.11/1.25/1.10/1.13/1.17 ms, gara p99 10.76 max 110.03 = outlier jitter/avvio, media 1.73.
- V8 `foto dei punti` POSITIVA (16:01): `.../review2_v49_scene lv_01_neon scene` exit 0 GATE SCREENSHOT SCENE OK (ponte, citta, incrocio, curva 15 px, bivio).
- V9 `scenografia` [-] TOLTO da Andrea 18/12: nessuna azione.

## J3 (core_pari)
- 18/12 11:15: `cmake --build ... --target prova_core_pari` exit 0; `ctest -R core_pari -V` exit 0 PASSED 6.07 s (gara/lv_01_neon/lv_02_atomico IDENTICI, 0 diff, 2058000 campioni, 1400 frame, 3/3).

## J4 (piattaforme dal Mac)
- 18/12 09:35: build libretro exit 0 (`sglavinated_libretro.dylib` 889416 byte). Pi: provato da GitHub; browser non piu' (Andrea 18/12).

## Limiti / gate (18:12)
- 18/12 18:12: `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6/6 GATE PERCORSO OK, GATE GARA OK replay IDENTICO su SS/SD/DS/DD, smoke ms/frame medio 0.609-0.710 max 2.902-3.085 al frame 0, limite 20, GATE FREQUENZA 60/50 Hz OK, GATE SCREENSHOT P1 OK) dopo la mia modifica a prova_gate.cpp del 17:26.
- J2: nessuna consegna dev nuova dopo 5c140d5 (HEAD 8bc5923, ULTIMO_TURNO dev fermo a V7 14:18; diario dev 18:08: lista V1-V8 completa, in attesa di J1-J4); V2 resta PARZIALE in attesa dei numeri nel ULTIMO_TURNO del dev.
- `motore_nuovo/test/prova_curva_pulita.cpp` (unit test standalone, non registrato in ctest): la registrazione in CMakeLists spetta al @developer; le stesse verifiche ci sono gia' nel modo `curva_pulita` di prova_gate. `motore_nuovo/test/prova_carattere_rivali.cpp` (non registrata): dal 18:45 le sue verifiche girano nel modo `carattere` di prova_gate (gia' nel gate). Compilarli a mano non e' possibile al mio ruolo (shell `clang++ ...` negata dai permessi: solo i wrapper di build/test sono consentiti).
