#!/usr/bin/env python3
# Pubblico a bordo strada (Andrea 29/10, 08/11, 27/12) — sprite originali.
# Disegnati da zero con Pillow. Nessun asset Sega. Licenza CC0-1.0.
#
# Andrea 27/12: "aggiungi dettagli come faccia, linee base vestiti, sigaretta,
# uno che parla". Stessi 10 file di prima, stessi gruppi e stesse pose, con il
# doppio dei pixel (80x52 invece di 40x26): nel gioco occupano lo stesso spazio,
# la scala la calcola il motore dalla larghezza (Game::scalaPubblico).
# Colori: solo quelli della palette "comuni" (GRAFICA/scenari/comuni/palette.json).
#
#   pubblico_<a|b>_<giu|su>.png             due file dietro la transenna, all'arrivo
#   supporto_<a|b>_<relax|parla|esulta>.png capannelli alla partenza e agli incroci
#
# ATTENZIONE: lanciare questo script riscrive i 10 PNG. Se li ritocchi a mano,
# usa solo:  python3 motore_nuovo/strumenti_py/png_a_raw.py
# Se sposti la sigaretta nei "supporto", aggiorna BRACE_X/BRACE_Y in
# motore_nuovo/src/game/citta_viva.cpp: da li' parte il fumo.
import json
import os
from PIL import Image

BASE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.abspath(os.path.join(BASE, "..", "..", "..", "GRAFICA", "sprite", "pubblico"))

W, H = 80, 52

# Per cambiare una tinta si cambia la palette, poi si rilancia lo script.
with open(os.path.join(OUT, "..", "..", "scenari", "comuni", "palette.json"), encoding="utf-8") as _f:
    C = {v["nome"]: tuple(v["rgb"]) for v in json.load(_f) if v["nome"] != "trasparente"}
NOTTE, ARDESIA, GRIGIO, CHIARO, BIANCO = (
    C[n] for n in ("notte", "ardesia", "grigio_ombra", "grigio_chiaro", "bianco"))
CREMA, CEMENTO, MATTONE, ROSSO, GIALLO, BLU, CIANO = (
    C[n] for n in ("crema", "cemento", "mattone", "rosso", "giallo", "blu_insegna", "ciano"))

# Ogni colore pieno con la sua ombra, sempre dentro la palette.
OMBRA = {CREMA: CEMENTO, MATTONE: ARDESIA, ROSSO: MATTONE, GIALLO: CEMENTO, BLU: ARDESIA,
         CIANO: BLU, BIANCO: CHIARO, CHIARO: GRIGIO, GRIGIO: ARDESIA, ARDESIA: NOTTE,
         CEMENTO: GRIGIO, NOTTE: NOTTE}

# --- Teste 9x10: s pelle, S pelle in ombra, h capelli, H capelli in ombra,
# d accessorio, D accessorio in ombra, k scuro, w bianco. La riga degli occhi e
# quella della bocca le mette faccia(). Il viso sta nelle colonne 1-7.
TESTE = {
    "corti": ["..hhhhh..", ".hhhhhhh.", ".hhhssHH.", ".hsssssS.", ".sssssSS.",
              ".sssssSS.", ".sssssSS.", "..ssssS..", "...sSS..."],
    "lunghi": ["..hhhhh..", ".hhhhhhh.", "hhhssshhH", "hhsssssHH", "hhssssSHH",
               "hhssssSHH", "hhssssSHH", "hhhsssHHH", "hh.sSS.HH", "h.......H"],
    "berretto": ["..ddddd..", ".dddwddD.", ".dddwddDD", "DDDDDDDDD", ".hssssSH.",
                 ".sssssSS.", ".sssssSS.", "..ssssS..", "...sSS..."],
    "afro": [".hhhhhhh.", "hhhhhhhhh", "hhhhhhhhH", "hhsssssHH", "hhssssSHH",
             "hsssssSSH", ".sssssSS.", "..ssssS..", "...sSS..."],
    "cresta": ["....hh...", "...hhH...", "...hhH...", ".ssshHsS.", ".sssssSS.",
               ".sssssSS.", ".sssssSS.", "..ssssS..", "...sSS..."],
    "cuffia": ["..kkkkk..", ".khhhhhk.", ".khhssHk.", "ddsssssdD", "ddssssSdD",
               "ddssssSdD", ".sssssSS.", "..ssssS..", "...sSS..."],
    "berretta": ["...ddd...", "..ddddD..", ".wwwwwww.", ".kkkkkkk.", ".sssssSS.",
                 "hsssssSSh", "hsssssSSh", "h.ssssS.h", "h..sSS..h", "h.......h"],
    "turbante": ["..dddDd..", ".ddDddDd.", "dDddDdddD", ".kDDdDDk.", ".sssssSS.",
                 ".sssssSS.", ".hsssshH.", "..hhhhH..", "...hHH..."],
    "barba": ["..hhhhh..", ".hhhhhhH.", ".hhsssHH.", ".hsssssS.", ".sssssSS.",
              ".sssssSS.", ".hsssshH.", ".hhhhhHH.", "...hHH..."],
    "coda": ["..hhhhh..", ".hhhhhhh.", ".hhssshHh", ".hssssSHh", ".sssssS.h",
             ".sssssSSH", ".sssssSS.", "..ssssS..", "...sSS..."],
}
# --- Busti 9x10 (le braccia si aggiungono): m maglia, M ombra, d secondo colore,
# D sua ombra, s pelle, k scuro, w bianco, g giallo.
BUSTI = {
    "maglietta": ["..msssM..", ".mmmsmmM.", ".mmmmmmM.", ".mmmmmmM.", ".mmmmmmM.",
                  ".mmmmmmM.", ".mmmmmMM.", ".mmmmmMM.", ".MMMMMMM."],
    "righe": ["..msssM..", ".mmmsmmM.", ".dddddDD.", ".mmmmmmM.", ".dddddDD.",
              ".mmmmmmM.", ".dddddDD.", ".mmmmmMM.", ".MMMMMMM."],
    "giacca": ["..mdsdM..", ".mmdddMM.", ".mmdddMM.", ".mmddDMM.", ".mmddDMM.",
               ".mkddDkM.", ".mmddDMM.", ".mmddDMM.", ".MM.D.MM."],
    "felpa": [".mmmmmMM.", ".mMkkkMM.", ".mmwmwmM.", ".mmwmwmM.", ".mmmmmmM.",
              ".mMMMMMM.", ".mMmmmMM.", ".mMmmmMM.", ".MMMMMMM."],
    "catena": ["..msssM..", ".mgmsmgM.", ".mmgmgmM.", ".mmmgmmM.", ".mmmgmmM.",
               ".mmmmmmM.", ".mmmmmMM.", ".mmmmmMM.", ".MMMMMMM."],
    "numero": ["..msssM..", ".mmmsmmM.", ".mmwwwmM.", ".mmmmwmM.", ".mmmwmmM.",
               ".mmmwmmM.", ".mmmmmMM.", ".dddddDD.", ".MMMMMMM."],
    "salopette": ["..msssM..", ".mdmsmdM.", ".mdmmmdM.", ".mdddDDM.", ".mdwwDDM.",
                  ".mdddDDM.", ".ddddDDD.", ".ddddDDD.", ".ddddDDD."],
    "canotta": ["..s.s.S..", ".smsssmS.", ".smmmmMS.", "..mmmmM..", "..dddDD..",
                "..mmmmM..", "..mmmmM..", "..sssSS..", "..kkgkk.."],
}
# --- Gambe 9x10: p pantaloni, P ombra, d gonna, s pelle, k scuro, c scarpe, w suola.
GAMBE = {
    "lunghe": [".pppppPP.", ".pppPpPP.", ".ppp.pPP.", ".ppp.pPP.", ".ppp.pPP.",
               ".ppP.pPP.", ".ppp.pPP.", ".ppp.pPP.", ".ccc.ccc.", "wwww.wwww"],
    "corte": [".pppppPP.", ".pppPpPP.", ".ppp.pPP.", ".PPP.PPP.", ".ss..sS..",
              ".ss..sS..", ".ss..sS..", ".ww..ww..", ".ccc.ccc.", "wwww.wwww"],
    "gonna": [".pppppPP.", ".pppppPP.", "ppPppPpPP", "ppPppPpPP", "..ss.sS..",
              "..ss.sS..", "..ss.sS..", "..ss.sS..", "..cc.cc..", "..ccc.cc."],
}


class Persona:
    def __init__(self, testa, pelle, capelli, busto, maglia, gambe="lunghe", pantaloni=ARDESIA,
                 due=BIANCO, accessorio=ROSSO, scarpe=ROSSO, occhiali=False, corte=False, labbra=None):
        self.testa, self.pelle, self.capelli, self.busto, self.maglia = testa, pelle, capelli, busto, maglia
        self.gambe, self.pantaloni, self.due, self.accessorio = gambe, pantaloni, due, accessorio
        self.scarpe, self.occhiali, self.corte = scarpe, occhiali, corte
        self.labbra = labbra or (MATTONE if pelle == CREMA else NOTTE)


def tinta(p, parte):
    due = p.accessorio if parte == "testa" else p.due
    return {"s": p.pelle, "S": OMBRA[p.pelle], "h": p.capelli, "H": OMBRA[p.capelli],
            "m": p.maglia, "M": OMBRA[p.maglia], "d": due, "D": OMBRA[due],
            "p": p.pantaloni, "P": OMBRA[p.pantaloni], "c": p.scarpe,
            "k": NOTTE, "w": BIANCO, "g": GIALLO}


class Foglio:
    """Pixel di una persona o di un oggetto, prima di essere incollati."""

    def __init__(self):
        self.px = {}

    def punto(self, x, y, c):
        self.px[(x, y)] = c

    def stampa(self, righe, x, y, colori):
        for j, r in enumerate(righe):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.px[(x + i, y + j)] = colori[ch]

    def linea(self, x0, y0, x1, y1, c, c2):
        """Tratto largo 2 px (braccia): c a sinistra, c2 in ombra a destra."""
        n = max(abs(x1 - x0), abs(y1 - y0), 1)
        for i in range(n + 1):
            x, y = round(x0 + (x1 - x0) * i / n), round(y0 + (y1 - y0) * i / n)
            self.px[(x, y)] = c
            self.px[(x + 1, y)] = c2


def incolla(img, f, contorno=True):
    """Incolla f; dove copre altri disegni lascia un filo scuro di stacco."""
    p = img.load()
    if contorno:
        for (x, y) in f.px:
            for dx, dy in ((-1, 0), (0, -1)):  # solo sinistra e sopra: da lontano la folla resta chiara
                q = (x + dx, y + dy)
                if q not in f.px and 0 <= q[0] < W and 0 <= q[1] < H and p[q][3]:
                    p[q] = NOTTE + (255,)
    for (x, y), c in f.px.items():
        if 0 <= x < W and 0 <= y < H:
            p[x, y] = c + (255,)


def faccia(f, p, x, y, bocca, verso):
    """Occhi e bocca sul viso (y = prima riga della testa). verso -1/0/1 = dove guarda."""
    ox = x + 4 + verso
    if p.occhiali:
        for i in range(-2, 3):
            f.punto(ox + i, y + 4, NOTTE)
        f.punto(ox - 2, y + 5, NOTTE)
        f.punto(ox + 2, y + 5, NOTTE)
        f.punto(ox - 1, y + 4, CIANO)
    else:
        f.punto(ox - 1, y + 4, NOTTE)
        f.punto(ox + 1, y + 4, NOTTE)
    f.punto(ox, y + 5, OMBRA[p.pelle])  # naso
    if bocca == "aperta":  # parla o urla
        for i in (-1, 0, 1):
            f.punto(ox + i, y + 6, NOTTE)
        f.punto(ox, y + 7, ROSSO)
    elif bocca == "sorriso":
        for i in (-1, 0, 1):
            f.punto(ox + i, y + 6, BIANCO)
            f.punto(ox + i, y + 7, OMBRA[p.pelle])
    else:
        f.punto(ox, y + 6, p.labbra)
        f.punto(ox + (verso or 1), y + 6, p.labbra)


def braccio(f, p, punti, mano=True):
    """Braccio lungo i punti (spalla, gomito, mano). Maniche corte: avambraccio nudo."""
    m, ms, s, ss = p.maglia, OMBRA[p.maglia], p.pelle, OMBRA[p.pelle]
    corte = p.corte or p.busto == "canotta"
    if p.busto == "canotta":
        m, ms = s, ss
    (x0, y0), (x1, y1), (x2, y2) = punti
    f.linea(x1, y1, x2, y2, s if corte else m, ss if corte else ms)
    f.linea(x0, y0, x1, y1, m, ms)
    if mano:
        for i, j in ((0, 0), (1, 0), (0, 1), (1, 1)):
            f.punto(x2 + i, y2 + j, s if i == 0 else ss)


def persona(img, x, piedi, p, sx="giu", dx="giu", bocca="chiusa", verso=0, seduto=False, extra=None):
    """x = colonna sinistra del busto (9 px), piedi = riga delle suole."""
    f = Foglio()
    alto = 9 + 9 + (4 if seduto else 10)
    t = piedi - alto + 1  # riga in cima alla testa
    b = t + 9             # riga delle spalle
    if seduto:
        c = tinta(p, "gambe")
        f.stampa([".pppppPP.", ".ppPpppP.", ".pp...pP.", ".ccc.ccc."], x, b + 9, c)
    else:
        f.stampa(GAMBE[p.gambe], x, b + 9, tinta(p, "gambe"))
    f.stampa(BUSTI[p.busto], x, b, tinta(p, "busto"))
    f.stampa(TESTE[p.testa], x, t, tinta(p, "testa"))
    faccia(f, p, x, t, bocca, verso)
    L, R = x - 1, x + 8
    pose_sx = {"giu": ((L, b + 2), (L, b + 5), (L, b + 8)), "fianco": ((L, b + 2), (L - 2, b + 5), (L + 1, b + 7)),
               "su": ((L, b + 2), (L - 2, b - 2), (L - 1, b - 11)), "tasca": ((L, b + 2), (L - 1, b + 5), (L + 1, b + 8)),
               "gesto": ((L, b + 2), (L - 2, b + 5), (L - 3, b + 1)), "bocca": ((L, b + 2), (L - 1, b + 4), (L + 1, b - 1)),
               "petto": ((L, b + 2), (L, b + 5), (L + 4, b + 4))}
    pose_dx = {"giu": ((R, b + 2), (R, b + 5), (R, b + 8)), "fianco": ((R, b + 2), (R + 2, b + 5), (R - 1, b + 7)),
               "su": ((R, b + 2), (R + 2, b - 2), (R + 1, b - 11)), "tasca": ((R, b + 2), (R + 1, b + 5), (R - 1, b + 8)),
               "gesto": ((R, b + 2), (R + 2, b + 5), (R + 3, b + 1)), "bocca": ((R, b + 2), (R + 1, b + 4), (R - 1, b - 1)),
               "petto": ((R, b + 2), (R, b + 5), (R - 4, b + 4))}
    if sx in pose_sx:
        braccio(f, p, pose_sx[sx], mano=sx != "tasca")
    if dx in pose_dx:
        braccio(f, p, pose_dx[dx], mano=dx != "tasca")
    if extra:
        extra(f, x, t, b)
    incolla(img, f)
    return t


# --- Oggetti in mano --------------------------------------------------------
def sigaretta(lato, filo=0):
    """Sigaretta in bocca con la brace. lato -1/1; filo 0/1 = due disegni del fumo."""
    def e(f, x, t, b):
        bx = x + 4 + lato
        for i in (1, 2):
            f.punto(bx + lato * i, t + 6, BIANCO)
        f.punto(bx + lato * 3, t + 6, ROSSO)
        for i, j in (((3, 4), (4, 3), (4, 2), (3, 0)), ((3, 3), (3, 2), (4, 0), (5, -1)))[filo]:
            f.punto(bx + lato * i, t + j, CHIARO)
    return e


def telefono(f, x, t, b):
    """Telefono tenuto davanti al petto, con lo schermo acceso."""
    f.stampa(["kkkk", "kbbk", "kbbk", "kkkk"], x + 3, b + 2, {"k": NOTTE, "b": CIANO})


def telefono_alto(f, x, t, b):
    """Filma l'arrivo: telefono sopra la testa."""
    f.stampa(["kkkkkk", "kbbbwk", "kbbbbk", "kkkkkk"], x + 7, b - 9, {"k": NOTTE, "b": CIANO, "w": BIANCO})


def lattina(f, x, t, b):
    f.stampa(["wW", "rR", "wW"], x + 8, b + 6, {"w": BIANCO, "W": CHIARO, "r": ROSSO, "R": MATTONE})


def bandiera(f, x, t, b):
    """Bandiera a scacchi sventolata in alto: quadretti di 2 px e un'onda."""
    mx, my = x + 10, b - 19
    for j in range(11):
        f.punto(mx, my + j, GRIGIO)
    for i in range(12):
        for j in range(8):
            f.punto(mx + 1 + i, my + j + (1 if 3 <= i < 9 else 0), BIANCO if (i // 2 + j // 2) % 2 else NOTTE)


LETTERE = {"G": ["###", "#..", "#.#", "#.#", "###"], "O": ["###", "#.#", "#.#", "#.#", "###"],
           "!": ["#", "#", "#", ".", "#"]}


def cartello(f, x, t, b):
    """Cartello GO! tenuto sopra la testa."""
    cx, cy = x - 2, b - 19
    for i in range(14):
        for j in range(9):
            f.punto(cx + i, cy + j, NOTTE if i in (0, 13) or j in (0, 8) else GIALLO)
    px = cx + 2
    for ch in "GO!":
        for j, r in enumerate(LETTERE[ch]):
            for i, v in enumerate(r):
                if v == "#":
                    f.punto(px + i, cy + 2 + j, ROSSO)
        px += len(LETTERE[ch][0]) + 1


# --- Oggetti a terra --------------------------------------------------------
def fumetto(img, x, y, cosa="puntini"):
    """Nuvoletta 15x9 con la codina: qualcuno sta parlando."""
    f = Foglio()
    for j in range(9):
        for i in range(15):
            bordo = i in (0, 14) or j in (0, 8)
            if (i in (0, 14)) and (j in (0, 8)):
                continue
            f.punto(x + i, y + j, NOTTE if bordo else BIANCO)
    f.stampa(["kwwk", ".kwk", "..kk"], x + 3, y + 8, {"k": NOTTE, "w": BIANCO})
    if cosa == "puntini":
        for i in (3, 7, 11):
            f.stampa(["kk", "kk"], x + i - 1, y + 4, {"k": NOTTE})
    else:  # nota musicale: sotto c'e' lo stereo
        f.stampa(["..rrrr", "..r..r", "..r..r", ".rr.rr", ".rr.rr"], x + 4, y + 2, {"r": ROSSO})
    incolla(img, f, contorno=False)


def stereo(img, x, y, battuta=False):
    """Stereo portatile 19x12: maniglia, due casse, cassetta e spie."""
    f = Foglio()
    f.stampa(["...ggggggggggggg...", "...g...........g...", "aaaaaaaaaaaaaaaaaaa", "acccccccccccccccccA",
              "acgggcrwywrwcgggcAA"[:19], "agkkkgcccccccgkkkgA", "agkwkgckkkkkcgkwkgA", "agkkkgckwkwkcgkkkgA",
              "acgggcckkkkkccgggcA"[:19], "acccccccccccccccccA", "AAAAAAAAAAAAAAAAAAA", ".kk.............kk."],
             x, y, {"g": CHIARO, "a": GRIGIO, "A": NOTTE, "c": ARDESIA, "k": NOTTE, "r": ROSSO,
                    "w": CIANO if battuta else BIANCO, "y": GIALLO})
    incolla(img, f)


def cassa(img, x, y):
    """Cassa di legno 16x10: assi, chiodi e un traverso."""
    f = Foglio()
    for j in range(10):
        for i in range(16):
            c = CEMENTO if j in (0, 1) else MATTONE
            if j in (4, 7) or i in (0, 15) or j == 9:
                c = NOTTE
            elif i in (3, 12) and j > 1:
                c = CEMENTO
            f.punto(x + i, y + j, c)
    incolla(img, f)


def ombra(img, x0, x1, y):
    """Filo d'ombra sotto le suole. Pieno: un retino, da lontano, diventa una barra."""
    p = img.load()
    for x in range(x0, x1 + 1):
        if p[x, y - 1][3]:
            p[x, y] = NOTTE + (255,)


def transenna(img):
    """Transenna: corrimano, pannelli bianchi e rossi in diagonale, piedi."""
    f = Foglio()
    for x in range(W):
        f.punto(x, 39, BIANCO)
        f.punto(x, 40, GRIGIO)
        for y in range(41, 49):
            rosso = ((x + (y - 41)) // 8) % 2 == 0
            c = ROSSO if rosso else BIANCO
            if y == 48:
                c = MATTONE if rosso else CHIARO
            f.punto(x, y, c)
        f.punto(x, 49, NOTTE)
        if x % 40 in (6, 7, 32, 33):
            f.punto(x, 50, GRIGIO)
            f.punto(x, 51, NOTTE)
    incolla(img, f)


# --- Le persone -------------------------------------------------------------
A = {
    "rapper": Persona("berretto", MATTONE, NOTTE, "catena", ROSSO, pantaloni=BLU, accessorio=ROSSO, scarpe=BIANCO),
    "bionda": Persona("lunghi", CREMA, GIALLO, "righe", BIANCO, "gonna", ROSSO, due=BLU, scarpe=NOTTE, corte=True, labbra=ROSSO),
    "turbante": Persona("turbante", MATTONE, NOTTE, "giacca", BIANCO, due=ROSSO, accessorio=GIALLO, scarpe=NOTTE),
    "chiacchiera": Persona("corti", CREMA, MATTONE, "giacca", BLU, pantaloni=ARDESIA, due=BIANCO, scarpe=ROSSO),
    "fumatore": Persona("barba", CREMA, NOTTE, "giacca", MATTONE, pantaloni=BLU, due=BIANCO, scarpe=NOTTE, occhiali=True),
    "afro": Persona("afro", MATTONE, NOTTE, "maglietta", GIALLO, "corte", BLU, scarpe=ROSSO, corte=True, occhiali=True),
}
B = {
    "cuffie": Persona("cuffia", CREMA, MATTONE, "felpa", GIALLO, pantaloni=BLU, accessorio=ROSSO, scarpe=BIANCO),
    "chiacchiera": Persona("afro", MATTONE, NOTTE, "righe", ROSSO, "gonna", ARDESIA, due=GIALLO, scarpe=BIANCO, corte=True),
    "tifoso": Persona("berretto", CREMA, MATTONE, "numero", BLU, "corte", CEMENTO, due=BIANCO, accessorio=BLU, scarpe=ROSSO, corte=True),
    "punk": Persona("cresta", CREMA, CIANO, "canotta", BIANCO, pantaloni=NOTTE, due=ROSSO, scarpe=ROSSO, labbra=ROSSO),
    "nonno": Persona("barba", CREMA, CHIARO, "salopette", ROSSO, pantaloni=BLU, due=BLU, scarpe=MATTONE),
    "berretta": Persona("berretta", MATTONE, NOTTE, "felpa", CIANO, pantaloni=ARDESIA, accessorio=ROSSO, scarpe=BIANCO),
}
EXTRA = {
    "rossa": Persona("coda", CREMA, ROSSO, "maglietta", CIANO, corte=True, labbra=ROSSO),
    "meccanico": Persona("berretto", MATTONE, NOTTE, "salopette", BIANCO, due=BLU, accessorio=GIALLO),
    "bruna": Persona("lunghi", MATTONE, NOTTE, "maglietta", CREMA, corte=True, occhiali=True),
    "signore": Persona("corti", CREMA, GRIGIO, "giacca", CEMENTO, due=BIANCO),
    "ragazzo": Persona("corti", MATTONE, NOTTE, "numero", ROSSO, due=BIANCO, corte=True),
}


def pubblico(nome, su):
    """Arrivo: due file dietro la transenna. (persona, braccia giu', braccia su, extra)"""
    img = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    if nome == "a":
        dietro = [EXTRA["signore"], A["turbante"], EXTRA["rossa"], EXTRA["meccanico"], EXTRA["bruna"]]
        davanti = [A["rapper"], A["bionda"], A["afro"], A["fumatore"], A["chiacchiera"], EXTRA["ragazzo"]]
        chi = {"cartello": 2, "fuma": 3, "filma": 4, "bandiera": 0}
    else:
        dietro = [EXTRA["bruna"], EXTRA["ragazzo"], B["berretta"], EXTRA["signore"], EXTRA["rossa"]]
        davanti = [B["tifoso"], B["punk"], B["chiacchiera"], B["cuffie"], B["nonno"], A["bionda"]]
        chi = {"cartello": 0, "fuma": 4, "filma": 3, "bandiera": 1}
    for i, p in enumerate(dietro):
        x = 9 + i * 13
        alza = su and i % 2 == 0
        persona(img, x, 36, p, "su" if alza else "giu", "su" if alza else "giu",
                "aperta" if alza else ("sorriso" if su or i % 2 else "chiusa"), (1, -1, 0, 1, -1)[i])
    in_alto = []  # cose alzate: si disegnano per ultime, sopra le teste
    for i, p in enumerate(davanti):
        x = 3 + i * 13
        sx = dx = "giu"
        bocca, verso, extra = ("sorriso" if su else "chiusa"), 0, None
        sopra = None
        if i == chi["cartello"] and su:
            sx = dx = "su"
            bocca, sopra = "aperta", cartello
        elif i == chi["bandiera"]:
            dx, sopra = ("su", bandiera) if su else ("gesto", None)
            bocca = "aperta" if su else "sorriso"
        elif i == chi["fuma"]:
            extra, verso, bocca = sigaretta(-1, int(su)), -1, "chiusa"
            sx = "gesto" if su else "bocca"
        elif i == chi["filma"]:
            dx, sopra, extra = ("su", telefono_alto, None) if su else ("petto", None, telefono)
            sx = "giu" if su else "petto"
        elif (nome == "a" and i == 5) or (nome == "b" and i == 2):  # si gira a parlare col vicino
            verso, bocca, sx = -1, "aperta", ("su" if su else "gesto")
        elif su:
            sx = "su"
            bocca = "aperta"
        t = persona(img, x, 46, p, sx, dx, bocca, verso, extra=extra)
        if sopra:
            in_alto.append((sopra, x, t))
    for sopra, x, t in in_alto:
        f = Foglio()
        sopra(f, x, t, t + 9)
        incolla(img, f)
    transenna(img)
    return img


def supporto(nome, posa):
    """Capannelli: a = attorno allo stereo, b = uno seduto sulla cassa."""
    img = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    su, parla = posa == "esulta", posa == "parla"
    t0 = 47  # suole
    if nome == "a":
        persona(img, 14, t0 - 3, A["turbante"], "su" if su else "tasca", "su" if su else "tasca",
                "sorriso" if su else "chiusa", 1)
        persona(img, 4, t0, A["bionda"], "su" if su else "fianco", "su" if su else "giu",
                "aperta" if su else "sorriso", 1)
        persona(img, 24, t0, A["chiacchiera"], "su" if su else "giu", "su" if su else ("gesto" if parla else "tasca"),
                "aperta" if parla or su else "chiusa", -1)
        stereo(img, 37, t0 - 11, battuta=parla)
        # Il fumatore tiene la sigaretta in bocca nelle tre pose: il fumo parte da li'.
        persona(img, 58, t0, A["fumatore"], "bocca" if posa == "relax" else "tasca", "su" if su else "tasca",
                "chiusa", -1, extra=sigaretta(-1, int(parla)))
        persona(img, 69, t0, A["rapper"], "giu", "su" if su else "tasca",
                "aperta" if su or posa == "relax" else "sorriso", -1)
        if parla:
            fumetto(img, 27, 5)
        elif posa == "relax":
            fumetto(img, 64, 5, "nota")
        ombra(img, 2, 36, t0 + 1)
        ombra(img, 37, 78, t0 + 1)
    else:
        cassa(img, 4, t0 - 9)
        persona(img, 7, t0 - (10 if su else 6), B["cuffie"], "su" if su else "giu", "su" if su else "petto",
                "aperta" if su else "sorriso", 1, seduto=not su, extra=None if su else telefono)
        persona(img, 24, t0, B["chiacchiera"], "su" if su else "fianco", "su" if su else ("gesto" if parla else "giu"),
                "aperta" if parla or su else "sorriso", 1)
        persona(img, 39, t0, B["tifoso"], "su" if su else "tasca", "su" if su else "giu",
                "aperta" if su or posa == "relax" else "sorriso", -1, extra=None if su else lattina)
        persona(img, 62, t0, B["punk"], "bocca" if posa == "relax" else "fianco", "su" if su else "tasca",
                "chiusa", -1, extra=sigaretta(-1, int(parla)))
        if parla:
            fumetto(img, 27, 5)
        elif posa == "relax":
            fumetto(img, 41, 5)
        ombra(img, 2, 50, t0 + 1)
        ombra(img, 58, 74, t0 + 1)
    return img


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    fogli = {f"pubblico_{n}_{p}": pubblico(n, p == "su") for n in "ab" for p in ("giu", "su")}
    fogli.update({f"supporto_{n}_{p}": supporto(n, p) for n in "ab" for p in ("relax", "parla", "esulta")})
    for nome, img in fogli.items():
        img.save(os.path.join(OUT, nome + ".png"))
        colori = {c[:3] for _, c in img.getcolors(9999) if c[3]}
        print(f"  [OK] {nome}.png {img.size} {len(colori)} colori")
