from pathlib import Path

root = Path(__file__).resolve().parents[3]
out = root / "UFFICIO/out/grafico/ULTIMO_TURNO.md"
out.write_text(
    "# ULTIMO_TURNO — @grafico (30/11/2026 12:00, Turno 2, V48 WG1/WG2)\n"
    "\n"
    "- **Blocco/passo:** V48 WG1 completo (controllo unico) + WG2 fermo (converti solo se Andrea cambia un PNG).\n"
    "- **File cambiati:** `UFFICIO/bacheche/grafico/diario.md` (una riga), `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto), `UFFICIO/Dipartimento Grafico/TOOLS/aggiorna_ultimo_turno.py` (testo aggiornato), `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto).\n"
    "- **Comando:** `python3 \"UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py\"` (30/11 12:00).\n"
    "- **Exit code:** 1.\n"
    "- **Esito:** date_png_raw exit 1 (oggetti 80/80 con raw; skyline 6/6 allineati, 0 da rigenerare; contenuto diverso da convertire 0; PNG-FUORI-COPERTURA `lv_03_foglie/skyline_og.png`, `lv_05_spray/skyline_bk.png` 16/11 — decisione Andrea, non tocco). png_non_catalogati exit 0 (3 noti non-asset auto Andrea). raw_senza_catalogo exit 0 (155/155 tracciati, 4 refs raw mancanti noti auto Andrea).\n"
    "- **WG2:** nessun PNG cambiato da Andrea → nessuna conversione; nessuna modifica a GRAFICA/raw/catalogo/codice.\n"
    "- **Gate:** non eseguito (30/11 12:00). Zero risorse esterne, zero Sega.\n",
    encoding="utf-8",
)
print(out)
