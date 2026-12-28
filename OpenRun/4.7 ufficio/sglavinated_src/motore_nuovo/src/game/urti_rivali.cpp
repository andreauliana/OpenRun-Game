// SPDX-License-Identifier: MIT
// urti_rivali (Andrea 28/12: "gli urti con altri giocatori non so se sono
// fatti molto bene, sarebbe da verificare meglio le casistiche"). Provate una
// per una, con la chiave spenta succedeva questo:
//  - dopo ogni botta di fianco il rivale crollava al 9% della punta in mezzo
//    secondo (il -12% della sbandata si applicava a ogni frame, non una volta)
//    e spariva alle spalle: qui perde poco e si riprende in ~5 s;
//  - saltava di lato di 160-256 unita' in un solo frame: qui scivola;
//  - la prima sportellata forte lo mandava quasi sempre fuori: qui dal centro
//    sbanda, fuori ci va se era gia' verso il bordo o gia' ammaccato;
//  - tamponarlo non lo spingeva: qui prende parte della velocita', e se il
//    colpo e' molto forte salta e gira;
//  - incidente e KO lo fermavano di colpo: usciva dallo schermo in 3 frame e
//    salto e fumo non si vedevano; qui vola e fuma accanto al giocatore;
//  - si sbatteva contro un'auto che stava volando sopra la strada;
//  - dopo il primo KO ogni botta era di nuovo KO: qui ne servono altre due;
//  - chi veniva speronato perdeva quanto chi sperona.
// Chiave "urti_rivali" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 BORDO_X = 650.0f;            // = RIVALE_X_MAX (game.cpp)
constexpr f32 INCIDENTE_S = 2.6f;          // = RIVALE_INCIDENTE_S (game.cpp)
constexpr f32 INCIDENTE_GIRO_S = 0.8f;     // = RIVALE_INCIDENTE_GIRO_S (game.cpp)
constexpr f32 SCIVOLA_PER_S = 11.0f;       // la spinta laterale si esaurisce in ~0,25 s
constexpr f32 FIANCO_PERDE = 0.10f;        // subito, per forza del colpo (1..1.6)
constexpr f32 FIANCO_SBANDATA_S = 5.0f;    // ripresa graduale
constexpr f32 SBANDATA_TETTO = 0.18f;      // punta in meno appena colpito, 0 a ripresa finita
constexpr f32 FUORI_V = 0.55f;             // come rivale_fuori
constexpr f32 FUORI_X = 300.0f;            // era gia' da questa parte prima della botta
constexpr f32 SPERONATO_RESTA = 0.93f;     // velocita' del giocatore quando il colpo lo da' il rivale
constexpr f32 SPERONA_V_LAT = 150.0f;      // sotto, il giocatore non stava andando addosso
constexpr f32 TAMPONA_PASSA = 0.35f;       // parte della differenza di velocita' data al rivale
constexpr f32 TAMPONA_VOLA = 0.40f;        // differenza (sulla punta) da cui il rivale salta
constexpr f32 TAMPONA_SBANDATA_S = 2.0f;
constexpr f32 TAMPONA_DOPO = 0.95f;        // = URTO_RIVALE_DOPO (game.cpp)
constexpr f32 SPINTA_X = 120.0f, OBIETTIVO_X = 190.0f; // scivolata, e dove poi si assesta
constexpr f32 KO_CALA_S = 1.6f;            // nel KO la velocita' cala in tanto, non di colpo
constexpr f32 INCIDENTE_FRENA_S = 0.7f;    // atterrato, si ferma in tanto
constexpr i32 KO_URTI = 4;                 // = RIVALE_KO_URTI (game.cpp)
constexpr f32 KO_S = 4.0f;                 // = RIVALE_KO_S (game.cpp)
constexpr f32 DANNO = 0.03f;               // = RIVALE_DANNO (game.cpp)
constexpr f32 ONDEGGIA_S = 1.3f, ONDEGGIA_X = 45.0f;

} // namespace

bool Game::rivaleInVolo(i32 fonte) const {
    if (!urtiRivali_ || fonte < 0 || fonte >= RIVALI) return false;
    return rivali_[(size_t)fonte].incidenteS > INCIDENTE_S - INCIDENTE_GIRO_S;
}

void Game::urtoRivale(i32 fonte, f32 lato, bool tamponamento, f32 scala) {
    // lato = spinta del giocatore (-1/+1); il rivale va dall'altra parte.
    Rivale& r = rivali_[(size_t)fonte];
    const f32 punta = player_.maxSpeed();
    const bool giaFuori = r.koS > 0.0f || r.incidenteS > 0.0f; // relitto: niente altri danni
    const bool sperona = tamponamento || player_.vLat * -lato > SPERONA_V_LAT;
    const f32 forza = tamponamento ? 0.6f : 1.0f + 0.6f * std::min(1.0f, std::abs(player_.vLat) / 1000.0f);
    const bool eraVersoIlBordo = r.x * -lato >= FUORI_X;
    bool vola = false;

    if (tamponamento) {
        const f32 mio = player_.speed * scala;
        const f32 differenza = std::max(0.0f, mio - r.passo);
        vola = differenza >= TAMPONA_VOLA * punta * scala;
        if (!giaFuori) r.passo = std::max(r.passo, std::min(r.passoMax, r.passo + TAMPONA_PASSA * differenza));
        player_.speed = std::min(player_.speed, r.passo / scala * TAMPONA_DOPO);
    } else {
        // Fuori: speronato quando era gia' verso il bordo o gia' ammaccato,
        // oppure stretto contro il bordo (li' basta l'appoggio).
        const bool alBordo = r.x * -lato >= BORDO_X - 50.0f;
        vola = rivaleFuori_ && player_.speed >= FUORI_V * punta &&
               (alBordo || (sperona && (eraVersoIlBordo || r.urti >= 1)));
        if (!giaFuori) r.passo *= 1.0f - FIANCO_PERDE * (sperona ? forza : 0.5f);
        player_.speed *= sperona ? bumpRallentaFattore_ : SPERONATO_RESTA;
    }
    player_.speed = std::max(player_.speed, 0.1f * punta); // mai fermi del tutto

    r.spintaX = -lato * SPINTA_X * forza;
    r.xObiettivo = std::clamp(r.x - lato * OBIETTIVO_X * forza, -BORDO_X, BORDO_X);
    r.dallaBottaS = 0.0f;
    r.latoBotta = tamponamento ? 0 : (i32)lato;
    r.segnalinoS = std::max(r.segnalinoS, 2.5f); // = SEGNALINO_DURATA_S
    if (effettiRivali_) segnaScintilleRivale(fonte, r.latoBotta);
    if (giaFuori) return;

    r.sbandataS = std::max(r.sbandataS, tamponamento ? TAMPONA_SBANDATA_S : FIANCO_SBANDATA_S);
    if (!tamponamento && r.carattere == RIV_CAR_VENDICATIVO) r.vendettaS = 8.0f;
    ++r.urti;
    if (r.urti >= KO_URTI) {
        r.koS = KO_S;
        r.xObiettivo = r.x < 0.0f ? -BORDO_X : BORDO_X; // si fa da parte
    } else {
        r.passoMax *= 1.0f - DANNO;
        if (vola) {
            incidenteRivale(r);
            r.incidenteDaBotta = true;
            ++rivaliFuori_;
        }
    }
}

void Game::aggiornaBottaRivale(Rivale& r, f32 dt) {
    // Una volta per frame, prima del passo del rivale.
    if (r.dallaBottaS < 0.0f) return;
    r.dallaBottaS += dt;
    if (r.spintaX != 0.0f) {
        const f32 passo = r.spintaX * std::min(1.0f, SCIVOLA_PER_S * dt);
        r.x = std::clamp(r.x + passo, -BORDO_X, BORDO_X);
        r.spintaX = std::abs(r.spintaX) < 2.0f ? 0.0f : r.spintaX - passo;
    }
}

f32 Game::tettoKoIncidente(const Rivale& r) const {
    // Punta (frazione) concessa a chi e' fuori combattimento per una botta
    // del giocatore; < 0 = regola di sempre (incidenti agli incroci, in curva).
    if (r.incidenteS > 0.0f) {
        if (!r.incidenteDaBotta) return -1.0f;
        const f32 t = INCIDENTE_S - r.incidenteS;
        if (t < INCIDENTE_GIRO_S) return 0.92f - 0.14f * t / INCIDENTE_GIRO_S;
        return 0.78f * std::max(0.0f, 1.0f - (t - INCIDENTE_GIRO_S) / INCIDENTE_FRENA_S);
    }
    const f32 t = KO_S - r.koS;
    if (r.koS > 0.0f && t < KO_CALA_S) return 0.88f - 0.48f * t / KO_CALA_S;
    return -1.0f;
}

f32 Game::tettoSbandata(const Rivale& r) const {
    return 1.0f - SBANDATA_TETTO * std::min(1.0f, r.sbandataS / FIANCO_SBANDATA_S);
}

f32 Game::ondeggiaRivale(const Rivale& r) const {
    // Coda che scodinzola appena colpito, poi torna dritto.
    if (!urtiRivali_ || r.dallaBottaS < 0.0f || r.dallaBottaS >= ONDEGGIA_S || r.incidenteS > 0.0f) return 0.0f;
    return ONDEGGIA_X * (1.0f - r.dallaBottaS / ONDEGGIA_S) * std::sin(r.dallaBottaS * 15.0f);
}

} // namespace sgl
