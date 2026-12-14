// SPDX-License-Identifier: MIT
// V49 scia_visibile (Andrea 13/12, verifica: "la scia c'e' ma non si vede e
// non si sente"). All'entrata in scia (sciaS_ >= 1 s dietro un'auto) un soffio
// leggero (Mixer::suonaScia). La scia in se' (spinta fino al 102%) non cambia.
// Le righe d'aria ai lati dello schermo sono state tolte il 14/12 (Andrea:
// "cosa sono queste righe orizzontali?"): resta solo il suono.
// Chiave "scia_visibile" assente o false: nulla di questo gira.
#include "game/game.h"

namespace sgl {
namespace {

constexpr f32 SCIA_V_MIN = 0.5f; // sotto meta' della punta niente soffio: l'aria non si sente

} // namespace

void Game::segnaScia() {
    const bool attiva = sciaS_ >= 1.0f && !player_.offroad && player_.speed >= SCIA_V_MIN * player_.maxSpeed();
    if (attiva && !sciaSentita_) mixer_.suonaScia();
    sciaSentita_ = attiva;
}

} // namespace sgl
