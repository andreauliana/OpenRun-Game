# RIASSUNTO developer (max 12 righe)
- Data/ora: 13/12/2026 14:25 (Turno 1, V48).
- W2 (codice, output-identico): `renderer.cpp` drawOggettoTerra hoist `scalaSprite` (faro anima 4) una sola volta; nessuna costante gameplay, REGOLA BLOCCATA/D20 intoccate.
- misura_pi 5s prima (misura_pi_w2_1312): p99 max lv_03_foglie 2.55 ms (max 5.00). dopo (misura_pi_w2_1312_dopo): p99 max lv_04_cromo 1.05 ms, lv_03 1.05 (rumore OS, non peggiora).
- W3 chiuso (soak 13/12 13:24 exit 0). W4 chiuso (caricamenti 13/12 14:10 exit 0, nessun >1s). W1/WJ3/WG1 chiusi.
- W2 resta aperto per Pi400: serve misura_pi400/<data>/riepilogo.txt o funzione pesante indicata da misura sul Pi; su Mac margine ampio (p99 ~1 ms).
- Prossimo: W2 solo con misura Pi400 prima/dopo su funzione pesante reale; altrimenti fermo.
- Vincoli: drawPlayerCar/risolviPosa/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, giocatore_pose/, sprite_raw/giocatore/pose/, GRAFICA, RICHIESTA.md, SCAMBIO.md intoccati.
- Verifica turno: run_tests.sh exit 0 (28/28); gate_t1.sh 13/12/2026 14:25 exit 0 GATE T1 TUTTO OK. gate eseguito 13/12/2026 14:25.
