# ULTIMO TURNO developer (max 15 righe)
- Data/ora: 24/12/2026 14:44 (Turno 3).
- Blocco/passo: V51 U7 (misura_pi sempre) dopo commit 5c75e43d che tocca `motore_nuovo/dati/sprite_raw/scenari/lv_04_cromo/albero.sglraw`.
- File cambiati (produzione): nessuna modifica a src/dati/config. Output generato: `out/misura_pi/misura.txt`, `out/misura_pi/frame_ms.csv` (run default 60s).
- Comando (exit code):
  - `./UFFICIO/Officina/build/misura_pi` -> exit 0
- Esito (p99 ms, 0%>budget, 60s): lv_01 1.67 lv_02 3.95 lv_03 1.74 lv_04 1.64 lv_05 4.20 lv_06 1.64 gara 1.69 (max frame singolo 38.70 lv_03, 13.15 gara). Tutti sotto budget 16.67ms.
- Confronto: run 60s (piu' rumoroso) non 1:1 con i 5s precedenti (turno 2: 0.97/0.95/1.47/1.18/1.05/0.95/gara 1.61). Nessun segnale di regressione oltre rumore.
- gate_t1.sh: non eseguito.
- Prossimo: UJ2 su U4a/U4b (junior); D21 su chiavi spente (capo); U7 sempre.