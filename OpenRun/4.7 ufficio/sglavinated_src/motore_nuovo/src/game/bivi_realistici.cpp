// SPDX-License-Identifier: MIT
// bivi_realistici (Andrea 30/12: "la decisionale tra destra e sinistra deve
// essere fatta bene [...] i concorrenti non devono sparire [...] i tempi degli
// altri concorrenti devono essere realistici nel percorso").
//  - scelta: finche' l'asfalto e' unito, chi sterza verso l'altro ramo ci va
//    davvero; poco prima della punta dello spartitraffico la scelta si chiude.
//    Tenere premuto verso il proprio ramo non porta piu' nell'erba.
//  - tempi: chi e' su un'altra strada corre le curve vere di quella tappa, con
//    gli stessi errori, incidenti e distacchi di chi corre col giocatore
//    (andatura() in aggiornaRivali, game.cpp).
//  - posizione: si confrontano tappa e frazione di tappa, non le unita' di
//    strada, che cambiano da un percorso all'altro (fino a ~8 s di differenza).
//  - rami: i rivali si dividono su tutti i percorsi dell'albero.
// Chiave "bivi_realistici" assente o false: nulla di questo gira.
#include "game/game.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>

namespace sgl {
namespace {

constexpr i32 PASSO_CURVE = 5;            // un campione di curva ogni 5 segmenti
constexpr f32 SCELTA_STERZO_S = 0.2f;     // sterzo tenuto cosi' a lungo = voglio l'altro ramo
constexpr f32 SCELTA_CHIUDE_S = 0.45f;    // la scelta si chiude questi secondi prima della punta
constexpr f32 SCELTA_CHIUDE_MIN = 6000.0f; // e comunque almeno a questa distanza
constexpr f32 MEZZO_RAMO = 0.82f;         // parte del ramo dove si tiene l'auto (oltre comincia il bordo)
constexpr f32 RIENTRO_MIN = 1200.0f;      // unita'/s, sopra lo sterzo pieno (~800)
constexpr f32 RIENTRO_MAX = 1600.0f;
constexpr f32 RIENTRO_PIANO = 250.0f;     // quando e' gia' il giocatore a sterzare dalla parte giusta

} // namespace

void Game::profiloCurve(const JsonValue& radice, const std::vector<Road::SegmentDesc>& pattern, std::vector<f32>& curve) const {
    // Stessa strada di caricaTracciato (curve raccordate, rettilineo del bivio).
    std::vector<Road::SegmentDesc> descs;
    for (i32 seg = 0; seg < Road::DRAW_DIST * 2;)
        for (const Road::SegmentDesc& d : pattern) {
            descs.push_back(d);
            seg += d.lunghezza > 0 ? d.lunghezza : 1;
        }
    Road strada;
    JsonValue campo;
    if (jsonGet(jsonAsObject(radice), "bivio_segmenti", campo) && jsonIsNumber(campo))
        strada.impostaBivioSeg((i32)jsonAsNumber(campo));
    strada.build(descs, seed_);
    const std::vector<RoadSegment>& segs = strada.segments();
    curve.clear();
    curve.reserve(segs.size() / (size_t)PASSO_CURVE + 1);
    for (size_t k = 0; k < segs.size(); k += (size_t)PASSO_CURVE) curve.push_back(segs[k].curve);
}

f32 Game::curvaTappa(i32 tappa, f32 z) const {
    if (tappa < 0 || tappa >= (i32)curveTappe_.size() || z < 0.0f) return 0.0f;
    const std::vector<f32>& c = curveTappe_[(size_t)tappa];
    const size_t k = (size_t)(z / (f32)(PASSO_CURVE * Road::SEG_LEN));
    return k < c.size() ? c[k] : 0.0f;
}

i32 Game::ramoRivale(i32 rivale, i32 bivio) const {
    // Rivali mescolati col seme e distribuiti sui percorsi: a ogni bivio si
    // dividono circa a meta' e nessuna strada resta vuota. Prima le due scelte
    // uscivano quasi sempre uguali e in lv_05 non andava quasi nessuno.
    std::array<i32, RIVALI> posto;
    std::iota(posto.begin(), posto.end(), 0);
    Rng rnd(seed_ * 2654435761u ^ 0x42495649u);
    for (i32 k = 0; k < 8; ++k) rnd.next();
    const u32 verso = rnd.next() >> 24;
    for (i32 k = RIVALI - 1; k > 0; --k) std::swap(posto[(size_t)k], posto[(rnd.next() >> 8) % (u32)(k + 1)]);
    return ((((u32)posto[(size_t)rivale] ^ verso) >> bivio) & 1u) ? 1 : -1;
}

f32 Game::distaccoGara(const Rivale& r) const {
    // Sulla stessa tappa: strada vera fra i due. Su tappe diverse: tappe fatte
    // piu' frazione di quella in corso, in unita' della tappa del giocatore.
    // Ai checkpoint non salta e al traguardo vale come l'ordine d'arrivo.
    const i32 qui = indiceTappa(tappaId_);
    if (r.passoPercorso >= r.nPercorso || qui < 0 || qui >= (i32)lunghezzeTappe_.size()) return 0.0f;
    const i32 sua = r.percorso[r.passoPercorso];
    if (sua == qui) return r.progressoTappa + r.oltreArrivo - player_.z;
    const f32 mia = std::max(1.0f, lunghezzeTappe_[(size_t)qui]);
    const f32 lung = std::max(1.0f, lunghezzeTappe_[(size_t)sua]);
    return ((f32)(r.passoPercorso - (numeroTappa_ - 1)) + r.progressoTappa / lung - player_.z / mia) * mia;
}

bool Game::sceltaChiusa() const {
    if (!biviRealistici_ || !road_.bivioAttivo() || road_.bivioNasoZ() <= 0.0f) return false;
    const f32 alSecondo = passoGiocatore_ * (f32)frequenzaHz_;
    return player_.z > road_.bivioNasoZ() - std::max(SCELTA_CHIUDE_MIN, alSecondo * SCELTA_CHIUDE_S);
}

void Game::sceltaRamo(const Road::Carreggiate& c, f32 dt) {
    if (player_.z < road_.bivioNasoZ())
        player_.asfaltoUnito = c.centro[1] + Player::OFFROAD_LIMIT * c.fattore;
    const i32 sterzo = sterzoBivio();
    if (sterzo == 0 || sterzo == ramoProvvisorio_ || sceltaChiusa()) { versoAltroRamoS_ = 0.0f; return; }
    versoAltroRamoS_ += dt;
    if (versoAltroRamoS_ < SCELTA_STERZO_S) return;
    versoAltroRamoS_ = 0.0f;
    ramoProvvisorio_ = sterzo;
    centroRamoPrec_ = c.centro[sterzo < 0 ? 0 : 1];
}

void Game::tieniSulRamo(f32 dt) {
    // Fuori dal proprio ramo si rientra; cambiando ramo, in tempo per la punta.
    const Road::Carreggiate c = road_.carreggiate(player_.z, 0);
    if (!c.doppia) return;
    const f32 rel = player_.x - c.centro[ramoProvvisorio_ < 0 ? 0 : 1];
    const f32 fuori = std::abs(rel) - Player::OFFROAD_LIMIT * c.fattore * MEZZO_RAMO;
    if (fuori <= 0.0f) return;
    const f32 alSecondo = std::max(1.0f, passoGiocatore_ * (f32)frequenzaHz_);
    const f32 allaPunta = std::max(0.2f, (road_.bivioNasoZ() - player_.z) / alSecondo);
    const f32 passo = std::min(fuori, std::clamp(1.5f * fuori / allaPunta, rel * (f32)sterzoBivio() > 0.0f ? RIENTRO_MIN : RIENTRO_PIANO, RIENTRO_MAX) * dt);
    player_.x += rel > 0.0f ? -passo : passo;
}

} // namespace sgl
