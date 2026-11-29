#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Handoff ULTIMO_TURNO.md del @grafico: riscritto a ogni turno.
# 28/11 20:46: si scrive solo ULTIMO_TURNO.md (il turno non chiede STATUS_ o REVIEW).
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
DEST = RADICE / "UFFICIO/out/grafico/ULTIMO_TURNO.md"
CONTENUTO = """\
# ULTIMO TURNO — @grafico (29/11/2026 07:52, V48 WG1/WG2)

- **Blocco/passo:** V48 WG1 (controllo unico VG3, exit 0 su main) + WG2 (converti solo se Andrea cambia PNG). Passo: verifica stato, nessun PNG nuovo.
- **File cambiati:** `UFFICIO/bacheche/grafico/diario.md` (append 1 riga), `UFFICIO/bacheche/grafico/RIASSUNTO.md` (riscritto), `UFFICIO/out/grafico/ULTIMO_TURNO.md` (riscritto).
- **Comando:** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → **exit 1** (29/11 07:52, invariato).
- **Esito vg3:** date_png_raw exit 1 (SKYLINE-MANCA `lv_03_foglie` png False/raw True [manca-sfondo]; SKYLINE-RESIDUO `skyline_trama.png` 27/11!=raw 22/11 da decidere Andrea; PNG-FUORI-COPERTURA `lv_03_foglie/skyline_og.png`, `lv_05_spray/skyline_bk.png` 16/11 nessun raw/categoria nota). png_non_catalogati exit 0 (3 noti). raw_senza_catalogo exit 0 (155/155, 4 refs noti).
- **WG2:** nessun PNG nuovo di Andrea; nessuna conversione.
- **Blocco:** WG1 exit 0 richiede decisione/asset Andrea su lv_03_foglie e skyline_bk fuori copertura; non tocco grafica Andrea.
- **Gate:** non eseguito (29/11 07:52). Nessuna modifica GRAFICA/raw/catalogo/codice. 0 risorse esterne; 0 Sega.
"""

if __name__ == "__main__":
    DEST.write_text(CONTENUTO, encoding="utf-8")
    print(f"OK {DEST}")
