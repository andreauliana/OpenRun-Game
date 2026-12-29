# RIASSUNTO developer (max 12 righe)
- Data/ora: 29/12/2026 00:20 Turno 2. Blocco V51 U6 chiusura schede chiavi.
- Gara off (chiavi spente, HEAD 5a520d0 src/dati) confermata IDENTICA: `prova_gate "UFFICIO/Officina/Test area/v51_u6_gara_off_check" lv_01_neon gara` exit 0 (4 percorsi replay IDENTICO).
- Foto on/off + identico_spento SI per tutte le chiavi in `UFFICIO/Officina/Test area/v51_chiavi/` (riepilogo.txt: 10 chiavi). jingle_radio esclusa (Andrea 18/12: no). curva_pulita solo audio (no foto pixel).
- Misure ON (turni 23:47-00:01, misura_pi 5s, stessa macchina): pausa_menu p99 gara 1.19 (spike host lv_01 10.66 0%); carattere_rivali 1.23; curva_pulita 1.04; guida_leggibile 1.31; cielo_musica 11.80 spike host; menu_radio 1.44; fondi_lastricato 1.28; fondi_guado 7.11 spike host; urti_leggibili 8.57 spike host; urti_a_schermo 1.81. Nessun costo sistematico vs off.
- U6 deliverable: riga per chiave in `UFFICIO/out/developer/ULTIMO_TURNO.md`. foto_chiavi non rieseguito (permesso shell negato, comando annotato in diario).
- U7 fatto 00:12 (5s, default spente) exit 0; nessun commit src/dati nuovo -> non rifare.
- U4a/U4b in repo chiavi spente, review junior POSITIVA, attesa prova Andrea. U5 fatto 23:42. D21/D22 al capo.
- gate_t1.sh non eseguito. GRAFICA, sponsor, tracciati, auto giocatore, config.json repo intoccati. Nessuna modifica codice/dati.
- Next: attesa prova Andrea su U4a/U4b (poi D21 dopo U6). U7 solo dopo nuovo commit src/dati.