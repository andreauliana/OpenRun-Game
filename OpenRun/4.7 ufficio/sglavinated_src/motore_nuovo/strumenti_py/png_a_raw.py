#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# png_a_raw.py — converte i PNG approvati dal grafico in raw per il core C++.
# Formato output: "SGLR" + u32 LE larghezza + u32 LE altezza + byte RGBA8888.
# Usa solo la libreria standard di Python 3 (zlib). Da lanciare dalla radice
# del progetto (sglavinated_src):
#   python3 motore_nuovo/strumenti_py/png_a_raw.py
# Legge:  GRAFICA/sponsor/<id>/cartellone.png  (7 sponsor)
#         GRAFICA/sprite/rivali/auto_rivale_<colore>_retro.png (7 rivali, RIV punto b)
#         GRAFICA/sprite/traffico/traffico_<nome>_retro.png (4 veicoli di traffico)
#         GRAFICA/sprite/pubblico/pubblico_<gruppo>_<posa>.png (pubblico all'arrivo)
# Scrive: motore_nuovo/dati/sprite_raw/sponsor/<id>.sglraw
#         motore_nuovo/dati/sprite_raw/rivali/auto_rivale_<colore>_retro.sglraw
#         motore_nuovo/dati/sprite_raw/traffico/traffico_<nome>_retro.sglraw
#         motore_nuovo/dati/sprite_raw/pubblico/pubblico_<gruppo>_<posa>.sglraw
# Il loader C++ corrispondente: motore_nuovo/src/render/sprite_raw.{h,cpp}.
import struct
import zlib
from pathlib import Path

PROJECT = Path(__file__).resolve().parent.parent.parent
ASSETS = PROJECT / "GRAFICA" / "sponsor"
OUTDIR = PROJECT / "motore_nuovo" / "dati" / "sprite_raw" / "sponsor"

SPONSOR = [
    "curve_pericolose",
    "brinis_udine",
    "piston_high",
    "canna_bis",
    "slow_down",
    "erba_medica",
    "green_box",
]

MAGIC = b"SGLR"

# Stesso elenco caricato da runner/main.cpp e test/prova_gate.cpp.
TRAFFICO_FILES = [
    "traffico_utilitaria_bianca_retro", "traffico_furgone_grigio_retro",
    "traffico_berlina_blu_retro", "traffico_camioncino_beige_retro",
]
# Stesso elenco caricato da Game::caricaSpriteFolla (game.cpp).
PUBBLICO_FILES = ["pubblico_a_giu", "pubblico_a_su", "pubblico_b_giu", "pubblico_b_su",
                  # gruppi di supporto alla partenza (Andrea 08/11)
                  "supporto_a_relax", "supporto_a_parla", "supporto_a_esulta",
                  "supporto_b_relax", "supporto_b_parla", "supporto_b_esulta",
                  # lo spettatore rapito dall'UFO (Andrea 29/12)
                  "rapito_fuma", "rapito_su"]

# Passate Adam7 (x0, y0, dx, dy): Sketch e altri programmi salvano PNG interlacciati.
ADAM7 = [(0, 0, 8, 8), (4, 0, 8, 8), (0, 4, 4, 8), (2, 0, 4, 4),
         (0, 2, 2, 4), (1, 0, 2, 2), (0, 1, 1, 2)]

def leggi_png(path):
    data = Path(path).read_bytes()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{path}: non e' un PNG")
    pos = 8
    idat = bytearray()
    ihdr = None
    while pos < len(data):
        (length,) = struct.unpack_from(">I", data, pos)
        ctype = data[pos + 4:pos + 8]
        cdata = data[pos + 8:pos + 8 + length]
        pos += 12 + length
        if ctype == b"IHDR":
            ihdr = cdata
        elif ctype == b"IDAT":
            idat += cdata
        elif ctype == b"IEND":
            break
    w, h, bd, ct, comp, filt, inter = struct.unpack(">IIBBBBB", ihdr)
    if bd != 8 or inter not in (0, 1) or ct not in (2, 6):
        raise ValueError(f"{path}: servono PNG 8-bit RGB/RGBA")
    raw = zlib.decompress(bytes(idat))
    bpp = 4 if ct == 6 else 3
    out = bytearray(w * h * 4)
    i = 0
    for x0, y0, dx, dy in (ADAM7 if inter else [(0, 0, 1, 1)]):
        pw = (w - x0 + dx - 1) // dx
        ph = (h - y0 + dy - 1) // dy
        if pw <= 0 or ph <= 0:
            continue
        stride = pw * bpp
        prev = bytearray(stride)
        for y in range(ph):
            f = raw[i]; i += 1
            line = bytearray(raw[i:i + stride]); i += stride
            if f > 4:
                raise ValueError(f"{path}: filtro {f} non supportato")
            for x in range(stride if f else 0):
                a = line[x - bpp] if x >= bpp else 0
                b = prev[x]
                if f == 1:
                    pr = a
                elif f == 2:
                    pr = b
                elif f == 3:
                    pr = (a + b) >> 1
                else:
                    c = prev[x - bpp] if x >= bpp else 0
                    p = a + b - c
                    pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                    pr = a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)
                line[x] = (line[x] + pr) & 0xFF
            prev = line
            for x in range(pw):
                o = ((y0 + y * dy) * w + x0 + x * dx) * 4
                out[o:o + 3] = line[bpp * x:bpp * x + 3]
                out[o + 3] = line[bpp * x + 3] if ct == 6 else 255
    return w, h, bytes(out)


def main():
    OUTDIR.mkdir(parents=True, exist_ok=True)
    n = 0
    for sponsor in SPONSOR:
        src = ASSETS / sponsor / "cartellone.png"
        if not src.exists():
            print(f"salta (manca): {src}")
            continue
        w, h, rgba = leggi_png(src)
        dst = OUTDIR / f"{sponsor}.sglraw"
        dst.parent.mkdir(parents=True, exist_ok=True)
        with open(dst, "wb") as f:
            f.write(MAGIC)
            f.write(struct.pack("<II", w, h))
            f.write(rgba)
        print(f"scritto {dst} ({w}x{h})")
        n += 1

    # Auto rivali (blocco RIV punto b): 7 modelli, uno per rivale (Andrea 29/10),
    # disegnati da @grafico e utente supremo Andrea in UFFICIO/Dipartimento Grafico/TOOLS/disegna_rivali.py.
    OUTDIR_RIVALE = PROJECT / "motore_nuovo" / "dati" / "sprite_raw" / "rivali"
    RIVALE_FILES = [
        "auto_rivale_rosso_retro", "auto_rivale_azzurro_retro",
        "auto_rivale_giallo_retro", "auto_rivale_verde_retro",
        "auto_rivale_bianco_retro", "auto_rivale_arancio_retro",
        "auto_rivale_viola_retro",
    ]
    ASSETS_RIVALE = PROJECT / "GRAFICA" / "sprite" / "rivali"
    for nome in RIVALE_FILES:
        src = ASSETS_RIVALE / (nome + ".png")
        if not src.exists():
            print(f"salta (manca): {src}")
            continue
        w, h, rgba = leggi_png(src)
        dst = OUTDIR_RIVALE / (nome + ".sglraw")
        dst.parent.mkdir(parents=True, exist_ok=True)
        with open(dst, "wb") as f:
            f.write(MAGIC)
            f.write(struct.pack("<II", w, h))
            f.write(rgba)
        print(f"scritto {dst} ({w}x{h})")
        n += 1
    # Traffico comune (Andrea 27/10): 4 veicoli, disegnati da @grafico e utente supremo Andrea
    # UFFICIO/Dipartimento Grafico/TOOLS/disegna_traffico.py.
    OUTDIR_TRAFFICO = PROJECT / "motore_nuovo" / "dati" / "sprite_raw" / "traffico"
    ASSETS_TRAFFICO = PROJECT / "GRAFICA" / "sprite" / "traffico"
    for nome in TRAFFICO_FILES:
        src = ASSETS_TRAFFICO / (nome + ".png")
        if not src.exists():
            print(f"salta (manca): {src}")
            continue
        w, h, rgba = leggi_png(src)
        dst = OUTDIR_TRAFFICO / (nome + ".sglraw")
        dst.parent.mkdir(parents=True, exist_ok=True)
        with open(dst, "wb") as f:
            f.write(MAGIC)
            f.write(struct.pack("<II", w, h))
            f.write(rgba)
        print(f"scritto {dst} ({w}x{h})")
        n += 1
    # Pubblico all'arrivo (Andrea 29/10), disegnato da @grafico e utente supremo Andrea
    # UFFICIO/Dipartimento Grafico/TOOLS/disegna_pubblico.py.
    OUTDIR_PUBBLICO = PROJECT / "motore_nuovo" / "dati" / "sprite_raw" / "pubblico"
    ASSETS_PUBBLICO = PROJECT / "GRAFICA" / "sprite" / "pubblico"
    for nome in PUBBLICO_FILES:
        src = ASSETS_PUBBLICO / (nome + ".png")
        if not src.exists():
            print(f"salta (manca): {src}")
            continue
        w, h, rgba = leggi_png(src)
        dst = OUTDIR_PUBBLICO / (nome + ".sglraw")
        dst.parent.mkdir(parents=True, exist_ok=True)
        with open(dst, "wb") as f:
            f.write(MAGIC)
            f.write(struct.pack("<II", w, h))
            f.write(rgba)
        print(f"scritto {dst} ({w}x{h})")
        n += 1
    print(f"convertiti {n} sprite in raw (sponsor {OUTDIR}, rivali {OUTDIR_RIVALE}, traffico {OUTDIR_TRAFFICO}, "
          f"pubblico {OUTDIR_PUBBLICO})")

if __name__ == "__main__":
    main()
