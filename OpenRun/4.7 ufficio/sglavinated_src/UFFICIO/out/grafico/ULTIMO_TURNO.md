# ULTIMO_TURNO — @grafico (24/12/2026 09:00, Turno 1)
- **Blocco/passo:** V51 UG3 CONVERSIONE (Andrea ha ripristinato lo skyline di lv_04_cromo).
- **Comandi:**
  1. `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_png_nuovi_g4.py"` — exit 1 (1 sospetto: GRAFICA/scenari/lv_04_cromo/skyline.png 08:55).
  2. `python3 "UFFICIO/Dipartimento Grafico/TOOLS/trama_scenari.py" lv_04_cromo` — exit 0 (bayer forza 0.5 zone 2 -> skyline_trama.png e skyline.sglraw).
  3. `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_png_nuovi_g4.py"` — exit 0 (202 PNG, 186 sglraw, 0 PNG dopo il raw piu' recente).
- **File cambiati:** motore_nuovo/dati/sprite_raw/scenari/lv_04_cromo/skyline.sglraw (riscritto), GRAFICA/scenari/lv_04_cromo/skyline_trama.png (rigenerato dalla pipeline), UFFICIO/bacheche/grafico/diario.md (1 riga), UFFICIO/bacheche/grafico/RIASSUNTO.md (riscritto), questo file. Originale skyline.png non toccato; catalogo invariato.
- **Verifiche:** ls su skyline.sglraw (131084 byte) e skyline_trama.png (13766 -> 13879 byte) esistenti; ricontrollo G4 pulito.
- **Gate:** gate non eseguito (24/12/2026 09:00).
- **Lacune:** nessuna (la mancanza di lv_04/skyline.png e' risolta).
- **Licenze:** nessuna risorsa esterna, materiale originale, zero Sega.
