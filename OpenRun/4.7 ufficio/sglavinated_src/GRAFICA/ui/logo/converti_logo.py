#!/usr/bin/env python3
# Logo UFFICIALE di OpenRun (Andrea 04/12): disegno a mano di Andrea, nero su
# trasparente, in logo_openrun_originale.png. Quel file non si tocca mai.
# Questo script ne ricava la versione per lo schermo 320x224, senza ridisegnare:
#   1. ritaglia il bordo trasparente;
#   2. rimpicciolisce a ALTEZZA px (media dei pixel, proporzioni uguali);
#   3. pixel pieno dove la copertura e' almeno meta' (niente sfumature);
#   4. colora il tratto: chiaro di default, perche' lo sfondo del menu e' blu
#      notte e il nero non si vedrebbe. --nero tiene il nero dell'originale.
# Scrive logo_openrun (menu) e logo_openrun_grande (schermata iniziale), .png e .sglraw.
# Se Andrea ridisegna il logo: sostituisce logo_openrun_originale.png e rilancia.
# Uso (da sglavinated_src): python3 "GRAFICA/ui/logo/converti_logo.py" [--nero]
import struct, sys
from pathlib import Path
from PIL import Image

QUI = Path(__file__).resolve().parent
RADICE = QUI.parents[2]  # sglavinated_src
ORIGINALE = QUI / "logo_openrun_originale.png"
RAW_UI = RADICE / "motore_nuovo" / "dati" / "sprite_raw" / "ui"

ALTEZZA = 96                    # px a schermo (Andrea 29/12: piu' presente): menu
ALTEZZA_GRANDE = 136            # schermata iniziale: logo_openrun_grande
CHIARO = (240, 240, 248, 255)   # stesso bianco delle scritte del menu
NERO = (0, 0, 0, 255)

def converti(colore, nome, altezza):
    alfa = Image.open(ORIGINALE).convert("RGBA").getchannel("A")
    alfa = alfa.crop(alfa.point(lambda v: 255 if v >= 128 else 0).getbbox())
    larg = round(alfa.width * altezza / alfa.height)
    maschera = alfa.resize((larg, altezza), Image.BOX).point(lambda v: 255 if v >= 128 else 0)
    img = Image.new("RGBA", (larg, altezza), (0, 0, 0, 0))
    img.paste(Image.new("RGBA", img.size, colore), (0, 0), maschera)
    img.save(QUI / (nome + ".png"))
    RAW_UI.mkdir(parents=True, exist_ok=True)
    with open(RAW_UI / (nome + ".sglraw"), "wb") as f:
        f.write(b"SGLR" + struct.pack("<II", img.width, img.height) + img.tobytes())
    return img.size

if __name__ == "__main__":
    colore = NERO if "--nero" in sys.argv else CHIARO
    for nome, altezza in (("logo_openrun", ALTEZZA), ("logo_openrun_grande", ALTEZZA_GRANDE)):
        w, h = converti(colore, nome, altezza)
        print(f"{ORIGINALE.name} -> {nome}.png ({w}x{h}) + .sglraw")
