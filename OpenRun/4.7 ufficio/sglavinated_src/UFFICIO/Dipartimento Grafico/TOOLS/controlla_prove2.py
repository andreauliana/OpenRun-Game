#!/usr/bin/env python3
"""Controllo prove_2: dimensioni identiche all'originale in GRAFICA e base
almeno bassa quanto quella dell'originale (niente oggetti che galleggiano).

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_prove2.py"
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
CARTELLA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"
SCENARI = RADICE / "GRAFICA" / "scenari"

def base_opaca(img):
    """Riga piu' bassa con almeno un pixel opaco (None se vuoto)."""
    for y in range(img.height - 1, -1, -1):
        if any(img.getpixel((x, y))[3] > 0 for x in range(img.width)):
            return y
    return None


esito = 0
for png in sorted(CARTELLA.glob("*/obj_*_alt.png")):
    img = Image.open(png).convert("RGBA")
    w, h = img.size
    nome = png.stem[len("obj_"):-len("_alt")]
    orig = SCENARI / png.parent.name / "oggetti" / ("obj_%s.png" % nome)
    atteso = Image.open(orig).size if orig.exists() else None
    base_var = base_opaca(img)
    base_orig = base_opaca(Image.open(orig).convert("RGBA")) if orig.exists() else None
    ok = (atteso is not None and img.size == atteso
          and base_var is not None and base_orig is not None and base_var >= base_orig)
    if not ok:
        esito = 1
    print("%s %dx%d atteso=%s base_var=%s base_orig=%s %s"
          % (png.relative_to(RADICE), w, h, atteso, base_var, base_orig, "OK" if ok else "FAIL"))
raise SystemExit(esito)
