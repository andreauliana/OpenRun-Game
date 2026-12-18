#!/usr/bin/env python3
"""Controllo prove_2: dimensioni identiche all'originale in GRAFICA e base sull'ultima riga.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_prove2.py"
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
CARTELLA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"
SCENARI = RADICE / "GRAFICA" / "scenari"

esito = 0
for png in sorted(CARTELLA.glob("*/obj_*_alt.png")):
    img = Image.open(png).convert("RGBA")
    w, h = img.size
    base = any(img.getpixel((x, h - 1))[3] > 0 for x in range(w))
    nome = png.stem[len("obj_"):-len("_alt")]
    orig = SCENARI / png.parent.name / "oggetti" / ("obj_%s.png" % nome)
    atteso = Image.open(orig).size if orig.exists() else None
    ok = atteso is not None and img.size == atteso and base
    if not ok:
        esito = 1
    print("%s %dx%d atteso=%s base=%s %s"
          % (png.relative_to(RADICE), w, h, atteso, base, "OK" if ok else "FAIL"))
raise SystemExit(esito)
