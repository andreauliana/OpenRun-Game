# STATUS_GRAFICO_PER_CAPO — @grafico (30/11/2026 10:29, Turno 2, V48 WG1/WG2)

- **Blocco/passo:** V48 WG1 controllo unico VG3 (completo) + WG2 converti solo se Andrea cambia PNG (nessun PNG nuovo).
- **File cambiati:** `UFFICIO/bacheche/grafico/diario.md` (+1 riga), `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto), `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (riscritto). `ULTIMO_TURNO.md` non aggiornato: write negato da permesso in questo turno.
- **Comando ed exit code (30/11 10:29):** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → **exit 1**.
  - date_png_raw exit 1: oggetti 80/80 con raw; skyline 6/6 allineati, 0 da rigenerare; contenuto diverso da convertire 0; PNG-FUORI-COPERTURA `GRAFICA/scenari/lv_03_foglie/skyline_og.png` e `GRAFICA/scenari/lv_05_spray/skyline_bk.png` (16/11, nessun raw/categoria nota — decisione Andrea, non tocco).
  - png_non_catalogati exit 0 (3 noti non-asset auto Andrea).
  - raw_senza_catalogo exit 0 (155/155 tracciati, 4 refs raw mancanti noti auto Andrea).
- **Stato:** WG1 completo (unico `vg3_controllo.py`, triade/_tmp_*.py assenti); exit 0 main bloccato solo dai 2 PNG fuori copertura Andrea. WG2 fermo: nessun PNG nuovo di Andrea, nessuna conversione. Nessuna modifica a GRAFICA/raw/catalogo/codice.
- **Licenze/Sega:** zero risorse esterne, zero materiale Sega.
- **Gate:** non eseguito (30/11 10:29). Review: da assegnare dal Capo.