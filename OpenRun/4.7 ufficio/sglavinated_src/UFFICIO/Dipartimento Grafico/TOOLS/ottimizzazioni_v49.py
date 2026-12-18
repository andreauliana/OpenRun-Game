#!/usr/bin/env python3
"""G3 V49 - controlli di ottimizzazione, sola lettura.

Non modifica niente: elenca, per i PNG di GRAFICA/ e i raw di
motore_nuovo/dati/sprite_raw/:
  - PNG piu' grandi del necessario (bordi trasparenti) con la misura utile;
  - PNG con troppi colori (>16) o colori saturi puri;
  - PNG presenti ma non usati da GRAFICA/CATALOGO_GRAFICO.json;
  - voci di catalogo che puntano a file mancanti;
  - .sglraw senza PNG sorgente (scenari: regola obj_<nome>.png).

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/ottimizzazioni_v49.py"
"""
import json
from collections import Counter
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
GRAFICA = RADICE / "GRAFICA"
CATALOGO = GRAFICA / "CATALOGO_GRAFICO.json"
RAW = RADICE / "motore_nuovo" / "dati" / "sprite_raw"


def e_puro(c):
    r, g, b = c[:3]
    return max(r, g, b) >= 240 and max(r, g, b) - min(r, g, b) >= 200


def analizza_png(percorso):
    img = Image.open(percorso).convert("RGBA")
    w, h = img.size
    px = img.load()
    bbox = img.getbbox()
    colori = Counter(p for p in img.get_flattened_data() if p[3] > 0)
    puri = [c for c in colori if e_puro(c)]
    return {
        "dim": (w, h),
        "bbox": bbox,
        "colori": len(colori),
        "puri": puri,
    }


def main():
    catalogo = json.loads(CATALOGO.read_text())
    voci = catalogo.get("elementi", [])
    file_catalogo = set()
    raw_catalogo = set()
    for voce in voci:
        file = voce.get("file")
        if isinstance(file, str):
            file_catalogo.add(file)
        elif isinstance(file, list):
            file_catalogo.update(file)
        if voce.get("raw"):
            raw_catalogo.add(voce["raw"])
        for r in voce.get("raw_elenco", []):
            raw_catalogo.add(r)

    png = sorted(p for p in GRAFICA.rglob("*.png"))
    risultati = []
    for p in png:
        rel = str(p.relative_to(RADICE))
        dati = analizza_png(p)
        dati["file"] = rel
        risultati.append(dati)

    print("== BORDI VUOTI (PNG piu' grande del contenuto) ==")
    trovati = False
    for r in risultati:
        w, h = r["dim"]
        bbox = r["bbox"]
        if bbox is None:
            print("- %s: completamente trasparente" % r["file"])
            trovati = True
            continue
        x0, y0, x1, y1 = bbox
        if bbox != (0, 0, w, h):
            trovati = True
            print(
                "- %s: %dx%d, contenuto %dx%d in (%d,%d); bordi sx %d dx %d alto %d basso %d"
                % (r["file"], w, h, x1 - x0, y1 - y0, x0, y0, x0, w - x1, y0, h - y1)
            )
    if not trovati:
        print("- nessuno")

    print()
    print("== COLORI: piu' di 16 o saturi puri ==")
    trovati = False
    for r in risultati:
        if r["colori"] > 16 or r["puri"]:
            trovati = True
            note = []
            if r["colori"] > 16:
                note.append("%d colori (>16)" % r["colori"])
            if r["puri"]:
                note.append("saturi puri %s" % ", ".join(str(c) for c in r["puri"][:4]))
            print("- %s: %s" % (r["file"], "; ".join(note)))
    if not trovati:
        print("- nessuno")

    print()
    print("== PNG NON USATI DAL CATALOGO ==")
    trovati = False
    for r in risultati:
        if r["file"] not in file_catalogo:
            trovati = True
            riserva = " (riserva)" if "_bk" in r["file"] or "_og" in r["file"] else ""
            print("- %s%s" % (r["file"], riserva))
    if not trovati:
        print("- nessuno")

    print()
    print("== VOCI DI CATALOGO SENZA FILE ==")
    trovati = False
    for voce in voci:
        file = voce.get("file")
        if not file:
            continue
        elenco = file if isinstance(file, list) else [file]
        for f in elenco:
            if not (RADICE / f).is_file():
                trovati = True
                print("- %s: %s" % (voce.get("id"), f))
    if not trovati:
        print("- nessuna")

    print()
    print("== .SGLRAW SENZA PNG ==")
    trovati = False
    raw = sorted(p for p in RAW.rglob("*.sglraw"))
    for p in raw:
        rel = str(p.relative_to(RADICE))
        if p.parent.parent.name == "scenari":  # sprite_raw/scenari/<livello>/
            livello = p.parent.name
            nome = p.stem
            if nome == "skyline":
                atteso = GRAFICA / "scenari" / livello / "skyline.png"
            else:
                atteso = GRAFICA / "scenari" / livello / "oggetti" / ("obj_%s.png" % nome if livello != "comuni" else "%s.png" % nome)
            if not atteso.is_file():
                trovati = True
                print("- %s: manca %s" % (rel, atteso.relative_to(RADICE)))
        elif rel not in raw_catalogo:
            trovati = True
            print("- %s: non elencato nel catalogo" % rel)
    if not trovati:
        print("- nessuno")

    print()
    print("totale PNG in GRAFICA/: %d · raw in sprite_raw/: %d" % (len(png), len(raw)))


if __name__ == "__main__":
    main()
