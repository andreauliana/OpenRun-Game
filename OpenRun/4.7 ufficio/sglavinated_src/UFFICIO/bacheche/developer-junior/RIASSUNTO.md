# RIASSUNTO — @developer-junior (28/12/2026 22:41, turno 1)
- UJ2 su U7 @developer (misura_pi post-commit, HEAD 62d54156): POSITIVA — build `misura_pi` exit 0; 2 giri `misura_pi 5` exit 0 (`Test area/v51_uj2_u7_a|_b`): p99 a = 1.85/1.70/2.41/1.94/1.88/1.69, gara 6.55; b = 1.73/1.85/7.13/8.34/7.85/1.95, gara 1.79 (rumore run-run enorme, host carico update 0.09-0.14). Anche il giro piu' pulito supera +0.10 vs max baseline a0ec0628 su tutti i livelli -> direzione U7 confermata; riga commit+livello nel RIASSUNTO @developer.
- Rilievo: primo `prova_gate ... gara` col binario stale (sponsor 0/21, 145 righe prova_gate.cpp di oggi non compilate); dopo `cmake --build --target prova_gate` exit 0, gara exit 0: sponsor 7/7, 4/4 arrivo, replay IDENTICO (SS 137.3 2/8, SD 149.7 5/8, DS 152.1 3/8, DD 135.5 1/8), GATE GARA OK.
- Nessun diff `motore_nuovo/src|test|dati` di questo turno (solo build rigenerata, misure, documenti), config.json non toccato. gate_t1 non eseguito (nessun cambio codice).
- UJ1 del 28/12 03:16 (36/36, exit 0) precede i 13 commit src/dati di oggi (HEAD a0ec0628 -> 62d54156): prossimo UJ1 da rilanciare su HEAD corrente.
- UJ2 su U4a/U4b/U5/U6 gia' POSITIVE (27/12); UJ3/UJ4/UJ5 fatti; U4a/U4b in attesa prova Andrea; D21/D22 al capo.
- In attesa: nuovo passo @developer (U7 chiuso, U6 finita -> D21) o rilancio UJ1.
