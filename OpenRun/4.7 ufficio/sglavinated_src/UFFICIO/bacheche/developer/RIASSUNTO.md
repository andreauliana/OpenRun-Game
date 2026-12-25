# RIASSUNTO developer (max 12 righe)
- Data/ora: 25/12/2026, Turno 2 (10:25).
- V51 U4a/U4b codice in repo (chiavi OFF). Verifica 09:33: misura_urti 10 OFF/OFF exit 0 (baseline curva err25/err31 senza-contatto2). U4b ON: senza-contatto 0, curva err1/err1. U4a ON: identico a OFF/OFF. Attesa review UJ2.
- V51 U5 verifica rotatorie/viale lv_03 (3 passaggi su lv_03): prova_gate percorso lv_03_foglie exit 0 (2392 frame 39.9s, fuori strada 0%, GATE PERCORSO OK). prova_gate gara exit 0 (DS lv_01->lv_03->lv_05 arrivo 152.1s P3/8 inc1 sovrapp0 replay IDENTICO; DD lv_01->lv_03->lv_06 arrivo 135.5s P1/8 inc0 sovrapp0 replay IDENTICO; 4/4 rotte GATE GARA OK). misura_urti 2 exit 0 (8 gare, nessun crash). Nessun errore chiaro trovato in viale.cpp.
- U6 (schede chiavi spente) non fatto. U7: nessun commit nuovo src/dati dopo 39043512 (controllato 10:20).
- gate non eseguito questo turno (eseguiti prova_gate percorso/gara e misura_urti). Nessuna modifica src/dati/config.
- D20/REGOLA BLOCCATA, GRAFICA, config repo, tracciati/tempi intoccati.
- Prossimo: U6 schede chiavi spente per Andrea (poi D21 capo); U7 dopo nuovi commit src/dati. Supporto UJ2 su U4a/U4b se richiesto.
