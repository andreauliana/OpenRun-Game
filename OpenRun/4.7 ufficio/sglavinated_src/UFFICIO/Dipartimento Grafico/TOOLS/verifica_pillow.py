#!/usr/bin/env python3
# verifica_pillow.py — controlla se Pillow (PIL) e' disponibile e quale versione.
import sys

try:
    import PIL
    from PIL import Image
    print(f"Pillow {PIL.__version__} OK")
    sys.exit(0)
except Exception as exc:  # noqa: BLE001
    print(f"Pillow NON disponibile: {exc}")
    sys.exit(1)
