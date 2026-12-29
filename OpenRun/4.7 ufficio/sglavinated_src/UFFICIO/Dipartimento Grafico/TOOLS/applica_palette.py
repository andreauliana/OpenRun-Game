#!/usr/bin/env python3
# SPDX-License-Identifier: CC0-1.0
# Porta nei disegni i colori cambiati in GRAFICA/scenari/<livello>/palette.json (Andrea 29/12).
# Da sglavinated_src:
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/applica_palette.py"             applica
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/applica_palette.py" --prova     dice cosa cambierebbe
#   python3 "UFFICIO/Dipartimento Grafico/TOOLS/applica_palette.py" --solo-qui  non tocca le altre palette
#
# In palette.json "rgb" puo' essere [47, 220, 245] oppure il codice di Coolors "2FDCF5".
# GRAFICA/scenari/palette_nei_disegni.json ricorda i colori che i disegni hanno adesso:
# dal confronto lo script sa quale colore sostituire, anche se la palette e' gia' in un commit.
# Un colore con lo stesso nome vale per tutti i livelli, quindi il cambio si estende
# alle altre palette (con --solo-qui no). Aggiorna: oggetti e skyline dei livelli,
# "colori" di livello.json, le animazioni dei finali (tabella COLORI di premiazione.cpp)
# e con la palette comuni anche pubblico e sponsor; poi i raw.
#
# Un livello puo' avere lo sfondo con valori suoi (Andrea 29/12: livelli 5 e 6): allora
# GRAFICA/scenari/<livello>/palette_sfondo.json vale per skyline.png e per il cielo, e
# palette.json per tutto il resto. Nello script e nello stato si chiama "<livello>/sfondo".
import json
import re
import subprocess
import sys
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SCENARI = RADICE / "GRAFICA/scenari"
LIVELLI = RADICE / "motore_nuovo/dati/livelli"
STATO = SCENARI / "palette_nei_disegni.json"
FINALI = RADICE / "motore_nuovo/src/render/premiazione.cpp"
GUIDA = RADICE / "UFFICIO/Dipartimento Grafico/GUIDA_GRAFICA_ANDREA.md"
CONVERTITORI = [RADICE / "UFFICIO/Dipartimento Grafico/TOOLS/converti_oggetti_raw.py",
                RADICE / "motore_nuovo/strumenti_py/png_a_raw.py"]
VICINI = 50  # sotto questa distanza due colori si confondono (il minimo di oggi e' 58)


def esa(c):
    return "%02X%02X%02X" % tuple(c)


def da_esa(s):
    return tuple(bytes.fromhex(s.lstrip("#")))


def leggi_rgb(valore, dove):
    if isinstance(valore, str) and re.fullmatch(r"#?[0-9A-Fa-f]{6}", valore):
        return da_esa(valore)
    if (isinstance(valore, list) and len(valore) == 3
            and all(type(v) is int and 0 <= v <= 255 for v in valore)):
        return tuple(valore)
    sys.exit(f"{dove}: colore non valido {valore!r}. Scrivi tre numeri da 0 a 255 o un codice come \"2FDCF5\".")


def file_palette(livello):
    nome, _, sfondo = livello.partition("/")
    return SCENARI / nome / ("palette_sfondo.json" if sfondo else "palette.json")


def ha_sfondo(livello):
    return file_palette(livello + "/sfondo").exists()


def leggi_palette(livello):
    """{nome: rgb} nell'ordine del file, senza 'trasparente'."""
    percorso = file_palette(livello)
    try:
        voci = json.loads(percorso.read_text(encoding="utf-8"))
        nomi = [v["nome"] for v in voci]
        valori = [v["rgb"] for v in voci]
    except (ValueError, KeyError, TypeError) as e:
        sys.exit(f"{percorso} non si legge ({e}): controlla virgole e parentesi.")
    if len(set(nomi)) != len(nomi):
        sys.exit(f"{percorso}: due voci hanno lo stesso nome.")
    return {n: leggi_rgb(v, f"{livello}, {n}") for n, v in zip(nomi, valori) if n != "trasparente"}


def scrivi_palette(livello, palette):
    voci = [{"nome": n, "rgb": list(c)} for n, c in palette.items()]
    voci.append({"nome": "trasparente", "rgb": [0, 0, 0]})
    file_palette(livello).write_text(
        json.dumps(voci, indent=2, ensure_ascii=False), encoding="utf-8")


def cambi_di(livello, prima, dopo):
    """{colore vecchio: colore nuovo}. Una voce sostituita con un altro nome vale
    se resta allo stesso posto nella lista."""
    cambi = {}
    for posto, (nome, vecchio) in enumerate(prima.items()):
        if nome in dopo:
            nuovo = dopo[nome]
        else:
            altro = list(dopo)[posto] if len(dopo) == len(prima) else None
            if altro is None or altro in prima:
                sys.exit(f"{livello}: manca il colore '{nome}'. Per sostituirlo metti la voce nuova al suo posto.")
            if livello == "comuni":
                sys.exit(f"comuni: '{nome}' e' usato per nome da pubblico e sponsor. Cambia il valore, non il nome.")
            nuovo = dopo[altro]
        if nuovo != vecchio:
            cambi[vecchio] = nuovo
    return cambi


def estendi(prima, dopo):
    """Porta ogni colore cambiato alle voci con lo stesso nome nelle altre palette."""
    scelti = {}
    for livello, palette in dopo.items():
        for nome, colore in palette.items():
            vecchio = prima[livello].get(nome)
            if vecchio is not None and colore != vecchio:
                if scelti.setdefault((nome, vecchio), (colore, livello))[0] != colore:
                    sys.exit(f"'{nome}' ha due valori nuovi diversi in {scelti[nome, vecchio][1]} e {livello}: "
                             "scegline uno, oppure usa --solo-qui.")
    for livello, palette in dopo.items():
        for nome, colore in palette.items():
            if colore == prima[livello].get(nome) and (nome, colore) in scelti:
                palette[nome] = scelti[nome, colore][0]


def distanza(a, b):
    r = (a[0] + b[0]) / 2
    return ((2 + r / 256) * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2
            + (2 + (255 - r) / 256) * (a[2] - b[2]) ** 2) ** 0.5


def controlla(prima, dopo):
    for livello, palette in dopo.items():
        voci = list(palette.items())
        for i, (n1, c1) in enumerate(voci):
            for n2, c2 in voci[i + 1:]:
                if c1 == c2:
                    sys.exit(f"{livello}: '{n1}' e '{n2}' avrebbero lo stesso colore {esa(c1)}. "
                             "Nei disegni non si potrebbero piu' distinguere.")
                nuovi = prima[livello].get(n1) != c1 or prima[livello].get(n2) != c2
                if nuovi and distanza(c1, c2) < VICINI:
                    print(f"  attenzione, {livello}: '{n1}' e '{n2}' sono quasi uguali")
    dei_livelli = {c for livello, p in dopo.items() if livello != "comuni" for c in p.values()}
    for nome, colore in dopo["comuni"].items():
        if colore not in dei_livelli:
            print(f"  attenzione: '{nome}' di comuni non e' piu' in nessun livello")


def disegni(livello):
    nome, _, sfondo = livello.partition("/")
    if sfondo:
        yield SCENARI / nome / "skyline.png"
        return
    yield from sorted((SCENARI / livello).glob("oggetti/*.png"))
    if livello == "comuni":
        yield from sorted((RADICE / "GRAFICA/sprite/pubblico").glob("*.png"))
        yield from sorted((RADICE / "GRAFICA/sponsor").glob("*/cartellone.png"))
    elif not ha_sfondo(livello):
        yield SCENARI / livello / "skyline.png"


def ricolora(png, cambi):
    """Immagine con i colori sostituiti, o None se non ne contiene nessuno."""
    with Image.open(png) as im:
        rgba = im.convert("RGBA")
    dati = bytearray(rgba.tobytes())
    toccato = False
    for i in range(0, len(dati), 4):
        nuovo = cambi.get(tuple(dati[i:i + 3])) if dati[i + 3] else None
        if nuovo:
            dati[i:i + 3] = bytes(nuovo)
            toccato = True
    return Image.frombytes("RGBA", rgba.size, bytes(dati)) if toccato else None


def ricolora_livello(testo, cambi, livello):
    """Cielo, erba e cordoli di livello.json. Il cielo segue lo sfondo. erba_alt e' l'erba piu' scura: segue l'erba."""
    blocco = re.search(r'"colori"\s*:\s*\{[^}]*\}', testo)
    if not blocco:
        return testo
    colori = {k: da_esa(v) for k, v in re.findall(r'"(\w+)"\s*:\s*"#([0-9A-Fa-f]{6})"', blocco[0])}
    if livello.endswith("/sfondo"):
        colori = {k: c for k, c in colori.items() if k == "cielo"}
    elif ha_sfondo(livello):
        colori.pop("cielo", None)
    nuovi = {k: cambi.get(c, c) for k, c in colori.items()}
    erba, alt = colori.get("erba"), colori.get("erba_alt")
    if erba and alt and nuovi["erba"] != erba and nuovi["erba_alt"] == alt:
        scuro = sum(alt) / max(1, sum(erba))
        nuovi["erba_alt"] = tuple(min(255, round(c * scuro)) for c in nuovi["erba"])
    fatto = blocco[0]
    for k, c in nuovi.items():
        if c != colori[k]:
            fatto = re.sub(rf'("{k}"\s*:\s*)"#[0-9A-Fa-f]{{6}}"', rf'\g<1>"#{esa(c)}"', fatto)
    return testo[:blocco.start()] + fatto + testo[blocco.end():]


def ricolora_finali(testo, cambi):
    """Tabella COLORI: una riga per livello, riconosciuta dal commento "// neon: ...".
    Le costanti (ORO, NOTTE...) prendono il cambio da comuni o, se manca li', dal livello."""
    di_tutti = {}
    for livello in sorted(cambi, key=lambda n: n != "comuni"):
        for vecchio, nuovo in cambi[livello].items():
            di_tutti.setdefault(vecchio, nuovo)
    righe = testo.splitlines(keepends=True)
    for i, riga in enumerate(righe):
        tema = re.search(r"\}\},?\s*//\s*(\w+):", riga)
        if tema:
            mappa = next((m for livello, m in cambi.items() if livello.endswith("_" + tema[1])), {})
        elif riga.startswith("constexpr u32 "):
            mappa = di_tutti
        else:
            continue
        righe[i] = re.sub(r"(?<=0xFF)[0-9A-Fa-f]{6}(?=u)",
                          lambda m: esa(mappa.get(da_esa(m[0]), da_esa(m[0]))), riga)
    return "".join(righe)


def aggiorna_guida(testo, livello, palette):
    codici = [esa(c).lower() for c in palette.values()]
    meta = (len(codici) + 1) // 2
    riga = (f"| `{livello}` | [colori 1-{meta}](https://coolors.co/{'-'.join(codici[:meta])}) "
            f"| [colori {meta + 1}-{len(codici)}](https://coolors.co/{'-'.join(codici[meta:])}) |")
    return re.sub(rf"^\| `{livello}` \| \[colori.*$", riga, testo, flags=re.M)


def main():
    argomenti = set(sys.argv[1:])
    if argomenti - {"--prova", "--solo-qui"}:
        sys.exit("uso: applica_palette.py [--prova] [--solo-qui]")
    prova = "--prova" in argomenti

    prima = {livello: {n: da_esa(c) for n, c in p.items()}
             for livello, p in json.loads(STATO.read_text(encoding="utf-8")).items()}
    dopo = {livello: leggi_palette(livello) for livello in prima}
    for livello, palette in dopo.items():
        if prima[livello].keys() <= palette.keys():  # voci aggiunte: i disegni le usano gia' cosi'
            prima[livello] = {**palette, **prima[livello]}
    if "--solo-qui" not in argomenti:
        estendi(prima, dopo)
    cambi = {livello: cambi_di(livello, prima[livello], dopo[livello]) for livello in prima}
    controlla(prima, dopo)

    immagini, testi = {}, {}
    for livello, mappa in cambi.items():
        if not mappa:
            continue
        print(f"{livello}: " + ", ".join(f"{esa(a)} -> {esa(b)}" for a, b in mappa.items()))
        toccati = 0
        for png in disegni(livello):
            nuova = ricolora(png, mappa)
            if nuova:
                immagini[png] = nuova
                toccati += 1
        print(f"  disegni da aggiornare: {toccati}")
        dati = LIVELLI / livello.partition("/")[0] / "livello.json"
        if dati.exists():
            vecchio = testi.get(dati) or dati.read_text(encoding="utf-8")
            nuovo = ricolora_livello(vecchio, mappa, livello)
            if nuovo != vecchio:
                testi[dati] = nuovo
                print("  cambiano anche cielo, erba o cordoli")
    vecchio = FINALI.read_text(encoding="utf-8")
    nuovo = ricolora_finali(vecchio, {n: m for n, m in cambi.items() if "/" not in n})
    if nuovo != vecchio:
        testi[FINALI] = nuovo
        print("Cambiano anche le animazioni dei finali: il gioco va ricompilato.")
    if not any(cambi.values()):
        print("Nessun colore cambiato: i disegni sono gia' uguali alle palette.")
    if prova:
        print("Prova: non ho scritto niente.")
        return 0

    for png, nuova in immagini.items():
        nuova.save(png)
    guida = GUIDA.read_text(encoding="utf-8")
    for livello, palette in dopo.items():
        scrivi_palette(livello, palette)
        guida = aggiorna_guida(guida, livello, palette)
    testi[GUIDA] = guida
    testi[STATO] = json.dumps({livello: {n: esa(c) for n, c in p.items()} for livello, p in dopo.items()},
                              indent=1, ensure_ascii=False) + "\n"
    for percorso, testo in testi.items():
        percorso.write_text(testo, encoding="utf-8")
    if immagini:
        for script in CONVERTITORI:
            if subprocess.run([sys.executable, str(script)], stdout=subprocess.DEVNULL).returncode:
                sys.exit(f"I PNG sono aggiornati, ma {script.name} ha dato errore: rilancialo per vedere quale file.")
        print("Fatto: disegni e file del gioco aggiornati. Avvia il gioco per vederli.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
