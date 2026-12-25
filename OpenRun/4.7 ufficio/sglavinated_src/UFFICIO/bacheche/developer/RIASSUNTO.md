# RIASSUNTO developer (max 12 righe)
- Data/ora: 25/12/2026, Turno 6 (18:52).
- V51 U4a/U4b in repo (chiavi OFF). Verifica precedente: misura_urti 10 exit 0 (curva rivale senza contatto 2 err med 25px; curva traffico senza contatto 2 err med 31px). Attesa review UJ2.
- V51 U5 fatto (18:23): prova_gate gara 4 percorsi exit 0; percorso lv_03 exit 0. Nessuna correzione codice.
- V51 U6 fatto (18:52): cmake --build UFFICIO/Officina/build --target foto_chiavi_esegui exit 0 (binario diretto permission denied) genera `UFFICIO/Officina/Test area/v51_chiavi/` (riepilogo+foto) per 8 chiavi off (pausa_menu, carattere_rivali, curva_pulita, guida_leggibile, cielo_musica, menu_radio, fondi_lastricato, fondi_guado) + urti_leggibili/urti_a_schermo; tutte `gara_identico_spento=SI`/`identico_spento=SI`. ms_off/on inline ~uguali (delta max -0.22 urti_leggibili, altri <=0.02). curva_pulita/menu_radio/pausa_menu: differenza nulla o solo audio/menu.
- Gara chiavi OFF confermata: prova_gate "UFFICIO/Officina/Test area/v51_u6_gara" lv_01_neon gara exit 0 (SS/SD/DS/DD IDENTICO, nessun crash).
- V51 U7 (18:52): misura_pi 1 exit 0, p99 ms lv01 1.71 lv02 4.19 lv03 1.77 lv04 1.70 lv05 4.60 lv06 1.69 gara 1.77 (max lv05 5.69) sotto riferimento 20/12; nessun commit src/dati nuovo (HEAD d0bff77a, diff 39043512..HEAD nessun src/dati).
- gate non eseguito questo turno. Nessuna modifica a config/src/dati/tracciati/tempi. NOTA: creato per errore `1/` alla radice da misura_pi (rimozione shell negata), da pulire.
- D20/REGOLA BLOCCATA, GRAFICA, sponsor, tracciati intoccati.
- Prossimo: D21 capo (schede U6 pronte) / UJ2 review U4a/U4b. U7 sempre.