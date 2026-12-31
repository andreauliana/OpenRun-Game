// SPDX-License-Identifier: MIT
// rivali_nervosi (Andrea 31/12: "Avversari nervosi: se li tallini, alcuni
// cominciano a ondeggiare"). Tre rivali su sette, scelti dal seme: se il
// giocatore resta incollato dietro, serpeggiano nella corsia finche' non si
// stacca o li affianca. Cambia solo la posizione di lato, mai la velocita'.
// Chiave "rivali_nervosi" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 DIETRO_Z = 6000.0f;    // piu' lontano di cosi' non si sente seguito
constexpr f32 DIETRO_X = 350.0f;     // il giocatore e' nella sua scia
constexpr f32 ATTESA_S = 0.6f;       // quanto regge prima di innervosirsi
constexpr f32 CRESCE_S = 1.2f;       // da fermo di lato a ondeggio pieno
constexpr f32 AMPIEZZA_X = 220.0f;   // mezza ondata, in unita' di corsia
constexpr f32 ONDE_RAD_S = 3.2f;     // un'ondata ogni ~2 s: di lato al massimo 704 unita'/s (NERVOSO_PER_S, game.cpp)
constexpr f32 BORDO_X = 650.0f - AMPIEZZA_X; // 650 = RIVALE_X_MAX: non finisce nell'erba

} // namespace

void Game::nervosismoRivale(Rivale& r, f32 davanti, f32 dxGiocatore, bool puo, f32 dt) {
    if (!rivaliNervosi_ || !r.nervoso) return;
    // Andrea 31/12 ("opzione nuova, non che vada contro il resto"): se in questo
    // fotogramma un'altra regola lo sposta (schivata, sorpasso, carattere, botta,
    // bivio) comanda quella e l'ondeggio riparte da capo.
    if (!puo) {
        r.nervosoS = r.nervosoFase = 0.0f;
        return;
    }
    // Mentre ondeggia la scia si allarga: e' lui che si sposta, non il giocatore.
    const f32 prima = std::max(0.0f, r.nervosoS - ATTESA_S);
    const bool seguito = davanti > URTO_Z_MIN && davanti < DIETRO_Z &&
                         std::abs(dxGiocatore) < DIETRO_X + (prima > 0.0f ? AMPIEZZA_X : 0.0f);
    r.nervosoS = std::clamp(r.nervosoS + (seguito ? dt : -dt), 0.0f, ATTESA_S + CRESCE_S);
    const f32 ora = r.nervosoS - ATTESA_S;
    if (ora <= 0.0f) {
        if (prima > 0.0f) r.xObiettivo = r.nervosoX; // calmo: torna dritto
        r.nervosoFase = 0.0f;
        return;
    }
    if (prima <= 0.0f) {
        r.nervosoX = std::clamp(r.x, -BORDO_X, BORDO_X);
        r.nervosoFase = 0.0f;
    }
    r.nervosoFase += ONDE_RAD_S * dt;
    r.xObiettivo = r.nervosoX + AMPIEZZA_X * (ora / CRESCE_S) * std::sin(r.nervosoFase);
}

} // namespace sgl
