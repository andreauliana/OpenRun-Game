// SPDX-License-Identifier: MIT
// Passaggio fra due tappe (Andrea 29/12: "quando finisce un livello e inizia
// un altro livello, vedo che non sono tanto corrette questi passaggi").
// Prima la tappa nuova si caricava tutta nel fotogramma del checkpoint: oltre
// la linea il terreno era vuoto, poi comparivano decine di oggetti insieme.
// Ora, bloccata la scelta al bivio:
//  1. la tappa scelta si carica in un Game a parte, un passo per fotogramma
//     (niente thread: vale anche per il browser);
//  2. i suoi primi oggetti si vedono gia' oltre il checkpoint;
//  3. cielo, skyline e notte cominciano a cambiare poco prima della linea;
//  4. al checkpoint la strada si prende dal Game a parte, gia' pronta.
// Tracciati, posizioni e colori sono quelli di caricaLivello, di sempre.
#include "game/game.h"
#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>

namespace sgl {
namespace {
// Parte della transizione dello sfondo che cade prima del checkpoint: con
// transizione_tema_s = 2 sono 1,4 secondi prima e 0,6 dopo.
constexpr f32 SFONDO_ANTICIPO = 0.7f;
// Oggetti della tappa nuova che si possono vedere prima del checkpoint.
constexpr f32 VISTA_OLTRE = (f32)((Road::DRAW_DIST + 12) * Road::SEG_LEN);
} // namespace

bool Game::tappaPronta(const std::string& id) const {
    return prossimaInVista() && prossima_->tappaId_ == id;
}

void Game::preparaProssimaTappa(const std::string& id) {
    if (!prossima_ || prossima_->tappaId_ != id || passoProssima_ >= PASSI_PROSSIMA) {
        prossima_ = std::make_unique<Game>(seed_);
        passoProssima_ = 0;
    }
    Game& p = *prossima_;
    const i32 passo = passoProssima_++;
    if (passo == 0) {
        // Quello che il caricamento legge dal gioco in corso.
        p.radiceDati_ = radiceDati_;
        p.tappe_ = tappe_;
        p.tappaId_ = id;
        p.numeroTappa_ = numeroTappa_ + 1;
        p.gara_ = gara_;
        p.corsaSingola_ = corsaSingola_;
        p.cittaViva_ = cittaViva_;
        p.scenografia_ = scenografia_;
        p.uscitaPonte_ = uscitaPonte_;
        p.trafficoColori_ = trafficoColori_;
        p.pubblicoIncroci_ = pubblicoIncroci_;
        p.effettiRivali_ = effettiRivali_;
        p.sponsorSpriteIdx_ = sponsorSpriteIdx_;
        p.sponsorId_ = sponsorId_;
        p.ren_.usaSponsorDi(&ren_); // stessi sprite, nessuna copia
        p.spriteSupporto_ = spriteSupporto_;
        p.spriteFolla_ = spriteFolla_;
        p.spriteCannone_ = spriteCannone_;
        // Campi che una tappa senza la voce nel file eredita dalla precedente.
        p.tempoLimiteTappaS_ = tempoLimiteTappaS_;
        p.sollevamentoAttivo_ = sollevamentoAttivo_;
        p.skylineId_ = skylineId_;
        p.oggettiBordoStrada_ = oggettiBordoStrada_;
        // Raccordo curva/collina con la tappa che finisce: il nuovo tracciato
        // parte dalla quota e dalla curva dell'ultimo segmento (niente scatto
        // di prospettiva).
        p.road_.impostaCameraMobile(cameraMobile_);
        p.road_.impostaBivio(road_.bivioAttivo());
        if (!road_.segments().empty()) {
            const RoadSegment& ultimo = road_.segments().back();
            p.road_.setCurvaInizioTappa(ultimo.curve);
            p.road_.setCollinaInizioTappa(ultimo.hill);
        }
    } else if (passo <= PASSI_LIVELLO) {
        p.caricaLivelloPasso(id, passo - 1);
    } else {
        p.sfoltisciIngressoTappa(); // oggetti del tema nuovo che entrano gradualmente
        p.ordinaSpriteFissi();
        p.preparaBivio();
        p.preparaArrivo();
        mostraProssimaTappa();
    }
}

void Game::mostraProssimaTappa() {
    // I primi oggetti della tappa nuova in coda a quelli di questa, spostati
    // oltre il checkpoint: gli elenchi restano ordinati per worldZ.
    const f32 giro = (f32)road_.totalLength();
    auto aggiungi = [giro](std::vector<SpriteInstance>& qui, const std::vector<SpriteInstance>& nuovi) {
        for (const SpriteInstance& o : nuovi) {
            if (o.worldZ >= VISTA_OLTRE) break;
            qui.push_back(o);
            qui.back().worldZ += giro;
        }
    };
    const Game& p = *prossima_;
    aggiungi(oggettiStrada_, p.oggettiStrada_);
    aggiungi(cartelloni_, p.cartelloni_);
    aggiungi(lampioni_, p.lampioni_);
    scenaSprites_.reserve(scenaSprites_.capacity() + p.scenaSprites_.capacity()); // zero alloc per frame
    ren_.impostaStradaOltre(&p.road_);
}

void Game::avvicinaProssimaTappa(f32 dt) {
    const Tappa* t = trovaTappa(tappaId_);
    if (!t) return;
    const std::string& id = latoBivio_ < 0 ? t->sinistra : t->destra;
    if (id.empty() || !trovaTappa(id)) return;
    if (!tappaPronta(id)) { preparaProssimaTappa(id); return; }
    if (sfondoAnticipato_ || dt <= 0.0f) return;
    // Conta il tempo che manca alla linea alla velocita' di adesso: andando
    // piano il cambio comincia piu' vicino, non prima.
    const f32 resta = (f32)road_.totalLength() - road_.playerZ;
    if (resta > passoGiocatore_ / dt * SFONDO_ANTICIPO * transizioneTemaS_) return;
    sfondoAnticipato_ = true;
    ren_.anticipaTransizioneTema(prossima_->ren_.tema().cielo, prossima_->ren_.skylineCorrente(), transizioneTemaS_);
}

void Game::prendiProssimaTappa() {
    Game& p = *prossima_;
    // Gli oggetti puntano agli sprite: quelli del Renderer si spostano senza
    // cambiare indirizzo, quelli negli array del Game cambiano casa.
    auto sposta = [](std::vector<SpriteInstance>& v, const auto& da, const auto& a) {
        const Sprite* const inizio = std::data(da);
        const Sprite* const fine = inizio + std::size(da);
        for (SpriteInstance& o : v)
            if (!std::less<const Sprite*>()(o.sprite, inizio) && std::less<const Sprite*>()(o.sprite, fine))
                o.sprite = std::data(a) + (o.sprite - inizio);
    };
    for (std::vector<SpriteInstance>* v : {&p.oggettiStrada_, &p.cartelloni_, &p.oggettiTerra_, &p.lampioni_,
                                           &p.verdeBivio_, &p.pubblicoIncrocio_, &p.fumoIncroci_, &p.folla_}) {
        sposta(*v, p.spriteLampione_, spriteLampione_);
        sposta(*v, p.spriteViale_, spriteViale_);
        sposta(*v, p.spriteSupporto_, spriteSupporto_);
        sposta(*v, p.spriteFolla_, spriteFolla_);
    }
    std::move(std::begin(p.spriteLampione_), std::end(p.spriteLampione_), std::begin(spriteLampione_));
    std::move(std::begin(p.spriteViale_), std::end(p.spriteViale_), std::begin(spriteViale_));
    spriteSupporto_ = std::move(p.spriteSupporto_);
    spriteFolla_ = std::move(p.spriteFolla_);
    spriteCannone_ = std::move(p.spriteCannone_);

    // Tracciato e oggetti.
    road_ = std::move(p.road_);
    zonaSeg_ = std::move(p.zonaSeg_);
    uscitaSeg_ = std::move(p.uscitaSeg_);
    oggettiStrada_ = std::move(p.oggettiStrada_);
    cartelloni_ = std::move(p.cartelloni_);
    oggettiTerra_ = std::move(p.oggettiTerra_);
    lampioni_ = std::move(p.lampioni_);
    lampioniZ_ = std::move(p.lampioniZ_);
    isoleZ_ = std::move(p.isoleZ_);
    verdeBivio_ = std::move(p.verdeBivio_);
    verdeBivioRamo_ = std::move(p.verdeBivioRamo_);
    pubblicoIncrocio_ = std::move(p.pubblicoIncrocio_);
    fumoIncroci_ = std::move(p.fumoIncroci_);
    folla_ = std::move(p.folla_);
    scenaSprites_.reserve(p.scenaSprites_.capacity());
    // Dati del livello.
    notte_ = p.notte_;
    viale_ = std::move(p.viale_);
    vialePienoDa_ = p.vialePienoDa_;
    vialePienoFino_ = p.vialePienoFino_;
    paesaggioAttivo_ = p.paesaggioAttivo_;
    paesaggioBase_ = p.paesaggioBase_;
    paesaggioTratti_ = std::move(p.paesaggioTratti_);
    paesaggioPezzi_ = std::move(p.paesaggioPezzi_);
    paesaggioDensitaAlberi_ = p.paesaggioDensitaAlberi_;
    scenografiaVoci_ = std::move(p.scenografiaVoci_);
    oggettoPerNome_ = std::move(p.oggettoPerNome_);
    ritocchiDa_ = p.ritocchiDa_;
    ritocchiA_ = p.ritocchiA_;
    tempoLimiteTappaS_ = p.tempoLimiteTappaS_;
    sollevamentoAttivo_ = p.sollevamentoAttivo_;
    sponsorLivello_ = std::move(p.sponsorLivello_);
    skylineId_ = std::move(p.skylineId_);
    oggettiBordoStrada_ = std::move(p.oggettiBordoStrada_);
    temaMeta_[0] = p.temaMeta_[0];
    temaMeta_[1] = p.temaMeta_[1];
    latoBivio_ = 0;
    if (p.nColoriTraffico_ >= 0) { // carrozzerie coi colori disegnati per questo livello
        std::copy(std::begin(p.coloriTraffico_), std::end(p.coloriTraffico_), std::begin(coloriTraffico_));
        nColoriTraffico_ = p.nColoriTraffico_;
        applicaColoriTraffico();
    }

    // Renderer: sprite e tema; lo sfondo continua la transizione gia' cominciata.
    ren_.prendiTappa(p.ren_);
    if (sfondoAnticipato_) {
        ren_.proseguiTransizioneTema(p.ren_.tema());
    } else {
        const TemaColori temaPrima = ren_.tema();
        const Sprite skylinePrima = ren_.skylineCorrente();
        ren_.impostaTema(p.ren_.tema());
        ren_.impostaSkyline(p.ren_.skylineCorrente());
        ren_.iniziaTransizioneTema(temaPrima, skylinePrima, transizioneTemaS_);
    }
    sfondoAnticipato_ = false;
    prossima_.reset();
}

} // namespace sgl
