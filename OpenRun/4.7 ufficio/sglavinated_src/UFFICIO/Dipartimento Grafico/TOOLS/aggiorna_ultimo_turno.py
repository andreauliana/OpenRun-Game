from pathlib import Path

root = Path(__file__).resolve().parents[3]
out = root / "UFFICIO/out/grafico/ULTIMO_TURNO.md"
out.write_text(
    "# ULTIMO_TURNO — @grafico (01/12/2026 07:58, Turno 1, V48 WG1/WG2)\n"
    "\n"
    "- **Blocco/passo:** V48 WG2 (converti solo se Andrea cambia un PNG).\n"
    "- **File cambiati:** `GRAFICA/scenari/lv_02_atomico/skyline_trama.png` + `motore_nuovo/dati/sprite_raw/scenari/lv_02_atomico/skyline.sglraw`; `GRAFICA/scenari/lv_06_desktop/skyline_trama.png` + `motore_nuovo/dati/sprite_raw/scenari/lv_06_desktop/skyline.sglraw` (rigenerati dai PNG di Andrea); `UFFICIO/bacheche/grafico/diario.md` (+1 riga); `RIASSUNTO.md` riscritto; questo file riscritto.\n"
    "- **Comando 1 (01/12 07:57):** `python3 \"UFFICIO/Dipartimento Grafico/TOOLS/trama_scenari.py\" lv_02_atomico lv_06_desktop` → **exit 0** (2/2 OK).\n"
    "- **Comando 2 (01/12 07:58):** `python3 \"UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py\"` → **exit 1**.\n"
    "- **Esito:** skyline 5/6 allineati, 0 da rigenerare (prima: 2 da rigenerare); oggetti 80/80 con raw, 0 da convertire.\n"
    "- **Residuo 1 (Andrea):** `lv_01_neon` senza `skyline.png` (assente dal 30/11 21:02; resta `skyline_trama.png` 21:01 diverso dal raw 29/11) — non tocco, serve il PNG di Andrea.\n"
    "- **Residuo 2 (Andrea):** PNG fuori copertura `lv_03_foglie/skyline_og.png`, `lv_05_spray/skyline_bk.png`.\n"
    "- **Verde:** png_non_catalogati exit 0 (3 noti non-asset auto Andrea); raw_senza_catalogo exit 0 (155/155, 4 refs noti auto Andrea); WG1 completo, script non riscritti.\n"
    "- **Gate:** non eseguito (01/12 07:58). Zero risorse esterne, zero Sega.\n",
    encoding="utf-8",
)
print(out)
