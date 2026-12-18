#!/usr/bin/env python3
"""G6 V49 - prove 2 ciuffo, una variante per livello (stesse dimensioni dell'originale).

Idea diversa dalla G2 (proposte_v49/<livello>/obj_ciuffo_alt.png):
  lv_01 fontana di fibre ottiche, lv_02 orbite atomiche su plinto,
  lv_03 foglia di canapa con fumo, lv_04 collina a griglia col tramonto,
  lv_05 vapore dalle grate industriali, lv_06 cartelle di sistema sul desktop.
Stesse dimensioni dell'originale, base appoggiata all'ultima riga,
palette del livello (toni presi dal suo obj_ciuffo.png) e dithering Bayer.
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_prove2_ciuffo.py"
"""
import math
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

W, H = 24, 12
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


def e_puro(c):
    """Colore saturo puro o quasi, tipo (255,0,0): da non usare nei disegni."""
    r, g, b = c[:3]
    return max(r, g, b) >= 240 and max(r, g, b) - min(r, g, b) >= 200


def ruoli(cartella):
    """Toni del ciuffo + accenti del livello."""
    png = cartella / "obj_ciuffo.png"
    img = Image.open(png).convert("RGBA")
    w, h = img.size
    basso = Counter(
        img.getpixel((x, y)) for y in range(h // 2, h) for x in range(w)
        if img.getpixel((x, y))[3] > 0
    )
    propria = colori_png(png)
    toni_png = sorted(set(propria), key=luminanza)
    scuro, chiaro = toni_png[0], toni_png[-1]
    medio = basso.most_common(1)[0][0]
    if medio == scuro and len(toni_png) > 1:
        medio = next(c for c in toni_png if c != scuro)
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
    lume = max(candidati, key=luminanza)
    return {
        "cont": scuro,
        "scuro": scuro,
        "medio": medio,
        "chiaro": chiaro,
        "accento": accento,
        "caldo": caldo,
        "rosa": rosa,
        "lume": lume,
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


def bezier2(t, p0, p1, p2, col, passi=20):
    """Curva quadratica: la fibra si gonfia verso il comando."""
    for k in range(passi + 1):
        f = k / passi
        u = 1 - f
        x = u * u * p0[0] + 2 * u * f * p1[0] + f * f * p2[0]
        y = u * u * p0[1] + 2 * u * f * p1[1] + f * f * p2[1]
        t.p(round(x), round(y), col)


def anello_ruotato(t, cx, cy, rx, ry, ang, col, passi=72):
    """Ellisse ruotata (orbita): un solo filo di 1 px."""
    ca, sa = math.cos(ang), math.sin(ang)
    for k in range(passi):
        th = 2 * math.pi * k / passi
        x = rx * math.cos(th)
        y = ry * math.sin(th)
        t.p(round(cx + x * ca - y * sa), round(cy + x * sa + y * ca), col)


def punto_orbita(cx, cy, rx, ry, ang, th):
    ca, sa = math.cos(ang), math.sin(ang)
    x = rx * math.cos(th)
    y = ry * math.sin(th)
    return round(cx + x * ca - y * sa), round(cy + x * sa + y * ca)


# --- una variante per livello --------------------------------------------


def lv01_fibra(r):
    """Fontana di fibre ottiche: cupola scura e punte pastello accese."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    acc, caldo = r["accento"], r["caldo"]
    # cupola base sull'ultima riga, ombra ditherata in basso
    t.ellisse(12, 11, 8, 2, scuro)
    t.su(4, 9, 21, 10, medio)
    t.sfuma(medio, scuro, 10, 12, 0.15, 0.8)
    # fibre che sbucano dalla cupola
    punte = [(3, 3), (6, 1), (9, 3), (12, 0), (15, 2), (18, 1), (21, 4)]
    for tx, ty in punte:
        ctrl = (12 + (tx - 12) * 0.7, (10 + ty) / 2 - 1.5)
        bezier2(t, (12, 10), ctrl, (tx, ty), medio)
    # punte accese con alone ditherato
    for i, (tx, ty) in enumerate(punte):
        col = acc if i % 2 == 0 else caldo
        t.p(tx, ty, col)
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            xx, yy = tx + dx, ty + dy
            if (0 <= xx < W and 0 <= yy < H and t.px[xx, yy][3] == 0
                    and (BAYER4[yy % 4][xx % 4] + 0.5) / 16 < 0.55):
                t.px[xx, yy] = medio
    t.contorno(r["cont"])
    return t


def lv02_orbite(r):
    """Ciuffo atomico: tre orbite con elettroni su un plinto a rivetti."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    caldo = r["caldo"]
    cx, cy, rx, ry = 12, 6, 9, 3.5
    for ang, col in ((0.0, medio), (math.pi / 3, chiaro), (2 * math.pi / 3, medio)):
        anello_ruotato(t, cx, cy, rx, ry, ang, col)
    # elettroni rubino
    for ang, th in ((0.0, 1.1), (math.pi / 3, 2.6), (2 * math.pi / 3, 4.2)):
        x, y = punto_orbita(cx, cy, rx, ry, ang, th)
        t.rett(x - 1, y, x + 1, y + 1, caldo)
    # nucleo
    t.ellisse(cx, cy, 2, 2, caldo)
    t.p(cx - 1, cy - 1, chiaro)
    # plinto sull'ultima riga
    t.rett(8, 10, 16, 12, scuro)
    t.rett(9, 10, 15, 11, medio)
    for x in (10, 12, 14):
        t.p(x, 10, chiaro)
    t.sfuma(medio, scuro, 11, 12, 0.3, 0.9)
    t.contorno(r["cont"])
    return t


def lv03_canapa(r):
    """Foglia di canapa a raggiera con fumo e zolla in base."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cx = 11.5
    # foglioline laterali: (y di base, angolo, lunghezza)
    foglioline = [(10, 16, 5), (9, 36, 6), (8, 56, 6), (7, 74, 5)]
    for verso in (1, -1):
        for by, ang, lung in foglioline:
            a = math.radians(ang)
            punti = []
            for k in range(lung + 1):
                punti.append((round(cx + verso * math.cos(a) * k), round(by - math.sin(a) * k)))
            for k, (x, y) in enumerate(punti):
                t.p(x, y, medio)
                t.p(x, y + 1, medio)
                if k % 2 == 0 and k >= 2:  # seghettatura
                    t.p(x + verso, y - 1, medio)
            for x, y in punti[: max(1, lung // 2)]:  # luce sul filo superiore
                if 0 <= y - 1 < H and t.px[x, y - 1][3] == 0:
                    t.px[x, y - 1] = chiaro
    # foglia centrale
    t.rett(11, 1, 13, 7, medio)
    for y in range(1, 7):
        t.p(11, y, chiaro)
    for k, y in enumerate(range(2, 7, 2)):
        t.p(13 if k % 2 else 10, y, medio)
    t.p(11, 0, chiaro)
    # stelo e zolla sull'ultima riga
    t.rett(11, 6, 13, 12, scuro)
    t.ellisse(12, 11, 5, 1, scuro)
    t.su(7, 10, 17, 11, medio)
    t.sfuma(medio, scuro, 11, 12, 0.3, 0.9)
    # fumo: due spirali sopra la foglia
    spirali = (((5, 4), (4, 3), (5, 2), (4, 1)), ((18, 4), (19, 3), (18, 2), (19, 1)))
    for i, punti in enumerate(spirali):
        for k, (x, y) in enumerate(punti):
            t.p(x, y, chiaro if (i + k) % 2 == 0 else medio)
    t.contorno(r["cont"])
    return t


def lv04_griglia(r):
    """Collina a griglia prospettica col tramonto dietro (visual grid)."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    caldo = r["caldo"]
    # orizzonte spezzato e sole dietro la collina
    for x in range(W):
        if x % 3 != 2:
            t.p(x, 5, caldo)
    t.ellisse(12, 5, 4, 4, caldo)
    # alone ditherato del sole
    for y in range(0, 11):
        for x in range(W):
            d = math.hypot(x + 0.5 - 12, y + 0.5 - 5)
            if 4.4 < d < 6.6 and t.px[x, y][3] == 0 and (BAYER4[y % 4][x % 4] + 0.5) / 16 < 0.55:
                t.px[x, y] = medio
    # collina: mezza cupola appoggiata all'ultima riga
    for x in range(W):
        f = (x + 0.5 - 12) / 10.5
        if abs(f) <= 1:
            ytop = 11 - round(5.5 * math.sqrt(max(0.0, 1 - f * f)))
            for y in range(ytop, H):
                t.px[x, y] = scuro
    # griglia: meridiani dal vertice + paralleli
    for xb in (2, 5, 8, 11, 14, 17, 20, 22):
        t.linea(11, 6, xb, 11, medio)
    for y in (8, 10):
        for x in range(W):
            if t.px[x, y] == scuro:
                t.px[x, y] = medio
    # cresta: primo pixel opaco di ogni colonna
    for x in range(W):
        for y in range(6, H):
            if t.px[x, y][3] > 0:
                t.px[x, y] = chiaro
                break
    t.contorno(r["cont"])
    return t


def lv05_vapore(r):
    """Vapore dalle grate industriali: colonne piene che si diradano in cima."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    acc = r["accento"]
    # tre colonne di vapore: nucleo pieno + frangia che si dissolve (Bayer)
    for fase, x0 in ((0.0, 6), (2.1, 12), (4.2, 18)):
        for y in range(0, 11):
            x = x0 + round(1.6 * math.sin(y * 0.8 + fase))
            larg = 3 if y > 6 else (2 if y > 3 else 1)
            col = chiaro if y > 5 else medio
            for dx in range(larg):
                t.p(x + dx, y, col)
            for xx in (x - 1, x + larg):
                if 0 <= xx < W and (BAYER4[y % 4][xx % 4] + 0.5) / 16 < 0.45:
                    t.p(xx, y, col)
    # griglia di ferro sull'ultima riga
    t.rett(1, 10, 23, 12, scuro)
    for x in range(2, 23, 2):
        t.px[x, 10] = chiaro
    for x in range(3, 22, 4):
        t.rett(x, 11, x + 3, 12, medio)
    for x in (7, 16):
        t.rett(x, 10, x + 2, 11, acc)
    t.contorno(r["cont"])
    return t


def lv06_cartelle(r):
    """Cartelle di sistema che sbucano dal desktop con la barra in fondo."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    acc, rosa = r["accento"], r["rosa"]
    # fogli che spuntano dalla cartella alta (prima delle cartelle)
    t.rett(19, 0, 23, 2, chiaro)
    for x in (20, 21):
        t.p(x, 1, scuro)
    # superficie del desktop, base sull'ultima riga
    t.rett(0, 10, W, 12, scuro)
    for x in range(W):
        for y in (10, 11):
            if (x + y) % 2 == 0:
                t.px[x, y] = medio
    # tre cartelle di misure diverse
    for i, (x0, y0, x1) in enumerate(((1, 5, 8), (9, 7, 15), (16, 3, 23))):
        corpo = rosa if i == 1 else medio
        t.rett(x0, y0, x1, 10, corpo)
        t.rett(x0, y0 - 1, x0 + 3, y0, acc)
        t.rett(x0, y0, x1, y0 + 1, chiaro)
        etichetta = min(y0 + 3, 8)
        t.rett(x0 + 1, etichetta, x1 - 2, etichetta + 1, scuro)
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": lv01_fibra,
    "lv_02_atomico": lv02_orbite,
    "lv_03_foglie": lv03_canapa,
    "lv_04_cromo": lv04_griglia,
    "lv_05_spray": lv05_vapore,
    "lv_06_desktop": lv06_cartelle,
}


def foglio_confronto(righe, w_obj, h_obj):
    """Origine | variante prove_2 per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 6, 5, 8, 3
    w = margine + barra + 4 + w_obj + gap_coppia + w_obj + margine
    h = margine + len(righe) * (h_obj + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (h_obj + gap_riga)
        x = margine
        for yy in range(y, y + h_obj):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y))
        foglio.alpha_composite(var, (x + barra + 4 + w_obj + gap_coppia, y))
    return foglio


def main():
    # 1) controllo taglie: niente scrittura se un originale non e' 24x12
    for livello in LIVELLI:
        w, h = Image.open(SCENARI / livello / "oggetti" / "obj_ciuffo.png").size
        print("originale %s %dx%d" % (livello, w, h))
        if (w, h) != (W, H):
            raise SystemExit("taglia inattesa per %s: %dx%d (attesa %dx%d)" % (livello, w, h, W, H))
    # 2) disegno e salvataggio
    righe = []
    w_obj = h_obj = None
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        r = ruoli(cartella)
        originale = Image.open(cartella / "obj_ciuffo.png").convert("RGBA")
        w_obj, h_obj = originale.size
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_ciuffo_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s (%dx%d)" % (destinazione.relative_to(RADICE), w_obj, h_obj))
    foglio = foglio_confronto(righe, w_obj, h_obj)
    percorso_foglio = USCITA / "confronto_ciuffo.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
