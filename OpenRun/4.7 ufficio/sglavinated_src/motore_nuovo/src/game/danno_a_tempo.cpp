// SPDX-License-Identifier: MIT
// danno_a_tempo (Andrea 29/12: "va bene che io recupero dopo 30 secondi con
// calma, solo che non voglio vedere questa nuvola di fumo tutto il tempo della
// corsa"; "terrei 30 secondi anche per gli altri concorrenti, in modo tale che
// si veda"). Un orologio interno, mai a schermo:
//  - giocatore: ogni botta con un'altra auto lo porta su di uno stato (3 in
//    tutto) e la punta cala un poco; negli ultimi RIPRESA_S secondi torna
//    piano a correre a tutta. Dal 2o stato fuma, ma solo per pochi secondi
//    dopo la botta; le ammaccature restano;
//  - rivali: ogni botta del giocatore li rallenta di piu' (3 stati) e fumano
//    finche' non si riprendono. Il conto delle botte resta: chi ne ha gia'
//    prese due, alla prossima e' di nuovo "molto danneggiato".
// Chiave "danno_a_tempo" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>

namespace sgl {
namespace {

constexpr i32 STATI = 3;
constexpr f32 GIOCATORE_PERDE = 0.02f; // punta in meno per ogni stato (al 3o -6%)
constexpr f32 RIPRESA_S = 10.0f;
constexpr i32 STATO_FUMO = 2;
constexpr f32 FUMO_S = 6.0f;
// Punta che resta al rivale nei tre stati. Prima il danno era per sempre
// (0.97, 0.94, 0.77): durando 30 s deve pesare di piu', se no la gara
// diventerebbe piu' difficile.
constexpr f32 RIVALE_RESTA[STATI] = {0.92f, 0.85f, 0.77f};

} // namespace

void Game::azzeraDannoGiocatore() {
    dannoStato_ = 0;
    dannoS_ = 0.0f;
    player_.statoMotore = 1.0f;
}

void Game::danneggiaGiocatore() {
    if (!dannoATempo_ || arrivo_) return;
    dannoStato_ = std::min(dannoStato_ + 1, STATI);
    dannoS_ = dannoGiocatoreS_;
}

void Game::aggiornaDannoGiocatore(f32 dt) {
    if (dannoStato_ == 0) return;
    dannoS_ -= dt;
    if (dannoS_ <= 0.0f) azzeraDannoGiocatore();
    else player_.statoMotore = 1.0f - GIOCATORE_PERDE * (f32)dannoStato_ * std::min(1.0f, dannoS_ / RIPRESA_S);
}

bool Game::fumaGiocatore() const { return dannoStato_ >= STATO_FUMO && dannoS_ > dannoGiocatoreS_ - FUMO_S; }

void Game::danneggiaRivale(Rivale& r) {
    // r.urti conta gia' questa botta.
    const f32 resta = RIVALE_RESTA[std::clamp(r.urti, 1, STATI) - 1];
    r.passoMax *= resta / r.dannoFattore;
    r.dannoFattore = resta;
    r.dannoS = dannoRivaliS_;
}

void Game::aggiornaDannoRivale(Rivale& r, f32 dt) const {
    if (r.dannoS <= 0.0f) return;
    r.dannoS -= dt;
    if (r.dannoS > 0.0f) return;
    r.dannoS = 0.0f;
    r.passoMax /= r.dannoFattore; // ripreso: torna veloce
    r.dannoFattore = 1.0f;
}

} // namespace sgl
