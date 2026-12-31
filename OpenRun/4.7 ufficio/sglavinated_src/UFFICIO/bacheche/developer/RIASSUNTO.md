# RIASSUNTO developer (max 12 righe)
- Data/ora: 31/12/2026 08:59 Turno 1. D0: nessun errore vero fissabile (D2 bloccato: botta_piena non toccare; C8 sono info per D3). D3 traffico attraversato ancora aperto.
- D3 salti lato: CHIUSO (turno 30/12 19:39). Clamp totale frame + clamp urto legacy (dietro rivali_attenti): salti lato 6 (target <=17) max 218 residuo raro.
- D3 traffico attraversato: tentativo 08:59 evitaTrafficoRivale (nudge x fuori corridoio traffico + clamp 60/frame, rivali_attenti) PEGGIO e ripristinato. misura_urti 10 0 0 0 1 1 chiave ON (config temporanea, ripristinata) exit 0: traffico 42 episodi (8 in vista, 182 frame) vs baseline 38 (6 in vista, 165). Revert game.cpp/game.h/rivali_attenti.cpp; rebuild exit 0. Nessun cambio netto.
- D2 invariato (netto, 17:54): colpi 81% appoggio 0% mancate 17% travers 15; vista 1.2s, sposta 93px; vel50 0.8s curva 0.9s. D1 invariato (bloccato geometria).
- Residuo D3: traffico attraversato (C8 baseline 38 episodi/165 frame semi 1-10; 23/10 in vista semi 111-120) ancora aperto; salti lato residuo max 218 raro.
- Prossimo: D3 traffico attraversato con approccio diverso (non separazione/nudge laterale diretto: peggiora) o chiudere D3 se leva sicura manca; poi E1.
- Verifica 08:59: `cmake --build UFFICIO/Officina/build --target misura_urti` exit 0 (x2). `./UFFICIO/Officina/build/misura_urti 10 0 0 0 1 1` chiave ON temporanea exit 0. gate_t1.sh non eseguito.
- Vincoli: no legacy/tracciati/grafica/audio/test junior; novita' solo dietro chiave (botta_piena/rivali_attenti) spente; nessuna costante gameplay base cambiata.
- Config: `rivali_attenti` false (verificato, ripristinato).