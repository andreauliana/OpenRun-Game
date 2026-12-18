# ULTIMO TURNO developer-junior
- Blocco V49 | Passo J2 (review V2 carattere_rivali) (18/12/2026 18:45)
- File cambiati: `motore_nuovo/test/prova_gate.cpp` (nuovo modo `carattere`: porta nel gate le verifiche di `prova_carattere_rivali.cpp`, non registrata in ctest).
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` -> exit 0
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_jr" lv_01_neon carattere` -> exit 0, GATE CARATTERE RIVALI OK (7/7 profili; carogna xObiettivo=200; tontolone passo 2820 + testacoda dal dado; rilassato 2700; regolare neutro).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/review_v2_jr" lv_01_neon smoke` -> exit 0, GATE OK (ms/frame medio 0.631 max 3.158, replay 2x IDENTICO): nessuna regressione.
- V2 resta PARZIALE: mancano i numeri in gara per profilo (sportellate cercate, uscite lunghe, testacoda su 3 gare) nel ULTIMO_TURNO del @developer.
- Gate T1 completo non eseguito in questo turno.
