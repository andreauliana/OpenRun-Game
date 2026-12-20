#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# disegna_viale_nogara.py (Claude, 20/12, su richiesta di Andrea)
# Elementi di via Monsignor Nogara (Udine) per lv_03_foglie, dalle foto di
# Andrea del 20/12: alberi spogli e misti dello spartitraffico, sempreverdi,
# cespugli rossi, lampione a Y, siepe, casa colonica in mattoni, condomini,
# capannone blu, cartelli della rotatoria, cartello UDINE, isola rotatoria.
# Disegnati da zero in pixel art (pochi colori), nessun materiale esterno.
#
# Uso, dalla radice sglavinated_src:
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/disegna_viale_nogara.py"          # solo i PNG che mancano
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/disegna_viale_nogara.py" --forza  # ridisegna tutto
# Scrive GRAFICA/scenari/lv_03_foglie/oggetti/obj_viale_*.png e i raw
# motore_nuovo/dati/sprite_raw/scenari/lv_03_foglie/viale_*.sglraw.
# Se Andrea ridisegna un PNG: converti_oggetti_raw.py aggiorna il raw.
import math
import random
import struct
import sys
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
PNG_DIR = RADICE / "GRAFICA" / "scenari" / "lv_03_foglie" / "oggetti"
RAW_DIR = RADICE / "motore_nuovo" / "dati" / "sprite_raw" / "scenari" / "lv_03_foglie"

T = (0, 0, 0, 0)


def c(h):
    h = h.lstrip("#")
    return (int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16), 255)


class Tela:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.im = Image.new("RGBA", (w, h), T)
        self.px = self.im.load()

    def p(self, x, y, col):
        x, y = int(round(x)), int(round(y))
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = col

    def get(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            return self.px[x, y]
        return T

    def rett(self, x0, y0, x1, y1, col):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.p(x, y, col)

    def linea(self, x0, y0, x1, y1, col, spessore=1):
        n = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
        for i in range(n + 1):
            t = i / max(1, n)
            x, y = x0 + (x1 - x0) * t, y0 + (y1 - y0) * t
            for d in range(spessore):
                self.p(x + d - spessore // 2, y, col)

    def ellisse(self, cx, cy, rx, ry, col, cond=None):
        for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
            for x in range(int(cx - rx) - 1, int(cx + rx) + 2):
                dx, dy = (x - cx) / max(0.5, rx), (y - cy) / max(0.5, ry)
                if dx * dx + dy * dy <= 1.0 and (cond is None or cond(x, y)):
                    self.p(x, y, col)


# ---------------------------------------------------------------- alberi
CORTECCIA = c("4A4038")
CORTECCIA_L = c("6E6258")
RAMETTI = c("5E544C")


def rami(t, x, y, ang, lung, spess, liv, rnd, foglie=None):
    x1 = x + math.cos(ang) * lung
    y1 = y - math.sin(ang) * lung
    t.linea(x, y, x1, y1, CORTECCIA if spess > 1 else RAMETTI, max(1, spess))
    if spess >= 2:
        t.linea(x + 1, y, x1 + 1, y1, CORTECCIA_L, 1)
    if liv == 0 or lung < 3:
        if foglie and rnd.random() < 0.8:
            col = rnd.choice(foglie)
            t.p(x1, y1, col)
            if rnd.random() < 0.6:
                t.p(x1 + rnd.choice((-1, 1)), y1 + rnd.choice((0, 1)), col)
        return
    n = 2 if rnd.random() < 0.75 else 3
    for k in range(n):
        da = rnd.uniform(0.25, 0.6) * (1 if k % 2 == 0 else -1) + rnd.uniform(-0.12, 0.12)
        rami(t, x1, y1, ang + da, lung * rnd.uniform(0.62, 0.8), spess - 1, liv - 1, rnd, foglie)


def albero_spoglio(seme, w=64, h=112, foglie=None, chioma_larga=1.0):
    """Albero spoglio d'inverno come nello spartitraffico (foto 2547-2556)."""
    rnd = random.Random(seme)
    t = Tela(w, h)
    base_x, base_y = w // 2, h - 1
    tronco = int(h * 0.30)
    t.rett(base_x - 1, base_y - tronco, base_x + 1, base_y, CORTECCIA)
    t.linea(base_x + 1, base_y - tronco, base_x + 1, base_y, CORTECCIA_L)
    for k in range(3 if chioma_larga > 0.9 else 2):
        ang = math.pi / 2 + (k - 1) * 0.42 * chioma_larga + rnd.uniform(-0.1, 0.1)
        rami(t, base_x, base_y - tronco, ang, h * 0.24, 3, 5, rnd, foglie)
    return t


def sempreverde(seme, w=56, h=80):
    """Sempreverde fitto e scuro (alloro, leccio) dello spartitraffico."""
    rnd = random.Random(seme)
    t = Tela(w, h)
    scuro, medio, chiaro, ombra = c("1C3320"), c("2B4A2E"), c("3F6A3E"), c("142618")
    t.rett(w // 2 - 1, h - 12, w // 2 + 1, h - 1, CORTECCIA)
    for _ in range(26):
        cx = w / 2 + rnd.uniform(-w * 0.28, w * 0.28)
        cy = h * 0.45 + rnd.uniform(-h * 0.3, h * 0.25)
        r = rnd.uniform(7, 12)
        t.ellisse(cx, cy, r, r * 1.05, medio)
    # luce dall'alto a sinistra, ombra in basso a destra, foglie a scacchi
    for y in range(h):
        for x in range(w):
            if t.get(x, y) != medio:
                continue
            sopra = t.get(x - 2, y - 3) == T
            sotto = t.get(x + 2, y + 3) == T
            if sopra and (x + y) % 2 == 0:
                t.p(x, y, chiaro)
            elif sotto:
                t.p(x, y, ombra if (x + y) % 2 else scuro)
            elif rnd.random() < 0.18:
                t.p(x, y, scuro)
    return t


def cespuglio_rosso(seme, w=44, h=30):
    """Cespuglio di fotinia (rosso e verde) come nella foto 2549."""
    rnd = random.Random(seme)
    t = Tela(w, h)
    verde, verde_s, rosso, rosso_s = c("2E4A2C"), c("1E3320"), c("8A3226"), c("5E2018")
    for _ in range(14):
        cx, cy = w / 2 + rnd.uniform(-w * 0.32, w * 0.32), h * 0.55 + rnd.uniform(-h * 0.2, h * 0.2)
        r = rnd.uniform(6, 9)
        t.ellisse(cx, cy, r * 1.1, r * 0.8, verde)
    for y in range(h):
        for x in range(w):
            if t.get(x, y) == T:
                continue
            alto = y < h * 0.5
            if alto and rnd.random() < 0.45:
                t.p(x, y, rosso if (x + y) % 2 == 0 else rosso_s)
            elif t.get(x + 1, y + 2) == T or rnd.random() < 0.2:
                t.p(x, y, verde_s)
    return t


# ---------------------------------------------------------------- arredo
def lampione_y(w=72, h=150):
    """Lampione a doppio braccio (a Y) al centro dello spartitraffico."""
    t = Tela(w, h)
    palo, palo_l, palo_s = c("7C828A"), c("A8AEB6"), c("50555C")
    vetro, vetro_l, cappello = c("FFB050"), c("FFE0A0"), c("30333A")
    cx = w // 2
    t.rett(cx - 1, 22, cx + 1, h - 1, palo)
    t.linea(cx - 1, 22, cx - 1, h - 1, palo_l)
    t.linea(cx + 1, 22, cx + 1, h - 1, palo_s)
    t.rett(cx - 2, h - 8, cx + 2, h - 1, palo_s)
    # bracci che si aprono a Y e poi vanno quasi orizzontali
    for lato in (-1, 1):
        x, y = cx, 24
        for i in range(30):
            dx = lato
            dy = -1 if i < 8 else (-1 if i % 4 == 0 and i < 20 else 0)
            x, y = x + dx, y + dy
            t.p(x, y, palo)
            t.p(x, y + 1, palo_s)
        # testa piatta con vetro sotto
        x0, x1 = (x - 2, x + 8) if lato > 0 else (x - 8, x + 2)
        t.rett(x0, y - 1, x1, y + 1, cappello)
        t.rett(x0 + 1, y + 2, x1 - 1, y + 2, vetro)
        t.rett(x0 + 3, y + 2, x1 - 3, y + 2, vetro_l)
    return t


def siepe(seme, w=128, h=48):
    """Arbusti lungo il lato destro (foto 2547-2549; Andrea 20/12: arbusti
    tondi e irregolari, non blocchi verdi alti): cespugli di altezze diverse
    accostati, con qualche varco."""
    rnd = random.Random(seme)
    t = Tela(w, h)
    sc, me, ch, ombra = c("1A2E1C"), c("27432A"), c("3A5E38"), c("142618")
    x = rnd.uniform(4, 10)
    while x < w - 8:
        r = rnd.uniform(7, 15)
        alto = rnd.uniform(0.45, 1.0)
        for _ in range(int(r // 2) + 3):
            cx = x + rnd.uniform(-r * 0.5, r * 0.5)
            cy = h - r * alto * 1.1 + rnd.uniform(-3, 3)
            rr = r * rnd.uniform(0.6, 0.95)
            t.ellisse(cx, cy, rr, rr * 0.9, me, cond=lambda xx, yy: yy < h)
        t.rett(int(x - r * 0.6), h - 3, int(x + r * 0.6), h - 1, me)
        x += r * rnd.uniform(1.1, 1.9) + (rnd.uniform(3, 8) if rnd.random() < 0.3 else 0)
    # luce dall'alto a sinistra, ombra in basso a destra, foglie a scacchi
    for y in range(h):
        for xx in range(w):
            if t.get(xx, y) != me:
                continue
            if t.get(xx - 2, y - 3) == T and (xx + y) % 2 == 0:
                t.p(xx, y, ch)
            elif t.get(xx + 2, y + 3) == T:
                t.p(xx, y, ombra if (xx + y) % 2 else sc)
            elif rnd.random() < 0.18:
                t.p(xx, y, sc)
    return t


def distributore(w=144, h=72):
    """Distributore di benzina di notte (Andrea 20/12): pensilina con le luci
    accese sotto, due colonnine, totem dei prezzi. I colori accesi e saturi
    restano accesi nel passaggio notte."""
    t = Tela(w, h)
    tetto, tetto_s, rosso, luce = c("D8D8D4"), c("9A9A96"), c("E02828"), c("FFE070")
    palo, colonna, colonna_s, vetro = c("6A6A70"), c("E8E8E8"), c("B0B0B0"), c("40E060")
    asf, asf_l = c("3A3A42"), c("FFD050")
    px0, px1 = 8, 104
    # piazzale illuminato sotto la pensilina
    for y in range(h - 10, h):
        for x in range(px0 - 4, px1 + 5):
            t.p(x, y, asf_l if (x + y) % 3 == 0 and y < h - 4 else asf)
    # pensilina: bordo bianco con fascia rossa, sotto file di luci
    t.rett(px0, 14, px1, 22, tetto)
    t.rett(px0, 17, px1, 19, rosso)
    t.rett(px0, 22, px1, 23, tetto_s)
    for x in range(px0 + 4, px1 - 2, 8):
        t.rett(x, 24, x + 3, 24, luce)
    for x in (px0 + 10, px1 - 12):
        t.rett(x, 25, x + 2, h - 10, palo)
    # colonnine
    for x in (px0 + 30, px0 + 60):
        t.rett(x, h - 26, x + 9, h - 10, colonna)
        t.rett(x + 7, h - 26, x + 9, h - 10, colonna_s)
        t.rett(x + 2, h - 23, x + 6, h - 19, vetro)
        t.rett(x, h - 28, x + 9, h - 27, rosso)
    # totem dei prezzi
    tx0, tx1 = 116, 136
    t.rett(tx0 + 8, h - 10, tx0 + 11, h - 1, palo)
    t.rett(tx0, 6, tx1, h - 10, c("1C1C22"))
    t.rett(tx0, 6, tx1, 14, rosso)
    for i, y in enumerate(range(18, h - 14, 8)):
        for x in range(tx0 + 3, tx1 - 2):
            if (x + i) % 4 != 0:
                t.p(x, y, luce if i % 2 == 0 else vetro)
            t.p(x, y + 1, luce if (i % 2 == 0 and x % 2 == 0) else c("1C1C22"))
    return t


def casa_colonica(w=112, h=76):
    """Casa colonica in mattoni mezza diroccata con graffiti (foto 2554-2556)."""
    t = Tela(w, h)
    mat, mat_s, mat_l, malta = c("8C4A32"), c("6A3424"), c("A86044"), c("9A7A64")
    tetto, tetto_s, buio = c("5C2E22"), c("3E1E16"), c("1A1210")
    base = 30
    t.rett(4, base, w - 5, h - 1, mat)
    for y in range(base, h):
        for x in range(4, w - 4):
            if y % 4 == 0:
                t.p(x, y, malta if x % 3 else mat)
            elif (x + (y // 4) * 4) % 8 == 0:
                t.p(x, y, mat_s)
    t.linea(4, base, 4, h - 1, mat_l)
    # tetto a due falde, a destra crollato (travi a vista)
    for y in range(12, base):
        k = (y - 12) / (base - 12)
        x0, x1 = int(w / 2 - (w / 2 - 2) * k), int(w / 2 + (w / 2 - 2) * k)
        for x in range(x0, x1 + 1):
            rotto = x > w * 0.62 and (x * 7 + y * 3) % 5 < 2
            t.p(x, y, tetto_s if rotto else (tetto if (x + y) % 4 else tetto_s))
    for k in range(4):
        x = int(w * 0.66) + k * 7
        t.linea(x, 16 + k, x + 3, base - 1, buio)
    # finestre vuote e porta
    for fx in (14, 34, 70, 88):
        t.rett(fx, base + 8, fx + 8, base + 18, buio)
        t.rett(fx - 1, base + 7, fx + 9, base + 7, malta)
    t.rett(50, base + 22, 60, h - 1, buio)
    t.rett(14, base + 28, 22, base + 38, buio)
    t.rett(88, base + 28, 96, base + 38, buio)
    # graffiti sul basso (pochi colori accesi: si leggono anche di notte)
    gr = [c("2FA8E0"), c("E040A0"), c("F0D020")]
    for i, x in enumerate(range(26, 46)):
        t.p(x, h - 6 + int(2 * math.sin(i)), gr[0])
    for i, x in enumerate(range(64, 84)):
        t.p(x, h - 8 + int(2 * math.cos(i * 0.8)), gr[1])
        if i % 3 == 0:
            t.p(x, h - 5, gr[2])
    return t


def condominio(seme, w=106, h=76, blocchi=2):
    """Condomini a schiera con tetti marroni (foto 2553-2556).
    Andrea 20/12 sera: due palazzine, non tre ("il terzo e' irreale")."""
    rnd = random.Random(seme)
    t = Tela(w, h)
    muro, muro_s, muro_l = c("B88A6A"), c("94684E"), c("D0A484")
    tetto, tetto_s, vetro, balc = c("6A3A2A"), c("4C281C"), c("3A4652"), c("E6DCD0")
    bw = w // blocchi
    for b in range(blocchi):
        x0, x1 = b * bw + 2, (b + 1) * bw - 3
        top = 22 + rnd.randint(-3, 3)
        t.rett(x0, top, x1, h - 1, muro if b % 2 == 0 else muro_l)
        t.linea(x1, top, x1, h - 1, muro_s)
        # tetto a capanna basso
        for y in range(top - 12, top):
            k = (y - (top - 12)) / 12
            m = (x0 + x1) / 2
            for x in range(int(m - (m - x0 + 3) * k), int(m + (x1 - m + 3) * k) + 1):
                t.p(x, y, tetto if (x // 2 + y) % 3 else tetto_s)
        for piano in range(3):
            y = top + 6 + piano * 16
            for fx in range(x0 + 5, x1 - 6, 12):
                t.rett(fx, y, fx + 5, y + 7, vetro)
                t.p(fx + 2, y, muro_s)
            t.rett(x0 + 3, y + 9, x1 - 3, y + 9, balc)
    return t


def capannone(w=160, h=64):
    """Capannone industriale grigio e blu (video: zona artigianale)."""
    t = Tela(w, h)
    grigio, grigio_s, blu, blu_s, vetro = c("A0A4A8"), c("7C8084"), c("3C6AB0"), c("2A4C80"), c("2C3440")
    t.rett(0, 12, w - 1, h - 1, grigio)
    t.rett(0, 12, w - 1, 14, grigio_s)
    t.rett(0, 20, w - 1, 30, blu)
    t.rett(0, 30, w - 1, 31, blu_s)
    for x in range(6, w - 10, 14):
        t.rett(x, 22, x + 9, 28, vetro)
    for x in range(0, w, 8):
        t.linea(x, 34, x, h - 1, grigio_s)
    t.rett(w // 2 - 12, h - 22, w // 2 + 12, h - 1, grigio_s)
    return t


def palo_cartello(t, x, y0, y1, col=c("1C1C20")):
    t.rett(x - 1, y0, x + 1, y1, col)


def cartello_rotatoria(w=40, h=84):
    """Cartello bianco di preavviso della rotatoria (foto 2555-2556)."""
    t = Tela(w, h)
    bianco, nero, grigio = c("F2F2EE"), c("18181C"), c("B0B0B0")
    palo_cartello(t, w // 2, 30, h - 1)
    t.rett(4, 2, w - 5, 34, bianco)
    t.rett(4, 2, w - 5, 2, grigio)
    t.ellisse(w / 2, 17, 8, 8, nero)
    t.ellisse(w / 2, 17, 5, 5, bianco)
    t.rett(w // 2 - 1, 25, w // 2 + 1, 33, nero)        # strada da sotto
    t.rett(8, 16, 12, 18, nero)                          # uscita a sinistra
    t.rett(w - 13, 16, w - 9, 18, nero)                  # uscita a destra
    t.rett(w // 2 - 1, 4, w // 2 + 1, 9, nero)           # dritto
    return t


def triangolo_rotatoria(w=36, h=72):
    """Triangolo di pericolo 'rotatoria' (foto 2552)."""
    t = Tela(w, h)
    rosso, bianco, nero = c("D02828"), c("F4F4F0"), c("18181C")
    palo_cartello(t, w // 2, 28, h - 1, c("8A8E94"))
    for y in range(2, 32):
        k = (y - 2) / 30
        x0, x1 = w / 2 - (w / 2 - 2) * k, w / 2 + (w / 2 - 2) * k
        for x in range(int(x0), int(x1) + 1):
            dentro = y > 7 and y < 29 and x > x0 + 3 and x < x1 - 3
            t.p(x, y, bianco if dentro else rosso)
    for a in range(0, 360, 30):
        r = math.radians(a)
        t.p(w / 2 + 5 * math.cos(r), 21 + 5 * math.sin(r), nero)
    t.p(w / 2 + 5, 17, nero); t.p(w / 2 + 6, 18, nero); t.p(w / 2 - 5, 25, nero)
    return t


def cartello_udine(w=48, h=60):
    """Cartello di inizio centro abitato UDINE / UDIN (video, fine)."""
    t = Tela(w, h)
    bianco, nero, bordo = c("F4F4F0"), c("141418"), c("2A2A30")
    palo_cartello(t, 8, 26, h - 1, c("8A8E94"))
    palo_cartello(t, w - 9, 26, h - 1, c("8A8E94"))
    t.rett(1, 2, w - 2, 28, bordo)
    t.rett(2, 3, w - 3, 27, bianco)
    font = {  # 3x5
        "U": ["101", "101", "101", "101", "111"], "D": ["110", "101", "101", "101", "110"],
        "I": ["111", "010", "010", "010", "111"], "N": ["101", "111", "111", "111", "101"],
        "E": ["111", "100", "110", "100", "111"],
    }

    def scrivi(testo, y):
        x = (w - (len(testo) * 4 - 1) * 2) // 2
        for ch in testo:
            for r, riga in enumerate(font[ch]):
                for k, b in enumerate(riga):
                    if b == "1":
                        t.rett(x + k * 2, y + r * 2, x + k * 2 + 1, y + r * 2 + 1, nero)
            x += 8
    scrivi("UDINE", 5)
    scrivi("UDIN", 16)
    return t


def isola_rotatoria(w=100, h=16):
    """Isola centrale della rotatoria: cordolo bianco e prato. Alberi e
    cartelli blu sono sprite a parte (stessa scala degli altri alberi)."""
    rnd = random.Random(7)
    t = Tela(w, h)
    cord, cord_s, prato, prato_s = c("C8C8C0"), c("707068"), c("2E5A2A"), c("244A22")
    cy, rx, ry = h / 2, w / 2 - 1, h / 2 - 1
    t.ellisse(w / 2, cy, rx, ry, cord)
    t.ellisse(w / 2, cy - 0.5, rx - 3, ry - 2, prato)
    for y in range(h):
        for x in range(w):
            if t.get(x, y) == prato and (x + y) % 2 == 0 and rnd.random() < 0.45:
                t.p(x, y, prato_s)
    t.ellisse(w / 2, cy + 1, rx, ry - 1, cord_s, cond=lambda x, y: y > cy + ry - 2)
    return t


def freccia_blu(w=16, h=36):
    """Cartello blu tondo con freccia in basso a destra (passaggio obbligatorio)."""
    t = Tela(w, h)
    blu, bianco, palo = c("1E50B4"), c("F4F4F4"), c("8A8E94")
    t.rett(w // 2 - 1, 12, w // 2, h - 1, palo)
    t.ellisse(w / 2 - 0.5, 7, 6.5, 6.5, blu)
    t.linea(w / 2 - 4, 4, w / 2 + 2, 10, bianco, 2)
    t.rett(int(w / 2), 8, int(w / 2) + 2, 10, bianco)
    t.rett(int(w / 2) + 2, 6, int(w / 2) + 2, 10, bianco)
    return t


def pannello_scuro(w=36, h=96):
    """Palo nero con pannello a messaggio variabile spento (foto 2552-2556)."""
    t = Tela(w, h)
    nero, grigio, led = c("16161A"), c("2C2C32"), c("D08020")
    palo_cartello(t, w - 8, 10, h - 1, nero)
    t.rett(2, 4, w - 6, 9, nero)
    t.rett(2, 10, w - 10, 30, grigio)
    t.rett(4, 12, w - 12, 28, nero)
    for x in range(6, w - 13, 4):
        t.p(x, 20, led)
    return t


ELEMENTI = {
    "viale_albero_spoglio_a": lambda: albero_spoglio(11, 64, 112),
    "viale_albero_spoglio_b": lambda: albero_spoglio(12, 56, 120, chioma_larga=0.7),
    "viale_albero_foglie": lambda: albero_spoglio(13, 64, 108, foglie=[c("8A4A2A"), c("A0602C"), c("6E3A22")]),
    "viale_sempreverde": lambda: sempreverde(21),
    "viale_cespuglio_rosso": lambda: cespuglio_rosso(22),
    "viale_lampione_y": lambda: lampione_y(),
    "viale_siepe": lambda: siepe(5),
    "viale_casa_colonica": lambda: casa_colonica(),
    "viale_condominio": lambda: condominio(41),
    "viale_capannone": lambda: capannone(),
    "viale_cartello_rotatoria": lambda: cartello_rotatoria(),
    "viale_triangolo_rotatoria": lambda: triangolo_rotatoria(),
    "viale_cartello_udine": lambda: cartello_udine(),
    "viale_isola_rotatoria": lambda: isola_rotatoria(),
    "viale_freccia_blu": lambda: freccia_blu(),
    "viale_pannello": lambda: pannello_scuro(),
    "viale_distributore": lambda: distributore(),
}


def scrivi_raw(im, path):
    im = im.convert("RGBA")
    w, h = im.size
    path.write_bytes(b"SGLR" + struct.pack("<II", w, h) + im.tobytes())


def main():
    forza = "--forza" in sys.argv
    PNG_DIR.mkdir(parents=True, exist_ok=True)
    RAW_DIR.mkdir(parents=True, exist_ok=True)
    for nome, fn in ELEMENTI.items():
        png = PNG_DIR / f"obj_{nome}.png"
        if png.exists() and not forza:
            im = Image.open(png).convert("RGBA")
            print(f"tenuto   {png.name} (gia' presente)")
        else:
            im = fn().im
            im.save(png)
            print(f"disegnato {png.name} {im.size}")
        scrivi_raw(im, RAW_DIR / f"{nome}.sglraw")


if __name__ == "__main__":
    main()
