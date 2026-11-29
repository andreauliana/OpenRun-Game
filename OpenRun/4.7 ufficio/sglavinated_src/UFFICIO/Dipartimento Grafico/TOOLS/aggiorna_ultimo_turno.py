#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Handoff ULTIMO_TURNO.md del @grafico: riscritto a ogni turno.
# 28/11 20:46: si scrive solo ULTIMO_TURNO.md (il turno non chiede STATUS_ o REVIEW).
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
DEST = RADICE / "UFFICIO/out/grafico/ULTIMO_TURNO.md"
CONTENUTO = """\
# ULTIMO_TURNO — @grafico (29/11/2026 09:41)
- **Blocco/passo:** V48 WG1 (controllo unico) + WG2 (converti solo se Andrea cambia PNG) — verifica stato.
- **File cambiati:** `UFFICIO/bacheche/grafico/diario.md` (append 1 riga), `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto), `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto via script), `UFFICIO/Dipartimento Grafico/TOOLS/aggiorna_ultimo_turno.py` (contenuto aggiornato).
- **Comando:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` — exit 1 (29/11 09:41).
- **Esito vg3:** date_png_raw exit 1 (skyline 6/6 allineati, 0 da rigenerare; PNG-FUORI-COPERTURA `GRAFICA/scenari/lv_03_foglie/skyline_og.png` e `GRAFICA/scenari/lv_05_spray/skyline_bk.png`, 16/11, nessun raw/categoria nota — decisione Andrea, non tocco). png_non_catalogati exit 0 (3 noti non-asset auto Andrea). raw_senza_catalogo exit 0 (155/155 tracciati, 4 refs raw mancanti noti auto Andrea).
- **WG1:** unico `vg3_controllo.py` presente, triade vecchia/_tmp_*.py assenti; exit 0 main bloccato solo da PNG fuori copertura Andrea.
- **WG2:** nessun PNG nuovo di Andrea rilevato; nessuna conversione.
- **Modifiche GRAFICA/raw/catalogo/codice:** nessuna.
- **Gate:** non eseguito (29/11 09:41). Zero risorse esterne, zero Sega.
"""

if __name__ == "__main__":
    DEST.write_text(CONTENUTO, encoding="utf-8")
    print(f"OK {DEST}")
