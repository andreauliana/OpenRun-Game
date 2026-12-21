from pathlib import Path
from PIL import Image
import json

root = Path(__file__).resolve().parents[3]
scenari = root / 'GRAFICA' / 'scenari'
levels = ['lv_01_neon','lv_02_atomico','lv_03_foglie','lv_04_cromo','lv_05_spray','lv_06_desktop']
for lv in levels:
    base = scenari / lv
    pal = base / 'palette.json'
    sky = base / 'skyline.png'
    ogg = base / 'oggetti'
    print(f'=== {lv} ===')
    print(f'  palette.json: {pal.exists()}')
    print(f'  skyline.png: {sky.exists()}')
    if sky.exists():
        im = Image.open(sky)
        cols = len(set(im.convert('RGBA').getdata()))
        print(f'  skyline size={im.size} colors={cols}')
    if ogg.exists():
        pngs = sorted(ogg.glob('*.png'))
        print(f'  oggetti png: {len(pngs)}')
        for p in pngs:
            im = Image.open(p)
            cols = len(set(im.convert('RGBA').getdata()))
            print(f'    {p.name}\t{im.size[0]}x{im.size[1]}\tcolors={cols}')
