#!/usr/bin/env python3
"""Zoom 4x delle prove_2 bidone (originale | variante) per il controllo visivo.

Output: UFFICIO/Officina/Test area/grafico/zoom_bidone.png
Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/zoom_prove2_bidone.py"
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA" / "scenari"
PROVE = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"
USCITA = RADICE / "UFFICIO" / "Officina" / "Test area" / "grafico" / "zoom_bidone.png"
SCALA = 4

LIVELLI = ["lv_01_neon", "lv_05_spray", "lv_06_desktop"]
MARGINE, GAP, BARRA = 8, 10, 4

righe = []
for livello in LIVELLI:
    orig = Image.open(SCENARI / livello / "oggetti" / "obj_bidone.png").convert("RGBA")
    var = Image.open(PROVE / livello / "obj_bidone_alt.png").convert("RGBA")
    print("%s originale size=%s bbox=%s ultima_riga_opaca=%s"
          % (livello, orig.size, orig.getbbox(),
             any(orig.getpixel((x, orig.height - 1))[3] > 0 for x in range(orig.width))))
    righe.append((livello, orig, var))

larg = max(max(o.width, v.width) for _l, o, v in righe) * SCALA
alt = max(max(o.height, v.height) for _l, o, v in righe) * SCALA
w = MARGINE + BARRA + larg + GAP + larg + MARGINE
h = MARGINE + len(righe) * (alt + GAP) - GAP + MARGINE
foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
for y in range(h):
    for x in range(w):
        if (x // 16 + y // 16) % 2 == 0:
            foglio.putpixel((x, y), (72, 76, 84, 255))

for i, (livello, orig, var) in enumerate(righe):
    y = MARGINE + i * (alt + GAP)
    o = orig.resize((orig.width * SCALA, orig.height * SCALA), Image.NEAREST)
    v = var.resize((var.width * SCALA, var.height * SCALA), Image.NEAREST)
    for yy in range(y, y + alt):
        for xx in range(MARGINE, MARGINE + BARRA):
            foglio.putpixel((xx, yy), (200, 90, 140, 255))
    foglio.alpha_composite(o, (MARGINE + BARRA + GAP, y + (alt - o.height) // 2))
    foglio.alpha_composite(v, (MARGINE + BARRA + GAP + larg + GAP, y + (alt - v.height) // 2))

USCITA.parent.mkdir(parents=True, exist_ok=True)
foglio.save(USCITA)
print("disegnato %s (%dx%d)" % (USCITA.relative_to(RADICE), w, h))
