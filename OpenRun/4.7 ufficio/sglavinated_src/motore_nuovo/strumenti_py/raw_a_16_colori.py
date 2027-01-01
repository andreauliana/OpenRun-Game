#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Porta i .sglraw dal formato SGLR (4 byte per pixel) a SGL4 (mezzo byte per pixel).

Versione di prova coi limiti del Mega Drive: ogni disegno ha al massimo 15 colori
piu' il trasparente. I colori non cambiano. Un disegno con piu' di 15 colori resta
com'e' e viene elencato. Il gioco legge tutti e due i formati, quindi dopo aver
convertito un PNG con gli strumenti di sempre basta rilanciare questo.

Uso, dalla cartella sglavinated_src:
  python3 motore_nuovo/strumenti_py/raw_a_16_colori.py            converte
  python3 motore_nuovo/strumenti_py/raw_a_16_colori.py --controlla  dice solo cosa farebbe
"""
import struct
import sys
from pathlib import Path

CARTELLA = Path(__file__).resolve().parents[1] / "dati" / "sprite_raw"


def impacca(b):
    """Byte SGLR -> byte SGL4, oppure il numero di colori se sono troppi."""
    w, h = struct.unpack("<II", b[4:12])
    px = b[12:12 + w * h * 4]
    if len(px) != w * h * 4:
        raise ValueError("file troncato")
    colori, indici = {}, []
    for i in range(0, len(px), 4):
        indici.append(colori.setdefault(px[i:i + 3], len(colori) + 1) if px[i + 3] >= 128 else 0)
    if len(colori) > 15:
        return len(colori)
    if len(indici) % 2:
        indici.append(0)
    corpo = bytes(indici[i] << 4 | indici[i + 1] for i in range(0, len(indici), 2))
    return b"SGL4" + b[4:12] + bytes([len(colori)]) + b"".join(colori) + corpo


def main():
    prova = "--controlla" in sys.argv[1:]
    prima = dopo = fatti = gia = 0
    for p in sorted(CARTELLA.rglob("*.sglraw")):
        b = p.read_bytes()
        prima += len(b)
        nuovo = b
        if b[:4] == b"SGL4":
            gia += 1
        elif b[:4] == b"SGLR":
            r = impacca(b)
            if isinstance(r, int):
                print(f"TROPPI COLORI ({r}, massimo 15): {p.relative_to(CARTELLA)}")
            else:
                nuovo, fatti = r, fatti + 1
                if not prova:
                    p.write_bytes(r)
        dopo += len(nuovo)
    print(f"{fatti} convertiti, {gia} gia' a 16 colori: {prima} byte -> {dopo} byte")


if __name__ == "__main__":
    main()
