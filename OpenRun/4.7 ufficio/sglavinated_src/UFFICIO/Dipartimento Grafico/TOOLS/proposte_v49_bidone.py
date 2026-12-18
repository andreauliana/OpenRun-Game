#!/usr/bin/env python3
"""G2 V49 - bidone alternativo, una variante per livello.

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
i toni del bidone vengono dal suo obj_bidone.png, gli accenti dagli altri
oggetti del livello. Ogni variante ha le stesse dimensioni del suo
originale, palette del livello e dithering Bayer. Salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_bidone_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_bidone.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_bidone.py"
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
    """Toni del bidone + accenti del livello."""
    png = cartella / "obj_bidone.png"
    propria = colori_png(png)
    toni = sorted(set(propria), key=luminanza)
    scuro, chiaro = toni[0], toni[-1]
    medio = toni[len(toni) // 2]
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


# --- sagoma di base: bidone con coperchio, corpo rastremato e piedini -------


def sagoma(t, r):
    """Bidone generico: coperchio, maniglia, corpo a doghe, ombra e piedini."""
    w, h = t.w, t.h
    scuro, medio, chiaro = toni(r)
    y_lid0 = 0
    lid_h = max(2, h // 5)
    y_lid1 = y_lid0 + lid_h
    y_base0 = h - 2
    # maniglia sul coperchio
    t.rett(w // 2 - 1, 0, w // 2 + 2, 1, scuro)
    # coperchio: bordo chiaro, faccia in tono medio
    t.rett(1, y_lid0, w - 1, y_lid1, chiaro)
    t.rett(2, y_lid0 + 1, w - 2, y_lid1, medio)
    # corpo rastremato di 1 px per lato verso il basso
    for y in range(y_lid1, y_base0):
        f = (y - y_lid1) / max(1, y_base0 - y_lid1 - 1)
        inset = 2 + int(round(f))
        t.rett(inset, y, w - inset, y + 1, medio)
    # doghe verticali e ombra a destra (dither leggero)
    for y in range(y_lid1, y_base0):
        for x in range(2, w - 2):
            if t.px[x, y][3] == 0:
                continue
            if (x - 2) % 4 == 0:
                t.p(x, y, scuro)
            elif x >= w // 2 and BAYER4[y % 4][x % 4] < 4:
                t.p(x, y, scuro)
    # fondo e piedini
    t.rett(2, y_base0, w - 2, y_base0 + 1, scuro)
    t.rett(3, y_base0 + 1, 5, h, scuro)
    t.rett(w - 5, y_base0 + 1, w - 3, h, scuro)
    # luce sul bordo sinistro del corpo
    for y in range(y_lid1, y_base0):
        for x in range(2, w):
            if t.px[x, y][3] > 0:
                t.p(x, y, chiaro)
                break


# --- una variante per livello --------------------------------------------


def bidone_neon(t, r):
    """Neon pastello: coperchio acceso, anelli di luce e gradiente freddo leggero."""
    scuro, medio, chiaro = toni(r)
    h = t.h
    t.sfuma(medio, scuro, h // 2, h - 2, 0.05, 0.5)
    t.rett(1, 0, t.w - 1, 1, r["accento"])  # filo del coperchio
    for y in range(4, h - 3, 4):  # anelli neon a dither
        for x in range(3, t.w - 3):
            if BAYER4[y % 4][x % 4] < 6 and t.px[x, y][3] > 0:
                t.p(x, y, r["accento"])
    for y in range(3, h - 2, 3):
        if t.px[2, y][3] > 0:
            t.p(2, y, chiaro)


def bidone_atomico(t, r):
    """Cromato atomico: riflesso metallico, rivetti e gemma rubino sul coperchio."""
    scuro, medio, chiaro = toni(r)
    for y in range(2, t.h - 2, 3):  # riflesso a bande
        t.su(3, y, t.w - 3, y + 1, chiaro)
    for x, y in ((4, 4), (t.w - 5, 4), (4, t.h - 4), (t.w - 5, t.h - 4)):
        if t.px[x, y][3] > 0:
            t.p(x, y, scuro)
    t.ellisse(t.w // 2, 1, 1, 1, r["caldo"])


def bidone_foglie(t, r):
    """Ruggine tropicale: muschio, foglie che escono dal coperchio e bacche."""
    scuro, medio, chiaro = toni(r)
    t.sfuma(medio, scuro, t.h // 3, t.h - 2, 0.15, 0.9)
    for x, y in ((3, 6), (7, 9), (t.w - 4, 7), (5, t.h - 5)):
        if t.px[x, y][3] > 0:
            t.p(x, y, r["caldo"])
    # fronda appoggiata sul coperchio
    for k, (dx, dy) in enumerate(((0, 0), (1, -0), (2, 0), (1, 1), (3, 1))):
        x, y = t.w // 2 + dx, 1 + dy
        if t.px[x, y][3] > 0:
            t.p(x, y, r["accento"] if k % 2 else r["caldo"])
    t.ellisse(t.w // 2, t.h - 3, 2, 1, r["caldo"])


def bidone_cromo(t, r):
    """Notturno cromo: sagoma scura, cresta al tramonto e griglia neon."""
    scuro, medio, chiaro = toni(r)
    t.su(0, 0, t.w, t.h, scuro)
    t.rett(1, 0, t.w - 1, 1, r["accento"])
    for y in range(2, t.h, 2):  # griglia
        for x in range(2, t.w - 2, 2):
            if t.px[x, y][3] > 0:
                t.p(x, y, medio)
    t.linea(2, 2, t.w - 3, t.h - 3, r["caldo"])
    for x in (3, t.w - 4):
        t.p(x, 2, chiaro)


def bidone_spray(t, r):
    """Urbano spray: tag graffiti, gocce che colano e adesivo."""
    scuro, medio, chiaro = toni(r)
    t.sfuma(medio, scuro, t.h // 2, t.h - 2, 0.2, 0.9)
    # tag a zig-zag sul corpo
    y = t.h // 2
    for k, x in enumerate(range(3, t.w - 3)):
        yy = y + (k % 2)
        if t.px[x, yy][3] > 0:
            t.p(x, yy, r["rosa"])
    # gocce
    for x in (4, t.w // 2 + 1, t.w - 5):
        for yy in range(y + 2, t.h - 2):
            if t.px[x, yy][3] > 0:
                t.p(x, yy, r["rosa"])
    t.rett(t.w - 6, 3, t.w - 3, 5, r["accento"])  # adesivo


def bidone_desktop(t, r):
    """Icona di sistema: tinte piatte, barra del titolo e cursore."""
    scuro, medio, chiaro = toni(r)
    t.rett(1, 1, t.w - 1, 3, r["accento"])  # barra del titolo
    t.rett(2, 3, t.w - 2, t.h - 2, medio)
    t.rett(2, t.h - 3, t.w - 2, t.h - 2, scuro)
    for x in range(2, t.w - 2, 2):  # scacchiera leggera
        for y in range(4, t.h - 3):
            if (x + y) % 2 == 0 and t.px[x, y][3] > 0:
                t.p(x, y, chiaro)
    for k in range(4):  # cursore
        t.rett(t.w - 5 + k, 4 + k, t.w - 3 + k, 5 + k, scuro)
        t.rett(t.w - 4 + k, 6 + k, t.w - 3 + k, 7 + k, chiaro)
    t.p(2, 1, chiaro)


VARIANTI = {
    "lv_01_neon": bidone_neon,
    "lv_02_atomico": bidone_atomico,
    "lv_03_foglie": bidone_foglie,
    "lv_04_cromo": bidone_cromo,
    "lv_05_spray": bidone_spray,
    "lv_06_desktop": bidone_desktop,
}


def foglio_confronto(righe):
    """Origine | variante per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 6, 5, 8, 3
    larg = max(max(o.width, v.width) for _l, o, v, _a in righe)
    alt = max(max(o.height, v.height) for _l, o, v, _a in righe)
    w = margine + barra + 4 + larg + gap_coppia + larg + margine
    h = margine + len(righe) * (alt + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (_livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (alt + gap_riga)
        x = margine
        for yy in range(y, y + alt):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y + (alt - orig.height) // 2))
        foglio.alpha_composite(var, (x + barra + 4 + larg + gap_coppia, y + (alt - var.height) // 2))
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
        sorgente = cartella / "obj_bidone.png"
        if not sorgente.exists():
            print("saltato %s: nessun obj_bidone.png" % livello)
            continue
        r = ruoli(cartella)
        originale = Image.open(sorgente).convert("RGBA")
        # si disegna dentro l'ingombro opaco dell'originale (+1 px di margine)
        x0, y0, x1, y1 = originale.getbbox()
        x0, y0 = max(0, x0 - 1), max(0, y0 - 1)
        x1, y1 = min(originale.width, x1 + 1), min(originale.height, y1 + 1)
        t = Tela(x1 - x0, y1 - y0)
        sagoma(t, r)
        VARIANTI[livello](t, r)
        t.contorno(r["cont"])
        finale = Image.new("RGBA", originale.size, T)
        finale.alpha_composite(t.img, (x0, y0))
        destinazione = USCITA / livello / "obj_bidone_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        finale.save(destinazione)
        righe.append((livello, originale, finale, r["accento"]))
        print("disegnato %s (ingombro %dx%d in %dx%d)"
              % (destinazione.relative_to(RADICE), t.w, t.h, originale.width, originale.height))
        if mostra_ascii:
            print(livello)
            print(ascii_anteprima(t))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_bidone.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
