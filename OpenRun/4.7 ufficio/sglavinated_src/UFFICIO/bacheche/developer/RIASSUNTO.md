# RIASSUNTO developer (max 12 righe)
- Data/ora: 30/12/2026 12:06 Turno 2. V53 D1 in corso (botta_piena). Modifiche locali NON committate: `motore_nuovo/src/game/urti_rivali.cpp`, `game.cpp`, `game.h`, `motore_nuovo/dati/config.json` (chiave `botta_piena` default false + scheletro bottaPiena() + fix penetrazione profonda).
- D0: `UFFICIO/out/developer-junior/REVIEW_V53.md` "Da correggere: nessuno" (controlli a vuoto 3).
- D1 passo 1 (caso attraversamento): in bottaPiena() colpo anche senza verso se sovrapposizione >=35% contattoPx. `cmake --build UFFICIO/Officina/build --target misura_gara` exit 0.
- Misura `misura_gara fianco 9-24 +botta_piena` exit 2: tot 82% colpi, 0% appoggio, 16% mancate, 18 travers.; vel50 80%/11 trav; vel75 88%/4; vel97 78%/3; lato330 94%/2; lato480 84%/4; lato650 68%/12; dritto 88%/8; in curva 70%/10. (baseline richiesta: 80% colpi/27 travers.; obiettivo D1: >=88% e <10 travers.)
- `misura_gara corsa 4 +botta_piena` exit 0: anomalie nessuna, 16/16 arrivi pulita/tasti/distratta (SS 115s SD 127 DS 122 DD 113; resti >=10s). `misura_gara corsa 4` (spenta) exit 0: 109/119/117/106 = baseline identico.
- ctest `--test-dir UFFICIO/Officina/build --output-on-failure` exit 8: 35/36 PASS, FALLITO `gate_decorazioni` (lv_03_foglie id scenario.lv_03_foglie.skyline non risolto, file GRAFICA/scenari/lv_03_foglie/skyline.png inesistente; non causato da D1).
- gate_t1.sh non eseguito questo turno.
- Prossimo D1: affrontare caso "di lato 650 lo scarto non arriva" o "in curva la spinta porta via" (piu' critici: lato650 68%, curva 70%); poi verificare fine D1 (fianco >=88% <10 travers + corsa 4 +botta_piena tempi entro 2s). D2-D3-E dopo D1.
- Nota: modifiche D1 non committate; config.json ha botta_piena=false (repo safe). Non toccare legacy/chiavi esistenti.
