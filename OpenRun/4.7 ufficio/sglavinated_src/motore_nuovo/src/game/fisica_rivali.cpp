// SPDX-License-Identifier: MIT
// fisica_rivali (Andrea 01/01/2027: "alle volte superano con una velocita'
// incredibile, quindi vorrei capire se anche gli altri giocatori avessero delle
// meccaniche di velocita' e di reattivita' un po' realistiche").
//  - motore e freni sono quelli del giocatore (Player::spintaA, Player::FRENO):
//    prima la velocita' seguiva un esponenziale e con qualcuno davanti
//    crollava in un fotogramma;
//  - chi ha davanti un'auto piu' lenta frena per tempo, e sterza al massimo
//    come il giocatore;
//  - chi raggiunge il giocatore rallentato (botta, erba, incidente) alza il
//    piede e lo passa con uno scarto che si vede, poi riaccelera. Misurato:
//    dopo un incidente passavano in 0,3 s, al 98% della punta. Non aspettano
//    mai nessuno: sotto SORPASSO_MIN non scendono.
//  - il passo non dipende piu' da dove sta il giocatore (prima chi era avanti
//    rallentava fino al 15% e chi era dietro spingeva altrettanto), e chi e'
//    ancora in gara quando lui arriva la finisce davvero, nel calcolo della
//    classifica: prima il suo tempo era una stima dalla media;
//  - al bivio chi e' davanti va per la sua strada; fra chi sta dietro solo i
//    grintosi possono cambiare idea e seguire il giocatore.
// I caratteri restano: danno a ognuno la sua punta, il suo spunto e i suoi errori.
// Le botte restano immediate: qui non si tocca chi e' stato appena colpito.
// Chiave "fisica_rivali" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 SCALA = 72.0f, SPINTA_V = 0.65f; // = ROAD_SCROLL_SCALE, ROAD_SCROLL_SPEED_BOOST (game.cpp)
constexpr f32 FRENA_COMODO = 0.7f;     // parte del freno usata quando si frena per tempo
constexpr f32 SORPASSO_SCARTO = 0.16f; // quanto piu' veloce del giocatore lo si passa (sulla punta)
constexpr f32 SORPASSO_MIN = 0.40f;    // ma mai piu' piano di cosi': nessuno aspetta il giocatore
constexpr f32 SORPASSO_DA_Z = -1500.0f; // da qui e' accanto: lo scarto vale gia'
constexpr f32 SORPASSO_A_Z = 6000.0f;  // e qui, ben visibile davanti, torna a spingere
constexpr f32 DALLO_START_S = 15.0f;   // = SPUNTO_FINO_S: la partenza ha gia' le sue regole
constexpr f32 STERZO_PIENO_V = 0.25f;  // come Player: sotto, si sterza meno

constexpr f32 AUTO_LARGA = 365.0f;      // = CARROZZERIA_X (urti_tra_rivali.cpp)
constexpr f32 FILA_Z = 750.0f;          // distanza di chi sta in fila
constexpr f32 BORDO_X = 650.0f;         // = RIVALE_X_MAX
constexpr f32 VEDE_Z = 14000.0f;        // circa mezzo secondo alla punta, tutto lo spazio per frenare
constexpr f32 LENTO = 0.75f;            // sotto questa parte del mio passo lo si sorpassa, non ci si accoda
constexpr f32 CURVA_SPINTA = 1400.0f;    // spinta in curva a tutta (curve_impegnative.h): oltre lo sterzo pieno si va larghi
constexpr f32 GARA_MAX_S = 180.0f;       // limite di sicurezza della corsa finita nel calcolo
constexpr f32 STRADA_VUOTA = 0.97f;      // = RIVALE_TRAFFICO_LONTANO: il traffico che non incontra
constexpr f32 RITMO = 0.035f;            // = RIVALE_RITMO
constexpr f32 CURVA_LENTA = 0.3f, CURVA_LENTA_MAX = 0.25f; // = RIVALE_CURVA_SCALE, RIVALE_CURVA_SLOW_MAX

f32 spuntoCarattere(i32 carattere) { // parte della spinta del giocatore: mai di piu'
    switch (carattere) {
        case 1: case 3: return 1.0f;  // aggressivo, vendicativo
        case 2: return 0.88f;         // prudente
        default: return 0.94f;
    }
}

} // namespace

f32 Game::velocitaDaPasso(f32 passo) const {
    // Inverso di passo = v * SCALA * (1 + SPINTA_V * v / punta): dalla strada
    // percorsa alla velocita' del contachilometri (0..1).
    const f32 q = std::max(0.0f, passo) / (player_.maxSpeed() * SCALA);
    return (std::sqrt(1.0f + 4.0f * SPINTA_V * q) - 1.0f) / (2.0f * SPINTA_V);
}

f32 Game::frenataRivale(f32 passo) const {
    // Quanto passo si perde in un secondo col freno del giocatore a fondo.
    return SCALA * (1.0f + 2.0f * SPINTA_V * velocitaDaPasso(passo)) * Player::FRENO;
}

void Game::spingiRivale(Rivale& r, f32 vuole, f32 dt) const {
    if (vuole <= r.passo) {
        r.passo = std::max(vuole, r.passo - frenataRivale(r.passo) * dt);
        return;
    }
    const f32 v = velocitaDaPasso(r.passo);
    const f32 spinta = SCALA * (1.0f + 2.0f * SPINTA_V * v) * Player::spintaA(v * player_.maxSpeed()) * spuntoCarattere(r.carattere);
    r.passo = std::min(vuole, r.passo + spinta * dt);
}

f32 Game::passoPerFermarsi(f32 passoDavanti, f32 spazio) const {
    // Il passo piu' alto da cui si arriva a quello di chi e' davanti nello spazio che resta.
    return passoDavanti + std::sqrt(2.0f * FRENA_COMODO * frenataRivale(passoDavanti) * std::max(0.0f, spazio));
}

void Game::sorpassaPiano(Rivale& r, f32 davanti, f32 dt) const {
    // davanti = quanto e' oltre il giocatore (negativo = lo sta raggiungendo).
    if (dt <= 0.0f || davanti >= SORPASSO_A_Z || arrivo_ || tempoTotaleS() < DALLO_START_S) return;
    const f32 punta = player_.maxSpeed() * SCALA * (1.0f + SPINTA_V);
    const f32 passa = std::max(SORPASSO_MIN * punta, passoGiocatore_ / dt + SORPASSO_SCARTO * punta);
    r.passo = std::min(r.passo, passoPerFermarsi(passa, SORPASSO_DA_Z - davanti));
}

f32 Game::sterzataRivale(const Rivale& r) const {
    return Player::STERZO_MAX * std::min(1.0f, velocitaDaPasso(r.passo) / STERZO_PIENO_V);
}

bool Game::scegliCorsia(i32 i, f32 larga, f32 dxGiocatore, f32 velocitaGiocatore) {
    // Chi e' molto piu' lento davanti (giocatore nei guai, rivale fermo, traffico)
    // si vede da lontano: si sceglie una corsia libera da tutti e ci si va
    // sterzando. Se non si fa in tempo si frena. true = si sta scansando qualcuno.
    Rivale& r = rivali_[(size_t)i];
    if (r.incidenteS > 0.0f || r.koS > 0.0f || r.bottaVistaS > 0.0f) return false;
    struct Ostacolo { f32 x, dz, passo; };
    std::array<Ostacolo, RIVALI + TRAFFICO + 1> lenti;
    size_t n = 0;
    const f32 f = std::max(0.5f, larga), mio = r.passo;
    const auto aggiungi = [&](f32 x, f32 dz, f32 passo) {
        if (dz > 0.0f && dz < VEDE_Z && passo < LENTO * mio) lenti[n++] = {x, dz, passo};
    };
    aggiungi(r.x - dxGiocatore / f, player_.z + URTO_Z_MIN - r.progressoTappa, velocitaGiocatore);
    for (i32 j = 0; j < RIVALI; ++j) {
        const Rivale& q = rivali_[(size_t)j];
        if (j != i && stessaStrada(r, q)) aggiungi(q.x, davantiDi(i, j, false), q.passo);
    }
    for (const Veicolo& v : traffico_)
        if (v.attivo) aggiungi(v.x / f, v.z - r.progressoTappa, v.passo);
    const f32 auto_ = AUTO_LARGA / f;
    const auto copre = [&](f32 x, const Ostacolo& o) { return std::max(0.0f, 1.0f - std::abs(x - o.x) / auto_); };
    bool davanti = false;
    for (size_t k = 0; k < n; ++k) davanti = davanti || copre(r.x, lenti[k]) > 0.0f || copre(r.xObiettivo, lenti[k]) > 0.0f;
    if (!davanti) return false;
    f32 meglio = 1e9f, scelta = r.xObiettivo;
    for (i32 c = -5; c <= 5; ++c) {
        const f32 x = (f32)c * BORDO_X / 5.0f;
        f32 costo = std::abs(x - r.x) + 0.3f * std::abs(x - r.xObiettivo); // vicina, e senza cambiare idea a ogni fotogramma
        for (size_t k = 0; k < n; ++k) {
            const f32 sopra = copre(x, lenti[k]);
            if (sopra > 0.0f) costo += 1000.0f + 3000.0f * sopra;
            else if ((lenti[k].x - r.x) * (lenti[k].x - x) < 0.0f) costo += 600.0f; // ci si passerebbe davanti
        }
        if (costo < meglio) { meglio = costo; scelta = x; }
    }
    r.xObiettivo = scelta;
    for (size_t k = 0; k < n; ++k) {
        const f32 manca = auto_ * copre(r.x, lenti[k]);
        if (manca <= 0.0f) continue;
        const f32 spazio = lenti[k].dz - FILA_Z, arrivaS = std::max(0.0f, spazio) / std::max(1.0f, mio - lenti[k].passo);
        if (manca > arrivaS * sterzataRivale(r) * 0.8f) r.passo = std::min(r.passo, passoPerFermarsi(lenti[k].passo, spazio));
    }
    return true;
}

f32 Game::passoInCurva(f32 curva) const {
    // Il pareggio del giocatore: a che velocita' lo sterzo pieno tiene la curva.
    const f32 v = std::min(1.0f, std::sqrt(Player::STERZO_MAX / std::max(1.0f, CURVA_SPINTA * curva + 0.05f * Player::STERZO_MAX)));
    return player_.maxSpeed() * SCALA * v * (1.0f + SPINTA_V * v);
}

void Game::inseguiAlBivio() {
    // Il giocatore ha appena scelto il ramo. Chi e' davanti, o gia' nel bivio, tiene
    // la strada decisa alla partenza; chi sta dietro e ha un conto da regolare lo segue.
    if (!biviRealistici_ || corsaSingola_) return;
    const i32 qui = indiceTappa(tappaId_);
    for (i32 i = 0; i < RIVALI; ++i) {
        Rivale& r = rivali_[(size_t)i];
        const i32 k = r.passoPercorso;
        if (r.tempoArrivoS >= 0.0f || k + 1 >= r.nPercorso || r.percorso[k] != qui || r.ramiPercorso[k] == latoBivio_) continue;
        if (r.progressoTappa >= road_.bivioInizioZ() || r.progressoTappa >= player_.z) continue;
        const bool segue = r.carattere == RIV_CAR_AGGRESSIVO || (r.carattere == RIV_CAR_VENDICATIVO && r.urti > 0);
        if (!segue) continue;
        r.ramiPercorso[k] = r.ramo = latoBivio_;
        for (i32 p = k; p + 1 < r.nPercorso; ++p) { // il resto del percorso parte dalla tappa nuova
            const Tappa& t = tappe_[(size_t)r.percorso[p]];
            const i32 dopo = indiceTappa(r.ramiPercorso[p] < 0 ? t.sinistra : t.destra);
            if (dopo < 0) { r.nPercorso = p + 1; break; }
            r.percorso[p + 1] = dopo;
        }
    }
}

f32 Game::corriFinoAlTraguardo(i32 i) const {
    // La gara che resta a chi e' ancora in strada, corsa fotogramma per
    // fotogramma: le sue curve, il suo motore, danni e incidente in corso.
    Rivale r = rivali_[(size_t)i];
    const f32 dt = 1.0f / (f32)frequenzaHz_;
    const f32 tetto = player_.maxSpeed() * SCALA * (1.0f + SPINTA_V) * 0.98f; // = RIVALE_TETTO_VERO
    f32 t = tempoTotaleS();
    for (const f32 fine = t + GARA_MAX_S; t < fine; t += dt) {
        const i32 tappa = r.percorso[std::clamp(r.passoPercorso, 0, RIVALE_MAX_TAPPE - 1)];
        if (tappa < 0 || tappa >= (i32)lunghezzeTappe_.size()) break;
        const f32 curva = std::abs(curvaTappa(tappa, r.progressoTappa));
        aggiornaDannoRivale(r, dt);
        r.ritmoFase += r.ritmoVel * dt;
        r.incidenteS = std::max(0.0f, r.incidenteS - dt);
        r.sbandataS = std::max(0.0f, r.sbandataS - dt);
        const f32 lenta = 1.0f - std::clamp(curva * CURVA_LENTA * r.bravura, 0.0f, CURVA_LENTA_MAX);
        const f32 vuole = r.incidenteS > 0.0f ? 0.0f : std::min({r.passoMax * (1.0f + RITMO * std::sin(r.ritmoFase)) * lenta * STRADA_VUOTA, tetto, passoInCurva(curva)});
        spingiRivale(r, vuole, dt);
        r.progressoTappa += r.passo * dt;
        if (r.progressoTappa < lunghezzeTappe_[(size_t)tappa]) continue;
        if (r.passoPercorso + 1 >= r.nPercorso) return t + dt;
        r.progressoTappa -= lunghezzeTappe_[(size_t)tappa];
        ++r.passoPercorso;
    }
    return t;
}

void Game::limitaFrenataRivale(Rivale& r, f32 passoPrima, f32 dt) const {
    // Chi e' stato colpito o e' nell'incidente perde velocita' subito, come sempre.
    if (r.incidenteS > 0.0f || r.koS > 0.0f || r.sbandataS > 0.0f || r.bottaVistaS > 0.0f) return;
    r.passo = std::max(r.passo, passoPrima - frenataRivale(passoPrima) * dt);
}

} // namespace sgl
