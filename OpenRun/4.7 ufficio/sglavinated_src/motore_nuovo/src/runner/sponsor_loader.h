// SPDX-License-Identifier: MIT
#pragma once
#include "render/sprite.h"
#include <string>
#include <utility>
#include <vector>

namespace sgl {

// Carica i cartelloni sponsor da <radice>/<id>/cartellone.png
// (riferimento: GRAFICA/sponsor/CATALOGO_SPONSOR.json; 7 sponsor,
// un cartellone ciascuno, sprite originali 128x64, nessun asset Sega).
// Restituisce coppie ("sponsor_id", Sprite) cosi' il core puo' abbinare lo
// sponsor_id di livello.json allo sprite corrispondente.
// La decodifica immagini spetta al runner (SDL2_image): il core resta senza SDL.
// Se SDL2_image non e' disponibile usa i raw di dati/sprite_raw/sponsor/.
std::vector<std::pair<std::string, Sprite>> caricaSponsorSprite(const std::string& radice = "GRAFICA/sponsor");

} // namespace sgl
