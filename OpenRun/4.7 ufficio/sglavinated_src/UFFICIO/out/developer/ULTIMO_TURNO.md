# ULTIMO_TURNO developer (30/12/2026 14:42)
- Blocco/passo: V53 D1 (botta_piena) — caso "contatto piccolo in curva/scarto" (soglia penetrazione schermo).
- File cambiati: `motore_nuovo/src/game/urti_rivali.cpp` (modifica provata poi revertata) -> netto nessun cambio sorgente.
- Comando: `cmake --build UFFICIO/Officina/build --target misura_gara` -> exit 0.
- Comando: `./UFFICIO/Officina/build/misura_gara fianco 9-24 +botta_piena` -> exit 2 (82% colpi, 15% mancate, 27 travers; lato650 66%/18/28% mancate; curva 75%/16/20% mancate).
- Comando: `./UFFICIO/Officina/build/misura_gara corsa 4 +botta_piena` -> exit 2 (16/16 arrivi pulita/tasti/distratta; tempi 119/131/126/116, +4s vs baseline 115/127/122/113; 1 anomalia scatto di lato seme 2 SS f4349).
- Comando: `cmake --build UFFICIO/Officina/build --target misura_gara` (post-revert) -> exit 0.
- Esito: D1 NON chiuso (target >=88% colpi e <10 travers). Tentativo soglia 35%->20% scartato (nessun guadagno fianco, regressione tempi/anomalia corsa).
- Gate: gate_t1.sh non eseguito.
- Prossimo: D1 indagare caso concreto (dettaglio) per causa mancata/traversata su lato650 o curva.