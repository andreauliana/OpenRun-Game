# RIASSUNTO developer (max 12 righe)
- Data/ora: 30/12/2026 14:42 Turno 3. V53 D1 aperto (botta_piena). D0: "Da correggere: nessuno" (controlli a vuoto 9).
- Codice: `motore_nuovo/src/game/urti_rivali.cpp` bottaPiena() invariato rispetto a prima del turno (tentativo soglia penetra schermo 35%->20% provato e revertato: nessun guadagno, corsa +4s + 1 anomalia).
- Misura 14:42 `fianco 9-24 +botta_piena` exit 2: tot 82% colpi, 0% appoggio, 15% mancate, 27 travers. Peggio: lato650 66%/18 trav 28% mancate; curva 75%/16 trav 20% mancate; vel50 79%/12; avanti700 70%/16.
- `corsa 4 +botta_piena` (con modifica, poi revertata) exit 2: 16/16 arrivi ma SS 119 SD 131 DS 126 DD 116 (+4s vs baseline 115/127/122/113), 1 anomalia scatto di lato (seme 2 SS pulita f4349 lv_02_atomico).
- Target D1 NON raggiunto: serve >=88% colpi e <10 travers. Gap reale: lato650/curva danno molti "mancate" (non arriva colpo) e molte "travers." (crossing non catturato/accettato).
- Prossimo D1 (un passo): indagare un caso concreto con dettaglio (es. lato650 dz700/dz1150 traversata o curva mancata) per capire se manca sovrapp, verso o finestra z; fissare UNA causa. Non cambiare costanti legacy.
- Vincoli: chiave botta_piena resta false nel repo; gate_t1.sh non eseguito; non toccare legacy/urti/tracciati/grafica/audio.
- D2-D3-E dopo D1 chiuso.
