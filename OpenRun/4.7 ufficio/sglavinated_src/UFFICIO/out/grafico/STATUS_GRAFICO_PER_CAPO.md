# STATUS_GRAFICO_PER_CAPO — @grafico (29/11/2026 07:25, Turno 1, V48 WG1/WG2)

- **Blocco/passo:** V48 @grafico — WG1 verifica controllo unico VG3; WG2 conversione skyline lv_05_spray (PNG cambiato da Andrea).
- **File cambiati:** `GRAFICA/scenari/lv_05_spray/skyline_trama.png` (rigenerato), `motore_nuovo/dati/sprite_raw/scenari/lv_05_spray/skyline.sglraw` (rigenerato), `UFFICIO/bacheche/grafico/diario.md` (+1 riga), `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto), `UFFICIO/Dipartimento Grafico/TOOLS/aggiorna_ultimo_turno.py` (aggiornato), `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto), questo file.
- **Comandi ed exit code (29/11 07:25):**
  - `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → **exit 1** (date_png_raw 1: SKYLINE-MANCA lv_03_foglie png False/raw True [manca-sfondo]; SKYLINE-RESIDUO skyline_trama.png 27/11!=raw 22/11 da decidere Andrea; PNG-FUORI-COPERTURA lv_03_foglie/skyline_og.png; PNG-FUORI-COPERTURA lv_05_spray/skyline_bk.png 16/11 nessun raw/categoria nota). png_non_catalogati 0 (3 noti). raw_senza_catalogo 0 (155/155, 4 refs noti).
  - `python3 "UFFICIO/Dipartimento Grafico/TOOLS/trama_scenari.py" lv_05_spray` → **exit 0** (WG2: Andrea ha cambiato `GRAFICA/scenari/lv_05_spray/skyline.png` 29/11 07:02; generati skyline_trama.png e skyline.sglraw).
  - `ls -l GRAFICA/scenari/lv_05_spray/skyline_trama.png motore_nuovo/dati/sprite_raw/scenari/lv_05_spray/skyline.sglraw` → file presenti (29/11 07:25).
  - `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → **exit 1** post-conversione (SKYLINE-DIVERSO lv_05_spray risolto; skyline allineati 5/6; restano bloccanti lv_03_foglie + skyline_bk.png fuori copertura).
- **Stato:** WG1 merge completo ma exit 0 sul main bloccato da dati GRAFICA/decisione Andrea (lv_03_foglie: manca skyline.png, skyline_trama residuo, skyline_og fuori copertura; lv_05_spray: skyline_bk.png fuori copertura). WG2 eseguito per skyline lv_05_spray. Nessuna modifica grafica di Andrea; nessuna risorsa esterna; 0 Sega.
- **Gate:** non eseguito (29/11 07:25). Review: da assegnare dal Capo.
