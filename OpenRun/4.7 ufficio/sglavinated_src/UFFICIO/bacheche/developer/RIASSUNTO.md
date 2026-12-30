# RIASSUNTO developer (max 12 righe)
- Data/ora: 30/12/2026 12:54 Turno 2. V53 D1 in corso (botta_piena). Codice D1 gia' in HEAD 599d4a4b (urti_rivali.cpp: sovrapp 35%, crossing world-space, fallback sovrappMondo). Nessuna modifica codice questo turno.
- D0: `UFFICIO/out/developer-junior/REVIEW_V53.md` "Da correggere: nessuno" (controlli a vuoto 5).
- D1 passi fatti (12:06/12:31, commit 6fb3377a+599d4a4b): penetrazione 35%, crossing dxUrto, fallback mondo. Config `botta_piena` default false (repo safe).
- Misura piena 9-24 (12:31, +botta_piena, exit 2): tot 82% colpi, 0% appoggio, 16% mancate, 18 travers.; lato650 68%/12 trav 28% mancate; curva 70%/10; vel50 80%/11; lato330 94%/2. Target D1 >=88% e <10 travers. NON raggiunto.
- Campione 12:54 `fianco 9-12 +botta_piena` exit 2: tot 83%, 4 travers; lato650 73%/4; curva 71%/4; vel50 82%/3 (migliora poco, campione piccolo).
- `misura_gara corsa 4 +botta_piena` exit 0 (12:54): anomalie nessuna, 16/16 arrivi pulita/tasti/distratta (SS 115s SD 127 DS 122 DD 113). Baseline spenta 109/119/117/106.
- `ctest --test-dir UFFICIO/Officina/build --output-on-failure` exit 0 (36/36) 12:54. gate_t1.sh non eseguito.
- Prossimo D1: caso "in curva la spinta porta via" (curva 70%/10 travers) o ridurre mancate lato650 (28%) senza toccare legacy; poi rifare fianco 9-24 e corsa 4 +botta_piena. D2-D3-E dopo D1.
- Non toccare legacy/chiavi esistenti. Non fare commit salvo richiesta.