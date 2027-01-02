// SPDX-License-Identifier: MIT
// urti_bordo (chiave config, Andrea 31/12: "player reagisce a urto paletti
// rallentando durante impatto. Se insisto allora vado fuori strada, o riparto dal
// centro del percorso [...] se non ci sono i paletti allora puo' uscire leggermente
// dal percorso [...] e poter urtare su edifici e elementi decorativi").
//
// - Il tocco del bordo (toccaCiglio) arriva quando la carrozzeria tocca il
//   paletto, non prima. Andrea 1/1: "piu' paletti prendo, piu' la macchina
//   dovrebbe rallentare": ogni paletto toglie una parte della velocita'. Il
//   rimbalzo e' leggero, poi l'auto rientra piano da sola finche' non si
//   sterza in fuori. Il ribaltamento arriva quando si ritocca piu' volte.
//   Chiave paletti_graduali: false = urto del 31/12 (rimbalzo secco, freno fisso).
// - Chi insiste con lo sterzo verso fuori passa la fila dei paletti.
// - Oltre i paletti, o dove non ce ne sono, si puo' uscire di USCITA_MAX: li'
//   palazzi, alberi e cartelli sono solidi, i cespugli frenano e basta.
// Ponte, gallerie, incroci, bivio, partenza e arrivo restano com'erano.
#include "game/game.h"
#include "road/paletti_variabili.h"

#include <algorithm>
#include <cmath>

namespace sgl {
namespace {
constexpr f32 AUTO_Z = 900.0f;           // = PALO_AUTO_Z: l'auto sta qui davanti alla telecamera
constexpr f32 META_AUTO = 170.0f;        // mezza carrozzeria a schermo, in unita' di strada
constexpr f32 USCITA_MAX = 550.0f;       // quanto oltre il limite di sempre (Player::X_LIMIT)
// Dove la strada e' doppia l'auto a schermo si allarga di piu' (urti_schermo.cpp):
// per ogni larghezza in piu' ci si ferma prima, se no i paletti erano gia' passati.
constexpr f32 LARGA_BASE = 140.0f, LARGA_USCITA = 340.0f;
constexpr f32 USCITA_APRE_PER_S = 1100.0f, USCITA_CHIUDE_PER_S = 800.0f;
constexpr f32 VEDE_AVANTI = 26000.0f;    // prima di ponti, gallerie e incroci si rientra per tempo
constexpr f32 PALI_VICINI = 2400.0f;     // passo piu' rado dei paletti
constexpr f32 PARTENZA_Z = 9000.0f, ARRIVO_Z = 14000.0f; // qui c'e' il pubblico
constexpr f32 INSISTE_S = 0.45f;         // sterzo tenuto fuori contro i paletti: si passa
constexpr f32 INSISTE_STERZO = 0.5f;
constexpr f32 CONTATTO_S = 0.6f;         // paletti piu' ravvicinati di cosi' = lo stesso urto
constexpr f32 PALO_RESTA = 0.88f;        // velocita' che resta dopo ogni paletto
constexpr f32 PALO_FRENO_S = 0.35f;      // senza paletti_graduali: durata del freno a paletto
constexpr f32 PALO_V_MIN = 0.20f;        // sotto questa parte della punta i paletti non frenano piu'
constexpr f32 PALO_FRENO = 300.0f;       // unita'/s^2: la perdita si vede scendere, non salta
constexpr f32 RIMBALZO_LEGGERO = 130.0f; // unita'/s verso la strada al tocco
constexpr f32 RIENTRO_PER_S = 170.0f;    // poi si rientra da soli a questo passo
constexpr f32 RIENTRO_MAX_S = 2.5f;
constexpr i32 TOCCHI_INCIDENTE = 3;      // tocchi ravvicinati (ciglio_memoria_s) = ribaltamento
constexpr f32 CORDOLO_FRENO_S = 0.15f;   // ruote oltre il bordo, prima dei paletti
constexpr f32 BORDO_FRENO = 200.0f;      // unita'/s^2 di cordolo e cespugli
constexpr f32 BORDO_V_MIN = 0.45f;       // sotto questa parte della punta non frenano piu'
constexpr f32 ALTO_ERBA = 350.0f;        // fin qui sono ciuffi: niente
constexpr f32 ALTO_MORBIDO = 900.0f;     // fin qui cespugli, siepi e frecce: frenano
constexpr f32 MORBIDO_FRENO_S = 0.2f;
constexpr f32 INCIDENTE_V = 0.40f;       // velocita' (0..1) x quanto si prende di fronte
constexpr f32 PROFONDITA_MAX = 3000.0f;  // il palazzo piu' profondo
constexpr f32 SCIVOLA_PER_S = 700.0f;    // fermo contro un ostacolo: si scivola verso la strada
constexpr f32 STRISCIA_FRENO = 130.0f;   // unita'/s^2 strisciando un muro
} // namespace

bool Game::bordoAperto(f32 z) const {
    // Dove valgono le regole nuove: strada appoggiata sul terreno.
    const f32 fine = (f32)road_.totalLength();
    if (!urtiBordo_ || arrivo_ || z >= fine) return false;
    return !road_.sospesoAt(z) && !road_.galleriaAt(z) && std::fabs(road_.incrocioD(z)) >= Road::INCROCIO_ZONA &&
           !(road_.bivioAttivo() && z >= road_.bivioInizioZ());
}

bool Game::uscitaLibera() const {
    const f32 z = road_.playerZ;
    if (z < PARTENZA_Z || z > (f32)road_.totalLength() - ARRIVO_Z) return false;
    const f32 v = player_.maxSpeed() > 0.0f ? player_.speed / player_.maxSpeed() : 0.0f;
    const f32 avanti = 2000.0f + VEDE_AVANTI * v;
    for (f32 d = 0.0f; d <= avanti; d += 400.0f)
        if (!bordoAperto(z + d)) return false;
    // Viale: a sinistra ci sono lo spartitraffico e l'altra carreggiata.
    return !(viale_.attivo && player_.x < player_.centroCorsia);
}

bool Game::palettiVicini(f32 z) const {
    if (!paliVariabili_) return true;
    const i32 da = (i32)std::floor((z - PALI_VICINI) / PALETTI_POSTO), a = (i32)std::floor((z + PALI_VICINI) / PALETTI_POSTO);
    for (i32 n = da; n <= a; ++n)
        if (palettoPresente(road_, n)) return true;
    return false;
}

bool Game::toccaFilaPaletti(i32 lato) const {
    // La carrozzeria, dove si vede, e' sulla riga dei paletti (40 oltre l'asfalto).
    const f32 fila = Road::ROAD_HALF_WORLD * std::max(1.0f, player_.larghezzaCorsia) + 40.0f;
    const f32 x = (f32)lato * ((urtiASchermo_ ? xAutoVista(AUTO_Z) : player_.x) - player_.centroCorsia);
    return std::fabs(x - fila) < META_AUTO + 15.0f;
}

void Game::urtoCordolo() {
    // Si esce dall'asfalto: con i paletti accanto il bordo frena un poco (il
    // tocco vero arriva col paletto); senza paletti si esce e basta.
    if (palettiVicini(road_.playerZ + AUTO_Z)) frenoBordoS_ = std::max(frenoBordoS_, CORDOLO_FRENO_S);
}

void Game::urtoPaletto() {
    // Chiamata da abbattiPali a ogni paletto preso.
    const bool nuovo = contattoPaliS_ <= 0.0f;
    contattoPaliS_ = CONTATTO_S;
    if (!palettiGraduali_) frenoBordoS_ = std::max(frenoBordoS_, PALO_FRENO_S);
    vPali_ = std::max(PALO_V_MIN * player_.maxSpeed(), (nuovo ? player_.speed : vPali_) * PALO_RESTA);
    // Rientrando dall'erba i paletti frenano e basta.
    if (nuovo && player_.offroad && uscitaExtra_ <= 0.0f && assistenzaBivio_ <= 0.0f) toccaCiglio();
}

bool Game::terzoTocco() {
    // Con i paletti si ribalta chi insiste: il primo e il secondo tocco frenano.
    if (ciglioMemoriaS_ <= 0.0f) tocchiPali_ = 0;
    return ++tocchiPali_ >= TOCCHI_INCIDENTE;
}

bool Game::rimbalzoLeggero(i32 lato) {
    // Al bivio resta il rimbalzo di sempre: i due rami hanno le loro regole.
    if (!urtiBordo_ || !palettiGraduali_ || (road_.bivioAttivo() && road_.playerZ + AUTO_Z >= road_.bivioInizioZ())) return false;
    player_.smorzaLaterale(0.0f);
    player_.vSpinta = player_.vLat = -(f32)lato * RIMBALZO_LEGGERO;
    rientraS_ = RIENTRO_MAX_S;
    return true;
}

void Game::aggiornaBordo(f32 dt) {
    if (!urtiBordo_ || playerFlipping_) return;
    const f32 fuori = player_.x > player_.centroCorsia ? 1.0f : -1.0f;
    contattoPaliS_ = std::max(0.0f, contattoPaliS_ - dt);
    if (frenoBordoS_ > 0.0f) {
        frenoBordoS_ = std::max(0.0f, frenoBordoS_ - dt);
        const f32 minimo = BORDO_V_MIN * player_.maxSpeed();
        if (player_.speed > minimo) player_.speed = std::max(minimo, player_.speed - BORDO_FRENO * dt);
    }
    // Finche' si strisciano i paletti il gas non riprende la velocita' persa.
    if (palettiGraduali_ && contattoPaliS_ > 0.0f && player_.speed > vPali_) player_.speed = std::max(vPali_, player_.speed - PALO_FRENO * dt);
    if (rientraS_ > 0.0f) {
        rientraS_ -= dt;
        const bool dentro = !player_.offroad && !player_.sulBordo;
        // Chi sterza in fuori non viene riportato; chi ha passato la fila resta di la'.
        if (dentro || uscitaExtra_ > 0.0f || assistenzaBivio_ > 0.0f) rientraS_ = 0.0f;
        else if (player_.sterzo() * fuori < 0.1f) player_.x -= fuori * RIENTRO_PER_S * dt;
    }
    const bool libera = uscitaLibera();
    const bool spinge = player_.sterzo() * fuori > INSISTE_STERZO;
    insisteS_ = contattoPaliS_ > 0.0f && spinge ? insisteS_ + dt : 0.0f;
    // Aperto: niente paletti, oppure si e' insistito; poi resta aperto finche'
    // l'auto e' ancora di la'.
    const bool diLa = uscitaExtra_ > 0.0f && player_.fuoriOltre > Player::X_LIMIT - Player::OFFROAD_LIMIT;
    const bool apre = libera && player_.offroad && (diLa || insisteS_ >= INSISTE_S || !palettiVicini(road_.playerZ + AUTO_Z));
    const f32 larga = std::max(0.0f, player_.larghezzaCorsia - 1.0f);
    const f32 chiuso = bordoAperto(road_.playerZ + AUTO_Z) ? -LARGA_BASE * larga : 0.0f;
    const f32 obiettivo = apre ? USCITA_MAX - LARGA_USCITA * larga : chiuso;
    uscitaExtra_ = uscitaExtra_ < obiettivo ? std::min(obiettivo, uscitaExtra_ + USCITA_APRE_PER_S * dt)
                                            : std::max(obiettivo, uscitaExtra_ - USCITA_CHIUDE_PER_S * dt);
    player_.uscitaExtra = uscitaExtra_;
}

f32 Game::fermaSuOstacoli(f32 passo, f32 dt) {
    // Ostacoli del paesaggio all'altezza dell'auto: ritorna quanta strada si
    // puo' fare in questo fotogramma. Si guarda tutto il tratto percorso, se no
    // alla velocita' dell'erba (~200 unita' a fotogramma) si salterebbero.
    const bool toccavaPrima = ostacoloToccato_;
    ostacoloToccato_ = false;
    const f32 zAuto = road_.playerZ + AUTO_Z;
    if (!urtiBordo_ || playerFlipping_ || assistenzaBivio_ > 0.0f || !player_.offroad || !bordoAperto(zAuto)) return passo;
    const f32 x = urtiASchermo_ ? xAutoVista(AUTO_Z) : player_.x;
    const f32 rel = x - player_.centroCorsia;
    // Rotatorie: l'isola ha la sua regola (game/viale.cpp).
    if (rel < 0.0f)
        for (const f32 zi : isoleZ_)
            if (std::fabs(zi - zAuto) < 3500.0f) return passo;
    const f32 verso = rel > 0.0f ? -1.0f : 1.0f; // verso la strada

    const SpriteInstance* davanti = nullptr;
    f32 zDavanti = zAuto + passo, coperto = 0.0f, scosta = 0.0f;
    bool morbido = false, striscia = false;
    const std::vector<SpriteInstance>* liste[] = {&oggettiStrada_, &lampioni_, &cartelloni_};
    for (const auto* v : liste) {
        auto it = std::lower_bound(v->begin(), v->end(), zAuto - PROFONDITA_MAX,
                                   [](const SpriteInstance& s, f32 z) { return s.worldZ < z; });
        for (; it != v->end() && it->worldZ <= zAuto + passo; ++it) {
            const SpriteInstance& o = *it;
            if (!o.sprite || o.anima != 0 || (o.worldX - player_.centroCorsia) * rel <= 0.0f) continue;
            const f32 alto = (f32)o.sprite->height * Renderer::SPRITE_WORLD_PX * o.scale;
            const bool sponsor = v == &cartelloni_; // bassi ma solidi, come sempre
            if (!sponsor && alto <= ALTO_ERBA) continue;
            const f32 largo = (f32)o.sprite->width * Renderer::SPRITE_WORLD_PX * o.scale;
            // Palazzi interi; di alberi e lampioni conta il tronco, non la chioma.
            const f32 mezza = o.palazzo ? 0.5f * largo : (sponsor || alto < 1500.0f) ? 0.4f * largo : 0.15f * largo;
            const f32 sopra = META_AUTO + mezza - std::fabs(o.worldX - x);
            if (sopra <= 0.0f) continue;
            if (o.worldZ < zAuto) { // gia' accanto: solo il fianco di un palazzo
                if (o.palazzo && zAuto < o.worldZ + Renderer::profonditaPalazzo(o)) { striscia = true; scosta = std::max(scosta, sopra); }
                continue;
            }
            if (!o.palazzo && !sponsor && alto <= ALTO_MORBIDO) { morbido = true; continue; }
            if (o.worldZ < zDavanti) { davanti = &o; zDavanti = o.worldZ; coperto = std::min(1.0f, sopra / META_AUTO); }
        }
    }
    const i32 lato = rel > 0.0f ? 1 : -1;
    if (morbido) {
        frenoBordoS_ = std::max(frenoBordoS_, MORBIDO_FRENO_S);
        rientroS_ = 0.0f;
    }
    if (!davanti && !striscia) return passo;

    ostacoloToccato_ = true;
    if (!toccavaPrima) {
        ++urtiGara_;
        segnaBotta(lato);
        const f32 forza = player_.speed / player_.maxSpeed() * coperto;
        if (davanti && forza >= INCIDENTE_V) { ribalta(); return 0.0f; } // si riparte dal centro
        player_.speed *= davanti ? 1.0f - 0.7f * coperto : 0.85f;
        urtoTraffico_ = true;
        urtoEffettoDurataS_ = 0.55f;
        urtoEffettoS_ = urtoEffettoDurataS_;
        mixer_.suonaUrto(false); // la botta di sempre, senza clacson
    }
    // Niente carrozzeria dentro i muri: si scivola verso la strada, e chi ha
    // l'ostacolo davanti non avanza finche' non l'ha scansato.
    if (player_.vLat * (f32)lato > 0.0f) player_.smorzaLaterale(0.0f);
    const f32 spinta = davanti ? SCIVOLA_PER_S * dt : std::min(scosta, 2.0f * SCIVOLA_PER_S * dt);
    player_.x += verso * spinta;
    if (striscia) player_.speed = std::max(0.2f * player_.maxSpeed(), player_.speed - STRISCIA_FRENO * dt);
    return davanti ? std::min(passo, std::max(0.0f, zDavanti - zAuto - 1.0f)) : passo;
}

} // namespace sgl
