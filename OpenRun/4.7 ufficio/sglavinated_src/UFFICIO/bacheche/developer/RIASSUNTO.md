# RIASSUNTO developer (max 12 righe)
- Data/ora: 29/12/2026 02:51 Turno 3. V51 U6 continua (schede chiavi spente) su cb410a8c, nessun nuovo commit src/dati.
- `git status --short -- motore_nuovo/src motore_nuovo/dati` exit 0 (pulito).
- U6 curva_pulita: `misura_pi .../v51_u6_curva_pulita/off 5` exit 0; `misura_pi .../on 5 "" curva_pulita` exit 0. p99 ms off/on: lv01 1.00/1.62 lv02 1.24/0.94 lv03 1.30/1.48 lv04 1.16/1.16 lv05 1.05/1.05 lv06 0.93/0.93 gara 1.14/1.23 (0% budget, picchi rumorosi). `prova_gate .../off_screen lv_01_neon screenshot` exit 0.
- Scheda curva_pulita: solo audio (suono curva tenuta al limite), nessuna diff pixel; costo render entro rumore. Artefatti in `UFFICIO/Officina/Test area/v51_u6_curva_pulita/`.
- U6 fatte: pausa_menu, carattere_rivali, curva_pulita. Restano: guida_leggibile, cielo_musica, menu_radio, fondi_lastricato, fondi_guado (jingle_radio escluso).
- U4a/U4b in repo chiavi spente, review junior POSITIVA, attesa prova Andrea. U5 fatto (lv_03 rotatorie/viale ok). D21/D22 al capo.
- U7 non dovuto (nessun nuovo commit src/dati dopo cb410a8c).
- Comandi negati questo turno (Permission denied): `UFFICIO/Officina/build/foto_chiavi "UFFICIO/Officina/Test area/v51_chiavi"` (x2), `./UFFICIO/Officina/build/prova_curva_pulita`.
- Nessuna modifica a codice/dati/config/GRAFICA. gate_t1.sh non eseguito questo turno.
