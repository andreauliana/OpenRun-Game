#!/usr/bin/env python3
"""G2 V49 - albero alternativo, una variante per livello (48x96).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
la palette dell'albero viene dal suo obj_albero.png, l'accento dal colore piu'
saturo del livello. Disegna una variante e salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_albero_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_albero.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_albero.py"
"""
from collections import Counter
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA" / "scenari"
USCITA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49"

LIVELLI = [
    "lv_01_neon",
    "lv_02_atomico",
    "lv_03_foglie",
    "lv_04_cromo",
    "lv_05_spray",
    "lv_06_desktop",
]

BAYER4 = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]
T = (0, 0, 0, 0)


def luminanza(c):
    r, g, b = c[:3]
    return 0.299 * r + 0.587 * g + 0.114 * b


def saturazione(c):
    r, g, b = c[:3]
    return max(r, g, b) - min(r, g, b)


def colori_png(png):
    img = Image.open(png).convert("RGBA")
    conta = Counter(px for px in img.get_flattened_data() if px[3] > 0)
    return [col for col, _ in conta.most_common(16)]


def ruoli(cartella):
    """Palette dell'albero per i toni; accento dal colore piu' saturo del livello."""
    propria = sorted(set(colori_png(cartella / "obj_albero.png")), key=luminanza)
    n = len(propria)

    def at(i):
        return propria[max(0, min(n - 1, i))]

    colori_livello = []
    for png in sorted(cartella.glob("*.png")):
        colori_livello.extend(colori_png(png))
    accento = max(colori_livello, key=saturazione)
    if saturazione(at(n - 1)) > saturazione(accento):
        accento = at(n - 1)
    return {
        "cont": at(0),
        "scuro": at(max(1, n // 4)),
        "medio": at(n // 2),
        "chiaro": at(n - 2),
        "lume": at(n - 1),
        "accento": accento,
    }


class Tela:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.img = Image.new("RGBA", (w, h), T)
        self.px = self.img.load()

    def p(self, x, y, col):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = col

    def rett(self, x0, y0, x1, y1, col):  # x1, y1 esclusi
        for y in range(max(0, y0), min(self.h, y1)):
            for x in range(max(0, x0), min(self.w, x1)):
                self.px[x, y] = col

    def ellisse(self, cx, cy, rx, ry, col):
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                if ((x + 0.5 - cx) / max(rx, 0.1)) ** 2 + ((y + 0.5 - cy) / max(ry, 0.1)) ** 2 <= 1.0:
                    self.p(x, y, col)

    def linea(self, x0, y0, x1, y1, col, spess=1):
        passi = max(abs(x1 - x0), abs(y1 - y0), 1)
        for k in range(passi + 1):
            x = round(x0 + (x1 - x0) * k / passi)
            y = round(y0 + (y1 - y0) * k / passi)
            for d in range(spess):
                self.p(x + d, y, col)

    def sfuma(self, da, a, b, y0, y1, soglia0=0.0, soglia1=1.0):
        """Sostituisce i pixel di colore `da` con un Bayer a/b che cresce da y0 a y1."""
        for y in range(self.h):
            f = min(1.0, max(0.0, (y - y0) / max(1, y1 - y0)))
            soglia = soglia0 + (soglia1 - soglia0) * f
            for x in range(self.w):
                if self.px[x, y] == da:
                    self.px[x, y] = b if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia else a

    def contorno(self, col):
        dentro = [[self.px[x, y][3] > 0 for x in range(self.w)] for y in range(self.h)]
        for y in range(self.h):
            for x in range(self.w):
                if dentro[y][x]:
                    continue
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    xx, yy = x + dx, y + dy
                    if 0 <= xx < self.w and 0 <= yy < self.h and dentro[yy][xx]:
                        self.px[x, y] = col
                        break


# --- una variante per livello --------------------------------------------


def albero_neon(r):
    """Palma neon: tronco ad anelli curvato, fronde piene con punte luminose."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    for y in range(28, 96):
        f = (96 - y) / 68
        x = 27 - int(6 * f * f)
        t.rett(x - 3, y, x + 4, y + 1, scuro)
        t.rett(x - 1, y, x + 2, y + 1, medio)
        if y % 6 == 0:
            t.rett(x - 3, y, x + 4, y + 1, chiaro)
        t.p(x + 4, y, r["cont"])
    cx, cy = 21, 28
    fronde = ((-24, -3), (-18, -9), (-10, -14), (-2, -16), (7, -14), (15, -9), (21, -2), (24, 6))
    for dx, dy in fronde:
        for k in range(24):
            f = k / 23
            x = cx + dx * f
            y = cy + dy * f + 17 * f * f
            sp = max(1, int(round(5 * (1 - f) + 1)))
            t.rett(int(x) - sp // 2, int(y), int(x) - sp // 2 + sp, int(y) + 2, medio)
            t.rett(int(x) - sp // 2, int(y) + 2, int(x) - sp // 2 + sp, int(y) + 3, scuro)
            if k % 3 == 0:
                t.p(int(x), int(y) - 1, chiaro)
    t.ellisse(cx + 3, cy + 2, 5, 4, scuro)
    t.p(cx, cy + 5, chiaro)
    t.p(cx + 6, cy + 5, chiaro)
    t.contorno(r["cont"])
    return t


def albero_atomico(r):
    """Saguaro con tre braccia, coste, spine e fiore in cima."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    acc = r["accento"]
    t.rett(18, 22, 31, 96, medio)
    t.rett(18, 22, 21, 96, scuro)
    t.rett(29, 24, 31, 96, chiaro)
    t.ellisse(24, 20, 7, 5, medio)
    t.ellisse(22, 18, 5, 3, scuro)
    t.rett(25, 16, 28, 21, chiaro)
    for x0, y0, y1 in ((5, 36, 62), (35, 30, 56)):
        t.rett(x0, y0, x0 + 9, y1, medio)
        t.rett(x0, y0, x0 + 2, y1, scuro)
        t.ellisse(x0 + 4, y0, 4, 3, medio)
    t.rett(5, 56, 19, 62, medio)
    t.rett(5, 59, 19, 62, scuro)
    t.rett(30, 50, 44, 56, medio)
    t.rett(30, 53, 44, 56, scuro)
    for x in (21, 24, 27):
        for y in range(26, 92, 4):
            t.p(x, y, chiaro if x != 24 else scuro)
    for y in range(30, 90, 6):
        t.p(17, y, chiaro)
        t.p(31, y + 2, scuro)
    t.ellisse(24, 13, 5, 4, acc)
    t.ellisse(24, 13, 2, 2, chiaro)
    t.ellisse(11, 33, 3, 3, acc)
    t.contorno(r["cont"])
    return t


def albero_foglie(r):
    """Albero tondo pieno con frutti e liana, pochi toni netti."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    t.rett(21, 54, 28, 96, tr)
    t.rett(22, 54, 25, 96, medio)
    t.ellisse(24, 93, 12, 3, tr)
    clumps = ((24, 26, 19), (12, 40, 10), (37, 40, 10), (24, 12, 11), (16, 20, 12), (33, 21, 13))
    for cx, cy, rr in clumps:
        t.ellisse(cx, cy, rr, rr * 0.9, scuro)
    for cx, cy, rr in ((22, 25, 14), (13, 37, 8), (34, 37, 9), (24, 13, 8)):
        t.ellisse(cx, cy, rr, rr * 0.85, medio)
    for cx, cy, rr in ((18, 18, 8), (11, 32, 5), (29, 17, 6), (23, 8, 5)):
        t.ellisse(cx, cy, rr, rr * 0.8, chiaro)
    t.sfuma(medio, medio, scuro, 30, 46, 0.2, 0.8)
    for x, y in ((10, 26), (16, 10), (25, 6), (33, 16), (37, 30), (20, 34)):
        t.p(x, y, chiaro)
        t.p(x + 1, y, chiaro)
    for x, y in ((14, 30), (22, 18), (31, 25), (35, 35), (18, 38)):
        t.ellisse(x, y, 2, 2, r["accento"])
    for y in range(40, 68):
        t.p(32 + (1 if y > 54 else 0), y, tr)
    for x, y in ((31, 47), (33, 53), (31, 60)):
        t.p(x, y, medio)
    t.contorno(r["cont"])
    return t


def albero_cromo(r):
    """Conifera cromata a piani con lama di luce centrale e base neon."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    acc = r["accento"]
    t.rett(21, 70, 27, 96, r["cont"])
    t.rett(22, 70, 25, 96, medio)
    t.rett(22, 70, 23, 96, chiaro)
    piani = ((4, 22, 8), (20, 40, 13), (38, 60, 18), (56, 78, 22))
    for y0, y1, raggio in piani:
        for y in range(y0, y1):
            f = (y - y0) / max(1, y1 - y0 - 1)
            meta = int(raggio * f) + 2
            t.rett(24 - meta, y, 24 + meta, y + 1, medio)
            t.p(24 - meta, y, chiaro)
            t.p(24 + meta - 1, y, scuro)
        t.sfuma(medio, medio, scuro, y0 + (y1 - y0) // 2, y1, 0.0, 0.7)
        t.rett(24 - 1, y0 + 2, 24 + 2, y0 + 4, chiaro)
    for y in range(6, 92, 2):
        t.p(24, y, acc)
        if y < 58:
            t.p(23, y + 1, chiaro)
    t.ellisse(24, 90, 13, 2, acc)
    t.contorno(r["cont"])
    return t


def albero_spray(r):
    """Albero secco urbano: tronco storto, corvo, targa verniciata, foglie rade."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    nodi = ((25, 96), (22, 66), (27, 44), (23, 26), (26, 10))
    for (x0, y0), (x1, y1) in zip(nodi, nodi[1:]):
        t.linea(x0, y0, x1, y1, tr, 6)
        t.linea(x0 - 1, y0, x1 - 1, y1, medio, 3)
        t.linea(x0 - 2, y0, x1 - 2, y1, chiaro, 1)
    rami = ((25, 60, 5, 46), (25, 52, 43, 42), (26, 42, 7, 26),
            (24, 34, 41, 20), (24, 25, 13, 7), (27, 36, 32, 30))
    for x0, y0, x1, y1 in rami:
        t.linea(x0, y0, x1, y1, tr, 4)
        t.linea(x0, y0 - 1, x1, y1 - 1, medio, 2)
        t.linea(x0, y0 - 2, x1, y1 - 2, chiaro, 1)
        t.ellisse(x1, y1, 3, 2, medio)
        t.p(x1 - 1, y1 - 1, chiaro)
    for x, y in ((8, 30), (14, 12), (36, 20), (40, 44), (18, 20), (30, 32)):
        t.ellisse(x, y, 2, 1, r["accento"] if (x + y) % 3 == 0 else medio)
    t.rett(20, 70, 30, 77, r["accento"])
    t.rett(21, 71, 23, 74, chiaro)
    t.rett(26, 74, 29, 76, scuro)
    t.ellisse(37, 41, 3, 2, tr)
    t.p(40, 40, tr)
    t.p(36, 39, scuro)
    t.contorno(r["cont"])
    return t


def albero_desktop(r):
    """Albero icona stile sistema operativo: contorno netto, tinte piatte."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    t.rett(19, 52, 29, 96, tr)
    t.rett(20, 52, 25, 96, medio)
    t.rett(20, 52, 22, 96, chiaro)
    t.rett(17, 92, 33, 96, tr)
    for cx, cy, rr in ((24, 28, 20), (13, 41, 10), (35, 40, 10), (24, 12, 11)):
        t.ellisse(cx, cy, rr, rr * 0.92, tr)
    for cx, cy, rr in ((24, 28, 18), (13, 40, 8), (35, 39, 8), (24, 12, 9)):
        t.ellisse(cx, cy, rr, rr * 0.9, medio)
    for cx, cy, rr in ((18, 20, 10), (11, 35, 5), (29, 16, 6), (24, 7, 5)):
        t.ellisse(cx, cy, rr, rr * 0.85, chiaro)
    for y in range(28, 48):
        for x in range(10, 42):
            if t.px[x, y] == medio and (x + y) % 2 == 0 and y > 34:
                t.px[x, y] = scuro
    for x, y in ((12, 20), (18, 8), (30, 12), (36, 28), (26, 36)):
        t.rett(x, y, x + 2, y + 2, chiaro)
    t.rett(16, 34, 19, 37, r["accento"])
    t.rett(31, 22, 34, 25, r["accento"])
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": albero_neon,
    "lv_02_atomico": albero_atomico,
    "lv_03_foglie": albero_foglie,
    "lv_04_cromo": albero_cromo,
    "lv_05_spray": albero_spray,
    "lv_06_desktop": albero_desktop,
}


def foglio_confronto(righe):
    """Origine | variante per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 8, 6, 10, 3
    w = margine + barra + 4 + 48 + gap_coppia + 48 + margine
    h = margine + len(righe) * (96 + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (96 + gap_riga)
        x = margine
        for yy in range(y, y + 96):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y))
        foglio.alpha_composite(var, (x + barra + 4 + 48 + gap_coppia, y))
    return foglio


def main():
    righe = []
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        r = ruoli(cartella)
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_albero_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        originale = Image.open(cartella / "obj_albero.png").convert("RGBA")
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_albero.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
