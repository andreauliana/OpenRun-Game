#!/usr/bin/env python3
# ispettione_png.py — stampa IHDR (dimensioni, bit depth, tipo colore, interlacciamento)
# di PNG indicati come argomenti, per capire perche' png_a_raw.py li rifiuta.
# Uso: python3 "UFFICIO/Dipartimento Grafico/TOOLS/ispettione_png.py" <png> [png...]
import struct
import sys
from pathlib import Path

TIPI = {0: "grigio", 2: "RGB", 3: "palette", 4: "grigio+alpha", 6: "RGBA"}


def mostra(path):
    data = Path(path).read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        print(f"{path}: non e' un PNG")
        return
    (length,) = struct.unpack_from(">I", data, 8)
    ctype = data[12:16]
    if ctype != b"IHDR":
        print(f"{path}: primo blocco {ctype!r}, non IHDR")
        return
    w, h, bd, ct, comp, filt, inter = struct.unpack(">IIBBBBB", data[16:16 + 13])
    print(f"{path}: {w}x{h} bit={bd} tipo={ct} ({TIPI.get(ct, '?')}) "
          f"interlaccio={inter} bytes={len(data)}")


for arg in sys.argv[1:]:
    mostra(arg)
