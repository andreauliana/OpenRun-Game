# ULTIMO_TURNO — @grafico (25/12/2026 08:35)

- **Blocco/passo:** V51 UG3 — conversione PNG oggetto lv_06_desktop modificato da Andrea.
- **Controllo:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_png_nuovi_g4.py"` -> exit 1 (1 sospetto: `GRAFICA/scenari/lv_06_desktop/oggetti/obj_edificio_medio.png` piu' recente del raw).
- **Conversione:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_oggetti_raw.py"` -> exit 0 (1 raw aggiornato: `motore_nuovo/dati/sprite_raw/scenari/lv_06_desktop/edificio_medio.sglraw` 64x96).
- **Verifica raw:** `ls -la "motore_nuovo/dati/sprite_raw/scenari/lv_06_desktop/edificio_medio.sglraw"` -> exit 0 (file presente, 24588 byte).
- **Ricontrollo:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_png_nuovi_g4.py"` -> exit 0 (0 PNG dopo il raw piu' recente).
- **File cambiati:** `motore_nuovo/dati/sprite_raw/scenari/lv_06_desktop/edificio_medio.sglraw` (aggiornato dal convertitore); `UFFICIO/bacheche/grafico/diario.md` (+1 riga); `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto); `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto); `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (riscritto).
- **Catalogo:** `oggetto.lv_06_desktop.edificio_medio` gia' coerente (nessuna modifica).
- **Gate:** gate non eseguito (25/12/2026 08:35).
- **Licenze:** nessuna risorsa esterna; zero Sega.
