// SPDX-License-Identifier: MIT
#pragma once
#include "render/sprite.h"
#include <string>
#include <vector>

namespace sgl {

// Carica uno sprite raw prodotto da png_a_raw.py (out/sviluppatore/):
// "SGLR" + u32 little-endian larghezza + u32 little-endian altezza +
// w*h*4 byte RGBA8888.
// Legge anche il formato di prova a 16 colori (strumenti_py/raw_a_16_colori.py):
// "SGL4" + larghezza + altezza (u32) + u8 numero di colori (1-15) +
// colori*3 byte RGB + un mezzo byte per pixel (prima il mezzo byte alto),
// 0 = trasparente, n = colore n. Stessa idea delle palette del Mega Drive.
// Decodifica con solo <cstdio>/<cstdint>: niente SDL, niente libpng, niente
// zlib (i file raw sono già decompressi). Il core resta indipendente dalla
// piattaforma. I colori vengono quantizzati a palette (max 256 colori,
// indice 0 = trasparente), coerentemente col decoder SDL2_image del runner
// (sponsor_loader.cpp), così lo stesso sprite viene disegnato ovunque.
// Restituisce Sprite vuoto (width=0) se il file manca o è danneggiato.
Sprite caricaSpriteRaw(const std::string& path);

// Solo lettura del file, in entrambi i formati: pixel RGBA senza unire i colori
// simili. false se il file manca o e' danneggiato.
bool leggiRawRGBA(const std::string& path, u32& w, u32& h, std::vector<u8>& rgba);

} // namespace sgl
