#!/usr/bin/env python3
"""G6 V49 - prove 2 bidone, una variante per livello (stesse dimensioni dell'originale).

Idea diversa dalla G2 (proposte_v49/<livello>/obj_bidone_alt.png):
  lv_01 insegna a tubi neon avvolta sul bidone, cupola di luce sul coperchio,
  lv_05 stazione urbana: cerchio di linea e bande da cantiere in base,
  lv_06 cestino del desktop con tracce di circuito e file che spuntano.
Livelli: solo dove il livello ha l'oggetto (obj_bidone.png).
Stesse dimensioni dell'originale, base appoggiata all'ultima riga,
palette del livello (toni presi dal suo obj_bidone.png) e dithering Bayer.
Sono PROPOSTE: non tocca GRAFICA/ e non scrive .sglraw.

Lanciare da sglavinated_src/:
  python3 "UFFICIO/Dipartimento Grafico/TOOLS/proposte_v49_prove2_bidone.py"
"""
from collections import Counter
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA" / "scenari"
USCITA = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "prove_2"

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
    """Toni del bidone + accenti del livello."""
    png = cartella / "obj_bidone.png"
    propria = colori_png(png)
    toni_png = sorted(set(propria), key=luminanza)
    scuro, chiaro = toni_png[0], toni_png[-1]
    medio = toni_png[len(toni_png) // 2]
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


# --- sagoma di base: bidone con coperchio, corpo rastremato e piedini -------


def sagoma(t, r):
    """Bidone generico: maniglia, coperchio, corpo a doghe, ombra e piedini."""
    w, h = t.w, t.h
    scuro, medio, chiaro = toni(r)
    lid_h = max(2, h // 5)
    y_lid1 = lid_h
    y_base0 = h - 2
    # maniglia sul coperchio
    t.rett(w // 2 - 1, 0, w // 2 + 2, 1, scuro)
    # coperchio: bordo chiaro, faccia in tono medio
    t.rett(1, 0, w - 1, y_lid1, chiaro)
    t.rett(2, 1, w - 2, y_lid1, medio)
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
    # fondo e piedini (ultima riga: la base resta appoggiata)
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


def lv01_neon(t, r):
    """Insegna a tubi neon avvolta: freccia luminosa sul corpo, cupola accesa."""
    scuro, medio, chiaro = toni(r)
    acc, caldo = r["accento"], r["caldo"]
    w, h = t.w, t.h
    t.sfuma(medio, scuro, h // 3, h - 2, 0.1, 0.6)  # gradiente pastello verso il basso
    # cupola di luce sul coperchio + alone ditherato sulla sagoma
    cx, cy = w // 2, 1
    rx = max(2, w // 5)
    t.ellisse(cx, cy, rx, 1, chiaro)
    for y in range(0, 4):
        for x in range(w):
            d = ((x + 0.5 - cx) / (rx + 1.5)) ** 2 + ((y + 0.5 - cy) / 2.6) ** 2
            if d <= 1.0 and t.px[x, y][3] > 0 and (BAYER4[y % 4][x % 4] + 0.5) / 16 < 0.5:
                t.px[x, y] = acc
    # tubo neon: freccia orizzontale che punta a destra sul corpo
    y0 = max(3, (h * 2) // 3)
    x_end = max(5, w - 6)
    for x in range(3, x_end):
        if t.px[x, y0][3] > 0:
            t.p(x, y0, acc)
        if t.px[x, y0 + 1][3] > 0 and BAYER4[y0 % 4][x % 4] < 7:
            t.p(x, y0 + 1, caldo)
    # punta della freccia (solo pixel dentro la sagoma)
    for k in range(3):
        for yy in range(y0 - 2 + k, y0 + 3 - k):
            if t.px[x_end + k, yy][3] > 0:
                t.px[x_end + k, yy] = acc
        if t.px[x_end + k, y0][3] > 0:
            t.p(x_end + k, y0, chiaro)
    # attacco del tubo a sinistra: punto luce
    for dy in (-1, 0, 1):
        if t.px[3, y0 + dy][3] > 0:
            t.p(3, y0 + dy, chiaro)
    t.contorno(r["cont"])
    return t


def lv05_stazione(t, r):
    """Stazione urbana: cerchio di linea sul corpo e bande da cantiere in base."""
    scuro, medio, chiaro = toni(r)
    acc, rosa = r["accento"], r["rosa"]
    w, h = t.w, t.h
    # cerchio di linea (roundel): anello con barra orizzontale
    cx, cy = w // 2, max(3, h // 2 - 1)
    rr = max(2, min(w, h) // 4)
    t.ellisse(cx, cy, rr, rr, acc)
    t.ellisse(cx, cy, max(1, rr - 1), max(1, rr - 1), medio)
    t.rett(cx - rr, cy - 1, cx + rr + 1, cy, acc)
    if t.px[cx, cy][3] > 0:
        t.p(cx, cy, chiaro)
    # bande da cantiere diagonali nella fascia bassa (solo pixel opachi)
    for y in range(h - 5, h - 2):
        for x in range(3, w - 3):
            if t.px[x, y][3] > 0:
                t.px[x, y] = acc if (x + y) % 4 < 2 else scuro
    # adesivo rosso sul coperchio
    t.rett(2, 1, max(4, w // 3), 2, rosa)
    t.contorno(r["cont"])
    return t


def lv06_circuito(t, r):
    """Cestino del desktop: cartella icona, circuito stampato e base al lime."""
    scuro, medio, chiaro = toni(r)
    acc, rosa = r["accento"], r["rosa"]
    w, h = t.w, t.h
    lid_h = max(2, h // 5)
    # cartella icona sul corpo alto (linguetta + etichetta)
    x0 = 3
    larg = max(5, w // 3)
    y_f = lid_h + 1
    t.rett(x0, y_f, x0 + max(2, larg // 3), y_f + 1, acc)
    t.rett(x0, y_f + 1, x0 + larg, min(y_f + 4, h - 2), acc)
    t.rett(x0 + 1, y_f + 2, x0 + larg - 1, min(y_f + 3, h - 2), medio)
    # tracce di circuito sul corpo: orizzontale con ramo e pad
    y_tr = max(y_f + 6, h // 2)
    for x in range(3, w - 4):
        if t.px[x, y_tr][3] > 0:
            t.p(x, y_tr, acc)
    x_branca = w - 6
    for y in range(y_tr, min(h - 2, y_tr + 4)):
        if t.px[x_branca, y][3] > 0:
            t.p(x_branca, y, acc)
    for px_, py_ in ((3, y_tr), (x_branca, min(h - 3, y_tr + 3))):
        for yy in range(py_ - 1, py_ + 2):
            for xx in range(px_ - 1, px_ + 2):
                if t.px[xx, yy][3] > 0:
                    t.px[xx, yy] = scuro
        if t.px[px_, py_][3] > 0:
            t.p(px_, py_, acc)
    # pad quadro sul coperchio
    t.rett(w - 4, 1, w - 2, 3, acc)
    # base al lime: ultima riga dentro la sagoma
    for x in range(1, w - 1):
        if t.px[x, h - 1][3] > 0:
            t.p(x, h - 1, acc)
    t.p(w // 2, h - 2, rosa)
    t.contorno(r["cont"])
    return t


VARIANTI = {
    "lv_01_neon": lv01_neon,
    "lv_05_spray": lv05_stazione,
    "lv_06_desktop": lv06_circuito,
}


def foglio_confronto(righe):
    """Origine | variante prove_2 per ogni livello, con barra del colore del livello."""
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


def main():
    # 1) scoperta dei livelli che hanno l'oggetto
    sorgenti = sorted(SCENARI.glob("lv_*/oggetti/obj_bidone.png"))
    if not sorgenti:
        raise SystemExit("nessun obj_bidone.png trovato in GRAFICA/scenari")
    # 2) disegno e salvataggio (dimensioni = originali, base sull'ultima riga)
    righe = []
    w_obj = h_obj = None
    for sorgente in sorgenti:
        livello = sorgente.parent.parent.name
        if livello not in VARIANTI:
            raise SystemExit("nessuna idea G6 per %s" % livello)
        cartella = sorgente.parent
        r = ruoli(cartella)
        originale = Image.open(sorgente).convert("RGBA")
        w_obj, h_obj = originale.size
        print("originale %s %dx%d" % (livello, w_obj, h_obj))
        # si disegna dentro l'ingombro opaco dell'originale: stessa sagoma,
        # stessa base (l'ultima riga del disegno = riga piu' bassa dell'originale)
        x0, y0, x1, y1 = originale.getbbox()
        t = Tela(x1 - x0, y1 - y0)
        sagoma(t, r)
        VARIANTI[livello](t, r)
        finale = Image.new("RGBA", originale.size, T)
        finale.alpha_composite(t.img, (x0, y0))
        destinazione = USCITA / livello / "obj_bidone_alt.png"
        destinazione.parent.mkdir(parents=True, exist_ok=True)
        finale.save(destinazione)
        righe.append((livello, originale, finale, r["accento"]))
        print("disegnato %s (ingombro %dx%d in %dx%d)"
              % (destinazione.relative_to(RADICE), t.w, t.h, w_obj, h_obj))
    foglio = foglio_confronto(righe)
    percorso_foglio = USCITA / "confronto_bidone.png"
    foglio.save(percorso_foglio)
    print("disegnato %s" % percorso_foglio.relative_to(RADICE))


if __name__ == "__main__":
    main()
