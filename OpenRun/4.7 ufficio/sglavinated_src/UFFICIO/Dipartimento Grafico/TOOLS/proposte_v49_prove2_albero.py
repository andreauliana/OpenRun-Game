#!/usr/bin/env python3
"""G6 V49 - prove 2 albero, una variante per livello (48x96).

Idea diversa dalla G2 (proposte_v49/<livello>/obj_albero_alt.png):
  lv_01 salice neon (fronde-luce appese), lv_02 sfera atomica su asta,
  lv_03 palma caraibica, lv_04 topiario cromo a due sfere,
  lv_05 pioppo urbano con graffiti, lv_06 albero a cartelle.
Stesse dimensioni dell'originale, base appoggiata all'ultima riga,
palette del livello (toni presi dal suo obj_albero.png) e dithering Bayer.
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_prove2_albero.py"
"""
from collections import Counter
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA" / "scenari"
USCITA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"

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
    conta = Counter(px for px in img.getdata() if px[3] > 0)
    return [col for col, _ in conta.most_common(16)]


def e_marrone(c):
    r, g, b = c[:3]
    return r >= g >= b and r > 40 and r - b >= 12


def ruoli(cartella):
    """Chioma e tronco dai colori dell'originale, accento dal livello."""
    propria = colori_png(cartella / "obj_albero.png")
    principale = propria[:8]
    tronco = [c for c in principale if e_marrone(c)]
    chioma = [c for c in principale if c not in tronco and saturazione(c) >= 20]
    if len(chioma) < 3:
        chioma = [c for c in principale if c not in tronco]
    if len(chioma) < 3:
        chioma = sorted(set(chioma + tronco[-2:]), key=luminanza)
    if not tronco:
        tronco = chioma
    chioma = sorted(chioma, key=luminanza)
    tronco = sorted(tronco, key=luminanza)
    medio = min(chioma, key=lambda c: principale.index(c) if c in principale else 99)
    colori_livello = []
    for png in sorted(cartella.glob("*.png")):
        colori_livello.extend(colori_png(png))
    accenti = [c for c in colori_livello if c not in principale]
    fuori = [c for c in propria if c not in chioma and c not in tronco]
    accento = None
    if fuori and saturazione(max(fuori, key=saturazione)) >= 40:
        accento = max(fuori, key=saturazione)
    if accento is None:
        accento = max(accenti or colori_livello, key=saturazione)

    def e_verde(c):
        rosso, verde, blu = c[:3]
        return verde > rosso + 20 and verde > blu + 20

    non_verdi = [c for c in colori_livello if not e_verde(c)]

    def punteggio_caldo(c):
        rosso, verde, _blu = c[:3]
        return (saturazione(c) >= 40, rosso - verde, saturazione(c))

    caldo = max(non_verdi or colori_livello, key=punteggio_caldo)
    return {
        "cont": min(propria, key=luminanza),
        "lume": max(propria, key=luminanza),
        "chioma": chioma,
        "medio": medio,
        "tronco": tronco,
        "accento": accento,
        "caldo": caldo,
    }


class Tela:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.img = Image.new("RGBA", (w, h), T)
        self.px = self.img.load()

    def p(self, x, y, col):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = col

    def dentro(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h and self.px[x, y][3] > 0

    def rett(self, x0, y0, x1, y1, col):  # x1, y1 esclusi
        for y in range(max(0, y0), min(self.h, y1)):
            for x in range(max(0, x0), min(self.w, x1)):
                self.px[x, y] = col

    def ellisse(self, cx, cy, rx, ry, col):
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                if ((x + 0.5 - cx) / max(rx, 0.1)) ** 2 + ((y + 0.5 - cy) / max(ry, 0.1)) ** 2 <= 1.0:
                    self.p(x, y, col)

    def anello(self, cx, cy, rx, ry, col):
        """Bordo dell'ellisse (1 px)."""
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                d = ((x + 0.5 - cx) / max(rx, 0.1)) ** 2 + ((y + 0.5 - cy) / max(ry, 0.1)) ** 2
                di = ((x + 0.5 - cx) / max(rx - 1.6, 0.1)) ** 2 + ((y + 0.5 - cy) / max(ry - 1.6, 0.1)) ** 2
                if d <= 1.0 and di > 1.0:
                    self.p(x, y, col)

    def linea(self, x0, y0, x1, y1, col, spess=1):
        passi = max(abs(x1 - x0), abs(y1 - y0), 1)
        for k in range(passi + 1):
            x = round(x0 + (x1 - x0) * k / passi)
            y = round(y0 + (y1 - y0) * k / passi)
            for d in range(spess):
                self.p(x + d, y, col)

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


def sfuma_sotto(t, da, a, b, y0, y1, k0=0.0, k1=1.0):
    """Pixel `da` sotto y0..y1 diventano Bayer a/b con soglia crescente."""
    for y in range(max(0, y0), min(t.h, y1)):
        f = min(1.0, max(0.0, (y - y0) / max(1, y1 - y0)))
        soglia = k0 + (k1 - k0) * f
        for x in range(t.w):
            if t.px[x, y] == da:
                t.px[x, y] = b if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia else a


def sfera(t, cx, cy, r, chiaro, medio, scuro):
    """Sfera con luce dall'alto a sinistra, bande ditherate Bayer."""
    for y in range(cy - r - 1, cy + r + 2):
        for x in range(cx - r - 1, cx + r + 2):
            dx = (x + 0.5 - cx) / r
            dy = (y + 0.5 - cy) / r
            if dx * dx + dy * dy > 1.0:
                continue
            luce = (-dx * 0.7 - dy * 0.7 + 1.4) / 2.8
            q = luce + (BAYER4[y % 4][x % 4] - 7.5) / 72.0
            col = chiaro if q > 0.66 else (medio if q > 0.34 else scuro)
            if -0.6 < dx < -0.15 and -0.6 < dy < -0.15:
                col = chiaro
            t.px[x, y] = col


def toni(r):
    ch, tr = r["chioma"], r["tronco"]
    return (ch[0], r["medio"], ch[-1], tr[0], tr[-1])


# --- una variante per livello --------------------------------------------


def lv01_salice_neon(r):
    """Salice neon: tronco curvo, cupola luminosa, fronde-luce appese."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    acc = r["accento"]
    for y in range(42, 96):
        f = (95 - y) / 53.0
        x0 = 20 + int(6 * f * f)
        t.rett(x0, y, x0 + 6, y + 1, tr)
        t.rett(x0, y, x0 + 2, y + 1, trc)
        t.p(x0 + 5, y, scuro)
        if y % 7 == 0:
            t.rett(x0, y, x0 + 6, y + 1, scuro)
    cx, cy, rx, ry = 24, 36, 20, 13
    t.ellisse(cx, cy, rx, ry, medio)
    sfuma_sotto(t, medio, medio, scuro, cy, cy + ry + 1, 0.0, 0.9)
    for x in range(cx - rx, cx + rx + 1):
        for y in range(cy - ry, cy + 1):
            if t.dentro(x, y) and t.px[x, y] in (medio, scuro) and not t.dentro(x, y - 1):
                t.px[x, y] = chiaro
                break
    for x in range(cx - 17, cx + 18, 4):
        dy = ry * (max(0.0, 1 - ((x - cx) / float(rx)) ** 2)) ** 0.5
        y0 = int(cy + dy) + 1
        lung = 12 + (x * 13) % 15
        for k in range(lung):
            y = y0 + k
            t.p(x, y, medio)
            if k % 2 == 0:
                t.p(x + 1, y, scuro)
        t.rett(x - 1, y0 + lung, x + 2, y0 + lung + 2, acc)
        t.p(x, y0 + lung, chiaro)
    t.ellisse(cx, cy - ry - 5, 1, 3, acc)
    t.ellisse(cx, cy - ry - 5, 3, 1, acc)
    t.p(cx, cy - ry - 5, chiaro)
    t.contorno(r["cont"])
    return t


def lv02_sfera_atomico(r):
    """Sfera atomica su asta: zoccolo, asta costolata, orbita rubin."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    acc = r["caldo"]
    t.rett(17, 91, 31, 96, r["cont"])
    t.rett(18, 92, 30, 95, medio)
    t.rett(18, 92, 30, 93, chiaro)
    t.rett(22, 44, 27, 92, medio)
    t.rett(22, 44, 24, 92, chiaro)
    t.rett(26, 44, 27, 92, scuro)
    for y in range(48, 90, 6):
        t.rett(22, y, 27, y + 1, scuro)
        t.rett(22, y, 23, y + 1, chiaro)
    cx, cy, rr = 24, 26, 15
    t.anello(cx, cy + 2, 21, 6, acc)
    sfera(t, cx, cy, rr, chiaro, medio, scuro)
    for x in range(cx - rr, cx + rr + 1):
        dy = (rr * rr - (x - cx) ** 2) ** 0.5 if abs(x - cx) <= rr else 0
        if int(dy) >= 3:
            t.px[x, cy + 3] = scuro
            t.px[x, cy + 4] = scuro if (x % 2 == 0) else medio
    t.anello(cx, cy + 2, 21, 6, acc)
    t.linea(cx, cy - rr, cx, cy - rr - 5, medio, 2)
    t.rett(cx - 1, cy - rr - 8, cx + 2, cy - rr - 5, acc)
    t.p(cx, cy - rr - 7, chiaro)
    t.contorno(r["cont"])
    return t


def lv03_palma(r):
    """Palma caraibica: tronco anellato, fronde con lacinie, noci di cocco."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    for i in range(58):
        f = i / 57.0
        x = 17 + int(9 * f * f)
        y = 95 - i
        t.rett(x, y, x + 5, y + 1, tr)
        t.rett(x, y, x + 2, y + 1, trc)
        t.p(x + 4, y, scuro)
        if i % 6 == 0:
            t.rett(x, y, x + 5, y + 1, scuro)
            t.rett(x, y, x + 2, y + 1, tr)
    fx, fy = 28, 36
    fronde = ((-22, -4), (-18, -13), (-10, -19), (2, -21), (12, -16), (20, -7))
    for dx, dy in fronde:
        for k in range(24):
            f = k / 23.0
            x = int(fx + dx * f)
            y = int(fy + dy * f + 15 * f * f)
            sp = max(1, int(round(5 * (1 - f))))
            t.rett(x, y, x + sp, y + 1, medio)
            t.p(x, y + 1, scuro)
            if k % 2 == 0:
                t.p(x + sp // 2, y - 1, chiaro)
            if k % 3 == 2 and sp > 1:
                t.p(x + sp + 1, y + 2, scuro)
                t.p(x - 1, y + 2, scuro)
    for cx2, cy2 in ((26, 42), (31, 44), (24, 46)):
        t.ellisse(cx2, cy2, 2, 2, tr)
        t.p(cx2 - 1, cy2 - 1, trc)
    t.contorno(r["cont"])
    return t


def lv04_topiario_cromo(r):
    """Topiario cromo: basamento a griglia, palo, due sfere a specchio."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    acc = r["accento"]
    t.rett(15, 89, 34, 96, r["cont"])
    t.rett(16, 90, 33, 95, scuro)
    t.rett(16, 90, 33, 91, chiaro)
    for x in range(17, 33, 4):
        t.rett(x, 91, x + 1, 95, medio)
    t.rett(22, 46, 27, 90, medio)
    t.rett(22, 46, 23, 90, chiaro)
    t.rett(26, 46, 27, 90, scuro)
    sfera(t, 24, 30, 15, chiaro, medio, scuro)
    for x in range(9, 40):
        if t.dentro(x, 33):
            t.px[x, 33] = scuro
        if t.dentro(x, 34) and x % 2 == 0:
            t.px[x, 34] = scuro
    sfera(t, 24, 11, 5, chiaro, medio, scuro)
    t.p(22, 9, acc)
    t.p(27, 14, acc)
    t.contorno(r["cont"])
    return t


def lv05_pioppo_graffiti(r):
    """Pioppo urbano: chioma ragegolata ditherata, tag spray sul tronco."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    acc = r["accento"]
    for y in range(34, 96):
        f = (95 - y) / 61.0
        x0 = 21 - int(2 * f)
        w = 5 + (1 if f > 0.6 else 0)
        t.rett(x0, y, x0 + w, y + 1, tr)
        t.rett(x0, y, x0 + 2, y + 1, trc)
        t.p(x0 + w - 1, y, scuro)
        if y % 9 == 0:
            t.rett(x0 + 2, y, x0 + w, y + 1, scuro)
    for x in range(5, 43):
        dx = (x + 0.5 - 24) / 18.0
        if abs(dx) > 1:
            continue
        h = 16 * (1 - dx * dx) ** 0.5
        top = int(30 - h) + ((x * 7 + 5) % 5) - 2
        bot = int(30 + 11 * (1 - dx * dx) ** 0.5) + ((x * 11 + 3) % 4) - 1
        for y in range(max(0, top), min(96, bot)):
            if y <= top + 1 and x < 26:
                col = chiaro
            elif y > 31 and (BAYER4[y % 4][x % 4] + 0.5) / 16 < (y - 31) / float(max(1, bot - 31)):
                col = scuro
            else:
                col = medio
            t.p(x, y, col)
    t.rett(20, 60, 27, 72, r["cont"])
    t.rett(21, 61, 26, 71, acc)
    t.linea(21, 69, 25, 63, scuro, 1)
    t.linea(22, 63, 25, 69, scuro, 1)
    t.p(22, 66, chiaro)
    t.p(24, 65, chiaro)
    t.p(21, 61, chiaro)
    t.contorno(r["cont"])
    return t


def cartella(t, x, y, w, h, medio, chiaro, cont):
    t.rett(x, y - 3, x + 6, y, cont)
    t.rett(x + 1, y - 2, x + 5, y - 1, chiaro)
    t.rett(x, y, x + w, y + h, cont)
    t.rett(x + 1, y + 1, x + w - 1, y + h - 1, medio)
    t.rett(x + 1, y + 1, x + w - 1, y + 2, chiaro)


def lv06_albero_cartelle(r):
    """Albero a cartelle: cavo-tronco annodato, chioma di cartelle di sistema."""
    t = Tela(48, 96)
    scuro, medio, chiaro, tr, trc = toni(r)
    acc = r["accento"]
    for y in range(44, 96):
        x0 = 22 + (1 if (y // 10) % 2 else 0)
        t.rett(x0, y, x0 + 5, y + 1, r["cont"])
        t.rett(x0 + 1, y, x0 + 3, y + 1, tr)
        if y % 8 < 3:
            t.p(x0 + 1, y, trc)
        else:
            t.p(x0 + 3, y, scuro)
    t.rett(18, 92, 31, 96, r["cont"])
    t.rett(19, 93, 30, 95, tr)
    t.rett(19, 93, 30, 94, trc)
    for fx, fy in ((16, 30), (29, 28), (8, 43), (35, 43), (22, 17), (22, 41)):
        cartella(t, fx, fy, 14, 11, medio, chiaro, r["cont"])
    t.rett(39, 24, 42, 27, acc)
    t.p(40, 25, chiaro)
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": lv01_salice_neon,
    "lv_02_atomico": lv02_sfera_atomico,
    "lv_03_foglie": lv03_palma,
    "lv_04_cromo": lv04_topiario_cromo,
    "lv_05_spray": lv05_pioppo_graffiti,
    "lv_06_desktop": lv06_albero_cartelle,
}


def foglio_confronto(righe):
    """Origine | variante prove_2 per ogni livello, con barra del colore del livello."""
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
        cartella_liv = SCENARI / livello / "oggetti"
        r = ruoli(cartella_liv)
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_albero_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        originale = Image.open(cartella_liv / "obj_albero.png").convert("RGBA")
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_albero.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
