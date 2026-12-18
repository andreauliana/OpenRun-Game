#!/usr/bin/env python3
"""G2 V49 - edificio basso alternativo, una variante per livello (96x64).

Legge in sola lettura i PNG oggetti di GRAFICA/scenari/<livello>/oggetti/:
i toni della facciata vengono dal suo obj_edificio_basso.png, gli accenti
dagli altri oggetti del livello. Ogni variante ha le stesse dimensioni
dell'originale, palette del livello e dithering Bayer. Salva:
  UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_edificio_basso_alt.png
  UFFICIO/Dipartimento Grafico/proposte_v49/confronto_edificio_basso.png
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_edificio_basso.py"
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

W, H = 96, 64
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
    png = cartella / "obj_edificio_basso.png"
    propria = colori_png(png)
    base = propria[0]
    toni = sorted(set(propria), key=luminanza)
    scuro, medio, chiaro = toni[0], toni[len(toni) // 2], toni[-1]

    def distanza(c, d):
        return sum((a - b) ** 2 for a, b in zip(c[:3], d[:3]))

    # vetro: il colore piu' luminoso della palette abbastanza lontano dalla facciata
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
    "C": ("011", "100", "100", "100", "011"),
    "D": ("110", "101", "101", "101", "110"),
    "E": ("111", "100", "110", "100", "111"),
    "F": ("111", "100", "110", "100", "100"),
    "G": ("011", "100", "101", "101", "011"),
    "H": ("101", "101", "111", "101", "101"),
    "I": ("111", "010", "010", "010", "111"),
    "L": ("100", "100", "100", "100", "111"),
    "N": ("101", "111", "111", "101", "101"),
    "O": ("010", "101", "101", "101", "010"),
    "P": ("110", "101", "110", "100", "100"),
    "R": ("110", "101", "110", "101", "101"),
    "S": ("011", "100", "010", "001", "110"),
    "T": ("111", "010", "010", "010", "010"),
    "U": ("101", "101", "101", "101", "011"),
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
    """Arcade al neon: tetto acceso, insegna ARCADE, vetrine grandi e porta ad arco."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo = r["accento"], r["caldo"]
    t.rett(0, 0, W, H, base)
    t.sfuma(base, scuro, 26, H - 1, 0.05, 0.35)
    # tetto con tubo al neon
    t.rett(0, 0, W, 5, acc)
    t.rett(0, 5, W, 6, chiaro)
    t.rett(0, 6, W, 8, scuro)
    # insegna
    t.rett(24, 11, 72, 22, scuro)
    t.rett(25, 12, 71, 13, acc)
    testo_largo(t, 27, 14, "ARCADE", chiaro)
    for x in range(26, 71, 4):
        t.p(x, 21, acc if (x // 4) % 2 else caldo)
    # vetrine grandi
    for x in (7, 55):
        finestra(t, x, 26, 34, 14, vetro, scuro, chiaro)
        for k in range(6):
            t.p(x + 3 + k, 28 + k, chiaro)
        t.rett(x, 40, x + 34, 41, chiaro)
    # vetrine piccole ai lati
    for x in (6, 74):
        finestra(t, x, 48, 16, 12, vetro, scuro, chiaro)
    # porta ad arco
    t.rett(38, 48, 58, H, acc)
    t.rett(40, 50, 56, H, scuro)
    t.rett(42, 52, 54, H, vetro)
    t.ellisse(48, 51, 5, 4, vetro)
    t.rett(47, 52, 49, H, chiaro)
    t.p(53, 57, caldo)
    t.rett(38, H - 2, 58, H, chiaro)
    # stelle al neon sulla facciata
    for x, y in ((12, 44), (30, 46), (66, 44), (84, 46)):
        t.p(x, y, acc)
        t.p(x - 1, y, chiaro)
        t.p(x + 1, y, chiaro)
        t.p(x, y - 1, chiaro)
        t.p(x, y + 1, chiaro)


def edificio_atomico(t, r):
    """Centrale atomica: cupola rubino, oblò rotondi, fasce di pericolo e tubi."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo = r["accento"], r["caldo"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 8, W, H, base, scuro, 0.18)
    # cupola sul tetto
    t.ellisse(48, 8, 11, 9, acc)
    t.ellisse(45, 6, 5, 4, chiaro)
    t.rett(0, 8, W, 11, caldo)
    t.rett(0, 11, W, 12, scuro)
    # giunti dei pannelli e rivetti
    for y in range(18, H, 10):
        t.rett(2, y, W - 2, y + 1, scuro)
        for x in range(5, W - 4, 7):
            t.p(x, y, chiaro)
    # oblò
    for cx, cy in ((22, 24), (48, 22), (74, 24), (22, 38), (48, 36), (74, 38)):
        t.ellisse(cx, cy, 7, 7, scuro)
        t.ellisse(cx, cy, 6, 6, vetro)
        t.ellisse(cx - 2, cy - 2, 2, 2, chiaro)
        t.p(cx + 3, cy + 3, acc)
    # fasce di pericolo a zig-zag
    for x0, x1 in ((6, 38), (58, 90)):
        y = 46
        for k, x in enumerate(range(x0, x1)):
            col = caldo if (k // 3) % 2 == 0 else scuro
            t.rett(x, y, x + 1, y + 5, col)
    # porta a tenuta
    porta(t, 40, 46, 56, H, scuro, vetro, acc)
    t.rett(40, 46, 56, 48, caldo)
    # tubi laterali
    for x in (3, 89):
        t.rett(x, 12, x + 4, H, scuro)
        t.rett(x, 12, x + 1, H, chiaro)
        for y in range(16, H, 12):
            t.rett(x - 1, y, x + 5, y + 2, acc)
    # scintilla atomica
    for k in range(6):
        t.p(48 + k, 14 - (k * k) // 5, chiaro)


def edificio_foglie(t, r):
    """Serra tropicale: vetrate con piante, travi, tenda a righe e rampicanti."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, verde, rosa = r["accento"], r["caldo"], r["verde"], r["rosa"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 6, W, H, base, scuro, 0.22)
    # tetto in foglie
    t.rett(0, 0, W, 6, scuro)
    t.trama(0, 0, W, 6, scuro, verde, 0.5)
    t.rett(0, 5, W, 6, chiaro)
    # travi
    for x in (0, 46, 93):
        t.rett(x, 0, x + 3, 44, scuro)
        t.rett(x, 0, x + 1, 44, chiaro)
    # vetrate con piante dentro
    for x0 in (5, 51):
        finestra(t, x0, 9, 38, 30, vetro, scuro, chiaro)
        # piante nella vetrata
        for k, (px, alt) in enumerate(((x0 + 8, 12), (x0 + 18, 16), (x0 + 28, 10))):
            for y in range(37 - alt, 37, 2):
                t.p(px + (y % 3) - 1, y, scuro)
                t.p(px, y - 1, verde if (y + k) % 3 else caldo)
            t.rett(px - 3, 37, px + 4, 39, caldo)
        for k in range(8):
            t.p(x0 + 3 + k, 11 + k, chiaro)
    # fioriere sotto le vetrate
    for x0 in (5, 51):
        t.rett(x0, 39, x0 + 38, 42, scuro)
        for x in range(x0 + 2, x0 + 37, 3):
            t.p(x, 40, rosa if x % 2 else caldo)
    # tenda a righe sulla porta
    for x in range(34, 62, 4):
        t.rett(x, 44, x + 2, 49, acc)
        t.rett(x + 2, 44, x + 4, 49, chiaro)
    for x in range(34, 62):
        if (x - 34) % 4 < 2:
            t.p(x, 49, acc)
    # porta di legno
    porta(t, 40, 50, 56, H, scuro, caldo, chiaro)
    t.rett(42, 52, 54, 53, chiaro)
    # rampicanti che scendono dal tetto
    for x in (10, 26, 62, 80):
        for y in range(6, 12 + x % 7, 2):
            t.p(x + (y % 3 == 0), y, verde)
            t.p(x + 1, y + 1, acc)


def edificio_cromo(t, r):
    """Palazzo notturno cromo: tramonto a griglia, finestre accese e striscia neon."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, freddo = r["accento"], r["freddo"]
    # cielo: scuro in alto, acceso verso l'orizzonte
    t.rett(0, 0, W, 16, scuro)
    for y in range(16):
        soglia = 0.15 + 0.8 * (y / 15)
        for x in range(W):
            if (BAYER4[y % 4][x % 4] + 0.5) / 16 < soglia:
                t.px[x, y] = freddo if y < 8 else acc
    # sole a strisce
    t.ellisse(48, 16, 11, 10, vetro)
    for y in range(10, 16, 2):
        t.rett(36, y, 60, y + 1, acc)
    t.rett(0, 15, W, 16, chiaro)
    # facciata
    t.rett(0, 16, W, H, base)
    t.trama(0, 16, W, H, base, scuro, 0.3)
    # griglia di finestre
    for riga, y in enumerate((20, 30, 40, 50)):
        for col, x in enumerate((7, 23, 39, 55, 71, 87)):
            acceso = (riga * 7 + col * 3) % 4 != 0
            colore = vetro if acceso else scuro
            t.rett(x, y, x + 8, y + 6, scuro)
            t.rett(x + 1, y + 1, x + 7, y + 5, colore)
            if acceso:
                t.rett(x + 1, y + 1, x + 4, y + 2, chiaro)
    # striscia neon verticale al centro
    for y in range(16, H):
        t.p(47, y, acc)
        t.p(48, y, chiaro if (y // 3) % 2 else acc)
        t.p(49, y, freddo)
    # griglia prospettica in basso
    for y in range(56, H):
        for x in range(W):
            if (x + y) % 6 == 0:
                t.p(x, y, chiaro)
    # porta
    porta(t, 40, 50, 56, H, chiaro, scuro, acc)
    t.rett(42, 52, 54, H, freddo)
    t.rett(47, 52, 49, H, chiaro)


def edificio_spray(t, r):
    """Caseggiato londinese: mattoni, finestre miste, negozio CAFE e tag sul muro."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, rosa = r["accento"], r["caldo"], r["rosa"]
    # muratura a mattoni: letti di malta e giunti sfalsati
    t.rett(0, 0, W, H, base)
    for riga, y in enumerate(range(0, H, 4)):
        t.trama(0, y, W, y + 1, base, scuro, 0.55)
        for x in range(0 if riga % 2 else 3, W, 6):
            t.p(x, y + 1, scuro)
            if (x // 6 + riga) % 3 == 0:
                t.p(x, y + 2, chiaro)
    t.trama(0, 6, W, H, base, chiaro, 0.1)
    # coronamento
    t.rett(0, 0, W, 5, scuro)
    t.rett(0, 4, W, 5, chiaro)
    # finestre
    for riga, y in enumerate((10, 21, 32)):
        for col, x in enumerate((8, 30, 52)):
            if riga == 2 and col == 2:
                continue
            t.rett(x, y, x + 16, y + 9, chiaro)
            t.rett(x + 1, y + 1, x + 15, y + 8, scuro)
            acceso = (riga + col) % 3 == 1
            if acceso:
                t.trama(x + 2, y + 2, x + 14, y + 7, caldo, scuro, 0.6)
            else:
                t.trama(x + 2, y + 2, x + 14, y + 7, vetro, scuro, 0.5)
            t.rett(x + 8, y + 1, x + 9, y + 8, chiaro)
            t.rett(x - 1, y + 9, x + 17, y + 10, chiaro)
    # negozio CAFE
    t.rett(8, 45, 56, 54, scuro)
    t.rett(9, 46, 55, 47, caldo)
    testo_largo(t, 15, 48, "CAFE", chiaro)
    # porta con vetro caldo
    porta(t, 40, 54, 56, H, scuro, caldo, chiaro)
    t.rett(42, 55, 54, 58, chiaro)
    # tag graffiti sul muro di destra
    for k, x in enumerate(range(62, 90)):
        y = 40 + (k % 3) - (1 if 10 < k < 20 else 0)
        t.rett(x, y, x + 1, y + 6, rosa)
        if k % 4 == 0:
            t.p(x, y - 1, chiaro)
    t.rett(64, 47, 88, 48, acc)
    for x in (66, 74, 82):
        t.p(x, 49, acc)
    # pluviale
    t.rett(92, 5, 95, H, scuro)
    t.rett(92, 5, 93, H, chiaro)
    t.rett(90, 20, 94, 22, scuro)


def edificio_desktop(t, r):
    """Finestra di sistema: barra del titolo, cartelle come finestre, cursore e taskbar."""
    base, scuro, chiaro, vetro = r["base"], r["scuro"], r["chiaro"], r["vetro"]
    acc, caldo, rosa, freddo = r["accento"], r["caldo"], r["rosa"], r["freddo"]
    t.rett(0, 0, W, H, base)
    t.trama(0, 10, W, 56, base, chiaro, 0.15)
    # barra del titolo
    t.rett(0, 0, W, 10, freddo)
    t.rett(0, 9, W, 10, scuro)
    testo(t, 5, 3, "OPEN RUN", chiaro)
    for i, col in enumerate((chiaro, caldo, rosa)):
        x = 72 + i * 8
        t.rett(x, 3, x + 5, 8, col)
        t.p(x + 1, 4, scuro)
    # cartelle-finestra
    for x0, y0, col in ((8, 14, acc), (54, 14, caldo)):
        t.rett(x0, y0, x0 + 34, y0 + 4, scuro)
        t.rett(x0 + 2, y0 - 3, x0 + 14, y0, scuro)
        t.rett(x0 + 1, y0 + 1, x0 + 33, y0 + 26, col)
        t.rett(x0 + 1, y0 + 1, x0 + 33, y0 + 2, chiaro)
        t.rett(x0 + 1, y0 + 25, x0 + 33, y0 + 26, scuro)
        # documento dentro la cartella
        t.rett(x0 + 8, y0 + 6, x0 + 26, y0 + 21, scuro)
        t.rett(x0 + 9, y0 + 7, x0 + 25, y0 + 20, vetro)
        for k in range(3):
            t.rett(x0 + 11, y0 + 9 + k * 3, x0 + 23 - k * 4, y0 + 10 + k * 3, scuro)
    # finestra piccola
    t.rett(30, 38, 66, 52, scuro)
    t.rett(31, 39, 65, 41, acc)
    t.rett(31, 42, 65, 51, chiaro)
    testo(t, 34, 44, "OK", scuro)
    # cursore
    for k in range(9):
        t.rett(70 + k, 38 + k, 72 + k, 40 + k, scuro)
        t.rett(71 + k, 38 + k, 72 + k, 39 + k, chiaro)
    t.rett(70, 38, 74, 42, scuro)
    t.p(70, 38, chiaro)
    # porta a forma di pulsante
    t.rett(40, 54, 56, 58, scuro)
    t.rett(41, 55, 55, 57, chiaro)
    # taskbar
    t.rett(0, 58, W, H, acc)
    t.rett(0, 58, W, 59, chiaro)
    for i in range(5):
        x = 4 + i * 12
        t.rett(x, 60, x + 8, 63, chiaro if i == 0 else scuro)
    t.rett(86, 60, 92, 63, caldo)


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
        sorgente = cartella / "obj_edificio_basso.png"
        if not sorgente.exists():
            print("saltato %s: nessun obj_edificio_basso.png" % livello)
            continue
        r = ruoli(cartella)
        print("%s: %d colori %s" % (livello, len(r["palette"]), r["palette"]))
        t = Tela(W, H)
        VARIANTI[livello](t, r)
        destinazione = USCITA / livello / "obj_edificio_basso_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        t.img.save(destinazione)
        originale = Image.open(sorgente).convert("RGBA")
        righe.append((livello, originale, t.img, r["accento"]))
        print("disegnato %s" % destinazione.relative_to(RADICE))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_edificio_basso.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
