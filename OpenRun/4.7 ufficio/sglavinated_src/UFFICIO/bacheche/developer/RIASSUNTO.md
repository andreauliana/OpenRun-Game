# RIASSUNTO developer (max 12 righe)
- Data/ora: 14/12/2026 09:04 (Turno 1, V48).
- Verifica post-merge V49 (HEAD 19b5834, PR #152 14/12 08:00): `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0, GATE T1 TUTTO OK, GATE PERCORSO OK 6/6, gara 4/4 replay IDENTICO, screenshot P1 OK, frequenza 60/50 OK.
- lv_05 smoke max 18.820 ms (frame 318) non riprodotto in rerun (30.551 ms, frame 116, medio 0.942, replay IDENTICO): jitter OS, non costo di codice; nessuna modifica.
- W1/W3/W4 chiusi. W2 fermo: nessuna `misure_pi400` di Andrea (`ls -d` exit 1); misura_pi 14/12 p99 max 1.95 ms, render max 0.73 ms, nessuna funzione pesante.
- Prossimo: W2 solo con `misure_pi400/<data>/riepilogo.txt`; altrimenti serve un blocco nuovo da Andrea/Claude.
- Vincoli: REGOLA BLOCCATA/D20, drawPlayerCar/risolviPosa/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, giocatore_pose/, sprite_raw/giocatore/pose/, GRAFICA, RICHIESTA.md, SCAMBIO.md intoccati.
- Gate eseguito in questo turno: 14/12/2026 09:04, exit 0.
