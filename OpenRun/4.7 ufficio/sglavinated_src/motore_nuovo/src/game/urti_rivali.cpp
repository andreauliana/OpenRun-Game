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
//  - quattro stati di danno e un KO che fermava il rivale erano troppo
//    (Andrea 29/12): qui tre stati, al terzo corre piano ma arriva;
//  - chi veniva speronato perdeva quanto chi sperona.
// Chiave "urti_rivali" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <array>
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
constexpr f32 VOLA_SPINTA = 2.5f;          // auto_pesanti: chi va fuori sbatte tutto di lato, non in alto
constexpr f32 INCIDENTE_FRENA_S = 0.7f;    // atterrato, si ferma in tanto
constexpr i32 MOLTO_DANNEGGIATO = 3;       // tre stati (Andrea 29/12): leggero, danneggiato, molto danneggiato
constexpr f32 MOLTO_DANNEGGIATO_PUNTA = 0.82f; // non si ferma: corre piu' piano fino all'arrivo
constexpr f32 BOTTA_LONTANO = 1e6f;        // botta_piena: rivale non accanto nel fotogramma prima
constexpr f32 BOTTA_STERZO = 0.5f;         // sterzo deciso verso l'altra auto (0..1)
constexpr f32 BOTTA_MARGINE = 10.0f;       // chi sta appoggiato e' esattamente alla larghezza d'urto
constexpr f32 BOTTA_SALTO_MAX = 600.0f;    // oltre, non e' un incrocio: e' un altro punto della strada
constexpr f32 BOTTA_Z_OLTRE = 250.0f;      // = SPORTELLATA_Z_DIETRO / _DAVANTI (game.cpp)
constexpr f32 BOTTA_VISTA_S = 1.4f;        // quanto dura la reazione di chi e' stato colpito
constexpr f32 BOTTA_CEDE_SUBITO = 0.01f;   // quanto e' piu' lento del giocatore appena colpito
constexpr f32 BOTTA_CEDE = 0.05f;          // e quanto in piu' alla fine
constexpr f32 BOTTA_CEDE_FUORI = 0.10f;    // se il colpo l'ha mandato fuori strada
constexpr f32 BOTTA_VISTA_Z_MAX = 4000.0f; // piu' lontano non lo si richiama
constexpr f32 DANNO = 0.03f;               // = RIVALE_DANNO (game.cpp)

} // namespace

bool Game::rivaleInVolo(i32 fonte) const {
    if (!urtiRivali_ || fonte < 0 || fonte >= RIVALI) return false;
    return rivali_[(size_t)fonte].incidenteS > INCIDENTE_S - INCIDENTE_GIRO_S;
}

void Game::urtoRivale(i32 fonte, f32 lato, bool tamponamento, f32 scala) {
    // lato = spinta del giocatore (-1/+1); il rivale va dall'altra parte.
    Rivale& r = rivali_[(size_t)fonte];
    const f32 punta = player_.maxSpeed();
    const bool giaFuori = r.incidenteS > 0.0f; // relitto: niente altri danni
    const bool sperona = tamponamento || player_.vLat * -lato > SPERONA_V_LAT;
    const f32 forza = tamponamento ? 0.6f : 1.0f + 0.6f * std::min(1.0f, std::abs(player_.vLat) / 1000.0f);
    const bool eraVersoIlBordo = r.x * -lato >= FUORI_X;
    bool vola = false;

    if (tamponamento) {
        const f32 mio = player_.speed * scala;
        const f32 differenza = std::max(0.0f, mio - r.passo);
        vola = rivaleFuori_ && differenza >= TAMPONA_VOLA * punta * scala;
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
    r.segnalinoS = std::max(r.segnalinoS, 2.5f); // = SEGNALINO_DURATA_S
    if (effettiRivali_) segnaScintilleRivale(fonte, tamponamento ? 0 : (i32)lato);
    if (giaFuori) return;
    if (sperona && !tamponamento) ++colpiDati_; // contati e basta: mai a schermo, mai nei punti (Andrea 31/12)

    if (bottaPiena_ && !tamponamento) r.bottaVistaS = BOTTA_VISTA_S;
    r.sbandataS = std::max(r.sbandataS, tamponamento ? TAMPONA_SBANDATA_S : FIANCO_SBANDATA_S);
    if (!tamponamento && r.carattere == RIV_CAR_VENDICATIVO) r.vendettaS = 8.0f;
    if (r.urti >= MOLTO_DANNEGGIATO && !dannoATempo_) return; // peggio di cosi' non va
    r.urti = std::min(r.urti + 1, MOLTO_DANNEGGIATO);
    if (dannoATempo_) danneggiaRivale(r); // rallenta, poi si riprende
    if (r.urti == MOLTO_DANNEGGIATO) {
        if (!dannoATempo_) r.passoMax *= MOLTO_DANNEGGIATO_PUNTA;
        r.xObiettivo = r.x < 0.0f ? -BORDO_X : BORDO_X; // si fa da parte
    } else {
        if (!dannoATempo_) r.passoMax *= 1.0f - DANNO;
        if (vola) {
            if (autoPesanti_) r.spintaX *= VOLA_SPINTA;
            incidenteRivale(r);
            r.incidenteDaBotta = true;
            ++rivaliFuori_;
        }
    }
}

void Game::bottaPiena(f32 dt) {
    // V53 D1, rifatta (Andrea 30/12): la sportellata di sempre chiede che lo
    // scivolamento dell'auto (vLat) vada verso l'altra; in curva la spinta lo
    // gira al contrario e il colpo non partiva. Qui conta quello che si vede:
    // le carrozzerie si toccano (o si sono incrociate in questo fotogramma) e
    // il giocatore sta sterzando verso l'altra auto. Un colpo alla volta: chi
    // passa accanto senza cercare il contatto non lo prende.
    if (!gara_) return;
    const bool ferma = playerBump_ || playerFlipping_ || arrivo_ || inPartenza() || assistenzaBivio_ > 0.0f;
    const f32 giro = (f32)road_.totalLength();
    const f32 sterzo = player_.sterzo();
    std::array<f32, RIVALI> dxOra;
    dxOra.fill(BOTTA_LONTANO);
    i32 colpito = -1;
    f32 dxColpo = 0.0f, vicino = 1e9f;
    for (size_t k = 0; k < sprites_.size() && k < spritesFonte_.size(); ++k) {
        const i32 fonte = spritesFonte_[k];
        if (fonte < 0 || fonte >= RIVALI || rivaleInVolo(fonte)) continue;
        f32 dz = std::fmod(sprites_[k].worldZ - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        if (dz <= URTO_Z_MIN - BOTTA_Z_OLTRE || dz >= URTO_Z_MAX + BOTTA_Z_OLTRE) continue;
        // Da dietro e piu' veloce: non si vede ancora, si scansa lui (19/12).
        if (dz <= URTO_Z_MIN && passoFonte(fonte) * dt > passoGiocatore_) continue;
        const f32 dx = dxUrto(sprites_[k]);
        const f32 prima = dxPrecBotta_[(size_t)fonte];
        dxOra[(size_t)fonte] = dx;
        const bool incrociati = prima < BOTTA_LONTANO && prima * dx < 0.0f && std::abs(prima - dx) < BOTTA_SALTO_MAX;
        if (std::abs(dx) >= larghezzaUrto() + BOTTA_MARGINE && !incrociati) continue;
        const f32 verso = incrociati ? prima : dx; // da che parte stava prima di passargli dentro
        if (verso * sterzo <= 0.0f || std::abs(sterzo) < BOTTA_STERZO) continue;
        if (std::abs(verso) < vicino) { vicino = std::abs(verso); dxColpo = verso; colpito = fonte; }
    }
    dxPrecBotta_ = dxOra;
    if (!ferma && colpito >= 0) urto(colpito, dxColpo, false);
}

void Game::restaInVista(Rivale& r, f32 dietroLocale, f32 dt) {
    // Andrea 30/12 ("la botta di fianco ancora non la vedo molto bene"): chi
    // prendeva il colpo usciva dallo schermo in 0,2-0,5 s. Andrea 31/12 ("lui
    // resta veloce per un secondo, e poi 'si accorge' di aver subito un colpo"):
    // tenerlo al passo del giocatore e poi lasciarlo era peggio. Ora cede dal
    // primo fotogramma, sempre di piu', e scivola indietro restando a schermo
    // circa un secondo; poi vale la sua andatura (danno compreso), o si ferma
    // se il colpo l'ha mandato fuori.
    r.bottaVistaS = std::max(0.0f, r.bottaVistaS - dt);
    if ((r.incidenteS > 0.0f && !r.incidenteDaBotta) || std::abs(dietroLocale) > BOTTA_VISTA_Z_MAX || dt <= 0.0f) return;
    const f32 mio = passoGiocatore_ / dt;
    const f32 t = 1.0f - r.bottaVistaS / BOTTA_VISTA_S; // 0 al colpo, 1 alla fine
    const f32 cede = r.incidenteS > 0.0f ? BOTTA_CEDE_FUORI : BOTTA_CEDE;
    r.passo = mio * (1.0f - BOTTA_CEDE_SUBITO - cede * t * t);
}

void Game::aggiornaBottaRivale(i32 i, f32 dt) {
    // Una volta per frame, prima del passo del rivale. L'indice arriva dal
    // chiamante (V53 D0): prima si ricavava con &r - &rivali_[0], sottrazione
    // di puntatori fuori dall'array se il riferimento non e' di rivali_.
    if (i < 0 || i >= RIVALI) return;
    Rivale& r = rivali_[(size_t)i];
    if (r.spintaX != 0.0f) {
        const f32 passo = r.spintaX * std::min(1.0f, SCIVOLA_PER_S * dt);
        if (urtiTraRivali_) spostaRivale(i, r.x + passo, dt, false); // non dentro un altro rivale
        else r.x = std::clamp(r.x + passo, -BORDO_X, BORDO_X);
        r.spintaX = std::abs(r.spintaX) < 2.0f ? 0.0f : r.spintaX - passo;
    }
}

f32 Game::tettoIncidente(const Rivale& r) const {
    // Punta (frazione) concessa a chi e' fuori combattimento per una botta
    // del giocatore; < 0 = regola di sempre (incidenti agli incroci, in curva).
    if (r.incidenteS > 0.0f) {
        if (!r.incidenteDaBotta) return -1.0f;
        const f32 t = INCIDENTE_S - r.incidenteS;
        if (t < INCIDENTE_GIRO_S) return 0.92f - 0.14f * t / INCIDENTE_GIRO_S;
        return 0.78f * std::max(0.0f, 1.0f - (t - INCIDENTE_GIRO_S) / INCIDENTE_FRENA_S);
    }
    return -1.0f;
}

f32 Game::tettoSbandata(const Rivale& r) const {
    return 1.0f - SBANDATA_TETTO * std::min(1.0f, r.sbandataS / FIANCO_SBANDATA_S);
}

} // namespace sgl
