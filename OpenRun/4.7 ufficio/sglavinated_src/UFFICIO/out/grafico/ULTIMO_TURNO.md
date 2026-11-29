# ULTIMO_TURNO — @grafico (29/11/2026 08:24)
- **Blocco/passo:** V48 WG1 (controllo unico VG3, verifica stato) + WG2 (conversione solo se Andrea cambia PNG) — nessun PNG nuovo, solo verifica.
- **File cambiati:**
  - `UFFICIO/bacheche/grafico/diario.md` (aggiunta 1 riga turno)
  - `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto)
  - `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto)
- **Comando ed exit code:**
  - `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → exit 1 (date_png_raw exit 1, png_non_catalogati exit 0, raw_senza_catalogo exit 0)
- **Esito:** WG1 merge già completo (unico `vg3_controllo.py`); exit 0 bloccato da decisione/asset Andrea: SKYLINE-MANCA `lv_03_foglie` (manca-sfondo), SKYLINE-RESIDUO `skyline_trama.png` 27/11!=raw 22/11, PNG-FUORI-COPERTURA `lv_03_foglie/skyline_og.png` e `lv_05_spray/skyline_bk.png`. WG2 fermo. Nessuna modifica a GRAFICA/raw/catalogo/codice; 0 risorse esterne; 0 Sega.
- **Gate:** non eseguito (29/11 08:24).
