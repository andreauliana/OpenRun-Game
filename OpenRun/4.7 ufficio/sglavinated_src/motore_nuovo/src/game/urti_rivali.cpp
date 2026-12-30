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
        if (bottaPiena_) vola = false; // V53 D2: niente volo, botta visibile
        if (!giaFuori) {
            const f32 perde = (bottaPiena_ && !sperona) ? 0.25f : (sperona ? forza : 0.5f);
            r.passo *= 1.0f - FIANCO_PERDE * perde; // D2: perde poco, resta in vista
        }
        player_.speed *= sperona ? bumpRallentaFattore_ : SPERONATO_RESTA;
    }
    player_.speed = std::max(player_.speed, 0.1f * punta); // mai fermi del tutto

    const f32 spintaScala = (bottaPiena_ && !tamponamento) ? 1.8f : 1.0f; // V53 D2: spostamento netto
    r.spintaX = -lato * SPINTA_X * forza * spintaScala;
    r.xObiettivo = std::clamp(r.x - lato * OBIETTIVO_X * forza * (bottaPiena_ && !tamponamento ? 1.5f : 1.0f), -BORDO_X, BORDO_X);
    r.segnalinoS = std::max(r.segnalinoS, 2.5f); // = SEGNALINO_DURATA_S
    if (effettiRivali_) segnaScintilleRivale(fonte, tamponamento ? 0 : (i32)lato);
    if (giaFuori) return;

    // V53 D2: botta visibile = riprende passo prima (resta in vista piu' a lungo),
    // senza toccare il tetto (leva diversa, evita traversate).
    const f32 durataSbandata = (bottaPiena_ && !tamponamento) ? 3.0f : FIANCO_SBANDATA_S;
    r.sbandataS = std::max(r.sbandataS, tamponamento ? TAMPONA_SBANDATA_S : durataSbandata);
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
    // V53 D1: il colpo parte quando le due carrozzerie si toccano a schermo,
    // mai prima. Si usa la proiezione vera (curve comprese): dxUrto puo'
    // sbagliare lato in curva, dove lo sterzo arrivava tardi e la spinta
    // portava via l'auto senza colpo.
    if (!gara_ || playerFlipping_ || arrivo_ || assistenzaBivio_ > 0.0f) return;
    constexpr f32 MEZZA_PLAYER_PX = 0.5f * 50.0f; // AUTO_GIOCATORE_LARGHEZZA / 2
    const f32 giro = (f32)road_.totalLength();
    for (size_t k = 0; k < sprites_.size() && k < spritesFonte_.size(); ++k) {
        const i32 fonte = spritesFonte_[k];
        if (fonte < 0 || fonte >= RIVALI || rivaleInVolo(fonte)) continue;
        const SpriteInstance& s = sprites_[k];
        const f32 passoRel = std::max(0.0f, passoGiocatore_ - passoFonte(fonte) * dt);
        f32 dz = std::fmod(s.worldZ - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        if (dz < URTO_Z_MIN - 250.0f || dz > URTO_Z_MAX + 250.0f || dz + passoRel < URTO_Z_MIN - 250.0f) continue;
        f32 sx = 0.0f, sy = 0.0f, proj = 0.0f;
        if (!ren_.puntoATerra(s.worldX, dz, sx, sy, proj)) continue;
        const f32 metaRivalePx = s.sprite
            ? 0.5f * (f32)s.sprite->width * proj * Renderer::SPRITE_WORLD_PX * s.scale
            : 13.0f * proj;
        const f32 contattoPx = MEZZA_PLAYER_PX + metaRivalePx;
        const f32 pxRel = sx - (f32)autoSchermoX_;
        const f32 dxw = dxUrto(s);
        const f32 dxwPrec = dxw + player_.vLat * dt;
        // Il giocatore sterza (o scivola) verso l'auto: non colpire chi passa
        // accanto senza che lo si cerchi. Se pero' le carrozzerie sono gia'
        // molto dentro l'una nell'altra, e' un attraversamento: il colpo serve
        // comunque (V53 D1, caso "si attraversano"). Se in un frame si passa
        // proprio attraverso (lato 650, scarto veloce), conta come colpo.
        const bool sovrappSchermo = std::abs(pxRel) < contattoPx;
        const bool sovrappMondo = std::abs(dxw) < larghezzaUrto();
        const bool sovrapp = sovrappSchermo || sovrappMondo;
        // crossing veloce (lato 650): in un frame si passa attraverso, serve il
        // colpo. Il margine scala col salto reale del frame (player + margine per
        // il rivale che puo' muoversi): a lato 650 lo scarto non arriva se il
        // limite e' fisso, perche' dxwPrec resta oltre il limite nel frame di crossing.
        // saltoLat e' in unita' player.x; dxw e' in spazio dxUrto (amplificato dalla
        // proiezione schermo), quindi il margine usa un fattore 2.5 per coprire il salto reale.
        const f32 saltoLat = std::abs(player_.vLat) * dt;
        const f32 saltoLatDx = saltoLat * 2.5f;
        const f32 dxwPrec2 = dxw + player_.vLat * dt * 2.0f;
        const f32 margineCross = saltoLatDx + larghezzaUrto() + 80.0f; // +80 margine movimento rivale
        const bool incrocioSchermo = (dxwPrec * dxw <= 0.0f && std::abs(dxwPrec) < std::max(larghezzaUrto() * 3.0f, margineCross))
                                  || (dxwPrec2 * dxw <= 0.0f && std::abs(dxwPrec2) < std::max(larghezzaUrto() * 4.0f, margineCross + saltoLatDx));
        // Appena passato oltre: in un frame si e' attraversato il rivale (dxw ha
        // cambiato lato rispetto al movimento) ma la stima a 1 frame e' gia' oltre.
        // Sterzo conta anche con vLat alta (in curva sterzo e scivolata possono
        // essere in disaccordo: senza questo il colpo andava perso). Margine
        // largo quanto il salto reale: a lato 650 il post-crossing puo' essere
        // oltre 1.1*larghezza ma entro il passo del frame.
        const bool passatoOltre = (dxw * player_.vLat < -0.01f || dxw * player_.sterzo() < -0.01f)
                               && std::abs(dxw) < std::max(larghezzaUrto() * 1.1f, saltoLatDx + larghezzaUrto());
        const bool incrocio = sovrapp || incrocioSchermo || passatoOltre;
        if (!incrocio) continue;
        const f32 penetra = sovrappSchermo ? (contattoPx - std::abs(pxRel)) : (larghezzaUrto() - std::abs(dxw));
        const f32 sogliaPenetra = sovrappSchermo ? (contattoPx * 0.35f) : (larghezzaUrto() * 0.35f);
        // verso = il giocatore va verso il rivale (sterzo o scivolata). Controllo
        // sia a schermo sia in mondo: in curva la proiezione puo' mettere i due
        // lati in disaccordo e il colpo andava perso ("la spinta porta via").
        const bool verso = pxRel * player_.sterzo() > 0.0f || dxw * player_.sterzo() > 0.0f
                        || pxRel * player_.vLat > 0.0f || dxw * player_.vLat > 0.0f;
        const bool versoPrec = dxwPrec * player_.sterzo() > 0.0f || dxwPrec * player_.vLat > 0.0f
                            || dxwPrec2 * player_.sterzo() > 0.0f || dxwPrec2 * player_.vLat > 0.0f;
        if (!sovrapp) {
            // incrocioSchermo = crossing reale (segno cambiato entro margine): e' contatto.
            if (!versoPrec && !passatoOltre && !incrocioSchermo) continue;
        } else if (!verso && !passatoOltre && penetra < sogliaPenetra && !incrocioSchermo) continue;
        urto(fonte, pxRel / std::max(0.01f, proj), false);
        return;
    }
}

void Game::aggiornaBottaRivale(Rivale& r, f32 dt) {
    // Una volta per frame, prima del passo del rivale.
    if (r.spintaX != 0.0f) {
        const f32 passo = r.spintaX * std::min(1.0f, SCIVOLA_PER_S * dt);
        if (urtiTraRivali_) spostaRivale((i32)(&r - &rivali_[0]), r.x + passo, dt, false); // non dentro un altro rivale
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
    // V53 D2: botta visibile = resta in vista piu' a lungo, quindi la sbandata
    // frena meno (il rivale si sposta di lato ma non perde troppo passo).
    const f32 tetto = bottaPiena_ ? 0.08f : SBANDATA_TETTO;
    return 1.0f - tetto * std::min(1.0f, r.sbandataS / FIANCO_SBANDATA_S);
}

} // namespace sgl
