# ULTIMO TURNO developer
- Blocco V49 | Passo V7 "Resa di tutto il V49" (18/12/2026 14:18)
- File cambiati: nessun sorgente/dato di gioco; `motore_nuovo/dati/config.json` acceso (6 chiavi V49) per la misura e ripristinato spento. Output generati in `UFFICIO/Officina/Test area/v49_resa/`.
- Comando: `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v49_resa/spenta" 5` -> exit 0
- Comando: `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v49_resa/accesa" 5` -> exit 0
- Comandi: 3 run singole lv_04 (2 accese, 1 spenta) -> exit 0
- p99 ms (spenta -> accesa): lv_01 0.93->0.98, lv_02 0.91->0.92, lv_03 0.94->0.96, lv_04 1.00->1.23, lv_05 0.95->0.96, lv_06 0.91->1.00, gara 1.05->1.00.
- lv_04 ripetuto: accesa 1.05/1.03 vs spenta 0.99 = +0.04-0.06 (la run 1.23 era jitter). Tutti gli scarti entro il tetto +0.10: nessuna chiave da alleggerire.
- Caricamenti sul Mac (log CARICAMENTO): max livello 6.5 ms, init 18.4 ms, gara 16.9 ms - nessuno sopra 1 s, nessuna lettura doppia da togliere.
- Gate non eseguito in questo turno.
