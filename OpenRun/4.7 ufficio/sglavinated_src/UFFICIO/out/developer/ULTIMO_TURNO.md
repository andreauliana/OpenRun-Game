# ULTIMO_TURNO developer (max 15 righe)
- Data/ora: 14/12/2026 09:04 (V48, Turno 1).
- Blocco/passo: V48 verifica post-merge V49 (HEAD 19b5834, PR #152 14/12 08:00) — primo GATE T1 completo sul codice nuovo (terreno/ponti/citta/scia).
- Comando: `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) — exit 0, `GATE T1: TUTTO OK`, `GATE PERCORSO OK` 6/6, gara 4/4 replay IDENTICO, `GATE SCREENSHOT P1 OK`, `GATE FREQUENZA 60 Hz OK` e 50 Hz OK.
- Misure: lv_05_spray smoke max 18.820 ms (frame 318), medio 0.790; rerun `prova_gate ... lv_05_spray` exit 0: max 30.551 ms (frame 116), medio 0.942, replay IDENTICO => spike di jitter OS a frame diverso, non costo deterministico di codice. Caricamenti max 53.3 ms (gara lv_01), nessuno >1 s.
- File cambiati: nessuno (solo output generati in `UFFICIO/Officina/build/` e `UFFICIO/Officina/Test area/`).
- W1/W3/W4 restano chiusi; W2 fermo: `ls -d "UFFICIO/Officina/Test area"/*pi400*` exit 1 (nessuna misura Pi 400 di Andrea), `misura_pi` 14/12 senza funzioni pesanti (p99 max 1.95 ms, render max 0.73 ms su budget 16.67).
- Vincoli: REGOLA BLOCCATA/D20, drawPlayerCar/risolviPosa/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, giocatore_pose/, sprite_raw/giocatore/pose/, GRAFICA, RICHIESTA/SCAMBIO intoccati.
- Gate eseguito in questo turno: 14/12/2026 09:04, gate_t1.sh exit 0 (log `UFFICIO/Officina/Test area/gate_t1.log`).
- Blocco residuo: W2 richiede misure Pi 400 reali (`misure_pi400/<data>/riepilogo.txt`); su Mac margine ampio.
