#!/usr/bin/env python3
"""G6 V49 - prove 2 cespuglio, una variante per livello (stesse dimensioni dell'originale).

Idea diversa dalla G2 (proposte_v49/<livello>/obj_cespuglio_alt.png):
  lv_01 insegna a tubi neon piegati, lv_02 ciuffo di cavi con spinotti,
  lv_03 felce a raggiera con radici, lv_04 cespuglio a griglia visuale,
  lv_05 cespuglio-mappa della metro, lv_06 cespuglio a finestre popup.
Stesse dimensioni dell'originale, base appoggiata all'ultima riga,
palette del livello (toni presi dal suo obj_cespuglio.png) e dithering Bayer.
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_prove2_cespuglio.py"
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


def e_puro(c):
    """Colore saturo puro o quasi, tipo (255,0,0): da non usare nei disegni."""
    r, g, b = c[:3]
    return max(r, g, b) >= 240 and max(r, g, b) - min(r, g, b) >= 200


def ruoli(cartella):
    """Toni del cespuglio + accenti del livello."""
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
    medio = basso.most_common(1)[0][0]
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


def sagoma(t, r):
    """Massa base del cespuglio che arriva all'ultima riga."""
    scuro = r["scuro"]
    for cx, cy, rx, ry in ((8, 15, 7, 7), (20, 12, 11, 9), (32, 15, 7, 7),
                           (14, 19, 9, 5), (27, 19, 9, 5)):
        t.ellisse(cx, cy, rx, ry, scuro)


# --- una variante per livello --------------------------------------------


def lv01_neon_tubi(r):
    """Insegna al neon: tubi piegati in anelli su sagoma scura, punte rubin."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    acc = r["accento"]
    sagoma(t, r)
    t.sfuma(scuro, medio, 14, 23, 0.1, 0.7)
    # tubo principale: zigzag con due anelli
    sentiero = [(4, 18), (8, 10), (13, 15), (20, 7), (26, 15), (32, 9), (36, 18)]
    for i in range(len(sentiero) - 1):
        t.linea(*sentiero[i], *sentiero[i + 1], chiaro, 2)
    t.anello(11, 13, 4, 4, chiaro)
    t.anello(29, 12, 4, 4, chiaro)
    # luce lungo il tubo e punte del tubo
    for x, y in sentiero:
        t.p(x, y - 1, acc)
    for x, y in ((4, 18), (36, 18)):
        t.rett(x - 1, y, x + 2, y + 2, acc)
        t.p(x, y - 1, chiaro)
    # bagliore ditherato attorno ai tubi
    for y in range(4, 23):
        for x in range(40):
            if t.px[x, y] == scuro and any(
                0 <= x + dx < 40 and 0 <= y + dy < 24 and t.px[x + dx, y + dy] == chiaro
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))
            ):
                t.px[x, y] = medio if (BAYER4[y % 4][x % 4] + 0.5) / 16 < 0.5 else scuro
    # piedini dell'insegna sull'ultima riga
    t.rett(17, 21, 20, 24, r["cont"])
    t.rett(24, 21, 27, 24, r["cont"])
    t.contorno(r["cont"])
    return t


def lv02_cavi(r):
    """Ciuffo di cavi: fasci dal collettore, spinotti e spia rubin."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    caldo = r["caldo"]
    cavi = [
        ((17, 20), (5, 6)), ((19, 19), (12, 3)), ((21, 19), (20, 2)),
        ((23, 19), (28, 3)), ((25, 20), (35, 6)), ((16, 21), (4, 14)),
        ((26, 21), (36, 14)), ((18, 22), (9, 19)), ((24, 22), (31, 19)),
    ]
    for (x0, y0), (x1, y1) in cavi:
        passi = max(abs(x1 - x0), abs(y1 - y0), 1)
        punti = []
        for k in range(passi + 1):
            f = k / passi
            # arco: il cavo si gonfia verso l'alto
            x = x0 + (x1 - x0) * f + 3.0 * (1 - (2 * f - 1) ** 2) * (1 if x1 > x0 else -1) * 0.4
            y = y0 + (y1 - y0) * f - 2.5 * (1 - (2 * f - 1) ** 2)
            punti.append((round(x), round(y)))
        for x, y in punti:
            t.p(x, y, scuro)
            t.p(x + 1, y, scuro)
        for x, y in punti[::4]:
            t.p(x, y, medio)
    # spinotti alle estremita'
    for (x1, y1) in (c[1] for c in cavi[:5]):
        t.rett(x1 - 2, y1 - 2, x1 + 3, y1 + 1, medio)
        t.rett(x1 - 2, y1 - 2, x1 + 3, y1 - 1, chiaro)
        t.p(x1 - 1, y1 + 1, r["cont"])
        t.p(x1 + 1, y1 + 1, r["cont"])
    # collettore in basso (base sull'ultima riga)
    t.rett(14, 19, 27, 24, scuro)
    t.rett(15, 20, 26, 23, medio)
    t.rett(15, 20, 26, 21, chiaro)
    t.rett(17, 21, 19, 23, caldo)
    t.p(22, 21, caldo)
    t.p(24, 22, r["cont"])
    t.contorno(r["cont"])
    return t


def lv03_felce(r):
    """Felce a raggiera: fronde sottili con lacinie e radici sull'ultima riga."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    acc = r["accento"]
    basex, basey = 20, 23
    fronde = [(-168, 15), (-150, 17), (-132, 18), (-114, 19), (-96, 19),
              (-78, 18), (-60, 17), (-42, 15), (-24, 13)]
    import math

    for ang, lung in fronde:
        a = math.radians(ang)
        punti = []
        for k in range(lung + 1):
            f = k / lung
            x = basex + math.cos(a) * lung * f
            y = basey + math.sin(a) * lung * f + 3.0 * f * f  # caduta
            punti.append((round(x), round(y)))
        for x, y in punti:
            t.p(x, y, scuro)
        # lacinie alternate sui due lati
        for k in range(2, lung, 2):
            x, y = punti[k]
            verso = 1 if (k // 2) % 2 == 0 else -1
            l = 2 + (k % 3)
            col = chiaro if k % 4 == 0 else medio
            for j in range(1, l + 1):
                t.p(x + verso * j, y - j + 1, col)
                t.p(x + verso * j, y - j, col)
        x, y = punti[-1]
        t.p(x, y, acc)
    # radici / ceppa
    t.ellisse(basex, basey, 5, 2, scuro)
    t.su(basex - 5, basey - 1, basex + 6, basey + 1, medio)
    t.rett(basex - 3, 22, basex + 4, 24, scuro)
    t.rett(basex - 2, 22, basex + 3, 23, medio)
    t.contorno(r["cont"])
    return t


def lv04_griglia(r):
    """Cespuglio a griglia visuale: massale squadrato, maglia e tramonto dither."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    caldo = r["caldo"]
    # massale a gradini (base sull'ultima riga)
    t.rett(4, 12, 36, 24, medio)
    t.rett(8, 6, 32, 12, medio)
    t.rett(14, 2, 26, 6, medio)
    # luce in alto a sinistra
    t.su(4, 2, 26, 6, chiaro)
    t.su(8, 6, 20, 12, chiaro)
    # tramonto: fascia bassa che sfuma nel scuro (Bayer)
    t.sfuma(medio, scuro, 15, 24, 0.15, 0.95)
    # maglia della griglia visuale
    for x in range(4, 36, 4):
        for y in range(2, 24):
            if t.px[x, y][3] > 0:
                t.px[x, y] = scuro
    for y in range(4, 24, 4):
        for x in range(4, 36):
            if t.px[x, y][3] > 0:
                t.px[x, y] = scuro
    # orizzonte rubino sul tramonto
    for x in range(4, 36):
        if t.px[x, 19][3] > 0:
            t.px[x, 19] = caldo
        if t.px[x, 18][3] > 0 and x % 2 == 0:
            t.px[x, 18] = caldo
    t.contorno(r["cont"])
    return t


def lv05_metro(r):
    """Cespuglio-mappa della metro: linee intrecciate con stazioni."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    acc, caldo, rosa = r["accento"], r["caldo"], r["rosa"]
    sagoma(t, r)
    t.sfuma(scuro, medio, 13, 23, 0.2, 0.9)
    linee = [
        ([(2, 17), (10, 13), (20, 15), (30, 11), (38, 14)], acc),
        ([(8, 3), (12, 10), (18, 16), (24, 21), (30, 23)], caldo),
        ([(33, 4), (28, 9), (21, 13), (13, 18), (7, 22)], rosa),
        ([(3, 8), (14, 7), (26, 6), (37, 8)], chiaro),
    ]
    for punti, col in linee:
        for i in range(len(punti) - 1):
            t.linea(*punti[i], *punti[i + 1], col, 2)
    # stazioni: pallino chiaro con centro scuro
    for punti, col in linee:
        for x, y in punti:
            t.ellisse(x, y, 2, 2, chiaro)
            t.p(x, y, r["cont"])
    # stazione interchange al centro
    t.ellisse(20, 13, 3, 3, chiaro)
    t.ellisse(20, 13, 1, 1, r["cont"])
    t.contorno(r["cont"])
    return t


def finestra(t, x, y, w, h, col_titolo, r, medio, chiaro):
    t.rett(x, y, x + w, y + h, r["cont"])
    t.rett(x + 1, y + 1, x + w - 1, y + h - 1, medio)
    t.rett(x + 1, y + 1, x + w - 1, y + 3, col_titolo)
    t.p(x + 1, y + 1, chiaro)
    t.rett(x + w - 4, y + 1, x + w - 2, y + 3, chiaro)
    t.p(x + w - 3, y + 2, r["cont"])


def lv06_popup(r):
    """Cespuglio a finestre popup impilate, stile internet culture."""
    t = Tela(40, 24)
    scuro, medio, chiaro = toni(r)
    acc, rosa = r["accento"], r["rosa"]
    finestra(t, 3, 3, 22, 13, acc, r, medio, chiaro)
    finestra(t, 12, 8, 24, 14, rosa, r, medio, chiaro)
    finestra(t, 6, 14, 24, 10, r["caldo"], r, medio, chiaro)
    # icona di avviso sulla finestra in mezzo
    t.rett(15, 12, 20, 17, r["caldo"])
    t.rett(16, 13, 19, 16, chiaro)
    t.p(17, 13, r["cont"])
    t.p(17, 15, r["cont"])
    # testo finto nelle finestre
    for x, y, l in ((15, 19, 8), (15, 21, 5), (8, 6, 9)):
        t.rett(x, y, x + l, y + 1, scuro)
    # base: la finestra bassa tocca l'ultima riga
    t.rett(6, 23, 30, 24, r["cont"])
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": lv01_neon_tubi,
    "lv_02_atomico": lv02_cavi,
    "lv_03_foglie": lv03_felce,
    "lv_04_cromo": lv04_griglia,
    "lv_05_spray": lv05_metro,
    "lv_06_desktop": lv06_popup,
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
    righe = []
    w_obj = h_obj = None
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        r = ruoli(cartella)
        originale = Image.open(cartella / "obj_cespuglio.png").convert("RGBA")
        w_obj, h_obj = originale.size
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_cespuglio_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s (%dx%d)" % (destinazione.relative_to(RADICE), w_obj, h_obj))
    foglio = foglio_confronto(righe, w_obj, h_obj)
    percorso_foglio = USCITA / "confronto_cespuglio.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
