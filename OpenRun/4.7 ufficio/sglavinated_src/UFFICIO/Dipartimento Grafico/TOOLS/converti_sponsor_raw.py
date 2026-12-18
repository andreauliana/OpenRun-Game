#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# G4 (V49): riconverte i cartelloni sponsor di GRAFICA nei raw che il motore
# legge (motore_nuovo/dati/sprite_raw/sponsor/<id>_<stile>.sglraw) quando Andrea
# cambia un PNG in GRAFICA/sponsor/. Stesso formato di png_a_raw.py:
# "SGLR" + u32 LE w + u32 LE h + RGBA8888.
# Riscrive solo i raw il cui contenuto differisce dal PNG: i file gia' in regola
# non vengono toccati (mtime invariato). Scrittura atomica (tmp + os.replace),
# poi rilettura e confronto: VERIFICA-FALLITA -> exit 1.
# Un PNG illeggibile non ferma gli altri: PNG-ILLEGGIBILE, saltato, exit 1.
# Lanciare da qualunque cartella (radice ricavata dal percorso dello script):
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_sponsor_raw.py"
import os
import struct
import tempfile
from pathlib import Path
from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SPONSOR = RADICE / "GRAFICA/sponsor"
RAW = RADICE / "motore_nuovo/dati/sprite_raw/sponsor"

# Stesso elenco di motore_nuovo/strumenti_py/png_a_raw.py (7 sponsor x 3 stili).
SPONSOR_STILI = [
    ("curve_pericolose", ["neon", "atomico", "foglie"]),
    ("brinis_udine", ["neon", "atomico", "foglie"]),
    ("piston_high", ["neon", "atomico", "foglie"]),
    ("canna_bis", ["neon", "atomico", "foglie"]),
    ("slow_down", ["neon", "atomico", "foglie"]),
    ("erba_medica", ["neon", "atomico", "foglie"]),
    ("green_box", ["neon", "atomico", "foglie"]),
]


def leggi_png(png):
    """Byte SGLR attesi per il PNG, o (None, None) se PIL non lo legge."""
    try:
        with Image.open(png) as im:
            rgba = im.convert("RGBA")
            return b"SGLR" + struct.pack("<II", rgba.width, rgba.height) + rgba.tobytes(), rgba.size
    except (OSError, ValueError):
        return None, None


def scrivi_raw(dst, dati):
    """Scrittura atomica: tmp nella stessa cartella, poi os.replace."""
    dst.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp = tempfile.mkstemp(dir=str(dst.parent), prefix=dst.name + ".", suffix=".tmp")
    try:
        with os.fdopen(fd, "wb") as f:
            f.write(dati)
        os.replace(tmp, dst)
    except BaseException:
        if os.path.exists(tmp):
            os.unlink(tmp)
        raise


def main():
    RAW.mkdir(parents=True, exist_ok=True)
    aggiornati = 0
    errori = []
    mancanti = 0
    for sponsor, stili in SPONSOR_STILI:
        for stile in stili:
            png = SPONSOR / sponsor / f"cartellone_{stile}.png"
            dst = RAW / f"{sponsor}_{stile}.sglraw"
            if not png.exists():
                mancanti += 1
                print(f"MANCA-PNG {png}")
                continue
            dati, size = leggi_png(png)
            if dati is None:
                errori.append(png)
                print(f"PNG-ILLEGGIBILE {png}: non apribile da PIL, saltato")
                continue
            if dst.exists() and dst.read_bytes() == dati:
                continue
            scrivi_raw(dst, dati)
            if dst.read_bytes() != dati:
                errori.append(dst)
                print(f"VERIFICA-FALLITA {dst}")
                continue
            print(f"aggiornato {dst} ({size[0]}x{size[1]}) da {png}")
            aggiornati += 1
    print(f"raw sponsor aggiornati: {aggiornati}")
    print(f"png mancanti: {mancanti}")
    print(f"errori: {len(errori)}")
    return 0 if not errori else 1


if __name__ == "__main__":
    raise SystemExit(main())
