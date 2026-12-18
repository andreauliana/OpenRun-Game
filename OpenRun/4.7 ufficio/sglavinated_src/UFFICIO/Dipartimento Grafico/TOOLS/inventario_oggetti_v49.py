#!/usr/bin/env python3
"""Inventario oggetti V49 (G1): sola lettura.

Elenca i PNG di GRAFICA/scenari/<livello>/oggetti/ e GRAFICA/scenari/comuni/oggetti/
con dimensioni, presenza del .sglraw corrispondente in motore_nuovo/dati/sprite_raw/
e gruppi di PNG identici byte per byte. Non scrive nulla.
"""
import hashlib
import struct
from pathlib import Path

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA" / "scenari"
RAW = RADICE / "motore_nuovo" / "dati" / "sprite_raw" / "scenari"


def dimensioni_png(percorso):
    with percorso.open("rb") as f:
        testa = f.read(24)
    if testa[:8] != b"\x89PNG\r\n\x1a\n":
        return None
    larghezza, altezza = struct.unpack(">II", testa[16:24])
    return larghezza, altezza


def sha12(percorso):
    return hashlib.sha256(percorso.read_bytes()).hexdigest()[:12]


def nome_raw(png):
    """obj_albero.png -> albero.sglraw ; barca.png -> barca.sglraw"""
    nome = png.stem
    if nome.startswith("obj_"):
        nome = nome[4:]
    return nome + ".sglraw"


def main():
    righe = []
    per_hash = {}
    for livello_dir in sorted(SCENARI.iterdir()):
        if not livello_dir.is_dir():
            continue
        oggetti = livello_dir / "oggetti"
        if not oggetti.is_dir():
            continue
        livello = livello_dir.name
        for png in sorted(oggetti.glob("*.png")):
            dim = dimensioni_png(png)
            h = sha12(png)
            raw = RAW / livello / nome_raw(png)
            righe.append(
                {
                    "livello": livello,
                    "png": png.name,
                    "dim": "%dx%d" % dim if dim else "?",
                    "raw": nome_raw(png),
                    "raw_ok": raw.is_file(),
                    "sha": h,
                }
            )
            per_hash.setdefault(h, []).append("%s/%s" % (livello, png.name))

    print("== TABELLA OGGETTI (livello x oggetto) ==")
    livello_corrente = None
    for r in righe:
        if r["livello"] != livello_corrente:
            livello_corrente = r["livello"]
            print()
            print("### %s" % livello_corrente)
            print("| oggetto | dimensioni | .sglraw | raw atteso | sha256 (12) |")
            print("|---|---|---|---|---|")
        print(
            "| %s | %s | %s | %s | %s |"
            % (
                r["png"],
                r["dim"],
                "si" if r["raw_ok"] else "NO",
                r["raw"],
                r["sha"],
            )
        )

    print()
    print("== GRUPPI IDENTICI BYTE PER BYTE ==")
    trovati = False
    for h, nomi in sorted(per_hash.items()):
        if len(nomi) > 1:
            trovati = True
            print("- %s : %s" % (h, ", ".join(nomi)))
    if not trovati:
        print("- nessuno")

    print()
    print("== COPIE DI RISERVA (_bk, _og) ==")
    riserve = [r for r in righe if "_bk" in r["png"] or "_og" in r["png"]]
    if not riserve:
        print("- nessuna")
    for r in riserve:
        print("- %s/%s (%s, raw %s)" % (r["livello"], r["png"], r["dim"], "si" if r["raw_ok"] else "NO"))

    print()
    print("totale PNG oggetti: %d" % len(righe))


if __name__ == "__main__":
    main()
