#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Personaggi dei fumetti disegnati da Andrea (sprite originali ritrovati, 18/12).
# Due passi:
# 1) dai fogli originali alle pose singole in PNG con trasparenza, gia' alla
#    misura del gioco (solo se mancano, o sempre con --rifai):
#      GRAFICA/sprite/personaggi/gianni_pose_sorgente.png  8 pose 64x64 (ingrandite x3)
#        -> GRAFICA/sprite/personaggi/gianni/pose_00..07.png (3/4: 46x44)
#      GRAFICA/sprite/personaggi/gesu_4_frame.png  4 pose 32x48 (ingrandite x4,
#        cornice grigia tra le pose) -> GRAFICA/sprite/personaggi/gesu/pose_00..03.png
#    Il fondo nero attorno al personaggio diventa trasparente (riempimento dai
#    bordi della posa: il nero dentro il disegno resta). Le stelline staccate
#    dal corpo di Gesu' (meno di 8 pixel) si tolgono. Andrea 18/12: "troppo
#    grande" -> Gesu' alla misura vera, Gianni ridotto a 3/4 (ogni pixel nuovo
#    prende il colore piu' presente nella sua zona, niente colori nuovi).
# 2) dai PNG delle pose ai raw che il gioco legge (chiave personaggi_fumetti):
#      motore_nuovo/dati/sprite_raw/personaggi/<gianni|gesu>/pose_NN.sglraw
#    Se Andrea ritocca un PNG di posa basta rilanciare lo script.
# Lanciare da qualunque cartella:
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_personaggi.py" [--rifai]
import os
import struct
import sys
from collections import Counter, deque

from PIL import Image

BASE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(BASE, "..", "..", ".."))
SRC = os.path.join(ROOT, "GRAFICA", "sprite", "personaggi")
DST = os.path.join(ROOT, "motore_nuovo", "dati", "sprite_raw", "personaggi")

# nome, file, ingrandimento del PNG, pose, x0, y0, passo, larghezza, altezza
# (misure in pixel veri, dopo aver tolto l'ingrandimento), scala nel gioco,
# togli stelline (solo Gesu': gli sbuffi di Gianni sono piccoli e restano)
FOGLI = [
    ("gianni", "gianni_pose_sorgente.png", 3, 8, 0, 0, 64, 64, 64, 0.75, False),
    ("gesu", "gesu_4_frame.png", 4, 4, 2, 2, 36, 32, 48, 0.75, True),  # 19/12: piu piccolo (24x36); volto ritoccato a mano nei PNG (righe 9-12): --rifai lo perde
]
NERO = (0, 0, 0)
STELLA_MAX = 8


def posa_rgba(fr, stelline):
    w, h = fr.size
    px = fr.load()
    fuori = [[False] * w for _ in range(h)]
    q = deque((x, y) for x in range(w) for y in (0, h - 1)) + deque((x, y) for y in range(h) for x in (0, w - 1))
    while q:
        x, y = q.popleft()
        if x < 0 or y < 0 or x >= w or y >= h or fuori[y][x] or px[x, y] != NERO:
            continue
        fuori[y][x] = True
        q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    # pezzi staccati piccoli (stelline del fondo) -> trasparenti
    visto = [[False] * w for _ in range(h)]
    for y0 in range(h):
        for x0 in range(w):
            if fuori[y0][x0] or visto[y0][x0]:
                continue
            pezzo, q = [], deque([(x0, y0)])
            visto[y0][x0] = True
            while q:
                x, y = q.popleft()
                pezzo.append((x, y))
                for nx, ny in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= nx < w and 0 <= ny < h and not fuori[ny][nx] and not visto[ny][nx]:
                        visto[ny][nx] = True
                        q.append((nx, ny))
            if stelline and len(pezzo) < STELLA_MAX:
                for x, y in pezzo:
                    fuori[y][x] = True
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    po = out.load()
    for y in range(h):
        for x in range(w):
            if not fuori[y][x]:
                po[x, y] = px[x, y] + (255,)
    return out


def riduci(p, scala):
    """Riduzione senza colori nuovi: ogni pixel prende il colore piu' presente."""
    w, h = p.size
    nw, nh = max(1, round(w * scala)), max(1, round(h * scala))
    src, out = p.load(), Image.new("RGBA", (nw, nh), (0, 0, 0, 0))
    po = out.load()
    for y in range(nh):
        ya, yb = int(y * h / nh), max(int(y * h / nh) + 1, int((y + 1) * h / nh))
        for x in range(nw):
            xa, xb = int(x * w / nw), max(int(x * w / nw) + 1, int((x + 1) * w / nw))
            c = Counter(src[i, j] for i in range(xa, xb) for j in range(ya, yb))
            po[x, y] = c.most_common(1)[0][0]
    return out


def pose_da_foglio(nome, file, ing, n, x0, y0, passo, w, h, scala, stelline):
    png = os.path.join(SRC, file)
    if not os.path.exists(png):
        print(f"manca {png}")
        return
    im = Image.open(png).convert("RGB")
    im = im.resize((im.width // ing, im.height // ing), Image.NEAREST)
    pose = [posa_rgba(im.crop((x0 + k * passo, y0, x0 + k * passo + w, y0 + h)), stelline) for k in range(n)]
    # stesso ritaglio per tutte le pose (restano allineate, piedi in basso)
    box = None
    for p in pose:
        b = p.getchannel("A").getbbox()
        if b:
            box = b if box is None else (min(box[0], b[0]), min(box[1], b[1]), max(box[2], b[2]), max(box[3], b[3]))
    os.makedirs(os.path.join(SRC, nome), exist_ok=True)
    for k, p in enumerate(pose):
        p = p.crop(box)
        if scala > 1:
            p = p.resize((round(p.width * scala), round(p.height * scala)), Image.NEAREST)
        elif scala < 1:
            p = riduci(p, scala)
        dest = os.path.join(SRC, nome, f"pose_{k:02d}.png")
        p.save(dest)
        print(f"scritto {os.path.relpath(dest, ROOT)} ({p.width}x{p.height}, trasparente)")


def main():
    rifai = "--rifai" in sys.argv
    for foglio in FOGLI:
        nome, n = foglio[0], foglio[3]
        pngs = [os.path.join(SRC, nome, f"pose_{k:02d}.png") for k in range(n)]
        if rifai or not all(os.path.exists(p) for p in pngs):
            pose_da_foglio(*foglio)
        os.makedirs(os.path.join(DST, nome), exist_ok=True)
        for k, png in enumerate(pngs):
            if not os.path.exists(png):
                print(f"manca {png}: {nome} resta il cubetto")
                continue
            p = Image.open(png).convert("RGBA")
            raw = os.path.join(DST, nome, f"pose_{k:02d}.sglraw")
            with open(raw, "wb") as f:
                f.write(b"SGLR" + struct.pack("<II", p.width, p.height) + p.tobytes())
            print(f"scritto {os.path.relpath(raw, ROOT)} ({p.width}x{p.height})")


if __name__ == "__main__":
    main()
