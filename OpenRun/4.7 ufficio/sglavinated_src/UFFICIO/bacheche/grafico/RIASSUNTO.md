# RIASSUNTO — @grafico (29/11/2026 09:56, Turno 1, V48 WG1/WG2)
- **Blocco:** V48 WG1 (controllo unico) + WG2 (converti solo se Andrea cambia un PNG).
- **WG1:** completo. Unico script `UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py`; triade vecchia e `_tmp_*.py` assenti. Exit 0 main bloccato solo da PNG fuori copertura di Andrea (non tocco).
- **Verifica 29/11 09:56:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → exit 1. date_png_raw: skyline 6/6 allineati, 0 da rigenerare; png_non_catalogati exit 0 (3 noti non-asset auto Andrea); raw_senza_catalogo exit 0 (155/155 tracciati, 4 refs raw mancanti noti auto Andrea).
- **Residuo exit 1 (decisione Andrea, non tocco):** PNG-FUORI-COPERTURA `GRAFICA/scenari/lv_03_foglie/skyline_og.png` e `GRAFICA/scenari/lv_05_spray/skyline_bk.png` (16/11, nessun raw/categoria nota).
- **WG2:** nessun PNG nuovo di Andrea rilevato; nessuna conversione.
- **Modifiche turno:** nessuna a GRAFICA/raw/catalogo/codice. Aggiornati solo diario, RIASSUNTO, ULTIMO_TURNO.
- **Gate:** non eseguito (29/11 09:56). Zero risorse esterne, zero Sega.
