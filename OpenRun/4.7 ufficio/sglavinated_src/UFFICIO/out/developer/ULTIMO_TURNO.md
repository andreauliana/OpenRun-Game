# ULTIMO TURNO developer (max 15 righe)
- Data/ora: 24/12/2026 19:15 (Turno 1).
- Blocco/passo: V51 U7 (misura_pi sempre) dopo commit d1b7defe che tocca `motore_nuovo/dati/sprite_raw/scenari/lv_04_cromo/edificio_alto.sglraw`, `edificio_basso.sglraw`, `edificio_medio.sglraw` (HEAD 0b84d154, diff da a9888716).
- File cambiati (produzione): nessuna modifica a src/dati/config. Output generato: `out/misura_pi/misura.txt`, `out/misura_pi/frame_ms.csv` (run default 60s).
- Comando (exit code):
  - `./UFFICIO/Officina/build/misura_pi` -> exit 0
- Esito (p99 ms, 0.0%>budget, 60s): lv_01 2.26 lv_02 4.61 lv_03 2.49 lv_04 2.26 lv_05 4.84 lv_06 2.25 gara 2.48 (max frame singolo 15.31 gara). Tutti sotto budget 16.67ms.
- Confronto: vs run 60s 14:44 (1.67/3.95/1.74/1.64/4.20/1.64/gara 1.69) tutti +0.59..+0.79ms, anche livelli non toccati dai nuovi sprite lv_04 = rumore host/carico; nessun regresso imputabile al commit, nessuna riga PER_CLAUDE.
- gate_t1.sh: non eseguito.
- Prossimo: UJ2 su U4a/U4b (junior); D21 su chiavi spente (capo); U7 sempre.
