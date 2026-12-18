#!/usr/bin/env python3
"""G2 V49 - edificio alto alternativo, una variante per livello (64x128).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
i toni della facciata vengono dal suo obj_edificio_alto.png, gli accenti
dagli altri oggetti del livello. Ogni variante ha le stesse dimensioni
dell'originale, palette del livello e dithering Bayer. Salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_edificio_alto_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_edificio_alto.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_edificio_alto.py"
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

W, H = 64, 128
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
    """Toni della facciata dall'edificio, accenti dagli altri oggetti del livello."""
    png = cartella / "obj_edificio_alto.png"
    propria = colori_png(png)
    base = propria[0]
    toni = sorted(set(propria), key=luminanza)
    scuro, medio, chiaro = toni[0], toni[len(toni) // 2], toni[-1]

    def distanza(c, d):
        return sum((a - b) ** 2 for a, b in zip(c[:3], d[:3]))

    vetro = max(propria, key=lambda c: luminanza(c) if distanza(c, base) > 1500 else -1)
    if vetro == base and len(propria) > 1:
        vetro = max(propria, key=luminanza)
    colori_livello = []
    for p in sorted(cartella.glob("*.png")):
        colori_livello.extend(colori_png(p))
    candidati = [c for c in colori_livello if not e_puro(c)] or colori_livello
    accenti = [c for c in candidati if c not in propria] or candidati
    accento = max(accenti, key=saturazione)

    def e_verde(c):
        rosso, verde, blu = c[:3]
        return verde > rosso + 20 and verde > blu + 20

    non_verdi = [c for c in candidati if not e_verde(c)]

    def punteggio_caldo(c):
        rosso, verde, _blu = c[:3]
        return (saturazione(c) >= 40, rosso - verde, saturazione(c))

    caldo = max(non_verdi or candidati, key=punteggio_caldo)
    freddo = max(candidati, key=lambda c: c[2] - c[0])
    rosa = max(candidati, key=lambda c: min(c[0], c[2]) - c[1])
    verde = max(candidati, key=lambda c: c[1] - (c[0] + c[2]) / 2)
    return {
        "palette": propria,
        "base": base,
        "scuro": scuro,
        "medio": medio,
        "chiaro": chiaro,
        "vetro": vetro,
        "accento": accento,
        "caldo": caldo,
        "freddo": freddo,
        "rosa": rosa,
        "verde": verde,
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

    def trama(self, x0, y0, x1, y1, a, b, soglia=0.5):
        """Riempe il rettangolo con un Bayer a/b."""
        for y in range(max(0, y0), min(self.h, y1)):
            for x in range(max(0, x0), min(self.w, x1)):
                self.px[x, y] = b if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia else a

    def sfuma(self, da, a, b, y0, y1, soglia0=0.0, soglia1=1.0):
        """Sostituisce i pixel di colore `da` con un Bayer a/b che cresce da y0 a y1."""
        for y in range(self.h):
            f = min(1.0, max(0.0, (y - y0) / max(1, y1 - y0)))
            soglia = soglia0 + (soglia1 - soglia0) * f
            for x in range(self.w):
                if self.px[x, y] == da:
                    self.px[x, y] = b if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia else a


# --- minuscolo font 3x5 per insegne ----------------------------------------

GLIFI = {
    "A": ("010", "101", "111", "101", "101"),
    "B": ("110", "101", "110", "101", "110"),
    "C": ("011", "100", "100", "100", "011"),
    "D": ("110", "101", "101", "101", "110"),
    "E": ("111", "100", "110", "100", "111"),
    "F": ("111", "100", "110", "100", "100"),
    "G": ("011", "100", "101", "101", "011"),
    "H": ("101", "101", "111", "101", "101"),
    "I": ("111", "010", "010", "010", "111"),
    "J": ("001", "001", "001", "101", "010"),
    "K": ("101", "101", "110", "101", "101"),
    "L": ("100", "100", "100", "100", "111"),
    "M": ("101", "111", "111", "101", "101"),
    "N": ("110", "101", "101", "101", "101"),
    "O": ("010", "101", "101", "101", "010"),
    "P": ("110", "101", "110", "100", "100"),
    "Q": ("010", "101", "101", "110", "011"),
    "R": ("110", "101", "110", "101", "101"),
    "S": ("011", "100", "010", "001", "110"),
    "T": ("111", "010", "010", "010", "010"),
    "U": ("101", "101", "101", "101", "011"),
    "V": ("101", "101", "101", "101", "010"),
    "W": ("101", "101", "111", "111", "101"),
    "X": ("101", "101", "010", "101", "101"),
    "Y": ("101", "101", "010", "010", "010"),
    "Z": ("111", "001", "010", "100", "111"),
    "0": ("111", "101", "101", "101", "111"),
    "1": ("010", "110", "010", "010", "111"),
    "2": ("110", "001", "010", "100", "111"),
    "3": ("110", "001", "010", "001", "110"),
    "4": ("101", "101", "111", "001", "001"),
    "5": ("111", "100", "110", "001", "110"),
    "6": ("011", "100", "110", "101", "010"),
    "7": ("111", "001", "010", "010", "010"),
    "8": ("010", "101", "010", "101", "010"),
    "9": ("010", "101", "011", "001", "110"),
    "-": ("000", "000", "111", "000", "000"),
    ".": ("000", "000", "000", "000", "010"),
    "!": ("010", "010", "010", "000", "010"),
    ":": ("000", "010", "000", "010", "000"),
    " ": ("000", "000", "000", "000", "000"),
}


def testo(t, x, y, s, col):
    cx = x
    for ch in s:
        for j, riga in enumerate(GLIFI.get(ch, ())):
            for i, v in enumerate(riga):
                if v == "1":
                    t.p(cx + i, y + j, col)
        cx += 4


def testo_largo(t, x, y, s, col):
    """Font 3x5 con ogni pixel raddoppiato: per le insegne grandi."""
    cx = x
    for ch in s:
        for j, riga in enumerate(GLIFI.get(ch, ())):
            for i, v in enumerate(riga):
                if v == "1":
                    t.rett(cx + 2 * i, y + 2 * j, cx + 2 * i + 2, y + 2 * j + 2, col)
        cx += 8


# --- pezzi comuni ----------------------------------------------------------


def finestra(t, x, y, w, h, vetro, telaio, luce=None):
    t.rett(x, y, x + w, y + h, telaio)
    t.rett(x + 1, y + 1, x + w - 1, y + h - 1, vetro)
    if luce:
        t.rett(x + 1, y + 1, x + max(2, w // 2), y + 2, luce)
        t.rett(x + 1, y + 1, x + 2, y + max(3, h // 2), luce)
    if w >= 8 and h >= 8:
        t.rett(x + w // 2, y + 1, x + w // 2 + 1, y + h - 1, telaio)
        t.rett(x + 1, y + h // 2, x + w - 1, y + h // 2 + 1, telaio)


def porta(t, x0, y0, x1, y1, telaio, dentro, maniglia):
    t.rett(x0, y0, x1, y1, telaio)
    t.rett(x0 + 1, y0 + 1, x1 - 1, y1, dentro)
    t.rett(x0 + 2, y1 - 2, x1 - 2, y1, telaio)
    t.p(x1 - 3, (y0 + y1) // 2, maniglia)


# --- una variante per livello ---------------------------------------------


def edificio_neon(t, r):
    """Motel a due piani: insegna MOTEL sul tetto, HOTEL verticale, finestre pastello."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, rosa = r["accento"], r["caldo"], r["rosa"]
    t.rett(0, 0, W, H, base)
    t.sfuma(base, scuro, 40, H - 1, 0.0, 0.5)
    # tetto: cornicione, tubo al neon, fascia chiara
    t.rett(0, 0, W, 3, scuro)
    t.rett(0, 3, W, 4, acc)
    t.rett(0, 4, W, 7, chiaro)
    t.rett(0, 7, W, 8, scuro)
    for x in range(2, W - 1, 6):
        t.p(x, 3, chiaro)
    # insegna MOTEL sul tetto
    t.rett(10, 9, 54, 23, scuro)
    t.rett(11, 10, 53, 22, base)
    t.rett(11, 10, 53, 11, acc)
    t.rett(11, 21, 53, 22, acc)
    testo_largo(t, 12, 12, "MOTEL", chiaro)
    t.p(51, 13, rosa)
    t.p(51, 17, caldo)
    # insegna verticale HOTEL
    t.rett(2, 27, 14, 67, scuro)
    t.rett(3, 28, 13, 66, base)
    t.rett(3, 28, 13, 29, acc)
    t.rett(3, 65, 13, 66, acc)
    for i, ch in enumerate("HOTEL"):
        col = chiaro if i % 2 == 0 else acc
        testo(t, 6, 31 + i * 7, ch, col)
        t.p(5, 32 + i * 7, rosa)
        t.p(11, 33 + i * 7, caldo)
    # finestre: 3 colonne x 5 file
    for riga, y in enumerate((28, 42, 56, 70, 84)):
        for col, x in enumerate((17, 31, 45)):
            acceso = (riga * 3 + col) % 3 != 1
            t.rett(x, y, x + 13, y + 11, scuro)
            t.rett(x + 1, y + 1, x + 12, y + 10, vetro if acceso else scuro)
            if acceso:
                t.trama(x + 2, y + 2, x + 11, y + 9, caldo, vetro, 0.45)
                t.rett(x + 2, y + 2, x + 5, y + 3, chiaro)
            t.rett(x, y + 11, x + 13, y + 12, chiaro)
            t.p(x + 6, y + 5, rosa)
    # stelle al neon
    for x, y in ((17, 99), (33, 101), (49, 99), (57, 95)):
        t.p(x, y, acc)
        t.p(x - 1, y, chiaro)
        t.p(x + 1, y, chiaro)
        t.p(x, y - 1, chiaro)
        t.p(x, y + 1, chiaro)
    # ingresso: pensilina, porta, vetrine
    t.rett(14, 104, 50, 107, acc)
    t.rett(14, 107, 50, 108, scuro)
    t.rett(26, 108, 38, H, scuro)
    t.rett(27, 110, 37, H, vetro)
    t.rett(31, 110, 32, H, chiaro)
    t.p(35, 118, caldo)
    for x in (5, 51):
        finestra(t, x, 110, 12, 12, vetro, scuro, chiaro)
    t.rett(0, H - 2, W, H, scuro)
    t.rett(0, H - 1, W, H, chiaro)


def edificio_atomico(t, r):
    """Torre del reattore: antenna, occhio rubino, fasce, cavi e porta a tenuta."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, freddo = r["accento"], r["caldo"], r["freddo"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 0, W, H, base, scuro, 0.2)
    # antenna e tetto a gradoni
    t.rett(31, 0, 33, 8, scuro)
    t.p(32, 0, acc)
    t.p(32, 1, caldo)
    t.rett(0, 8, W, 12, scuro)
    t.rett(0, 11, W, 12, chiaro)
    t.rett(20, 12, 44, 16, scuro)
    t.rett(22, 12, 42, 15, base)
    t.p(31, 14, acc)
    t.p(32, 14, caldo)
    # grande occhio del reattore
    t.ellisse(32, 28, 13, 13, scuro)
    t.ellisse(32, 28, 11, 11, acc)
    t.ellisse(32, 28, 8, 8, vetro)
    t.ellisse(32, 28, 4, 4, chiaro)
    t.p(31, 27, freddo)
    # alone Bayer attorno all'occhio
    for y in range(14, 42):
        for x in range(18, 47):
            dx, dy = x + 0.5 - 32, y + 0.5 - 28
            d = (dx * dx + dy * dy) ** 0.5
            if 13 < d < 16 and (BAYER4[y % 4][x % 4] + 0.5) / 16 < (16 - d) / 3 * 0.6:
                t.px[x, y] = acc
    # pannelli e rivetti
    for y in range(44, 104, 9):
        t.rett(2, y, W - 2, y + 1, scuro)
        for x in range(5, W - 4, 6):
            t.p(x, y, chiaro)
    # prese d'aria
    for y in (48, 60):
        for x in (5, 25, 45):
            t.rett(x, y, x + 14, y + 5, scuro)
            for k in range(y + 1, y + 5, 2):
                t.rett(x + 1, k, x + 13, k + 1, chiaro)
    # fasce di pericolo
    for x0, x1 in ((4, 26), (38, 60)):
        for k, x in enumerate(range(x0, x1)):
            col = caldo if (k // 3) % 2 == 0 else scuro
            t.rett(x, 72, x + 1, 78, col)
    # scala di servizio a destra
    t.rett(56, 44, 58, 104, chiaro)
    for y in range(48, 104, 10):
        t.rett(55, y, 61, y + 2, scuro)
    # cavi sui lati
    for x in (0, 60):
        t.rett(x, 16, x + 4, H, scuro)
        t.rett(x, 16, x + 1, H, chiaro)
        for y in range(22, H, 16):
            t.rett(max(0, x - 1), y, min(W, x + 5), y + 2, acc)
    # porta a tenuta
    porta(t, 24, 104, 40, H, scuro, vetro, acc)
    t.rett(24, 104, 40, 106, caldo)
    t.ellisse(32, 112, 4, 4, chiaro)
    t.ellisse(32, 112, 2, 2, acc)


def edificio_foglie(t, r):
    """Palazzina rasta a tre piani: tetto di foglie, tende colorate, balconi fioriti, BAR."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, verde, rosa = r["accento"], r["caldo"], r["verde"], r["rosa"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 10, W, H, base, scuro, 0.18)
    # tetto di foglie
    t.rett(0, 0, W, 7, scuro)
    t.trama(0, 0, W, 7, scuro, verde, 0.5)
    for x in range(0, W, 3):
        alt = 2 + (x * 5) % 4
        t.rett(x, 7, x + 2, 7 + alt, verde if (x // 3) % 2 else scuro)
    for x in range(4, W, 12):
        t.p(x, 6, caldo)
    # tenda a righe rasta
    for y, col in ((10, verde), (11, caldo), (12, rosa)):
        t.rett(0, y, W, y + 1, col)
    # insegna BAR
    t.rett(18, 15, 46, 27, scuro)
    t.rett(19, 16, 45, 26, base)
    t.rett(19, 16, 45, 17, acc)
    testo_largo(t, 25, 18, "BAR", chiaro)
    for x in range(20, 45, 3):
        t.p(x, 25, acc if x % 2 else rosa)
    # tre piani con balconi fioriti
    for y0 in (31, 55, 79):
        t.rett(0, y0, W, y0 + 2, caldo)
        t.rett(0, y0 + 2, W, y0 + 3, scuro)
        for x in (5, 35):
            finestra(t, x, y0 + 4, 24, 10, vetro, scuro, chiaro)
            t.rett(x + 1, y0 + 4, x + 3, y0 + 13, acc)
            t.rett(x + 21, y0 + 4, x + 23, y0 + 13, acc)
        # ringhiera
        t.rett(0, y0 + 14, W, y0 + 15, chiaro)
        for x in range(1, W, 3):
            t.rett(x, y0 + 15, x + 1, y0 + 19, chiaro)
        t.rett(0, y0 + 19, W, y0 + 20, scuro)
        # piante sul balcone
        for x in range(3, W - 3, 9):
            alt = 3 + (x * 7 + y0) % 4
            t.ellisse(x, y0 + 13 - alt // 2, 3, alt, verde)
            t.p(x - 1, y0 + 12 - alt, rosa)
            t.p(x + 2, y0 + 13 - alt, caldo)
        # rampicanti appesi
        for x in (14, 30, 46, 58):
            for y in range(y0 + 20, y0 + 22 + x % 5, 2):
                t.p(x + (y % 3 == 0), y, verde)
    # pianterreno: porta e fioriere
    t.rett(0, 103, W, 105, caldo)
    t.rett(0, 105, W, 106, scuro)
    porta(t, 24, 106, 40, H, scuro, caldo, chiaro)
    t.rett(26, 108, 38, 110, chiaro)
    for x in (6, 48):
        finestra(t, x, 108, 10, 10, vetro, scuro, chiaro)
        t.rett(x - 2, 121, x + 12, H, caldo)
        t.ellisse(x + 5, 119, 4, 3, verde)
        t.p(x + 3, 118, rosa)


def edificio_cromo(t, r):
    """Torre cromo al tramonto: sole a righe, griglia di finestre, neon verticale, ventole."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, freddo, rosa = r["accento"], r["freddo"], r["rosa"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 0, W, H, base, scuro, 0.3)
    # cornice
    t.rett(0, 0, W, 3, scuro)
    t.rett(0, 2, W, 3, chiaro)
    # sole a righe in alto
    t.ellisse(32, 16, 12, 10, acc)
    for y in range(8, 26, 3):
        t.rett(0, y, W, y + 1, base)
    t.rett(0, 26, W, 27, scuro)
    # insegna a punta al neon
    for k in range(11):
        t.rett(24 + k, 28 + k, 40 - k, 29 + k, acc if k % 2 else rosa)
        t.p(24 + k, 28 + k, chiaro)
        t.p(39 - k, 28 + k, chiaro)
    t.rett(30, 39, 34, 43, chiaro)
    # griglia di finestre
    for riga, y in enumerate(range(46, 106, 8)):
        for col, x in enumerate(range(4, 59, 9)):
            acceso = (riga * 5 + col * 3) % 4 != 0
            t.rett(x, y, x + 8, y + 6, scuro)
            t.rett(x + 1, y + 1, x + 7, y + 5, vetro if acceso else scuro)
            if acceso:
                t.rett(x + 1, y + 1, x + 4, y + 2, chiaro)
    # striscia neon centrale
    for y in range(44, 110):
        t.p(31, y, acc if (y // 3) % 2 else chiaro)
        t.p(32, y, freddo)
    # ventole laterali con vapore
    for x0 in (0, 54):
        t.rett(x0, 76, x0 + 10, 100, scuro)
        for y in range(78, 100, 3):
            t.rett(x0 + 1, y, x0 + 9, y + 2, chiaro)
    for y in range(64, 78):
        soglia = (y - 64) / 14 * 0.8
        for x in list(range(0, 12)) + list(range(52, W)):
            if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia:
                t.px[x, y] = chiaro
    # griglia prospettica in basso, solo ai lati della porta
    for y in range(112, H):
        for x in list(range(0, 20)) + list(range(44, W)):
            if (x + y) % 5 == 0:
                t.p(x, y, freddo)
    # porta con cornice neon
    t.rett(22, 106, 42, H, scuro)
    t.rett(23, 107, 41, H, vetro)
    t.rett(31, 107, 33, H, chiaro)
    for x in (22, 41):
        t.rett(x, 106, x + 1, H, acc)
    t.rett(22, 106, 42, 107, acc)


def edificio_spray(t, r):
    """Palazzone londinese: comignoli, nebbia, roundel TUBE, scale antincendio, tag e bottega."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, rosa, freddo = r["accento"], r["caldo"], r["rosa"], r["freddo"]
    t.rett(0, 0, W, H, base)
    for riga, y in enumerate(range(0, H, 4)):
        t.trama(0, y, W, y + 1, base, scuro, 0.55)
        for x in range(0 if riga % 2 else 3, W, 6):
            t.p(x, y + 1, scuro)
            if (x // 6 + riga) % 3 == 0:
                t.p(x, y + 2, chiaro)
    # comignoli sul tetto
    for x in (8, 26, 44):
        t.rett(x, 0, x + 6, 8, scuro)
        t.rett(x - 1, 0, x + 7, 2, chiaro)
        t.p(x + 2, 3, chiaro)
    # nebbia in alto
    for y in range(8, 16):
        soglia = 0.75 - (y - 8) * 0.1
        for x in range(W):
            if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia:
                t.px[x, y] = chiaro
    # coronamento
    t.rett(0, 16, W, 19, scuro)
    t.rett(0, 18, W, 19, chiaro)
    # roundel TUBE
    t.ellisse(32, 32, 10, 10, acc)
    t.ellisse(32, 32, 7, 7, chiaro)
    t.rett(20, 30, 44, 35, freddo)
    testo(t, 24, 30, "TUBE", chiaro)
    # finestre: 4 file x 2 colonne
    for riga, y in enumerate((46, 62, 78, 94)):
        for col, x in enumerate((3, 31)):
            t.rett(x, y, x + 18, y + 11, chiaro)
            t.rett(x + 1, y + 1, x + 17, y + 10, scuro)
            acceso = (riga + col) % 3 == 1
            if acceso:
                t.trama(x + 2, y + 2, x + 16, y + 9, caldo, scuro, 0.6)
            else:
                t.trama(x + 2, y + 2, x + 16, y + 9, vetro, scuro, 0.5)
            t.rett(x + 8, y + 1, x + 9, y + 10, chiaro)
            t.rett(x - 1, y + 11, x + 19, y + 12, chiaro)
    # scala antincendio a destra
    t.rett(54, 19, 56, 116, chiaro)
    for y in range(23, 116, 12):
        t.rett(52, y, 62, y + 2, scuro)
        t.rett(52, y + 2, 62, y + 3, chiaro)
    for y in range(23, 104, 12):
        t.linea(56, y + 3, 60, y + 12, chiaro)
    # pluviale
    t.rett(60, 19, 62, 116, scuro)
    # tag graffiti in basso
    for k, x in enumerate(range(2, 30)):
        y = 108 + (k % 3) - (1 if 10 < k < 20 else 0)
        t.rett(x, y, x + 1, y + 6, rosa)
        if k % 4 == 0:
            t.p(x, y - 1, chiaro)
    t.rett(4, 116, 28, 117, acc)
    # negozio caldo e porta
    t.rett(30, 106, 52, 114, scuro)
    t.rett(31, 107, 51, 108, caldo)
    t.trama(31, 109, 51, 113, caldo, scuro, 0.5)
    porta(t, 34, 114, 48, H, scuro, caldo, chiaro)


def edificio_desktop(t, r):
    """Gestore di file a tutta altezza: barra del titolo, icone, documento, avanzamento, taskbar."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, rosa, freddo = r["accento"], r["caldo"], r["rosa"], r["freddo"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 0, W, H, base, chiaro, 0.12)
    # finestra
    t.rett(2, 2, W - 2, 112, scuro)
    t.rett(3, 3, W - 3, 111, chiaro)
    # barra del titolo
    t.rett(3, 3, W - 3, 12, freddo)
    t.rett(3, 11, W - 3, 12, scuro)
    testo(t, 5, 5, "OPEN RUN", chiaro)
    for i, col in enumerate((chiaro, caldo, rosa)):
        x = 40 + i * 7
        t.rett(x, 5, x + 5, 10, col)
        t.p(x + 1, 6, scuro)
        t.p(x + 3, 8, scuro)
    # riga menu
    t.rett(3, 12, W - 3, 18, base)
    testo(t, 5, 13, "FILE", scuro)
    testo(t, 22, 13, "VIEW", scuro)
    testo(t, 39, 13, "RUN", scuro)
    # colonna icone
    t.rett(3, 18, 17, 110, chiaro)
    for i, col in enumerate((acc, caldo, rosa, freddo, acc, caldo, rosa, freddo)):
        y = 21 + i * 11
        t.rett(5, y + 2, 15, y + 10, scuro)
        t.rett(6, y, 12, y + 2, scuro)
        t.rett(6, y + 1, 14, y + 9, col)
        t.rett(6, y + 1, 14, y + 2, chiaro)
        t.p(10, y + 5, scuro)
        t.p(10, y + 7, scuro)
    # pannello principale
    t.rett(17, 18, W - 3, 110, chiaro)
    t.rett(18, 19, W - 4, 109, base)
    # documento con righe di testo
    t.rett(21, 22, 57, 52, scuro)
    t.rett(22, 23, 56, 51, chiaro)
    for k in range(7):
        t.rett(24, 26 + k * 4, 54 - (k % 3) * 6, 27 + k * 4, scuro)
    # barra di avanzamento
    t.rett(21, 56, 57, 62, scuro)
    t.rett(22, 57, 56, 61, chiaro)
    t.rett(23, 58, 45, 60, acc)
    for x in range(23, 45, 4):
        t.rett(x, 58, x + 1, 60, base)
    # pulsanti OK / NO
    t.rett(21, 66, 36, 74, scuro)
    t.rett(22, 67, 35, 73, acc)
    testo(t, 26, 68, "OK", chiaro)
    t.rett(40, 66, 55, 74, scuro)
    t.rett(41, 67, 54, 73, chiaro)
    testo(t, 45, 68, "NO", scuro)
    # casella di scelta e righe elenco
    for k in range(3):
        y = 80 + k * 8
        t.rett(21, y, 25, y + 4, scuro)
        t.rett(22, y + 1, 24, y + 3, acc if k == 1 else chiaro)
        t.rett(28, y + 1, 54 - k * 5, y + 3, scuro)
    # barra di stato
    t.rett(3, 100, W - 3, 110, base)
    t.rett(3, 100, W - 3, 101, scuro)
    testo(t, 5, 102, "OK", scuro)
    t.rett(40, 101, 41, 109, scuro)
    t.rett(42, 101, 43, 109, scuro)
    # cursore
    for k in range(8):
        t.rett(44 + k, 100 + k, 46 + k, 102 + k, scuro)
        t.rett(45 + k, 100 + k, 46 + k, 101 + k, chiaro)
    t.rett(44, 100, 48, 104, scuro)
    # taskbar
    t.rett(0, 116, W, H, acc)
    t.rett(0, 116, W, 117, chiaro)
    for i in range(5):
        x = 3 + i * 12
        t.rett(x, 119, x + 9, 126, chiaro if i == 0 else scuro)
        if i == 0:
            testo(t, x + 3, 120, "M", scuro)
    t.rett(54, 119, 61, 126, caldo)


VARIANTI = {
    "lv_01_neon": edificio_neon,
    "lv_02_atomico": edificio_atomico,
    "lv_03_foglie": edificio_foglie,
    "lv_04_cromo": edificio_cromo,
    "lv_05_spray": edificio_spray,
    "lv_06_desktop": edificio_desktop,
}


def foglio_confronto(righe):
    """Origine | variante per ogni livello, con barra del colore del livello."""
    margine, gap_coppia, gap_riga, barra = 8, 6, 10, 3
    w = margine + barra + 4 + W + gap_coppia + W + margine
    h = margine + len(righe) * (H + gap_riga) - gap_riga + margine
    foglio = Image.new("RGBA", (w, h), (84, 88, 96, 255))
    for y in range(h):
        for x in range(w):
            if (x // 8 + y // 8) % 2 == 0:
                foglio.putpixel((x, y), (72, 76, 84, 255))
    for i, (_livello, orig, var, acc) in enumerate(righe):
        y = margine + i * (H + gap_riga)
        x = margine
        for yy in range(y, y + H):
            for xx in range(x, x + barra):
                foglio.putpixel((xx, yy), acc)
        foglio.alpha_composite(orig, (x + barra + 4, y))
        foglio.alpha_composite(var, (x + barra + 4 + W + gap_coppia, y))
    return foglio


def main():
    righe = []
    for livello in LIVELLI:
        cartella = SCENARI / livello / "oggetti"
        sorgente = cartella / "obj_edificio_alto.png"
        if not sorgente.exists():
            print("saltato %s: nessun obj_edificio_alto.png" % livello)
            continue
        originale = Image.open(sorgente).convert("RGBA")
        if originale.size != (W, H):
            print("saltato %s: %s invece di %dx%d" % (livello, originale.size, W, H))
            continue
        r = ruoli(cartella)
        print("%s: %d colori %s" % (livello, len(r["palette"]), r["palette"]))
        t = Tela(W, H)
        VARIANTI[livello](t, r)
        destinazione = USCITA / livello / "obj_edificio_alto_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        t.img.save(destinazione)
        righe.append((livello, originale, t.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_edificio_alto.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
