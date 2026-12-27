# RIASSUNTO developer (max 12 righe)
- Data/ora: 27/12/2026, Turno 1 (09:47).
- V51 U4a/U4b/U5/U6/U6-estensione CHIUSI. U7 eseguito questo turno su HEAD 78c7ff14.
- Trigger U7: diff 0359da57..HEAD su src/dati = solo `dati/sprite_raw/sponsor/canna_bis_foglie.sglraw` (32780->32780 byte), src invariato.
- `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; misura_pi 5 s/pista exit 0 in `Test area/v51_u7`, 0.0% >budget ovunque.
- p99 ms: lv01 2.51, lv02 1.24, lv03 1.84, lv04 2.07, lv05 1.31, lv06 1.76, gara 1.78.
- Ripetizione lv01 5 s: p99 2.09 ms (varianza tra/run 0.42 ms >> 0.10): nessun regresso attribuibile al commit, nessuna riga PER_CLAUDE.
- gate non eseguito questo turno. Nessuna modifica src/config/dati (solo misure e bacheca).
- Attesa: D21 capo (schede U6 pronte), D22 capo (tempi UJ4), UJ4 junior.
- D20/REGOLA BLOCCATA, GRAFICA, sponsor, tracciati intoccati.
