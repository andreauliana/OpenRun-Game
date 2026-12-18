#!/usr/bin/env python3
"""Controllo prove_2: dimensioni 48x96 e base sull'ultima riga (y=95).

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_prove2.py"
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
CARTELLA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"

esito = 0
for png in sorted(CARTELLA.glob("*/obj_*_alt.png")):
    img = Image.open(png).convert("RGBA")
    w, h = img.size
    base = any(img.getpixel((x, h - 1))[3] > 0 for x in range(w))
    ok = (w, h) == (48, 96) and base
    if not ok:
        esito = 1
    print("%s %dx%d base=%s %s" % (png.relative_to(RADICE), w, h, base, "OK" if ok else "FAIL"))
raise SystemExit(esito)
