# ULTIMO TURNO — @developer-junior

- Turno: 1 (26/12/2026 07:50)
- Blocco/passo: V51 UJ2 U6 estensione — rilievo 3 (minore): `misura_pi` dedicata ON/OFF per `urti_leggibili`/`urti_a_schermo`. UJ1 gia' fatto oggi 07:24.
- File cambiati: `motore_nuovo/test/misura_pi.cpp` (+5/-1: 2 chiavi in kChiaviMisurabili/applicaChiave, help e commento); output `UFFICIO/Officina/Test area/v51_chiavi/{urti_leggibili,urti_leggibili_on,urti_a_schermo,urti_a_schermo_on}/misura.txt+frame_ms.csv`; `REVIEW_V51.md`, diario, RIASSUNTO, ULTIMO_TURNO, STATUS_OFFICINA (riga).
- Comandi: `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; `misura_pi <dir> 5 ""` OFF exit 0 (x2); `misura_pi <dir>_on 5 "" urti_leggibili` exit 0; idem `urti_a_schermo` exit 0.
- Verifica ON `urti_leggibili`: p99 lv_01 1.98 lv_02 1.87 lv_03 2.39 lv_04 2.07 lv_05 1.89 lv_06 1.69 gara 1.56 ms, 0.0%>budget su tutte.
- Verifica ON `urti_a_schermo`: p99 1.79/1.84/2.17/2.05/2.00/1.50/1.99 ms, 0.0%>budget.
- Verifica OFF baseline (stessa macchina, rumorosa): p99 1.27-2.55 ms, 1 spike 22.77 ms lv_01 (rumore); update mean 0.08-0.10 ON/OFF -> nessuna regressione, config.json repo non toccato.
- Esito: rilievo 3 coperto; U6 estensione+misura_pi sono modifiche del junior -> serve conferma indipendente @developer, non auto-approvata.
- Gate: `gate_t1.sh` non eseguito (solo build/run misura_pi).
- Residui: conferma @developer; D21/D22 @capo.
