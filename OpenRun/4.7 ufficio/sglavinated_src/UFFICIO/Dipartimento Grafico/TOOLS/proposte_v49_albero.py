#!/usr/bin/env python3
"""G2 V49 - albero alternativo, una variante per livello (48x96).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/ per
prendere la palette del livello, disegna una variante dell'albero e salva:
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


def palette_livello(cartella):
    """Colori usati dai PNG oggetti del livello, dal piu' frequente."""
    conta = Counter()
    for png in sorted(cartella.glob("*.png")):
        img = Image.open(png).convert("RGBA")
        for px in img.getdata():
            if px[3] > 0:
                conta[px] += 1
    return [col for col, _ in conta.most_common(16)]


def ruoli(cols):
    """Ruoli stabili per luminanza; l'accento e' il colore piu' saturo."""
    cols = sorted(set(cols), key=luminanza)
    n = len(cols)

    def at(i):
        return cols[max(0, min(n - 1, i))]

    return {
        "cont": at(0),
        "scuro": at(max(1, n // 4)),
        "medio": at(n // 2),
        "chiaro": at(n - 2),
        "lume": at(n - 1),
        "accento": max(cols, key=saturazione),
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
    """Palma neon con tronco curvo e fronde piene."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    for y in range(28, 96):
        f = (96 - y) / 68
        x = 26 - int(7 * f * f)
        t.rett(x - 2, y, x + 3, y + 1, tr)
        if y % 6 == 0:
            t.rett(x - 2, y, x + 3, y + 1, chiaro)
        t.p(x + 3, y, medio)
    cx, cy = 19, 27
    for dx, dy in ((-22, -2), (-16, -8), (-8, -12), (0, -14), (8, -12), (16, -7), (22, 0)):
        for k in range(19):
            f = k / 18
            x = cx + int(dx * f)
            y = cy + int(dy * f) + int(15 * f * f)
            spess = 3 if f < 0.65 else 2
            t.rett(x - 1, y, x - 1 + spess, y + 2, medio)
            t.rett(x - 1, y + 2, x - 1 + spess, y + 3, scuro)
            if k % 4 == 0:
                t.p(x, y - 1, chiaro)
    t.ellisse(cx + 3, cy + 1, 5, 3, scuro)
    t.p(cx - 2, cy + 4, chiaro)
    t.p(cx + 4, cy + 4, chiaro)
    t.contorno(r["cont"])
    return t


def albero_atomico(r):
    """Saguaro con tre braccia, coste, spine e fiore atomico in cima."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    acc = r["accento"]
    t.rett(18, 20, 31, 96, medio)
    t.rett(18, 20, 21, 96, scuro)
    t.rett(29, 22, 31, 96, chiaro)
    t.ellisse(24, 19, 6, 5, medio)
    # braccia con gomito
    for x0, y0, y1, verso in ((5, 36, 60, 1), (35, 30, 54, -1)):
        t.rett(x0, y0, x0 + 8, y1, medio)
        t.rett(x0, y0, x0 + 2, y1, scuro)
        t.rett(min(x0, x0 + verso * 8), y1 - 6, max(x0, x0 + verso * 8) + 8, y1, medio)
        t.ellisse(x0 + 4, y0, 4, 3, medio)
    # coste e spine
    for x in (22, 26, 29):
        for y in range(24, 92, 4):
            t.p(x, y, chiaro if x != 26 else scuro)
    for y in range(28, 90, 6):
        t.p(17, y, chiaro)
        t.p(31, y + 2, scuro)
    # fiore grande + orbita atomica
    t.ellisse(24, 14, 4, 4, acc)
    t.ellisse(24, 14, 2, 2, chiaro)
    for x in range(12, 37):
        if (x - 24) % 2 == 0:
            t.p(x, 14 + (1 if x % 4 else -1), acc)
    t.p(13, 13, chiaro)
    t.p(35, 15, chiaro)
    t.ellisse(40, 28, 2, 2, acc)
    t.contorno(r["cont"])
    return t


def albero_foglie(r):
    """Albero tondo pieno con frutti e liana."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    t.rett(21, 54, 28, 96, tr)
    t.rett(21, 54, 23, 96, medio)
    t.ellisse(24, 93, 12, 3, tr)
    clumps = ((24, 26, 19), (12, 40, 10), (37, 40, 10), (24, 12, 11), (16, 20, 12), (33, 21, 13))
    for cx, cy, rr in clumps:
        t.ellisse(cx, cy, rr, rr * 0.9, scuro)
    t.sfuma(scuro, scuro, medio, 6, 44, 0.15, 0.75)
    for cx, cy, rr in ((22, 24, 13), (13, 37, 7), (34, 37, 8), (24, 13, 7)):
        t.ellisse(cx, cy, rr, rr * 0.85, medio)
    t.sfuma(medio, medio, chiaro, 8, 30, 0.1, 0.5)
    for x, y in ((10, 26), (16, 10), (25, 7), (33, 16), (37, 30), (20, 34)):
        t.p(x, y, chiaro)
        t.p(x + 1, y, chiaro)
    for x, y in ((14, 30), (22, 18), (31, 25), (35, 35), (18, 38)):
        t.ellisse(x, y, 2, 2, r["accento"])
    # liana
    for y in range(40, 68):
        t.p(32 + (1 if y > 54 else 0), y, tr)
    for x, y in ((31, 47), (33, 53), (31, 60)):
        t.p(x, y, medio)
    t.contorno(r["cont"])
    return t


def albero_cromo(r):
    """Conifera cromata a piani con lama di luce centrale."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    acc = r["accento"]
    t.rett(21, 74, 27, 96, r["cont"])
    t.rett(23, 74, 25, 96, medio)
    piani = ((4, 22, 9), (20, 42, 14), (38, 62, 19), (56, 80, 23))
    for y0, y1, raggio in piani:
        for y in range(y0, y1):
            f = (y - y0) / max(1, y1 - y0 - 1)
            meta = int(raggio * f) + 2
            t.rett(24 - meta, y, 24 + meta, y + 1, medio)
            t.p(24 - meta, y, chiaro)
            t.p(24 + meta - 1, y, scuro)
        t.sfuma(medio, medio, scuro, y0, y1, 0.1, 0.7)
        t.rett(24 - 1, y0 + 2, 24 + 2, y0 + 5, chiaro)
    # lama verticale di luce
    for y in range(5, 94, 2):
        t.p(24, y, acc)
        if y < 60:
            t.p(23, y + 1, chiaro)
    t.ellisse(24, 92, 14, 2, acc)
    t.contorno(r["cont"])
    return t


def albero_spray(r):
    """Albero secco urbano: tronco storto, corvo, targa verniciata, foglie rade."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    nodi = ((24, 96), (22, 66), (26, 44), (23, 26), (25, 12))
    for (x0, y0), (x1, y1) in zip(nodi, nodi[1:]):
        t.linea(x0, y0, x1, y1, tr, 5)
        t.linea(x0 - 1, y0, x1 - 1, y1, medio, 2)
    rami = ((24, 58, 6, 44), (24, 50, 42, 40), (25, 40, 8, 24), (24, 32, 40, 18), (24, 24, 14, 8))
    for x0, y0, x1, y1 in rami:
        t.linea(x0, y0, x1, y1, tr, 3)
        t.linea(x0, y0 - 1, x1, y1 - 1, medio, 1)
        t.ellisse(x1, y1, 3, 2, medio)
        t.p(x1 - 1, y1 - 1, chiaro)
    for x, y in ((8, 30), (14, 12), (36, 20), (40, 44), (18, 20)):
        t.ellisse(x, y, 2, 1, r["accento"] if (x + y) % 3 == 0 else medio)
    # targa verniciata sul tronco
    t.rett(20, 70, 29, 76, r["accento"])
    t.rett(21, 71, 23, 73, chiaro)
    t.rett(25, 73, 28, 75, scuro)
    # corvo
    t.ellisse(37, 39, 3, 2, tr)
    t.p(40, 38, tr)
    t.p(36, 37, scuro)
    t.contorno(r["cont"])
    return t


def albero_desktop(r):
    """Albero icona stile sistema operativo: contorno netto, trama ordinata."""
    t = Tela(48, 96)
    scuro, medio, chiaro = r["scuro"], r["medio"], r["chiaro"]
    tr = r["cont"]
    t.rett(20, 52, 28, 96, tr)
    t.rett(21, 52, 24, 96, medio)
    t.rett(20, 90, 30, 96, tr)
    t.rett(17, 92, 33, 96, tr)
    for cx, cy, rr in ((24, 28, 19), (13, 41, 10), (35, 40, 10), (24, 13, 10)):
        t.ellisse(cx, cy, rr, rr * 0.92, tr)
    for cx, cy, rr in ((24, 28, 17), (13, 40, 8), (35, 39, 8), (24, 13, 8)):
        t.ellisse(cx, cy, rr, rr * 0.9, medio)
    t.sfuma(medio, medio, scuro, 18, 48, 0.05, 0.65)
    t.sfuma(scuro, scuro, chiaro, 8, 24, 0.0, 0.35)
    for x, y in ((12, 20), (18, 8), (30, 12), (36, 28), (26, 36)):
        t.rett(x, y, x + 2, y + 2, chiaro)
    t.rett(16, 34, 18, 36, r["accento"])
    t.rett(31, 22, 33, 24, r["accento"])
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
    foglio = Image.new("RGBA", (w, h), (18, 18, 24, 255))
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
        r = ruoli(palette_livello(cartella))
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
