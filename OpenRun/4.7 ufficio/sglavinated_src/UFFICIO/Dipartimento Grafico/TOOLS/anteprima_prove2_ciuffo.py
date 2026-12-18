#!/usr/bin/env python3
"""Anteprima x8 della prova 2 ciuffo: solo controllo visivo, non e' un asset.

Legge in sola lettura prove_2/confronto_ciuffo.png e lo ingrandisce a 8x
(nearest) in UFFICIO/Officina/Test area/grafico/.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/anteprima_prove2_ciuffo.py"
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SRC = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2" / "confronto_ciuffo.png"
DST = RADICE / "UFFICIO" / "Officina" / "Test area" / "grafico" / "prove2_ciuffo_x8.png"

img = Image.open(SRC).convert("RGBA")
out = img.resize((img.width * 8, img.height * 8), Image.NEAREST)
DST.parent.mkdir(parents=True, exist_ok=True)
out.save(DST)
print("disegnato %s (%dx%d)" % (DST.relative_to(RADICE), out.width, out.height))
