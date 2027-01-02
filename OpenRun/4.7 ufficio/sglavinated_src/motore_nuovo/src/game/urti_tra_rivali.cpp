// SPDX-License-Identifier: MIT
// urti_tra_rivali (Andrea 29/12: "verifica con attenzione la parte degli
// scontri per avversari"). Con la chiave spenta due rivali che si toccavano
// non facevano niente, e chi stava dietro veniva riportato indietro di colpo.
//  - di fianco: nessuno entra nell'altro; chi ci va contro da' una botta,
//    scintille dal lato giusto e i due si aprono;
//  - in fila: chi si trova troppo vicino alza il piede, non torna indietro;
//  - al bivio, su strade diverse, non si ostacolano piu';
//  - come vuole Andrea (29/12): niente KO, nessuno si ferma, e i tre stati di
//    danno restano solo per le botte del giocatore (r.urti non si tocca);
//  - botte leggere (Andrea 29/12: "non enfatizzare troppo"): solo scintille,
//    il fumo e' di chi e' stato colpito dal giocatore.
// Chiave "urti_tra_rivali" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 BORDO_X = 650.0f;        // = RIVALE_X_MAX (game.cpp)
constexpr f32 FILA_Z = 750.0f;         // = meta' RIVALE_DISTANZA_MIN: distanza di chi sta in fila
constexpr f32 FILA_X = 250.0f;         // = RIVALE_LATERALE_MIN
constexpr f32 FILA_CEDE = 2.0f;        // troppo vicino: tanto piu' piano quanto manca (al secondo)
constexpr f32 FIANCO_Z = 500.0f;       // entro questa distanza le due auto sono di fianco
constexpr f32 FIANCO_X = 245.0f;       // carrozzerie a contatto (unita' di strada)
constexpr f32 CARROZZERIA_X = 365.0f;  // fisica_rivali: larghezza disegnata (44 px x 8,5); a 245 si vedevano una dentro l'altra per un terzo
constexpr f32 STACCA_PER_S = 600.0f;   // se sono gia' sovrapposte si aprono piano
constexpr f32 SPINTA_X = 40.0f;        // un terzo della spinta data dal giocatore
constexpr f32 OBIETTIVO_X = 100.0f;    // dove si assesta dopo la botta
constexpr f32 PERDE = 0.98f;           // velocita' che resta a chi ha urtato
constexpr f32 TOCCO_Z = 600.0f;        // muso contro coda (in un frame chi frena ne perde fino a 300)
constexpr f32 PAUSA_S = 20.0f;         // tempo minimo fra due botte
constexpr f32 DUELLO_Z = 350.0f;       // fianco a fianco davvero, ben dentro FIANCO_Z
constexpr f32 DUELLO_X = 700.0f;
constexpr f32 VIA_S = 10.0f;           // il gruppo della partenza non si prende a botte
constexpr f32 PASSO_MIN = 0.5f;        // piu' piano di cosi' e' solo un appoggio
constexpr f32 GIOCATORE_Z = 3000.0f;   // davanti al giocatore: niente spinte verso di lui
constexpr f32 GIOCATORE_X = 420.0f;

} // namespace

bool Game::stessaStrada(const Rivale& r, const Rivale& q) const {
    return q.tempoArrivoS < 0.0f && r.passoPercorso < r.nPercorso && q.passoPercorso < q.nPercorso &&
           r.percorso[r.passoPercorso] == q.percorso[q.passoPercorso];
}

f32 Game::scartoX(const Rivale& r, const Rivale& q) const {
    // Di quanto q e' a destra di r, in unita' di mondo come si disegnano: al
    // bivio conta anche il ramo, finche' le due strade non si staccano.
    const Road::Carreggiate c = road_.carreggiate(r.progressoTappa, latoBivio_);
    const auto centro = [&](i32 ramo) { return c.centro[latoBivio_ == 0 ? (ramo < 0 ? 0 : 1) : (ramo == latoBivio_ ? 0 : 1)]; };
    return (q.x - r.x) * c.fattore + (c.doppia && r.ramo != q.ramo ? centro(q.ramo) - centro(r.ramo) : 0.0f);
}

f32 Game::davantiDi(i32 i, i32 j, bool mosso) const {
    // Quanto j sta davanti a i nello stesso istante. aggiornaRivali() muove i
    // rivali uno alla volta e in un frame si fanno ~400 unita': senza questo
    // conto una coppia risulta vicina o lontana secondo chi viene prima.
    const Rivale& r = rivali_[(size_t)i];
    const Rivale& q = rivali_[(size_t)j];
    const f32 passo = q.passo / (f32)frequenzaHz_;
    const f32 corretto = j < i ? (mosso ? 0.0f : -passo) : (mosso ? passo : 0.0f);
    return q.progressoTappa + corretto - r.progressoTappa;
}

bool Game::vuoleToccare(const Rivale& r, const Rivale& q) const {
    // Solo l'aggressivo e il vendicativo cercano il contatto; gli altri tengono le distanze.
    return (r.carattere == RIV_CAR_AGGRESSIVO || r.carattere == RIV_CAR_VENDICATIVO) && r.bottaS <= 0.0f && q.bottaS <= 0.0f && r.erroreS <= 0.0f &&
           r.incidenteS <= 0.0f && q.incidenteS <= 0.0f && !moltoDanneggiato(r) && tempoTotaleS() >= VIA_S &&
           r.passo >= PASSO_MIN * r.passoMax && q.passo >= PASSO_MIN * q.passoMax &&
           !(road_.bivioAttivo() && r.progressoTappa >= road_.bivioInizioZ());
}

void Game::tieniFila(i32 i) {
    Rivale& r = rivali_[(size_t)i];
    const f32 filaX = fisicaRivali_ && tempoTotaleS() >= VIA_S ? CARROZZERIA_X : FILA_X;
    for (i32 j = 0; j < RIVALI; ++j) {
        const Rivale& q = rivali_[(size_t)j];
        if (j == i || !stessaStrada(r, q) || std::abs(scartoX(r, q)) >= filaX) continue;
        const f32 dz = davantiDi(i, j, false);
        if (dz <= 0.0f || dz >= FILA_Z) continue;
        if (vuoleToccare(r, q)) {
            if (dz > TOCCO_Z) continue; // si avvicina fino alla coda
            if (r.passo > q.passo) bottaTraRivali(i, j, true);
        }
        r.passo = std::min(r.passo, std::max(0.0f, q.passo - FILA_CEDE * (FILA_Z - dz)));
    }
}

void Game::spostaRivale(i32 i, f32 xNuovo, f32 dt, bool mosso) {
    // Porta il rivale verso xNuovo fermandosi contro chi ha di fianco.
    // mosso = in questo frame ha gia' fatto la sua strada.
    Rivale& r = rivali_[(size_t)i];
    const f32 xPrima = r.x;
    const f32 fattore = std::max(0.3f, road_.carreggiate(r.progressoTappa, latoBivio_).fattore);
    const f32 fianco = fisicaRivali_ && tempoTotaleS() >= VIA_S ? CARROZZERIA_X : FIANCO_X; // in griglia sono piu' stretti
    i32 toccato = -1;
    for (i32 j = 0; j < RIVALI; ++j) {
        const Rivale& q = rivali_[(size_t)j];
        if (j == i || !stessaStrada(r, q) || std::abs(davantiDi(i, j, mosso)) >= FIANCO_Z) continue;
        const f32 scarto = scartoX(r, q) / fattore, qx = r.x + scarto; // q nelle misure di r.x
        const f32 larga = fianco / fattore;
        const f32 lato = scarto != 0.0f ? (scarto < 0.0f ? 1.0f : -1.0f) : (i > j ? 1.0f : -1.0f);
        if (std::abs(scarto) < larga) { // gia' sovrapposte: si aprono
            const f32 fuori = r.x + lato * STACCA_PER_S * dt;
            xNuovo = lato > 0.0f ? std::max(xNuovo, fuori) : std::min(xNuovo, fuori);
        } else if ((xNuovo - qx) * lato < larga) {
            xNuovo = qx + lato * larga;
            toccato = j;
        }
    }
    r.x = std::clamp(xNuovo, -BORDO_X, BORDO_X);
    if (rivaliAttenti_) {
        const f32 dx = r.x - xPrima;
        if (std::abs(dx) > 60.0f) r.x = xPrima + (dx > 0.0f ? 60.0f : -60.0f);
    }
    if (toccato >= 0) bottaTraRivali(i, toccato, false);
}

void Game::cercaContatto(i32 i) {
    // Duello: chi e' fianco a fianco con un altro rivale lo va a stringere
    // (solo i due grintosi). Senza, i rivali si evitavano sempre e una botta fra
    // loro non si vedeva mai: 2 in 40 gare, nessuna davanti al giocatore.
    Rivale& r = rivali_[(size_t)i];
    for (i32 j = 0; j < RIVALI; ++j) {
        const Rivale& q = rivali_[(size_t)j];
        if (j == i || !stessaStrada(r, q) || !vuoleToccare(r, q)) continue;
        if (std::abs(davantiDi(i, j, false)) < DUELLO_Z && std::abs(q.x - r.x) < DUELLO_X) {
            r.xObiettivo = q.x;
            return;
        }
    }
}

void Game::bottaTraRivali(i32 chi, i32 altro, bool dietro) {
    Rivale& r = rivali_[(size_t)chi];
    Rivale& q = rivali_[(size_t)altro];
    if (r.bottaS > 0.0f || q.bottaS > 0.0f || tempoTotaleS() < VIA_S) return;
    if (r.incidenteS > 0.0f || q.incidenteS > 0.0f || r.passo < PASSO_MIN * r.passoMax || q.passo < PASSO_MIN * q.passoMax) return;
    if (road_.bivioAttivo() && r.progressoTappa >= road_.bivioInizioZ()) return;
    if (dietro) { // tamponata leggera: poi chi e' dietro esce a sorpassare (aggiornaRivali)
        q.passo = std::min(q.passoMax, q.passo * (2.0f - PERDE));
        r.passo *= PERDE;
        r.bottaS = q.bottaS = PAUSA_S;
        segnaScintilleRivale(altro, 0);
        return;
    }
    const f32 verso = q.x > r.x ? 1.0f : -1.0f; // da che parte va chi viene urtato
    // Proprio davanti al giocatore nessuno gli viene spinto addosso.
    const f32 xGiocatore = player_.x - player_.centroCorsia;
    const auto addosso = [&](const Rivale& a, f32 spinta) {
        const f32 dz = a.progressoTappa - player_.z, dx = xGiocatore - a.x;
        return dz > 0.0f && dz < GIOCATORE_Z && dx * spinta > 0.0f && std::abs(dx) < GIOCATORE_X;
    };
    if (addosso(q, verso) || addosso(r, -verso)) return;
    q.spintaX = verso * SPINTA_X;
    r.spintaX = -verso * SPINTA_X;
    q.xObiettivo = std::clamp(q.x + verso * OBIETTIVO_X, -BORDO_X, BORDO_X);
    r.xObiettivo = std::clamp(r.x - verso * OBIETTIVO_X, -BORDO_X, BORDO_X);
    r.passo *= PERDE;
    r.bottaS = q.bottaS = PAUSA_S;
    if (effettiRivali_) {
        // lato = da dove parte la scintilla sull'auto (come urtoRivale).
        segnaScintilleRivale(altro, (i32)-verso);
        segnaScintilleRivale(chi, (i32)verso);
    }
}

} // namespace sgl
