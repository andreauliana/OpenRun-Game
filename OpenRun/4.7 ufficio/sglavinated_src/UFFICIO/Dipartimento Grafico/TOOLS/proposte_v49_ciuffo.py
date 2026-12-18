#!/usr/bin/env python3
"""G2 V49 - ciuffo alternativo, una variante per livello (24x12).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
i toni del ciuffo vengono dal suo obj_ciuffo.png, l'accento dagli altri
oggetti del livello. Disegna una variante per livello e salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_ciuffo_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_ciuffo.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_ciuffo.py"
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
    conta = Counter(px for px in img.get_flattened_data() if px[3] > 0)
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


# --- sagoma di base: cespo con fili d'erba ---------------------------------
# (x in basso, y della punta, y della base, scarto della punta)
FILI = [
    (3, 9, 11, 0),
    (6, 5, 11, -1),
    (9, 3, 11, 1),
    (12, 1, 11, 0),
    (15, 3, 11, -1),
    (18, 5, 11, 1),
    (21, 9, 11, 0),
]


def cespo(t, corpo, punta, base=None, spesso=1):
    """Fili d'erba: corpo pieno, punta colorata in cima, base opzionale."""
    for x, y0, y1, scarto in FILI:
        for k, y in enumerate(range(y0, y1 + 1)):
            xx = x + (scarto if k < 2 else 0)
            for s in range(spesso):
                t.p(xx + s, y, punta if k < 2 else corpo)
    if base is not None:
        t.ellisse(12, 11, 10, 2, base)


def toni(r):
    return r["scuro"], r["medio"], r["chiaro"]


# --- una variante per livello --------------------------------------------


def ciuffo_neon(r):
    """Erba pastello luminosa: fili morbidi, punte accese e puntini neon."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cespo(t, medio, chiaro, scuro, spesso=2)
    for x, y in ((5, 4), (10, 2), (13, 0), (17, 2), (20, 6)):
        t.p(x, y, r["accento"])
    for x, y in ((8, 7), (15, 6), (11, 9)):
        t.p(x, y, r["caldo"])
    t.sfuma(medio, scuro, 9, 12, 0.2, 0.9)
    t.contorno(r["cont"])
    return t


def ciuffo_atomico(r):
    """Erba cromata: fili metallici con riflesso, rivetti e una gemma rubino."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cespo(t, medio, chiaro, None, spesso=2)
    for x in (3, 6, 9, 12, 15, 18, 21):  # riflesso verticale a sinistra del filo
        for y in range(2, 12):
            if t.px[x, y][3] > 0:
                t.px[x, y] = chiaro
                break
    t.su(0, 10, 24, 11, scuro)
    t.su(0, 11, 24, 12, medio)
    for x, y in ((7, 8), (14, 6), (19, 9)):
        t.p(x, y, scuro)
    t.ellisse(12, 1, 1, 1, r["caldo"])
    t.contorno(r["cont"])
    return t


def ciuffo_foglie(r):
    """Erba tropicale: fronde che si piegano, punte chiare e bacche."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    for x, y0, y1, scarto in FILI:
        for k, y in enumerate(range(y0, y1 + 1)):
            xx = x + (scarto * k // 3 if k < (y1 - y0) // 2 else 0)
            col = chiaro if k < 2 else medio
            t.p(xx, y, col)
            if k >= 2 and k % 3 == 0:
                t.p(xx + (1 if scarto >= 0 else -1), y, scuro)
    t.ellisse(12, 11, 10, 2, scuro)
    t.ellisse(12, 10, 8, 1, medio)
    for x, y in ((6, 10), (12, 9), (18, 10)):
        t.p(x, y, r["caldo"])
    t.contorno(r["cont"])
    return t


def ciuffo_cromo(r):
    """Erba notturna: sagoma scura, cresta al tramonto e luci sparse."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cespo(t, scuro, scuro, scuro, spesso=2)
    for x in range(W):  # cresta: primo pixel opaco di ogni colonna
        for y in range(H):
            if t.px[x, y][3] > 0:
                t.px[x, y] = chiaro if (x // 2) % 2 else r["caldo"]
                break
    t.sfuma(scuro, medio, 8, 11, 0.2, 0.8)
    for x, y in ((6, 9), (13, 10), (18, 8)):
        if t.px[x, y][3] > 0:
            t.px[x, y] = chiaro
    t.contorno(r["cont"])
    return t


def ciuffo_spray(r):
    """Erba urbana: foschia in alto, tag graffiti sulla base e gocce."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cespo(t, medio, chiaro, scuro, spesso=2)
    t.sfuma(medio, scuro, 8, 12, 0.2, 0.9)
    for y in range(2, 7):  # foschia
        for x in range(1, 23):
            if t.px[x, y][3] > 0 and (x + y) % 5 == 0:
                t.px[x, y] = chiaro
    for x in range(4, 20):  # tag
        y = 9 + (x % 2)
        if t.px[x, y][3] > 0:
            t.px[x, y] = r["rosa"]
    for x in (8, 14, 17):  # gocce
        for y in range(9, 12):
            if t.px[x, y][3] > 0:
                t.px[x, y] = r["rosa"]
    t.contorno(r["cont"])
    return t


def ciuffo_desktop(r):
    """Erba icona di sistema: tinte piatte, base a scacchiera e cursore."""
    t = Tela(W, H)
    scuro, medio, chiaro = toni(r)
    cespo(t, medio, chiaro, None, spesso=2)
    for y in range(9, H):
        for x in range(W):
            if t.px[x, y][3] > 0 and (x + y) % 2 == 0:
                t.px[x, y] = scuro
    t.su(0, 11, W, 12, scuro)
    for x, y in ((9, 4), (16, 5)):
        t.rett(x, y, x + 2, y + 2, r["rosa"])
    for k in range(4):  # cursore
        t.rett(19 + k, 1 + k, 21 + k, 2 + k, r["cont"])
        t.rett(20 + k, 3 + k, 21 + k, 4 + k, chiaro)
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": ciuffo_neon,
    "lv_02_atomico": ciuffo_atomico,
    "lv_03_foglie": ciuffo_foglie,
    "lv_04_cromo": ciuffo_cromo,
    "lv_05_spray": ciuffo_spray,
    "lv_06_desktop": ciuffo_desktop,
}


def foglio_confronto(righe):
    """Origine | variante per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 6, 5, 8, 3
    w = margine + barra + 4 + W + gap_coppia + W + margine
    h = margine + len(righe) * (H + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (H + gap_riga)
        x = margine
        for yy in range(y, y + H):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y))
        foglio.alpha_composite(var, (x + barra + 4 + W + gap_coppia, y))
    return foglio


def ascii_anteprima(t):
    """Sagoma in testo (# opaco, . trasparente): controllo veloce senza aprire il PNG."""
    return "\n".join(
        "".join("#" if t.px[x, y][3] > 0 else "." for x in range(t.w))
        for y in range(t.h)
    )


def main():
    import sys

    mostra_ascii = "--ascii" in sys.argv
    righe = []
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        r = ruoli(cartella)
        variante = VARIANTI[livello](r)
        destinazione = USCITA / livello / "obj_ciuffo_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        variante.img.save(destinazione)
        originale = Image.open(cartella / "obj_ciuffo.png").convert("RGBA")
        righe.append((livello, originale, variante.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
        if mostra_ascii:
            print(livello)
            print(ascii_anteprima(variante))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_ciuffo.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
