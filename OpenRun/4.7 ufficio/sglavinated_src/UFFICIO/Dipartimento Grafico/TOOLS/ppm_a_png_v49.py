#!/usr/bin/env python3
"""Converte le foto V8 (.ppm) in PNG leggibili per la review G5.
Sola conversione: gli originali PPM non vengono toccati.
Uscita: UFFICIO/Dipartimento Grafico/proposte_v49/scene_png/<livello>/<nome>.png
"""
from pathlib import Path

from PIL import Image

RADICE = Path(__file__).resolve().parents[3]
SORGENTE = RADICE / "UFFICIO" / "Officina" / "Test area" / "v49_scene"
DESTINAZIONE = RADICE / "UFFICIO" / "Dipartimento Grafico" / "proposte_v49" / "scene_png"


def main() -> None:
    convertiti = 0
    for ppm in sorted(SORGENTE.rglob("*.ppm")):
        uscita = DESTINAZIONE / ppm.relative_to(SORGENTE).with_suffix(".png")
        uscita.parent.mkdir(parents=True, exist_ok=True)
        with Image.open(ppm) as img:
            img.save(uscita)
        convertiti += 1
    print(f"convertiti {convertiti} PPM in {DESTINAZIONE.relative_to(RADICE)}")


if __name__ == "__main__":
    main()
