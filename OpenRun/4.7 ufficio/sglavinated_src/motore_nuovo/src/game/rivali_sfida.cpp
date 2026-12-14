// SPDX-License-Identifier: MIT
// V49 rivale_fuori (Andrea 13/12, incoerenze della verifica del 13/12): il
// giocatore puo' mandare fuori un rivale. Una sportellata, sopra il 55% della
// punta, che lo spinge contro il bordo (dopo il colpo e' a meno di 200 u dal
// suo bordo e la spinta lo porta fino li') e' incidente per il rivale: lo
// stesso salto di sempre (incidenteRivale), che poi lo fa scivolare al bordo.
// Prima il rivale restava fermo al bordo come contro un muro. Piu' piano, o
// verso il centro, resta la botta di sempre.
// Chiave assente o false: nulla di questo gira, gara e replay come prima.
#include "game/game.h"

namespace sgl {
namespace {

constexpr f32 RIVALE_BORDO_X = 650.0f;   // = RIVALE_X_MAX (game.cpp): laterale massimo di un rivale
constexpr f32 RIVALE_BORDO_VICINO = 450.0f; // dopo il colpo, almeno qui dalla parte della spinta
constexpr f32 RIVALE_FUORI_V = 0.55f;    // frazione della punta del giocatore

} // namespace

void Game::provaRivaleFuori(i32 fonte, f32 lato) {
    if (!rivaleFuori_ || fonte < 0 || fonte >= RIVALI) return;
    Rivale& r = rivali_[(size_t)fonte];
    if (r.incidenteS > 0.0f) return;
    if (player_.speed < RIVALE_FUORI_V * player_.maxSpeed()) return;
    // Spinto dalla parte opposta al giocatore (-lato): urto() ha gia' spostato
    // r.x e messo in r.xObiettivo dove la spinta lo porta.
    const bool vicinoAlBordo = r.x * -lato >= RIVALE_BORDO_VICINO;
    const bool spintoAlBordo = r.xObiettivo * -lato >= RIVALE_BORDO_X - 1.0f;
    if (!vicinoAlBordo || !spintoAlBordo) return;
    incidenteRivale(r);
    ++rivaliFuori_;
}

} // namespace sgl
