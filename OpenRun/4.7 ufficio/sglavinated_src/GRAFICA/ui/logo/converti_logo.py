#!/usr/bin/env python3
# Logo UFFICIALE di OpenRun (Andrea 04/12): disegno a mano di Andrea, nero su
# trasparente, in logo_openrun_originale.png. Quel file non si tocca mai.
# Questo script ne ricava la versione per lo schermo 320x224, senza ridisegnare:
#   1. ritaglia il bordo trasparente;
#   2. rimpicciolisce a ALTEZZA px (media dei pixel, proporzioni uguali);
#   3. pixel pieno dove la copertura e' almeno meta' (niente sfumature);
#   4. colora il tratto: chiaro di default, perche' lo sfondo del menu e' blu
#      notte e il nero non si vedrebbe. --nero tiene il nero dell'originale.
# Scrive logo_openrun.png (in gioco, stesso nome di prima) e il .sglraw.
# Se Andrea ridisegna il logo: sostituisce logo_openrun_originale.png e rilancia.
# Uso (da sglavinated_src): python3 "GRAFICA/ui/logo/converti_logo.py" [--nero]
import struct, sys
from pathlib import Path
from PIL import Image

QUI = Path(__file__).resolve().parent
RADICE = QUI.parents[2]  # sglavinated_src
ORIGINALE = QUI / "logo_openrun_originale.png"
PNG = QUI / "logo_openrun.png"
RAW = RADICE / "motore_nuovo" / "dati" / "sprite_raw" / "ui" / "logo_openrun.sglraw"

ALTEZZA = 96                    # px a schermo (Andrea 29/12: piu' presente): menu da y=10 a y=105, le voci da 116
CHIARO = (240, 240, 248, 255)   # stesso bianco delle scritte del menu
NERO = (0, 0, 0, 255)

def converti(colore):
    alfa = Image.open(ORIGINALE).convert("RGBA").getchannel("A")
    alfa = alfa.crop(alfa.point(lambda v: 255 if v >= 128 else 0).getbbox())
    larg = round(alfa.width * ALTEZZA / alfa.height)
    maschera = alfa.resize((larg, ALTEZZA), Image.BOX).point(lambda v: 255 if v >= 128 else 0)
    img = Image.new("RGBA", (larg, ALTEZZA), (0, 0, 0, 0))
    img.paste(Image.new("RGBA", img.size, colore), (0, 0), maschera)
    img.save(PNG)
    RAW.parent.mkdir(parents=True, exist_ok=True)
    with open(RAW, "wb") as f:
        f.write(b"SGLR" + struct.pack("<II", img.width, img.height) + img.tobytes())
    return img.size

if __name__ == "__main__":
    w, h = converti(NERO if "--nero" in sys.argv else CHIARO)
    print(f"{ORIGINALE.name} -> {PNG.name} ({w}x{h}) -> {RAW}")
