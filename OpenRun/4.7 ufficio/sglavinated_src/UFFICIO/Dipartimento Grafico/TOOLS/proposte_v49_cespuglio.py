#!/usr/bin/env python3
"""G2 V49 - cespuglio alternativo, una variante per livello (40x24).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
i toni del cespuglio vengono dal suo obj_cespuglio.png, l'accento dagli altri
oggetti del livello. Disegna una variante per livello e salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_cespuglio_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_cespuglio.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_cespuglio.py"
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


def e_puro(c):
    """Colore saturo puro o quasi, tipo (255,0,0): da non usare nei disegni."""
    r, g, b = c[:3]
    return max(r, g, b) >= 240 and max(r, g, b) - min(r, g, b) >= 200


def ruoli(cartella):
    """Toni del cespuglio + accento caldo del livello."""
    png = cartella / "obj_cespuglio.png"
    img = Image.open(png).convert("RGBA")
    w, h = img.size
    basso = Counter(
        img.getpixel((x, y)) for y in range(h // 2, h) for x in range(w)
        if img.getpixel((x, y))[3] > 0
    )
    propria = colori_png(png)
    toni = sorted(set(propria), key=luminanza)
    scuro, chiaro = toni[0], toni[-1]
    medio = basso.most_common(1)[0][0]  # colore del corpo in basso, non i puntini
    if medio == scuro and len(toni) > 1:
        medio = next(c for c in toni if c != scuro)
    colori_livello = []
    for p in sorted(cartella.glob("*.png")):
        colori_livello.extend(colori_png(p))
    candidati = [c for c in colori_livello if not e_puro(c)] or colori_livello
    accenti = [c for c in candidati if c not in propria]
    accento = max(accenti or candidati, key=saturazione)

    def e_verde(c):
        rosso, verde, blu = c[:3]
        return verde > rosso + 20 and verde > blu + 20

    non_verdi = [c for c in candidati if not e_verde(c)]

    def punteggio_caldo(c):
        rosso, verde, _blu = c[:3]
        return (saturazione(c) >= 40, rosso - verde, saturazione(c))

    caldo = max(non_verdi or candidati, key=punteggio_caldo)
    rosa = max(candidati, key=lambda c: min(c[0], c[2]) - c[1])
    return {
        "cont": scuro,
        "scuro": scuro,
        "medio": medio,
        "chiaro": chiaro,
        "accento": accento,
        "caldo": caldo,
        "rosa": rosa,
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

    def linea(self, x0, y0, x1, y1, col):
        passi = max(abs(x1 - x0), abs(y1 - y0), 1)
        for k in range(passi + 1):
            self.p(round(x0 + (x1 - x0) * k / passi), round(y0 + (y1 - y0) * k / passi), col)

    def su(self, x0, y0, x1, y1, col):
        """Ricolora solo i pixel gia' opachi (dentro la sagoma)."""
        for y in range(max(0, y0), min(self.h, y1)):
            for x in range(max(0, x0), min(self.w, x1)):
                if self.px[x, y][3] > 0:
                    self.px[x, y] = col

    def sfuma(self, a, b, y0, y1, soglia0=0.0, soglia1=1.0):
        """Sostituisce i pixel di colore `a` con un Bayer a/b che cresce da y0 a y1."""
        for y in range(self.h):
            f = min(1.0, max(0.0, (y - y0) / max(1, y1 - y0)))
            soglia = soglia0 + (soglia1 - soglia0) * f
            for x in range(self.w):
                if self.px[x, y] == a:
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


def toni(r):
    return r["scuro"], r["medio"], r["chiaro"]


# --- una variante per livello --------------------------------------------


def cespuglio_neon(r):
    """Cespuglio pastello luminoso: masse tonde, bordo luce e puntini neon."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((8, 16, 7, 6), (20, 12, 10, 8), (32, 16, 7, 6), (14, 19, 9, 5), (27, 19, 9, 5)):
        t.ellisse(cx, cy, rx, ry, medio)
    t.sfuma(medio, scuro, 15, 24, 0.15, 0.95)
    for cx, cy, rx, ry in ((9, 12, 4, 3), (20, 8, 6, 4), (31, 13, 3, 2)):
        t.ellisse(cx, cy, rx, ry, chiaro)
    for x, y in ((5, 13), (13, 7), (22, 4), (28, 10), (35, 14), (17, 15), (24, 17)):
        t.p(x, y, r["accento"])
    for x, y in ((8, 8), (18, 10), (30, 17)):
        t.p(x, y, r["caldo"])
    t.contorno(r["cont"])
    return t


def cespuglio_atomico(r):
    """Cespuglio di cromature: coste metalliche a segmenti e bacche rubino."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((9, 15, 8, 7), (20, 11, 11, 8), (31, 15, 8, 7)):
        t.ellisse(cx, cy, rx, ry, medio)
    for x in range(3, 38, 5):
        t.su(x, 4, x + 1, 23, scuro)
        t.su(x + 1, 4, x + 2, 23, chiaro)
    t.su(2, 9, 38, 10, chiaro)
    t.sfuma(medio, scuro, 14, 22, 0.2, 0.9)
    for x, y in ((10, 7), (21, 4), (30, 8), (15, 13), (26, 12)):
        t.ellisse(x, y, 1, 1, r["caldo"])
    t.contorno(r["cont"])
    return t


def cespuglio_foglie(r):
    """Cespuglio di foglie piene: strati verdi, punte di foglia e frutti."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((8, 16, 8, 7), (20, 12, 11, 9), (32, 16, 8, 7), (14, 20, 10, 4), (27, 20, 10, 4)):
        t.ellisse(cx, cy, rx, ry, scuro)
    for cx, cy, rx, ry in ((9, 14, 6, 5), (20, 10, 8, 6), (31, 14, 5, 4)):
        t.ellisse(cx, cy, rx, ry, medio)
    for cx, cy, rx, ry in ((8, 11, 3, 2), (19, 7, 4, 3), (30, 11, 2, 2)):
        t.ellisse(cx, cy, rx, ry, chiaro)
    for x, y in ((5, 8), (13, 3), (23, 2), (32, 7), (36, 11)):
        t.linea(x, y + 5, x, y, chiaro)
        t.p(x - 1, y + 2, medio)
    t.sfuma(medio, scuro, 15, 23, 0.2, 0.95)
    for x, y in ((11, 16), (21, 13), (29, 17), (17, 19)):
        t.p(x, y, r["caldo"])
    t.contorno(r["cont"])
    return t


def cespuglio_cromo(r):
    """Cespuglio notturno: sagoma scura, cresta neon al tramonto e luci sparse."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((9, 17, 8, 6), (20, 14, 10, 8), (31, 17, 8, 6)):
        t.ellisse(cx, cy, rx, ry, scuro)
    for cx, cy, rx, ry in ((10, 14, 5, 3), (20, 11, 7, 4), (30, 14, 4, 2)):
        t.ellisse(cx, cy, rx, ry, medio)
    t.sfuma(medio, scuro, 11, 21, 0.1, 0.8)
    for x in range(40):  # cresta: primo pixel opaco di ogni colonna
        for y in range(24):
            if t.px[x, y][3] > 0:
                t.px[x, y] = chiaro if (x // 2) % 2 else r["caldo"]
                break
    for x, y in ((8, 18), (15, 20), (24, 18), (30, 21), (19, 16)):  # luci sparse
        if t.px[x, y][3] > 0:
            t.px[x, y] = chiaro
    t.contorno(r["cont"])
    return t


def cespuglio_spray(r):
    """Cespuglio urbano: foschia in alto, tag graffiti e gocce."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((8, 16, 7, 6), (20, 12, 10, 8), (32, 16, 7, 6), (14, 19, 9, 5), (27, 19, 9, 5)):
        t.ellisse(cx, cy, rx, ry, medio)
    t.sfuma(medio, scuro, 13, 23, 0.15, 0.9)
    for y in range(3, 12):  # foschia
        for x in range(2, 38):
            if t.px[x, y][3] > 0 and (x + y) % 5 == 0:
                t.px[x, y] = chiaro
    for x in range(13, 27):  # tag
        y = 15 + (x % 3)
        if t.px[x, y][3] > 0:
            t.px[x, y] = r["rosa"]
        if x % 2 and t.px[x, y + 1][3] > 0:
            t.px[x, y + 1] = chiaro
    for x, y0 in ((15, 17), (21, 18), (24, 16)):  # gocce
        for y in range(y0, min(23, y0 + 4)):
            if t.px[x, y][3] > 0:
                t.px[x, y] = r["rosa"]
    t.contorno(r["cont"])
    return t


def cespuglio_desktop(r):
    """Cespuglio icona di sistema: tinte piatte, scacchiera e cursore."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    for cx, cy, rx, ry in ((8, 15, 8, 7), (20, 11, 11, 8), (32, 15, 8, 7)):
        t.ellisse(cx, cy, rx, ry, medio)
    for y in range(16, 24):
        for x in range(40):
            if t.px[x, y][3] > 0 and (x + y) % 2 == 0:
                t.px[x, y] = scuro
    for cx, cy, rx, ry in ((9, 11, 5, 3), (20, 7, 6, 3), (31, 11, 4, 2)):
        t.ellisse(cx, cy, rx, ry, chiaro)
    for x, y in ((13, 13), (26, 10), (33, 16)):
        t.rett(x, y, x + 2, y + 2, r["rosa"])
    for k in range(5):  # cursore
        t.rett(30 + k, 3 + k, 32 + k, 4 + k, r["cont"])
        t.rett(31 + k, 6 + k, 32 + k, 7 + k, chiaro)
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": cespuglio_neon,
    "lv_02_atomico": cespuglio_atomico,
    "lv_03_foglie": cespuglio_foglie,
    "lv_04_cromo": cespuglio_cromo,
    "lv_05_spray": cespuglio_spray,
    "lv_06_desktop": cespuglio_desktop,
}


def foglio_confronto(righe):
    """Origine | variante per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 6, 5, 8, 3
    w = margine + barra + 4 + 40 + gap_coppia + 40 + margine
    h = margine + len(righe) * (24 + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (24 + gap_riga)
        x = margine
        for yy in range(y, y + 24):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y))
        foglio.alpha_composite(var, (x + barra + 4 + 40 + gap_coppia, y))
    return foglio


def main():
    righe = []
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        r = ruoli(cartella)
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_cespuglio_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        originale = Image.open(cartella / "obj_cespuglio.png").convert("RGBA")
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_cespuglio.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
