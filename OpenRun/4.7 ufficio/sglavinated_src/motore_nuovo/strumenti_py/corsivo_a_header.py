#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Porta il corsivo di Andrea (GRAFICA/ui/font/corsivo/corsivo.png) in
motore_nuovo/src/render/font_corsivo.h. Lo lancia da solo CMake a ogni
compilazione; a mano, da qualunque cartella:
    python3 motore_nuovo/strumenti_py/corsivo_a_header.py
Nel PNG: bianco su nero, 1 pixel = 1 quadretto; START, PAUSE e WINNER una ogni
8 righe, alte 5 pixel (righe 1-5, 9-13, 17-21). Richiede Pillow. Se qualcosa non
va avvisa e lascia l'header com'era, senza fermare la compilazione."""
import os

RADICE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..")
PNG = os.path.join(RADICE, "GRAFICA/ui/font/corsivo/corsivo.png")
OUT = os.path.join(RADICE, "motore_nuovo/src/render/font_corsivo.h")
PAROLE, CELLA, RIGHE = ("START", "PAUSE", "WINNER"), 8, 5


def lettere(pieni):
    """Gruppi di pixel che si toccano (anche in diagonale), da sinistra a destra."""
    resto, gruppi = set(pieni), []
    while resto:
        coda, g = [resto.pop()], []
        while coda:
            x, y = coda.pop()
            g.append((x, y))
            for v in [(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1)]:
                if v in resto:
                    resto.remove(v)
                    coda.append(v)
        gruppi.append(g)
    return sorted(gruppi, key=lambda g: sum(x for x, _ in g) / len(g))


def main():
    from PIL import Image
    img = Image.open(PNG).convert("RGBA")
    if img.height < CELLA * (len(PAROLE) - 1) + 1 + RIGHE:
        raise ValueError("il PNG e' troppo basso")
    out = ["// SPDX-License-Identifier: MIT",
           "// GENERATO da motore_nuovo/strumenti_py/corsivo_a_header.py: non modificare a mano,",
           "// si disegna in GRAFICA/ui/font/corsivo/corsivo.png. Ogni cifra e' un quadretto",
           "// pieno e dice di quale lettera e' (1 = la prima); '.' = vuoto.",
           "#pragma once", '#include "core/types.h"', "", "namespace sgl {",
           "constexpr i32 CORSIVO_RIGHE = %d;" % RIGHE]
    esito = []
    for i, nome in enumerate(PAROLE):
        pieni = []
        for y in range(RIGHE):
            for x in range(img.width):
                r, g, b, a = img.getpixel((x, i * CELLA + 1 + y))
                if a >= 128 and r + g + b > 384:
                    pieni.append((x, y))
        if not pieni:
            raise ValueError(nome + " e' vuota")
        gruppi = lettere(pieni)
        if len(gruppi) > 9:
            raise ValueError("%s ha %d pezzi staccati, al massimo 9" % (nome, len(gruppi)))
        x0, x1 = min(x for x, _ in pieni), max(x for x, _ in pieni)
        righe = [["."] * (x1 - x0 + 1) for _ in range(RIGHE)]
        for n, g in enumerate(gruppi):
            for x, y in g:
                righe[y][x - x0] = str(n + 1)
        out += ["constexpr i32 CORSIVO_%s_LETTERE = %d;" % (nome, len(gruppi)),
                "constexpr const char* CORSIVO_%s[CORSIVO_RIGHE] = {" % nome,
                *['    "%s",' % "".join(r) for r in righe], "};"]
        esito.append("%s %d lettere" % (nome, len(gruppi)))
    testo = "\n".join(out + ["} // namespace sgl", ""])
    vecchio = open(OUT, encoding="utf-8").read() if os.path.exists(OUT) else ""
    if testo != vecchio:
        with open(OUT, "w", encoding="utf-8") as f:
            f.write(testo)
        print("corsivo aggiornato: " + ", ".join(esito))


if __name__ == "__main__":
    try:
        main()
    except Exception as e:  # la compilazione va avanti con l'header di prima
        print("ATTENZIONE corsivo non aggiornato: %s" % e)
