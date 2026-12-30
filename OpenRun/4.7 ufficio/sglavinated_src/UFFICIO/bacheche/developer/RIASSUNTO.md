# RIASSUNTO developer (max 12 righe)
- Data/ora: 30/12/2026 12:31 Turno 2. V53 D1 in corso (botta_piena). Modifiche locali NON committate: `motore_nuovo/src/game/urti_rivali.cpp`, `game.cpp`, `game.h`, `motore_nuovo/dati/config.json` (chiave `botta_piena` default false; bottaPiena() + crossing world-space in urti_rivali.cpp).
- D0: `UFFICIO/out/developer-junior/REVIEW_V53.md` "Da correggere: nessuno" (controlli a vuoto 4).
- D1 passo 1 (12:06): colpo anche senza verso se sovrapposizione >=35% contattoPx.
- D1 passo 2 (12:31): aggiunto crossing world-space (dxUrto segno opposto, |dxwPrec| < 2.5*larghezzaUrto(), solo se versoPrec) per traversal veloce; numeri invariati.
- Misura `misura_gara fianco 9-24 +botta_piena` exit 2 (ultima 12:31): tot 82% colpi, 0% appoggio, 16% mancate, 18 travers.; vel50 80%/11 trav; vel75 88%/4; vel97 78%/3; lato330 94%/2; lato480 84%/4; lato650 68%/12 trav 28% mancate; dritto 88%/8; in curva 70%/10. Target D1: >=88% e <10 travers. NON raggiunto.
- `misura_gara corsa 4 +botta_piena` exit 0 (12:31): anomalie nessuna, 16/16 arrivi pulita/tasti/distratta (SS 115s SD 127 DS 122 DD 113). `corsa 4` spenta exit 0: 109/119/117/106 baseline (delta +6-8s con botta accesa, come turno precedente).
- ctest ultimo turno 12:06 exit 8 (35/36, unico FAIL `gate_decorazioni` lv_03_foglie skyline mancante, non causato da D1). gate_t1.sh non eseguito.
- Prossimo D1: indagare lato650 (28% mancate = gap non chiuso? soglia contatto/schermo) o curva 70% (spinta porta via); poi rifare fianco 9-24 e corsa 4 +botta_piena. D2-D3-E dopo D1.
- Nota: config.json ha botta_piena=false (repo safe). Non toccare legacy/chiavi esistenti. Non fare commit.
