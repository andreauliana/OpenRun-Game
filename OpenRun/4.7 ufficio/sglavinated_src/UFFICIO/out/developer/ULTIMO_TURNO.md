# ULTIMO_TURNO (developer)
- Data/ora: 30/12/2026 12:31
- Blocco/passo: V53 D1 passo 2 (botta_piena, caso lato 650 / attraversamento veloce).
- File cambiati: `motore_nuovo/src/game/urti_rivali.cpp` (bottaPiena(): aggiunto crossing world-space su dxUrto, segno opposto con |dxwPrec| < 2.5*larghezzaUrto(), colpo solo se versoPrec; mantiene soglia 35% sovrapposizione del passo 1). Non committato. `config.json` resta con `botta_piena: false`.
- Build: `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0.
- Misura (gate D1): `./UFFICIO/Officina/build/misura_gara fianco 9-24 +botta_piena` exit 2. Tot 82% colpi, 0% appoggio, 16% mancate, 18 travers. (invariato). Critici: lato650 68% colpi/12 travers/28% mancate; in curva 70%/10; vel50 80%/11. OK: lato330 94%, dritto 88%, vel75 88%.
- Regressione corsa: `./UFFICIO/Officina/build/misura_gara corsa 4 +botta_piena` exit 0, anomalie nessuna, 16/16 arrivi pulita/tasti/distratta (SS 115s SD 127 DS 122 DD 113, resti >=10s).
- gate_t1.sh: non eseguito.
- Esito: passo fatto ma target D1 non raggiunto (>=88% colpi e <10 travers.). Crossing aggiunto non ha mosso i numeri; probabile causa residua lato650 = mancate (gap non chiuso) più che travers.
- Prossimo: D1 caso curva 70% ("spinta porta via") oppure lato650 mancate; poi verificare fine D1.