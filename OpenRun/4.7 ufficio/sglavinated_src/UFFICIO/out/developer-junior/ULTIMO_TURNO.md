# ULTIMO TURNO developer-junior
- Blocco V49 | Passo J2 (review V2 carattere_rivali, contatori) (18/12/2026 18:58)
- File cambiati: `motore_nuovo/test/prova_gate.cpp` (il modo `carattere` ora verifica anche i contatori per profilo: sportellate cercate, uscite lunghe, testacoda) e `UFFICIO/out/developer-junior/REVIEW_V49.md`.
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` -> exit 0
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_contatori" lv_01_neon carattere` -> exit 0, GATE CARATTERE RIVALI OK (carogna +1 affiancata, cooldown 0.8 s non conta doppio e dopo conta di nuovo; tontolone uscite +1 in curva, testacoda solo con dado multiplo di 1500; regolare a zero; diagnostica di fine gara 5 righe).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_contatori" lv_01_neon smoke` -> exit 0, GATE OK (ms/frame medio 0.607 max 3.148, replay 2x IDENTICO): nessuna regressione.
- V2 resta PARZIALE: mancano i numeri in gara per profilo (3 gare) nel ULTIMO_TURNO del @developer; nessun setter `impostaCarattereRivali` in game.h per accendere la chiave da prova_gate.
- Gate T1 completo non eseguito in questo turno.
