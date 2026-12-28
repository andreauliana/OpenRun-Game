#!/usr/bin/env python3
# deinterlaccia_png.py — riscrive in PNG non interlacciato (Adam7 -> scanline)
# i PNG indicati, senza toccare un solo pixel: decodifica con Pillow, riconfronta
# i pixel RGBA originali con quelli riscritti e segnala errore se differiscono.
# Serve a rendere convertibili con png_a_raw.py i PNG interlacciati di Andrea.
# Uso: python3 "UFFICIO/Dipartimento Grafico/TOOLS/deinterlaccia_png.py" <png> [png...]
import sys
from pathlib import Path

from PIL import Image


def deinterlaccia(path):
    p = Path(path)
    data = p.read_bytes()
    interlacciato = data[28] == 1  # byte interlacing dell'IHDR
    if not interlacciato:
        print(f"gia' non interlacciato, salto: {p}")
        return 0
    with Image.open(p) as img:
        img.load()
        rgba_antes = img.convert("RGBA")
    rgba_antes.save(p, format="PNG", interlace=0, optimize=False)
    with Image.open(p) as img2:
        img2.load()
        rgba_dopo = img2.convert("RGBA")
    if list(rgba_antes.getdata()) != list(rgba_dopo.getdata()):
        print(f"ERRORE pixel diversi dopo riscrittura: {p}")
        return 1
    dopo = p.read_bytes()
    if dopo[28] == 1:
        print(f"ERRORE ancora interlacciato: {p}")
        return 1
    print(f"deinterlacciato (pixel identici): {p}")
    return 0


def main():
    if len(sys.argv) < 2:
        print("uso: deinterlaccia_png.py <png> [png...]")
        return 2
    kodo = 0
    for arg in sys.argv[1:]:
        kodo = max(kodo, deinterlaccia(arg))
    return kodo


if __name__ == "__main__":
    sys.exit(main())
