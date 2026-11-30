# RIASSUNTO — @grafico (30/11/2026 12:00, Turno 2, V48 WG1/WG2)
- **Blocco:** V48 WG1 (controllo unico) + WG2 (converti solo se Andrea cambia un PNG).
- **WG1:** completo. Unico script `UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py`; triade vecchia e `_tmp_*.py` assenti.
- **Verifica 30/11 12:00:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → exit 1. date_png_raw: oggetti 80/80 con raw, skyline 6/6 allineati, 0 da rigenerare, contenuto diverso da convertire 0; png_non_catalogati exit 0 (3 noti non-asset auto Andrea); raw_senza_catalogo exit 0 (155/155 tracciati, 4 refs raw mancanti noti auto Andrea).
- **Residuo exit 1 (decisione Andrea, non tocco):** PNG-FUORI-COPERTURA `GRAFICA/scenari/lv_03_foglie/skyline_og.png` e `GRAFICA/scenari/lv_05_spray/skyline_bk.png` (16/11, nessun raw/categoria nota).
- **WG2:** nessun PNG nuovo di Andrea rilevato (contenuto diverso da convertire 0); nessuna conversione. In attesa di un PNG cambiato da Andrea.
- **Modifiche turno:** nessuna a GRAFICA/raw/catalogo/codice (WG2 non chiede codice/dati senza PNG nuovi).
- **Gate:** non eseguito (30/11 12:00). Zero risorse esterne, zero Sega.
