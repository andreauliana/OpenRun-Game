#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# UFO dei personaggi (spec v85c "Sglavinated": 2 fotogrammi, passa da destra a
# sinistra in alto, mai una frase). Il gioco cerca:
#   motore_nuovo/dati/sprite_raw/personaggi/ufo/frame_00.sglraw, frame_01.sglraw
# Sorgente, in quest'ordine:
#   GRAFICA/sprite/personaggi/ufo_2_frame.png            disegno di Andrea (se c'e')
#   GRAFICA/sprite/personaggi/ufo_provvisorio_2_frame.png segnaposto (tolto 19/12)
# (ufo_2_frame.png = ripulito da ufo_2_frame_sorgente_rovinato.png: 4x -> 1x,
#  frammenti a destra e sotto tolti, pancia sotto lo scafo specchiata)
# Il foglio ha i fotogrammi uno accanto all'altro, separati da almeno una
# colonna del colore di fondo (quello del pixel in alto a sinistra), che
# diventa trasparente. Se il foglio e' ingrandito: --riduci 3 (o 4...).
# Lanciare da qualunque cartella:
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_ufo.py" [--riduci N]
import os
import struct
import sys

from PIL import Image

BASE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(BASE, "..", "..", ".."))
SRC = os.path.join(ROOT, "GRAFICA", "sprite", "personaggi")
DST = os.path.join(ROOT, "motore_nuovo", "dati", "sprite_raw", "personaggi", "ufo")
FOGLI = ["ufo_2_frame.png", "ufo_provvisorio_2_frame.png"]


def main():
    riduci = 1
    if "--riduci" in sys.argv:
        riduci = int(sys.argv[sys.argv.index("--riduci") + 1])
    png = next((os.path.join(SRC, f) for f in FOGLI if os.path.exists(os.path.join(SRC, f))), None)
    if not png:
        print("manca il foglio dell'UFO: in gioco non passa")
        return
    im = Image.open(png).convert("RGB")
    if riduci > 1:
        im = im.resize((im.width // riduci, im.height // riduci), Image.NEAREST)
    fondo = im.getpixel((0, 0))
    px = im.load()
    piene = [any(px[x, y] != fondo for y in range(im.height)) for x in range(im.width)]
    pezzi, x = [], 0
    while x < im.width:
        if piene[x]:
            x0 = x
            while x < im.width and piene[x]:
                x += 1
            pezzi.append((x0, x))
        x += 1
    if len(pezzi) < 2:
        print(f"{os.path.basename(png)}: trovati {len(pezzi)} fotogrammi, ne servono 2")
        return
    frames = []
    for x0, x1 in pezzi[:2]:
        fr = im.crop((x0, 0, x1, im.height)).convert("RGBA")
        d = fr.load()
        for y in range(fr.height):
            for xx in range(fr.width):
                if d[xx, y][:3] == fondo:
                    d[xx, y] = (0, 0, 0, 0)
        frames.append(fr)
    # stessa misura per i due fotogrammi (allineati in alto a sinistra)
    w = max(f.width for f in frames)
    box = None
    for f in frames:
        b = f.getchannel("A").getbbox()
        box = b if box is None else (0, min(box[1], b[1]), w, max(box[3], b[3]))
    os.makedirs(DST, exist_ok=True)
    for k, f in enumerate(frames):
        p = Image.new("RGBA", (w, f.height), (0, 0, 0, 0))
        p.paste(f, (0, 0))
        p = p.crop((0, box[1], w, box[3]))
        raw = os.path.join(DST, f"frame_{k:02d}.sglraw")
        with open(raw, "wb") as out:
            out.write(b"SGLR" + struct.pack("<II", p.width, p.height) + p.tobytes())
        print(f"scritto {os.path.relpath(raw, ROOT)} ({p.width}x{p.height}) da {os.path.basename(png)}")


if __name__ == "__main__":
    main()
