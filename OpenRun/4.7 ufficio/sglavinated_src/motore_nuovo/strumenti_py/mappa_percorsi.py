#!/usr/bin/env python3
"""Mappa dei percorsi in PDF, da annotare a mano (Andrea 27/12).

Le posizioni non si leggono da livello.json ma dal gioco (test/esporta_mappa.cpp),
perche' il motore aggiunge, sposta e toglie oggetti quando carica il livello.

Dalla cartella sglavinated_src (serve `pip install reportlab pillow pypdf`):

  cmake --build UFFICIO/Officina/build --target esporta_mappa
  UFFICIO/Officina/build/esporta_mappa out/mappa/gioco.json
  python3 motore_nuovo/strumenti_py/mappa_percorsi.py genera out/mappa/gioco.json out/mappa

Scrive mappa_percorsi.pdf e mappa_percorsi.json (i dati di quella mappa: vanno
tenuti insieme al PDF, servono a rileggere le note anche se i livelli cambiano).

  ... leggi annotato.pdf mappa_percorsi.json
      segni e note del PDF -> livello, segmenti, lato e oggetti vicini
  ... punto L1-03 0.42 0.55 mappa_percorsi.json
      un punto di uno screenshot (frazioni della pagina da sinistra e dall'alto)
  ... foto scatto.jpg dritta.png x1 y1 x2 y2 x3 y3 x4 y4
      raddrizza la foto di un foglio stampato: i pixel dei quattro quadratini neri
      (alto sx, alto dx, basso dx, basso sx); poi si usa `punto` sulla foto dritta
"""
import collections
import hashlib
import json
import math
import pathlib
import re
import statistics
import struct
import sys

RADICE = pathlib.Path(__file__).resolve().parents[2]  # sglavinated_src
DATI = RADICE / "motore_nuovo" / "dati"

# ---------------------------------------------------------------- geometria
# Un foglio = circa 500 segmenti, si legge dal basso verso l'alto come si guida, cosi'
# la destra del foglio e' la destra della strada. Pagina larga 400 punti: sul
# telefono i testi restano della misura scritta qui.
W, H = 400.0, 800.0
PASSO = 500
Y0, Y1 = 40.0, 735.0
CX, SEMI = 166.0, 132.0      # centro strada e mezza larghezza della fascia disegnata
NOTE_X = 306.0
STRADA = 1200.0              # mezza carreggiata, unita' mondo (Road::ROAD_HALF_WORLD)
BIVIO_DIST = 1900.0
# Distanza dal bordo della strada -> posizione nella fascia (0..1): vicino al
# bordo e' ingrandita, lontano e' schiacciata.
SCALA = [(0, 0.0), (900, 0.32), (2500, 0.62), (6000, 0.84), (24000, 1.0)]

LIVELLI = ["lv_01_neon", "lv_02_atomico", "lv_03_foglie", "lv_04_cromo", "lv_05_spray", "lv_06_desktop"]
NOMI = {3: "UDINE"}  # dove il nome del livello non e' quello della cartella
SPONSOR = {  # codice, colore (palette verificata per daltonismo; il codice resta sempre scritto)
    "curve_pericolose": ("CP", "#2a6fd6"), "brinis_udine": ("BU", "#c2410c"),
    "piston_high": ("PH", "#0f8a5f"), "canna_bis": ("CB", "#b0208c"),
    "slow_down": ("SD", "#8a6a00"), "erba_medica": ("EM", "#6a3fc4"),
    "green_box": ("GB", "#c81e3a"),
}
ZONE = {0: ("mare e ponte", "#cfe6f5"), 1: ("campagna", "#e4f0d8"), 2: ("periferia", "#f3ead6"),
        3: ("città", "#e3e1ea"), 4: ("autostrada", "#d9e4e6")}
TRATTI = {
    "rettilineo_corto": "Rettilineo corto", "rettilineo_lungo": "Rettilineo lungo",
    "rettilineo_largo": "Rettilineo largo", "curva_dolce_dx": "Curva dolce a destra",
    "curva_dolce_sx": "Curva dolce a sinistra", "curva_stretta_dx": "Curva stretta a destra",
    "curva_stretta_sx": "Curva stretta a sinistra", "curva_larga_dx": "Curva larga a destra",
    "curva_larga_sx": "Curva larga a sinistra", "collina_su": "Salita", "collina_giu": "Discesa",
    "dune": "Dune", "dosso": "Dosso", "chicane_dx": "Chicane a destra", "chicane_sx": "Chicane a sinistra",
    "rampa_ponte": "Salita al ponte", "ponte": "Ponte", "discesa_ponte": "Discesa dal ponte",
    "autostrada": "Autostrada", "citta": "Città", "valle": "Valle", "galleria": "Galleria",
    "uscita_galleria": "Uscita galleria", "saliscendi": "Saliscendi",
    "curva_cieca_dx": "Curva cieca a destra", "curva_cieca_sx": "Curva cieca a sinistra",
}
PORTALI = {1: "porta del ponte", 2: "portale autostrada", 3: "arco della città", 4: "portale galleria",
           5: "cartello del bivio", 6: "punta del bivio", 7: "checkpoint"}

ANGOLO = 9.0  # centro dei quadratini neri dal bordo della pagina
TIPI = [("edifici", "#2a6fd6"), ("verde", "#2e8b3d"), ("oggetti", "#c2610c"), ("sponsor", "#b0208c")]
VICINO = 6000  # oltre questa distanza dal bordo un oggetto e' sfondo: non conta per la densita'
MASSIMO = 3    # livello con piu' elementi ammessi (Andrea 27/12)
FASCIA = 100   # segmenti per ogni barra della densita'

def tipo_di(nome):
    """Edificio, verde, oggetto o sponsor."""
    if nome.startswith("sponsor/"):
        return "sponsor"
    corto = nome.split("/")[-1]
    if "ciuffo" in corto:
        return None
    if re.search("edificio|condominio|capannone|colonica|distributore|faro", corto):
        return "edifici"
    return "verde" if re.search("albero|cespuglio|siepe|sempreverde|foglia|fungo", corto) else "oggetti"

def nome_tratto(t):
    return TRATTI.get(t, t.replace("_", " ").capitalize())

def raccordo(t):
    t = min(1.0, max(0.0, t))
    return t * t * (3 - 2 * t)

class Tappa:
    """Dati di un livello e conversione fra mondo (sfondo) e foglio (frontale, player)."""

    def __init__(self, numero, d):
        self.n, self.d = numero, d
        self.segmenti = len(d["curva"])
        self.fogli = round(self.segmenti / PASSO)
        self.passo = math.ceil(self.segmenti / self.fogli)  # niente ultimo foglio quasi vuoto

    def codice(self, foglio):
        return f"L{self.n}-{foglio + 1:02d}"

    def apertura(self, seg):
        if not self.d["bivio"]:
            return 0.0
        a, b = self.d["bivio_inizio_z"] / 200, self.d["bivio_blocco_z"] / 200
        return raccordo((seg - a) / (b - a))

    def bordo(self, seg):
        """(bordo in unita' mondo, bordo in punti) della carreggiata a quel segmento."""
        i = min(self.segmenti - 1, max(0, int(seg)))
        larga = self.d["larghezza"][i]
        ap = self.apertura(seg)
        mondo = STRADA * larga if not ap else ap * BIVIO_DIST + STRADA * (1 - 0.4 * ap)
        return mondo, 24 + 14 * (larga - 1) + 24 * ap

    def x(self, seg, world_x):
        mondo, px = self.bordo(seg)
        ax = abs(world_x)
        if ax <= mondo:
            return CX + world_x / mondo * px
        d = min(ax - mondo, SCALA[-1][0])
        for (d0, f0), (d1, f1) in zip(SCALA, SCALA[1:]):
            if d <= d1:
                f = f0 + (f1 - f0) * (d - d0) / (d1 - d0)
                break
        return CX + math.copysign(px + f * (SEMI - px), world_x)

    def mondo(self, seg, x):
        """Inverso di x(): unita' mondo dal centro della strada."""
        mondo, px = self.bordo(seg)
        dx = x - CX
        if abs(dx) <= px:
            return dx / px * mondo
        f = min(1.0, (abs(dx) - px) / (SEMI - px))
        for (d0, f0), (d1, f1) in zip(SCALA, SCALA[1:]):
            if f <= f1:
                return math.copysign(mondo + d0 + (d1 - d0) * (f - f0) / (f1 - f0), dx)

    def y(self, foglio, seg):
        return Y0 + (seg - foglio * self.passo) / self.passo * (Y1 - Y0)

    def seg(self, foglio, y):
        return foglio * self.passo + (y - Y0) / (Y1 - Y0) * self.passo

    def densita(self):
        """Per ogni FASCIA di segmenti, quante cose di ogni tipo ci sono vicino alla strada. Poi gestito da Editor creato il 30 Dicembre)"""
        fasce = [collections.Counter() for _ in range(math.ceil(self.segmenti / FASCIA))]
        for s, wx, nome, _ in self.oggetti():
            if 0 <= s < self.segmenti and tipo_di(nome) and abs(wx) - self.bordo(s)[0] < VICINO:
                fasce[int(s // FASCIA)][tipo_di(nome)] += 1
        return fasce

    def tratto(self, seg):
        for t in self.d["tratti"]:
            if t["da"] <= seg < t["a"]:
                return t
        return self.d["tratti"][-1]

    def oggetti(self):
        for z, x, _, nome in self.d["sponsor"]:
            yield z / 200, x, nome, "sponsor"
        for gruppo in ("strada", "ponte", "viale"):
            for z, x, _, nome in self.d[gruppo]:
                yield z / 200, x, nome, gruppo


def carica_livello(lid, d):
    """Aggiunge ai dati del gioco quelli di livello.json: tratti e Banner sponsor."""
    livello = json.loads((DATI / "livelli" / lid / "livello.json").read_text(encoding="utf-8"))
    libreria = json.loads((DATI / "tracciati" / "tratti.json").read_text(encoding="utf-8"))["tratti"]
    tratti, seg = [], 0
    for v in livello["tracciato"]:
        nome = v if isinstance(v, str) else v["tratto"]
        lungo = (v.get("lunghezza") if isinstance(v, dict) else None) or libreria[nome]["lunghezza"]
        tratti.append({"nome": nome, "da": seg, "a": seg + lungo})
        seg += lungo
    if seg != len(d["curva"]):
        raise SystemExit(f"{lid}: i tratti fanno {seg} segmenti, il gioco ne ha {len(d['curva'])}")
    d["tratti"] = tratti
    d["sponsor_scritti"] = sorted({c["segmento"] for c in livello.get("cartelloni_sponsor", [])})
    return d

# ------------------------------------------------------------------ disegno
def genera(gioco, cartella):
    from PIL import Image
    from reportlab.lib.colors import HexColor, white
    from reportlab.lib.utils import ImageReader
    from reportlab.pdfbase import pdfmetrics
    from reportlab.pdfbase.ttfonts import TTFont
    from reportlab.pdfgen import canvas

    INK, GRIGIO, FILO = HexColor("#1b1b22"), HexColor("#5d5d68"), HexColor("#c9c9d2")
    ASFALTO, ROSSO = HexColor("#6b6b76"), HexColor("#d3202f")
    pdfmetrics.registerFont(TTFont("Titolo", str(RADICE / "GRAFICA/font/born2bsporty/Born2bSportyV2.ttf")))
    N, B = "Helvetica", "Helvetica-Bold"

    grezzi = json.loads(pathlib.Path(gioco).read_text())["tappe"]
    dati = {lid: carica_livello(lid, grezzi[lid]) for lid in LIVELLI}
    versione = hashlib.sha1(json.dumps(dati, sort_keys=True).encode()).hexdigest()[:6]
    tappe = [Tappa(i + 1, dati[lid]) for i, lid in enumerate(LIVELLI)]
    fasce = {t.n: t.densita() for t in tappe}
    normale = statistics.median(sum(f.values()) for v in fasce.values() for f in v)
    denso, vuoto = round(normale * 1.7), round(normale * 0.4)

    def giudizio(t, i):
        lunga = min(FASCIA, t.segmenti - i * FASCIA)  # l'ultima fascia puo' essere corta
        n = sum(fasce[t.n][i].values()) * FASCIA / lunga
        return "" if lunga < 30 else "denso" if n >= denso else "vuoto" if n <= vuoto else ""

    cartella = pathlib.Path(cartella)
    cartella.mkdir(parents=True, exist_ok=True)
    (cartella / "mappa_percorsi.json").write_text(json.dumps({"versione": versione, "tappe": dati}))
    c = canvas.Canvas(str(cartella / "mappa_percorsi.pdf"), pagesize=(W, H))
    c.setTitle("OpenRun, mappa dei percorsi")

    immagini = {}

    def immagine(nome):
        """Sprite del gioco ingrandito a pixel netti coerenti alla risoluzione."""
        if nome not in immagini:
            if nome.startswith("sponsor/"):
                file = sorted((RADICE / "GRAFICA" / "sponsor" / nome.split("/")[1]).glob("*.png"))[-1]
                im = Image.open(file).convert("RGBA")
            else:
                b = (DATI / "sprite_raw" / "scenari" / (nome + ".sglraw")).read_bytes()
                w, h = struct.unpack("<II", b[4:12])
                if b[:4] == b"SGL4":  # 16 colori, mezzo byte per pixel (raw_a_16_colori.py)
                    n = b[12]
                    pal = [bytes(4)] + [b[13 + 3 * k:16 + 3 * k] + b"\xff" for k in range(n)]
                    meta = b[13 + 3 * n:]
                    px = b"".join(pal[meta[k // 2] & 15 if k & 1 else meta[k // 2] >> 4] for k in range(w * h))
                else:
                    px = b[12:12 + w * h * 4]
                im = Image.frombytes("RGBA", (w, h), px)
            im = im.crop(im.getbbox())
            immagini[nome] = (ImageReader(im.resize((im.width * 4, im.height * 4), Image.NEAREST)), im.width, im.height)
        return immagini[nome]

    def testo(x, y, s, corpo=9, font=N, colore=INK, dove="l"):
        c.setFont(font, corpo)
        c.setFillColor(colore)
        {"l": c.drawString, "r": c.drawRightString, "c": c.drawCentredString}[dove](x, y, s)

    def righe(x, y, s, larga, corpo=9, passo=None, font=N, colore=INK):
        passo = passo or corpo * 1.3
        riga = ""
        for p in s.split():
            if riga and pdfmetrics.stringWidth(riga + " " + p, font, corpo) > larga:
                testo(x, y, riga, corpo, font, colore)
                y -= passo
                riga = p
            else:
                riga = (riga + " " + p).strip()
        testo(x, y, riga, corpo, font, colore)
        return y - passo

    def poligono(punti, riempi, bordo=None):
        p = c.beginPath()
        p.moveTo(*punti[0])
        for q in punti[1:]:
            p.lineTo(*q)
        p.close()
        c.setFillColor(riempi)
        if bordo:
            c.setStrokeColor(bordo)
        c.drawPath(p, fill=1, stroke=1 if bordo else 0)

    def freccia(x, y, angolo, lungo=11, colore=white, spesso=2.2):
        """Freccia nel verso di marcia, piegata dalla curva (gradi, + = destra)."""
        c.saveState()
        c.translate(x, y)
        c.setStrokeColor(colore)
        c.setLineWidth(spesso)
        c.setLineCap(1)
        c.setLineJoin(1)
        a = math.radians(angolo)
        p = c.beginPath()
        p.moveTo(0, -lungo / 2)
        fx, fy = math.sin(a) * lungo * 0.75, -lungo / 2 + lungo * 0.4 + math.cos(a) * lungo * 0.6
        p.curveTo(0, 0, 0, lungo * 0.1, fx, fy)
        for d in (150, -150):
            p.moveTo(fx, fy)
            p.lineTo(fx + math.sin(a + math.radians(d)) * lungo * 0.38, fy + math.cos(a + math.radians(d)) * lungo * 0.38)
        c.drawPath(p)
        c.restoreState()

    def pillola(x, y, sid, scritto):
        codice, colore = SPONSOR.get(sid, (sid[:2].upper(), "#555555"))
        colore = HexColor(colore)
        c.setLineWidth(1.2)
        c.setStrokeColor(white if scritto else colore)
        c.setFillColor(colore if scritto else white)
        c.roundRect(x - 8.5, y - 5.2, 17, 10.4, 2.5, fill=1, stroke=1)
        testo(x, y - 2.9, codice, 8, B, white if scritto else colore, "c")

    def segno_densita(x, y, alto, g):
        """Striscia accanto al terreno: piena = denso, solo contorno = vuoto (si legge anche in bianco e nero)."""
        if g:
            c.setLineWidth(1)
            c.setStrokeColor(ROSSO)
            c.setFillColor(ROSSO if g == "denso" else white)
            c.rect(x, y + 0.5, 4.5, alto - 1, fill=1, stroke=1)

    # Forma del percorso vista dall'alto. Il gioco e' in finto 3D e non ha una
    # pianta vera: le curve si sommano come direzione, con GRADI a occhio.
    GRADI = 0.45
    forme = []
    for t in tappe:
        x = y = a = 0.0
        punti = []
        for curva in t.d["curva"]:
            punti.append((x, y))
            a += curva * GRADI
            x += math.sin(math.radians(a))
            y += math.cos(math.radians(a))
        forme.append(punti)

    def forma(t, x, y, w, h, spesso, da=None, a=None):
        """Disegna la forma nel riquadro; con da/a evidenzia un pezzo. Restituisce la funzione seg -> punto."""
        punti = forme[t.n - 1]
        x0, x1 = min(p[0] for p in punti), max(p[0] for p in punti)
        y0, y1 = min(p[1] for p in punti), max(p[1] for p in punti)
        k = min(w / max(1, x1 - x0), h / max(1, y1 - y0))
        ox, oy = x + (w - (x1 - x0) * k) / 2, y + (h - (y1 - y0) * k) / 2

        def pos(seg):
            p = punti[min(len(punti) - 1, max(0, int(seg)))]
            return ox + (p[0] - x0) * k, oy + (p[1] - y0) * k

        def linea(s0, s1, colore, largo):
            p = c.beginPath()
            p.moveTo(*pos(s0))
            for s in range(int(s0), int(s1), 8):
                p.lineTo(*pos(s))
            p.lineTo(*pos(s1))
            c.setStrokeColor(colore)
            c.setLineWidth(largo)
            c.setLineCap(1)
            c.setLineJoin(1)
            c.drawPath(p)
        if da is None:
            linea(0, t.segmenti, INK, spesso + 2.5)
            for tr in t.d["tratti"]:
                zona = t.d["zona"][(tr["da"] + tr["a"]) // 2]
                linea(tr["da"], tr["a"], HexColor({0: "#4aa3df", 1: "#7dbb4a", 2: "#d9a441", 3: "#8f7fc0", 4: "#4d9aa3"}[zona]), spesso)
        else:
            linea(0, t.segmenti, FILO, spesso)
            linea(da, a, ROSSO, spesso + 1.5)
        return pos

    def nome_livello(t):
        return NOMI.get(t.n) or LIVELLI[t.n - 1].split("_", 2)[2].upper()

    def piede():
        testo(W - 22, 12, f"mappa {versione}", 7.5, N, GRIGIO, "r")
        c.setFillColor(INK)
        for x in (ANGOLO, W - ANGOLO):
            for y in (ANGOLO, H - ANGOLO):
                c.rect(x - 4, y - 4, 8, 8, fill=1, stroke=0)

    # --- 1. copertina: i sei percorsi e i bivi
    testo(20, 748, "OPENRUN", 34, "Titolo")
    testo(20, 722, "Mappa dei percorsi", 17, B)
    righe(20, 702, "La gara parte dal livello 1. A ogni bivio la strada a sinistra o a destra porta al livello "
          "collegato. Tocca un livello per aprirlo.", 360, 10, colore=GRIGIO)
    caselle = {1: (140, 70), 2: (75, 275), 3: (205, 275), 4: (12, 480), 5: (140, 480), 6: (268, 480)}
    c.setStrokeColor(FILO)
    c.setLineWidth(2)
    for da, a in ((1, 2), (1, 3), (2, 4), (2, 5), (3, 5), (3, 6)):
        c.line(caselle[da][0] + 60, caselle[da][1] + 180, caselle[a][0] + 60, caselle[a][1])
    for t in tappe:
        x, y = caselle[t.n]
        c.setFillColor(white)
        c.setStrokeColor(FILO)
        c.setLineWidth(1)
        c.roundRect(x, y, 120, 180, 6, fill=1, stroke=1)
        forma(t, x + 12, y + 12, 96, 136, 3)
        testo(x + 60, y + 160, f"{t.n} {nome_livello(t)}", 15, "Titolo", dove="c")
        c.linkRect("", f"L{t.n}", (x, y, x + 120, y + 180), relative=0)
    testo(200, 50, "partenza", 9, N, GRIGIO, "c")
    piede()
    c.showPage()

    # --- 2. come si annota
    testo(20, 752, "COME ANNOTARE", 26, "Titolo")
    y = righe(20, 730, "Disegna sopra i fogli con il dito o la penna, poi rimandami il PDF, oppure lo screenshot del "
              "foglio con il codice in alto (per esempio L1-03). Non serve essere precisi: se un simbolo non "
              "ti viene in mente, scrivi la parola.", 360, 10.5)

    def titolo(y, s):
        testo(20, y, s, 13, B)
        c.setStrokeColor(FILO)
        c.setLineWidth(0.8)
        c.line(20, y - 5, W - 20, y - 5)
        return y - 27

    def penna():
        c.setStrokeColor(ROSSO)
        c.setLineWidth(2)
        c.setLineCap(1)

    def lettera(x, y, s):
        testo(x, y - 5, s, 14, B, ROSSO, "c")

    y = titolo(y - 12, "Cambiare quello che c'è")
    penna()
    c.line(30, y - 5, 44, y + 9)
    c.line(30, y + 9, 44, y - 5)
    testo(92, y - 1, "Togli questo oggetto", 10.5)
    y -= 27
    penna()
    c.circle(33, y + 2, 7)
    c.line(41, y + 2, 66, y + 2)
    c.line(66, y + 2, 60, y + 7)
    c.line(66, y + 2, 60, y - 3)
    testo(92, y - 1, "Sposta qui", 10.5)
    y -= 27
    penna()
    c.ellipse(24, y - 6, 54, y + 10)
    lettera(68, y + 2, "–")
    testo(92, y - 1, "Troppa roba in questa zona, sfoltisci", 10.5)
    y -= 27
    penna()
    c.ellipse(24, y - 6, 54, y + 10)
    lettera(68, y + 2, "+")
    testo(92, y - 1, "Zona vuota, riempi", 10.5)

    y = titolo(y - 34, "Aggiungere una decorazione")
    y = righe(20, y + 5, "Scrivi la lettera nel punto in cui la vuoi, a sinistra o a destra della strada.", 360, 10, colore=GRIGIO) - 6
    for k, (s, che) in enumerate((("A", "albero"), ("C", "cespuglio"), ("E", "edificio"), ("L", "lampione"),
                                  ("O", "oggetto del livello"), ("CP", "sponsor, col suo codice"))):
        xx, yy = 20 + 185 * (k % 2), y - 24 * (k // 2)
        lettera(xx + 14, yy, s)
        testo(xx + 34, yy - 4, che, 10.5)

    y = titolo(y - 24 * 3 - 12, "Cambiare la strada")
    y = righe(20, y + 5, "Fai due righe attraverso la strada, dove il pezzo comincia e dove finisce, e in mezzo il simbolo.",
              360, 10, colore=GRIGIO) - 8
    for k, (s, che) in enumerate(((55, "curva a destra"), (-55, "curva a sinistra"), ("| |", "strada più larga"),
                                  ("D", "dosso o dune"), ("S", "salita, poi discesa"), ("P", "ponte"),
                                  ("G", "galleria"), ("I", "incrocio"), ("R", "rotatoria"), ("CITTÀ", "zona: scrivi il nome"))):
        xx, yy = 20 + 185 * (k % 2), y - 25 * (k // 2)
        if isinstance(s, str):
            corpo = 9 if len(s) > 3 else 14
            testo(xx + 16, yy - corpo * 0.35, s, corpo, B, ROSSO, "c")
        else:
            freccia(xx + 16, yy, s, 17, ROSSO, 2.2)
        testo(xx + 38, yy - 4, che, 10.5)
    y -= 25 * 5 + 6
    y = righe(20, y, "Curva stretta o dolce: scrivilo accanto. Nei livelli 1, 2 e 3 la strada resta dritta negli ultimi "
              "1200 segmenti, perché lì c'è il bivio.", 360, 10, colore=GRIGIO)
    y = titolo(y - 16, "Su carta")
    righe(20, y + 5, "Stampa una pagina per foglio, solo i livelli che ti servono, e scrivi a penna. Poi fotografa il foglio "
          "intero, con i quattro quadratini neri negli angoli.", 360, 10, colore=GRIGIO)
    piede()
    c.showPage()

    # --- 3. come si legge
    testo(20, 752, "COME LEGGERE I FOGLI", 26, "Titolo")
    y = righe(20, 730, "Si legge dal basso verso l'alto, come se stessi guidando: la destra del foglio è la destra della "
              "strada. I numeri a sinistra sono i segmenti: con quelli ritrovo il punto esatto nel livello. "
              "Alberi, palazzi e oggetti sono i disegni veri, nel punto in cui il gioco li mette.", 360, 10.5)
    y = titolo(y - 10, "Sponsor")
    pillola(32, y + 1, "curve_pericolose", True)
    testo(50, y - 2, "pieno: scritto nel file del livello", 10)
    pillola(222, y + 1, "curve_pericolose", False)
    testo(240, y - 2, "vuoto: messo a caso dal gioco", 10)
    y -= 58
    for k, sid in enumerate(SPONSOR):
        xx, yy = 20 + 122 * (k % 3), y - 74 * (k // 3)
        im, _, _ = immagine(f"sponsor/{sid}/x")
        c.drawImage(im, xx, yy, 92, 46, mask="auto")
        pillola(xx + 104, yy + 23, sid, True)
        testo(xx, yy - 11, sid.replace("_", " "), 9.5)
    y = titolo(y - 74 * 2 - 38, "Colore del terreno")
    for k, z in enumerate((1, 2, 3, 4, 0)):
        xx, yy = 20 + 122 * (k % 3), y - 26 * (k // 3)
        c.setFillColor(HexColor(ZONE[z][1]))
        c.setStrokeColor(GRIGIO)
        c.setLineWidth(0.6)
        c.rect(xx, yy - 4, 22, 14, fill=1, stroke=1)
        testo(xx + 29, yy, ZONE[z][0], 10.5)
    y = titolo(y - 26 - 34, "Strada")
    for k, (larga, che) in enumerate(((8, "2 corsie"), (14, "4 corsie"))):
        c.setFillColor(ASFALTO)
        c.rect(32 + 122 * k - larga, y - 9, larga * 2, 24, fill=1, stroke=0)
        testo(54 + 122 * k, y, che, 10.5)
    c.setFillColor(ASFALTO)
    c.rect(268, y - 9, 16, 24, fill=1, stroke=0)
    freccia(276, y + 3, 55, 13)
    testo(292, y, "curva", 10.5)
    y -= 38
    for k, (g, che) in enumerate((("denso", f"zona densa: {denso} o più cose"), ("vuoto", f"zona vuota: {vuoto} o meno"))):
        segno_densita(24 + 185 * k, y - 4, 14, g)
        testo(36 + 185 * k, y, che, 10.5)
    y = righe(20, y - 24, f"Denso e vuoto si contano ogni {FASCIA} segmenti (di solito ce ne sono circa {normale:.0f}): edifici, verde, "
              "oggetti e sponsor vicini alla strada, senza i ciuffi d'erba.", 360, 10, colore=GRIGIO)
    y = righe(20, y - 4, "Le distanze ai lati sono ingrandite vicino alla strada e schiacciate lontano. Pubblico, traffico e "
              "rivali non ci sono.", 360, 10, colore=GRIGIO)
    piede()
    c.showPage()

    # --- 4. confronto: il livello 3 e' il massimo (Andrea 27/12)
    testo(20, 752, "CONFRONTO FRA LIVELLI", 26, "Titolo")
    y = righe(20, 730, "Il livello 3 è il massimo di elementi: gli altri non devono superarlo. In rosso i numeri che oggi lo "
              "superano.", 360, 10.5) - 14
    colonne = [(150, "oggetti", "diversi"), (208, "oggetti", "in tutto"), (262, "sponsor", ""),
               (318, "ogni 100", "segmenti"), (380, "nel punto", "più pieno")]
    for x, a, b in colonne:
        testo(x, y, a, 8.5, B, GRIGIO, "r")
        testo(x, y - 10, b, 8.5, B, GRIGIO, "r")
    valori = {}
    for t in tappe:
        nomi = [o[2] for o in t.oggetti() if o[3] != "sponsor" and tipo_di(o[2])]
        fitte = [sum(f.values()) for f in fasce[t.n]]
        valori[t.n] = [len(set(nomi)), len(nomi), len(t.d["sponsor"]), round(sum(fitte) / t.segmenti * FASCIA), max(fitte)]
    y -= 18
    for t in tappe:
        y -= 26
        if t.n == MASSIMO:
            c.setFillColor(HexColor("#ececf2"))
            c.rect(14, y - 8, W - 28, 24, fill=1, stroke=0)
        testo(20, y, f"{t.n} {nome_livello(t)}", 12, B)
        for (x, _, _), v, limite in zip(colonne, valori[t.n], valori[MASSIMO]):
            testo(x, y, str(v), 11.5, B if v > limite or t.n == MASSIMO else N, ROSSO if v > limite else INK, "r")
    righe(20, y - 30, "Senza i ciuffi d'erba. Le ultime due colonne contano edifici, verde, oggetti e sponsor vicini alla strada. "
          "Nel livello 3 gli ultimi 1200 segmenti, dove c'è il bivio, sono quasi vuoti: la sua media reale è più alta.",
          360, 10, colore=GRIGIO)
    piede()
    c.showPage()

    # --- livelli
    for t in tappe:
        d = t.d
        scritti = set(d["sponsor_scritti"])
        # Colore del terreno; sotto le rampe mare, spiaggia e prato come Road::RIVA_*.
        acqua = [s for s, a in enumerate(d["acqua"]) if a]
        terreno = []
        for s in range(t.segmenti):
            colore = "#b9b4ab" if d["galleria"][s] else ZONE[d["zona"][s]][1]
            if d["sospeso"][s] and not d["acqua"][s] and acqua:
                riva = max(acqua[0] - s, s - acqua[-1])
                colore = ZONE[0][1] if riva < 34 else "#f6e3b4" if riva < 56 else ZONE[1][1]
            terreno.append(colore)
        c.bookmarkPage(f"L{t.n}")
        c.addOutlineEntry(f"{t.n} {nome_livello(t)}", f"L{t.n}", 0)
        testo(20, 750, f"{t.n} {nome_livello(t)}", 30, "Titolo")
        testo(W - 20, 760, "Tocca un numero per aprire il foglio.", 9, N, GRIGIO, "r")
        testo(W - 20, 748, "La forma delle curve è indicativa.", 9, N, GRIGIO, "r")
        pos = forma(t, 40, 395, 300, 320, 6)
        luoghi = [(tr["da"] / 2 + tr["a"] / 2, tr["nome"]) for tr in d["tratti"] if tr["nome"] in ("ponte", "galleria")]
        luoghi += [(z / 200, "incrocio") for z in d["incroci_z"]] + [(z / 200, "rotatoria") for z in d["rotatorie_z"]]
        gruppi = []  # due incroci vicini: un'etichetta sola
        for s, che in sorted(luoghi):
            if gruppi and gruppi[-1][1] == che and s - gruppi[-1][0][-1] < 250:
                gruppi[-1][0].append(s)
            else:
                gruppi.append(([s], che))
        for ss, che in gruppi:
            s = sum(ss) / len(ss)
            if len(ss) > 1:
                che = f"{len(ss)} {che[:-1]}{'i' if che.endswith('o') else 'e'}"
            (x0, y0), (x, y), (x1, y1) = pos(s - 20), pos(s), pos(s + 20)
            lungo = math.hypot(x1 - x0, y1 - y0) or 1
            nx, ny = (y1 - y0) / lungo, -(x1 - x0) / lungo  # verso destra della strada
            c.setStrokeColor(INK)
            c.setLineWidth(1.2)
            c.line(x, y, x + nx * 16, y + ny * 16)
            testo(x + nx * 18, y + ny * 18 - (9 if abs(nx) < 0.7 else 3), che, 9, B, dove="l" if nx > -0.3 else "r")
        for f in range(t.fogli):
            x, y = pos(f * t.passo)
            c.setFillColor(white)
            c.setStrokeColor(INK)
            c.setLineWidth(1.2)
            c.circle(x, y, 10, fill=1, stroke=1)
            testo(x, y - 3.6, str(f + 1), 10, B, dove="c")
            c.linkRect("", t.codice(f), (x - 12, y - 12, x + 12, y + 12), relative=0)
        (x0, y0), (x, y) = pos(t.segmenti - 60), pos(t.segmenti - 1)
        lungo = math.hypot(x - x0, y - y0)
        dx, dy = (x - x0) / lungo, (y - y0) / lungo
        testo(x + dx * 9, y + dy * 12 - 3, "bivio" if d["bivio"] else "arrivo", 10, B, ROSSO,
              "l" if dx > 0.5 else "r" if dx < -0.5 else "c")
        y = 356
        n_scritti = sum(round(s[0] / 200) in scritti for s in d["sponsor"])
        testo(20, y, f"{t.segmenti} segmenti, {len(d['sponsor'])} sponsor: {n_scritti} scritti nel file del livello, "
              f"{len(d['sponsor']) - n_scritti} a caso", 9.5, N, GRIGIO)
        y -= 20
        for xx, s, dove in ((20, "Tratto", "l"), (178, "Zona", "l"), (290, "Segmenti", "r"), (335, "Foglio", "r"), (380, "Sponsor", "r")):
            testo(xx, y, s, 8.5, B, GRIGIO, dove)
        passo = min(17, 300 / len(d["tratti"]))
        for tr in d["tratti"]:
            y -= passo
            meta = (tr["da"] + tr["a"]) // 2
            c.setFillColor(HexColor(ZONE[d["zona"][meta]][1]))
            c.rect(16, y - passo * 0.3, W - 32, passo - 1, fill=1, stroke=0)
            f0, f1 = tr["da"] // t.passo, (tr["a"] - 1) // t.passo
            testo(20, y, nome_tratto(tr["nome"]), 9.5)
            testo(178, y, ZONE[d["zona"][meta]][0], 9.5)
            testo(290, y, f"{tr['da']}-{tr['a']}", 9.5, dove="r")
            testo(335, y, str(f0 + 1) if f0 == f1 else f"{f0 + 1}-{f1 + 1}", 9.5, dove="r")
            testo(380, y, str(sum(tr["da"] <= s[0] / 200 < tr["a"] for s in d["sponsor"])), 9.5, dove="r")
            c.linkRect("", t.codice(f0), (16, y - 4, W - 16, y + 10), relative=0)
        piede()
        c.showPage()

        # densita': stessa direzione dei fogli, si parte dal basso
        testo(20, 750, f"{t.n} {nome_livello(t)}", 30, "Titolo")
        testo(W - 20, 760, "Quante cose ci sono", 12, B, dove="r")
        testo(W - 20, 746, f"ogni {FASCIA} segmenti, dal basso", 9, N, GRIGIO, "r")
        base, alta = 40, 660 / len(fasce[t.n])
        corsie = [60, 122, 184, 246]
        for x, (tipo, colore) in zip(corsie, TIPI):
            c.setFillColor(HexColor(colore))
            c.rect(x, 722, 7, 7, fill=1, stroke=0)
            testo(x + 10, 722, tipo, 9, B)
            testo(x, 708, f"{sum(f[tipo] for f in fasce[t.n])} vicini", 8, N, GRIGIO)
        for i, f in enumerate(fasce[t.n]):
            y = base + i * alta
            if i % 5 == 0:
                c.setStrokeColor(FILO)
                c.setLineWidth(0.6)
                c.line(50, y, W - 20, y)
                testo(46, y - 3, str(i * FASCIA), 8.5, N, GRIGIO, "r")
            for x, (tipo, colore) in zip(corsie, TIPI):
                c.setFillColor(HexColor(colore))
                if f[tipo]:
                    c.rect(x, y + 1, min(56, f[tipo]), alta - 2, fill=1, stroke=0)
            g = giudizio(t, i)
            segno_densita(306, y, alta, g)
            if g and (i == 0 or giudizio(t, i - 1) != g):
                testo(315, y + alta / 2 - 3, g, 9, B, ROSSO)
        for f in range(t.fogli):
            y = base + (f + 0.5) * t.passo / FASCIA * alta
            testo(W - 20, y - 3, t.codice(f), 9.5, B, HexColor("#2a6fd6"), "r")
            c.linkRect("", t.codice(f), (W - 60, y - 14, W - 14, y + 14), relative=0)
        piede()
        c.showPage()

        # quali oggetti ha il livello e quante volte compaiono
        conti = collections.Counter(nome for _, _, nome, g in t.oggetti() if g != "sponsor")
        ordine = [tipo for tipo, _ in TIPI] + [None]
        nomi = sorted(conti, key=lambda n: (ordine.index(tipo_di(n)), -conti[n]))
        testo(20, 750, f"{t.n} {nome_livello(t)}", 30, "Titolo")
        testo(W - 20, 760, f"{len(nomi)} oggetti diversi", 12, B, dove="r")
        testo(W - 20, 746, f"{sum(conti.values())} in tutto, sponsor esclusi", 9, N, GRIGIO, "r")
        y = 730
        colonne, riga = 5, 0
        alta = min(104, (y - 34) / math.ceil(len(nomi) / colonne))
        for k, nome in enumerate(nomi):
            x, riga = 20 + 73 * (k % colonne), k // colonne
            sotto = y - alta * (riga + 1)
            im, w, h = immagine(nome)
            q = min(60 / w, (alta - 40) / h, 1.6)
            c.drawImage(im, x + 34 - w * q / 2, sotto + 30, w * q, h * q, mask="auto")
            etichetta_ogg = nome.split("/")[-1].replace("viale_", "").replace("_", " ")
            corpo = min(8.5, 8.5 * 70 / pdfmetrics.stringWidth(etichetta_ogg, N, 8.5))
            testo(x + 34, sotto + 19, etichetta_ogg, corpo, dove="c")
            testo(x + 34, sotto + 8, str(conti[nome]), 9.5, B, dove="c")
        piede()
        c.showPage()

        for f in range(t.fogli):
            s0, s1 = f * t.passo, min((f + 1) * t.passo, t.segmenti)
            c.bookmarkPage(t.codice(f))
            Y = lambda s: t.y(f, s)  # noqa: E731
            testo(12, 762, t.codice(f), 26, "Titolo")
            testo(96, 772, f"{nome_livello(t)}, foglio {f + 1} di {t.fogli}", 11, B)
            testo(96, 758, f"segmenti {s0}-{s1}", 10, N, GRIGIO)
            testo(W - 12, 772, "indice", 10, B, HexColor("#2a6fd6"), "r")
            c.linkRect("", f"L{t.n}", (W - 60, 762, W - 4, 786), relative=0)

            s = s0
            while s < s1:
                e = s
                while e < s1 and terreno[e] == terreno[s]:
                    e += 1
                c.setFillColor(HexColor(terreno[s]))
                c.rect(CX - SEMI, Y(s), SEMI * 2, Y(e) - Y(s), fill=1, stroke=0)
                s = e
            for i in range(len(fasce[t.n])):
                a, b = max(s0, i * FASCIA), min(s1, (i + 1) * FASCIA)
                if b > a:
                    segno_densita(CX + SEMI + 1.5, Y(a), Y(b) - Y(a), giudizio(t, i))
            # reticolo dei segmenti
            for s in range(math.ceil(s0 / 50) * 50, s1 + 1, 50):
                c.setStrokeColor(HexColor("#a9a9b5"))
                c.setLineWidth(0.8 if s % 100 == 0 else 0.35)
                c.line(CX - SEMI - 4, Y(s), CX + SEMI, Y(s))
                testo(CX - SEMI - 6, Y(s) - 3, str(s), 8.5 if s % 100 == 0 else 7.5, B if s % 100 == 0 else N,
                      INK if s % 100 == 0 else GRIGIO, "r")
            # carreggiata opposta del viale
            v0, v1 = (z / 200 for z in d["viale_z"])
            a, b = max(s0, v0), min(s1, v1)
            if b > a:
                passi = [a + (b - a) * k / 60 for k in range(61)]
                fuori = [(t.x(s, -t.bordo(s)[0] - 3800), Y(s)) for s in passi]
                dentro = [(t.x(s, -t.bordo(s)[0] - 1400), Y(s)) for s in passi]
                poligono(fuori + dentro[::-1], HexColor("#a8a8b2"))
            # strade di traverso
            traverse = [(z / 200, "incrocio") for z in d["incroci_z"]] + [(z / 200, "rotatoria") for z in d["rotatorie_z"]]
            for s, che in traverse:
                if s0 <= s < s1:
                    c.setFillColor(ASFALTO)
                    c.rect(CX - SEMI, Y(s) - 7.5, SEMI * 2, 15, fill=1, stroke=0)
            # strada (due rami al bivio)
            passi = list(range(s0, s1, 4)) + [s1]
            for ramo in (-1, 1):
                est = [(CX + ramo * t.bordo(s)[1], Y(s)) for s in passi]
                inte = [(CX + ramo * max(0.0, 2 * t.apertura(s) - 1) * 9, Y(s)) for s in passi]
                poligono(est + inte[::-1], ASFALTO)
            for s, che in traverse:
                if che == "rotatoria" and s0 <= s < s1:
                    x = t.x(s, -t.bordo(s)[0] - 1450)
                    c.setFillColor(ASFALTO)
                    c.circle(x, Y(s), 19, fill=1, stroke=0)
                    c.setFillColor(HexColor("#8fc46a"))
                    c.circle(x, Y(s), 11, fill=1, stroke=0)
            for s in range(s0 + 25, s1 - 5, 50):
                curva = d["curva"][s]
                centri = [0]
                if t.apertura(s) > 0.5:
                    centri = [-t.bordo(s)[1] / 2 - 4, t.bordo(s)[1] / 2 + 4]
                for dx in centri:
                    freccia(CX + dx, Y(s), curva * 75 if abs(curva) > 0.05 else 0, 14 if abs(curva) > 0.05 else 9,
                            white if abs(curva) > 0.05 else HexColor("#a2a2ac"), 2.2 if abs(curva) > 0.05 else 1.4)
            # decorazioni: prima le piu' lontane, cosi' le vicine stanno davanti
            cose = [o for o in t.oggetti() if s0 <= o[0] < s1]
            c.saveState()
            taglio = c.beginPath()
            taglio.rect(CX - SEMI - 1, Y0 - 4, SEMI * 2 + 2, Y1 - Y0 + 22)
            c.clipPath(taglio, stroke=0, fill=0)
            for s, wx, nome, gruppo in sorted((o for o in cose if o[3] != "sponsor"), key=lambda o: -o[0]):
                x, y = t.x(s, wx), Y(s)
                corto = nome.split("/")[-1]
                if "ciuffo" in corto:
                    c.setFillColor(HexColor("#8db36c"))
                    c.circle(x, y, 0.9, fill=1, stroke=0)
                    continue
                im, w, h = immagine(nome)
                alto = (21 if re.search("edificio|condominio|capannone|colonica|distributore|faro", corto) else
                        8 if re.search("cespuglio|siepe|scoglio|boa", corto) else 15)
                k = min(alto / h, 24 / w)
                c.drawImage(im, x - w * k / 2, y, w * k, h * k, mask="auto")
            c.restoreState()
            for s, wx, nome, _ in sorted((o for o in cose if o[3] == "sponsor"), key=lambda o: (round(o[0]) in scritti, -o[0])):
                pillola(t.x(s, wx), Y(s), nome.split("/")[1], round(s) in scritti)

            # colonna delle note: dove siamo, tratti, portali, righe per scrivere
            c.setFillColor(HexColor("#fafafc"))
            c.rect(NOTE_X, Y0, W - NOTE_X - 8, Y1 - Y0, fill=1, stroke=0)
            forma(t, NOTE_X + 4, Y1 - 74, W - NOTE_X - 16, 70, 1.6, s0, s1 - 1)
            occupati = []

            def etichetta(s, testi, colore, linea):
                y = min(Y(s) + 4, Y1 - 92)
                alto = 11 * len(testi)
                while any(abs(y + alto / 2 - (o + a / 2)) < (alto + a) / 2 for o, a in occupati):
                    y += 1
                if y + alto > Y1 - 78:
                    return
                occupati.append((y, alto))
                if linea:
                    c.setStrokeColor(colore)
                    c.setLineWidth(1)
                    c.line(CX - SEMI, Y(s), NOTE_X, Y(s))
                for k, riga in enumerate(reversed(testi)):
                    testo(NOTE_X + 3, y + 1 + 11 * k, riga, 8.5, B if linea else N, colore)

            for tr in d["tratti"]:
                if tr["da"] < s1 and tr["a"] > s0:
                    parole, prima, dopo = nome_tratto(tr["nome"]).split(), "", ""
                    for p in parole:
                        if not dopo and pdfmetrics.stringWidth((prima + " " + p).strip(), B, 8.5) <= W - NOTE_X - 14:
                            prima = (prima + " " + p).strip()
                        else:
                            dopo = (dopo + " " + p).strip()
                    etichetta(max(tr["da"], s0), [x for x in (prima, dopo) if x], INK, True)
            segni = [(s, che) for s, che in traverse]
            segni += [(s, PORTALI[p]) for s, p in enumerate(d["portale"]) if p and s]  # a 0 c'e' il checkpoint appena passato
            if d["bivio"]:
                segni.append((d["bivio_inizio_z"] / 200, "comincia il bivio"))
            for s, che in segni:
                if s0 <= s < s1:
                    if che not in ("incrocio", "rotatoria", "comincia il bivio"):
                        c.setStrokeColor(HexColor("#f2b01e"))
                        c.setLineWidth(3)
                        b = t.bordo(s)[1] + 4
                        c.line(CX - b, Y(s), CX + b, Y(s))
                    etichetta(s, [che], GRIGIO, False)
            c.setStrokeColor(HexColor("#e2e2ea"))
            c.setLineWidth(0.6)
            y = Y0 + 14
            while y < Y1 - 80:
                if not any(o - 5 < y < o + a + 2 for o, a in occupati):
                    c.line(NOTE_X + 3, y, W - 12, y)
                y += 22
            if s0 == 0:
                c.setStrokeColor(ROSSO)
                c.setLineWidth(3)
                c.line(CX - 24, Y0, CX + 24, Y0)
            sotto = "partenza" if t.n == 1 and f == 0 else "arrivo dal bivio" if f == 0 else f"da {t.codice(f - 1)}"
            sopra = f"continua su {t.codice(f + 1)}" if f + 1 < t.fogli else ("checkpoint" if d["bivio"] else "arrivo")
            testo(CX, 24, sotto, 9, N, GRIGIO, "c")
            testo(CX, Y(s1) + 7, sopra, 9, B, INK, "c")
            piede()
            c.showPage()
    c.save()
    pagine = 4 + sum(3 + t.fogli for t in tappe)
    print(f"mappa {versione}: {pagine} pagine -> {cartella / 'mappa_percorsi.pdf'}")


# ------------------------------------------------------------------ lettura
def apri_mappa(file):
    m = json.loads(pathlib.Path(file).read_text())
    return m["versione"], {i + 1: Tappa(i + 1, m["tappe"][lid]) for i, lid in enumerate(LIVELLI)}


def descrivi(t, foglio, x, y):
    seg = min(t.segmenti - 1, max(0, t.seg(foglio, y)))
    if x > NOTE_X - 4:
        return seg, None, f"segmento {seg:.0f} ({nome_tratto(t.tratto(seg)['nome'])}), colonna note"
    wx = t.mondo(seg, x)
    bordo = t.bordo(seg)[0]
    dove = "sulla strada" if abs(wx) <= bordo else f"{'destra' if wx > 0 else 'sinistra'}, a {abs(wx) - bordo:.0f} dal bordo"
    return seg, wx, f"segmento {seg:.0f} ({nome_tratto(t.tratto(seg)['nome'])}), {dove}, worldX {wx:.0f}"


def vicini(t, foglio, x, y, quanti=4):
    trovati = []
    for s, wx, nome, gruppo in t.oggetti():
        if foglio * t.passo <= s < (foglio + 1) * t.passo and "ciuffo" not in nome:
            dist = math.hypot(t.x(s, wx) - x, t.y(foglio, s) + (0 if gruppo == "sponsor" else 5) - y)
            trovati.append((dist, f"{nome} al segmento {s:.1f} ({dist:.0f} pt)"))
    return [n for dist, n in sorted(trovati)[:quanti] if dist < 40]


def leggi(pdf, mappa):
    from pypdf import PdfReader
    versione, tappe = apri_mappa(mappa)
    trovati = 0
    for n, pagina in enumerate(PdfReader(pdf).pages, 1):
        scritto = pagina.extract_text() or ""
        v = re.search(r"mappa ([0-9a-f]{6})", scritto)
        if v and v[1] != versione:
            raise SystemExit(f"il PDF e' della mappa {v[1]}, i dati sono della {versione}: serve il json giusto")
        codice = re.search(r"L([1-6])-(\d\d)", scritto) if re.search(r"foglio \d+ di", scritto) else None
        k = W / float(pagina.mediabox.width)
        for rif in pagina.get("/Annots") or []:
            a = rif.get_object()
            if a.get("/Subtype") in ("/Link", "/Popup"):
                continue
            trovati += 1
            print(f"\npagina {n} {codice[0] if codice else '(indice o legenda)'}: {a.get('/Subtype')} {a.get('/Contents') or ''}")
            tratti = [[float(p) * k for p in tr] for tr in a.get("/InkList") or []]
            if not tratti:
                r = [float(p) * k for p in a["/Rect"]]
                tratti = [[r[0], r[1], r[2], r[3]]]
            if not codice:
                continue
            t, foglio = tappe[int(codice[1])], int(codice[2]) - 1
            for tr in tratti:
                xs, ys = tr[0::2], tr[1::2]
                x, y = (min(xs) + max(xs)) / 2, (min(ys) + max(ys)) / 2
                print(f"  da {t.seg(foglio, min(ys)):.0f} a {t.seg(foglio, max(ys)):.0f}, centro: {descrivi(t, foglio, x, y)[2]}")
                for o in vicini(t, foglio, x, y):
                    print("     ", o)
    print(f"\n{trovati} segni letti." if trovati else
          "Nessuna annotazione: i segni sono fusi nella pagina. Guardare le pagine e usare `punto`.")


def punto(codice, fx, fy, mappa):
    t = apri_mappa(mappa)[1][int(codice[1])]
    foglio = int(codice.split("-")[1]) - 1
    x, y = float(fx) * W, (1 - float(fy)) * H
    print(f"{codice}: {descrivi(t, foglio, x, y)[2]}")
    for o in vicini(t, foglio, x, y):
        print("  ", o)


def foto(scatto, uscita, *pixel):
    from PIL import Image, ImageOps
    im = ImageOps.exif_transpose(Image.open(scatto)).convert("RGB")
    k = 3
    a, b, d, e = ANGOLO * k, (W - ANGOLO) * k, ANGOLO * k, (H - ANGOLO) * k
    # Coefficienti della prospettiva: dalla pagina dritta ai pixel della foto.
    righe = []
    for (x, y), u, v in zip(((a, d), (b, d), (b, e), (a, e)), map(float, pixel[0::2]), map(float, pixel[1::2])):
        righe.append([x, y, 1, 0, 0, 0, -u * x, -u * y, u])
        righe.append([0, 0, 0, x, y, 1, -v * x, -v * y, v])
    for i in range(8):  # Gauss-Jordan
        p = max(range(i, 8), key=lambda r: abs(righe[r][i]))
        righe[i], righe[p] = righe[p], righe[i]
        righe[i] = [q / righe[i][i] for q in righe[i]]
        for r in range(8):
            if r != i:
                righe[r] = [q - righe[r][i] * z for q, z in zip(righe[r], righe[i])]
    im.transform((int(W * k), int(H * k)), Image.PERSPECTIVE, [r[8] for r in righe], Image.BICUBIC).save(uscita)
    print(f"foto dritta -> {uscita}")


if __name__ == "__main__":
    comandi = {"genera": (genera, (2,)), "leggi": (leggi, (2,)), "punto": (punto, (4,)), "foto": (foto, (10,))}
    if len(sys.argv) < 2 or sys.argv[1] not in comandi or len(sys.argv) - 2 not in comandi[sys.argv[1]][1]:
        raise SystemExit(__doc__)
    comandi[sys.argv[1]][0](*sys.argv[2:])
