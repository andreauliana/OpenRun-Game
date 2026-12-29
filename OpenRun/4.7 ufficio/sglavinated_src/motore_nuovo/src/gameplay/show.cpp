// SPDX-License-Identifier: MIT
#include <algorithm>
#include <limits>
#include "gameplay/show.h"

// Motore degli show — vedi SPEC_GAMEPLAY.md §1 (trigger e priorita'):
//   crash > off-road in attesa > periodico > inattivita'; UFO senza frase.
// Nessun vincolo hardware della v87 (156 fumetti, VRAM, 88 px): qui servono
// solo regole di comportamento e dati deterministici.
namespace sgl::gameplay {

void ShowManager::reset(u32 seed) {
    cfg_ = ShowConfig{}; // default; setConfig() va richiamato dopo il reset
    esc_.reset();
    sel_.reset(seed);
    ufo_.reset();
    show_ = DatiShow{};
    tempoS_ = 0;
    tempoGaraInizioS_ = 0;
    tempoStageS_ = 0;
    tempoUltimoShowS_ = 0;
    tempoOffRoadS_ = 0;
    tempoIdleS_ = 0;
    offRoadPending_ = false;
    tempoOffRoadAttesaS_ = 0;
    crashPending_ = false;
    crashAttesa_ = false;
    inattivitaArmata_ = false;
    garaVista_ = false;
    rotRampa_ = 0;
    ufoVisto_ = false;
    urtiPending_ = false;
    scenaOccupata_ = false;
    fineVistoS_ = -1.0e9f;
    ultimoVisto_ = Personaggio::Nessuno;
    nRecenti_ = 0;
    rng_ = (seed ^ 0x9E3779B9u) | 1u;
    fermoPending_ = false;
    uscitaContata_ = false;
    rotFermo_ = 0;
}

void ShowManager::cambiaStage() {
    esc_.reset();
    chiudiShow();
    tempoOffRoadS_ = 0;
    tempoIdleS_ = 0;
    offRoadPending_ = false;
    tempoOffRoadAttesaS_ = 0;
    crashPending_ = false;
    crashAttesa_ = false;
    inattivitaArmata_ = false;
    rotRampa_ = 0;
    fermoPending_ = false;
    uscitaContata_ = false;
    tempoStageS_ = tempoS_;
    tempoUltimoShowS_ = tempoS_;
}

void ShowManager::crash() { crashPending_ = true; }

void ShowManager::avviaShow(f32 tempoS, Personaggio p, OrigineShow o, u32 idFrase) {
    show_.attivo = true;
    show_.personaggio = p;
    show_.origine = o;
    show_.idFrase = idFrase;
    show_.tempoInizio = tempoS;
    show_.durata = cfg_.durataShow;
    tempoUltimoShowS_ = tempoS;
    // V49 (Andrea 19/12): fine dell'ultimo show che si vede (i periodici al
    // livello 0 non si disegnano e non contano).
    if (coerente_ && (o != OrigineShow::Periodico || esc_.livello() >= LIVELLO_PERIODICO_VISTO)) {
        fineVistoS_ = tempoS + show_.durata;
        ultimoVisto_ = p;
    }
}

void ShowManager::chiudiShow() { show_ = DatiShow{}; }

bool ShowManager::bollaVisibile() const {
    if (!show_.attivo) return false;
    if (tempoS_ - show_.tempoInizio < cfg_.bollaAppare) return false;
    const f32 rimasti = show_.tempoRimasto(tempoS_);
    const f32 nascondi = (show_.personaggio == Personaggio::Gesu)
                             ? cfg_.bollaNascondiGesu
                             : cfg_.bollaNascondiGianni;
    return rimasti >= nascondi;
}

u32 ShowManager::pesca(const u32* a, u32 na, const u32* b, u32 nb) {
    const u32 n = na + nb;
    if (n == 0) return 0;
    auto prendi = [&](u32 i) { return i < na ? a[i] : b[i - na]; };
    // Finestra delle ripetute: meta' della scelta (max RECENTI), cosi' anche
    // una tabella corta resta imprevedibile e non diventa un giro fisso.
    const u32 finestra = std::min(RECENTI, n / 2);
    auto recente = [&](u32 id) {
        for (u32 k = 1; k <= finestra && k <= nRecenti_; ++k)
            if (recenti_[(nRecenti_ - k) % RECENTI] == id) return true;
        return false;
    };
    u32 id = 0;
    for (u32 prova = 0; prova < 24; ++prova) {
        rng_ ^= rng_ << 13; rng_ ^= rng_ >> 17; rng_ ^= rng_ << 5; // xorshift32
        id = prendi(rng_ % n);
        if (!recente(id)) break;
    }
    recenti_[nRecenti_ % RECENTI] = id;
    ++nRecenti_;
    return id;
}

// V49 (Andrea 19/12): Gesu' breve e saggio finche' si guida quasi bene; con
// l'escalation (incidenti, uscite ripetute) le frasi diventano piu' dure.
u32 ShowManager::fraseGesu(i32 livello) {
    switch (livello) {
        case 0:
        case 1:  return pesca(tabelle::jsaggio, 24);
        case 2:  return pesca(tabelle::jsaggio, 24, tabelle::j2t, 6);
        default: return pesca(tabelle::j3t, 6, tabelle::j2t, 6);
    }
}

u32 ShowManager::fraseCrash() {
    if (coerente_) return fraseGesu(esc_.livello()); // V49 19/12
    const i32 liv = esc_.livello();
    if (liv <= 0) return sel_.scegli(TabId::Xtab, tabelle::xtab, 32);
    switch (liv) {
        case 1:  return sel_.scegli(TabId::J1, tabelle::j1t, 6);
        case 2:  return sel_.scegli(TabId::J2, tabelle::j2t, 6);
        default: return sel_.scegli(TabId::J3, tabelle::j3t, 6);
    }
}

// Rampa del personaggio agli show periodici (SPEC_GAMEPLAY §3): contatori a
// rotazione, probabilita' esatte a ciclo chiuso (come VAR184 nella v87).
bool ShowManager::parlaGesuPeriodico(i32 livello) {
    switch (livello) {
        case 0:  return false;                             // Gianni sempre
        case 1:  return (rotRampa_++ & 1u) != 0u;          // Gesu' 1 su 2
        case 2:  return (rotRampa_++ & 3u) != 1u;          // Gesu' 3 su 4
        default: return true;                              // Gesu' sempre
    }
}

void ShowManager::frasePeriodica(i32 livello, Personaggio& p, TabId& tab,
                                 const u32*& ids, u32& n) {
    if (parlaGesuPeriodico(livello)) {
        p = Personaggio::Gesu;
        switch (livello) {
            case 1:  tab = TabId::J1; ids = tabelle::j1t; n = 6; break;
            case 2:  tab = TabId::J2; ids = tabelle::j2t; n = 6; break;
            case 3:  tab = TabId::J3; ids = tabelle::j3t; n = 6; break;
            default: tab = TabId::J;  ids = tabelle::jtab; n = 32; break;
        }
    } else {
        p = Personaggio::Gianni;
        switch (livello) {
            case 1:  tab = TabId::G1; ids = tabelle::g1t; n = 6; break;
            case 2:  tab = TabId::G2; ids = tabelle::g2t; n = 6; break;
            case 3:  tab = TabId::G3; ids = tabelle::g3t; n = 6; break;
            default: tab = TabId::Ph; ids = tabelle::ptab; n = 32; break;
        }
    }
}

const DatiShow& ShowManager::aggiorna(const StatoGameplayInput& in) {
    tempoS_ += in.dt;

    // 1) Decadimento escalation (20 s puliti -> -1 errore).
    // V49 coerente: decadimentoErrori e' in secondi -> fotogrammi alla frequenza di gioco.
    if (coerente_ && in.dt > 0.0f)
        esc_.aggiorna(in.frame, static_cast<u32>(cfg_.decadimentoErrori / in.dt + 0.5f));
    else
        esc_.aggiorna(in.frame, cfg_.decadimentoErrori);

    // 2) Inizio gara: ci serve per la guardia minGaraS.
    if (in.inGara && !garaVista_) {
        tempoGaraInizioS_ = tempoS_;
        garaVista_ = true;
    } else if (!in.inGara) {
        garaVista_ = false;
    }

    // 3) Fine show per durata.
    if (show_.attivo && tempoS_ - show_.tempoInizio >= show_.durata) chiudiShow();

    // 4) SBORDATA (v85c): off-road in attesa fa chiudere uno show periodico
    //    che ha gia' fatto leggere il fumetto; gli show reattivi non si tagliano.
    //    Coerente: uno show che si vede finisce sempre con la sua uscita
    //    (prima Gianni spariva di colpo a meta' scena).
    if (offRoadPending_ && show_.attivo && !(coerente_ && showVisibile()) &&
        show_.origine == OrigineShow::Periodico &&
        tempoS_ - show_.tempoInizio >= cfg_.offRoadTagliaPeriodico) {
        chiudiShow();
    }

    // 5) Rilevamento off-road: >= soglia secondi di fila scatta una volta l'evento.
    //    Ignorato se un crash e' pendente (v87). Non conta come errore subito:
    //    lo decide Escalation (una uscita su due).
    if (in.inGara && in.offRoad && !crashPending_) {
        tempoOffRoadS_ += in.dt;
        if (tempoOffRoadS_ >= cfg_.offRoadSoglia) {
            offRoadPending_ = true;
            tempoOffRoadAttesaS_ = tempoS_; // attesa 5 s prima di servire (v85c SBORDATA)
            // V49 coerente: una sola notifica per uscita (prima una a ogni
            // frame fuori strada: escalation al massimo in pochi frame).
            if (!coerente_ || !uscitaContata_) esc_.notificaUscitaStrada(in.frame);
            uscitaContata_ = true;
            tempoIdleS_ = 0; // "nessun off-road" vale anche per l'inattivita'
        }
    } else if (!in.offRoad) {
        tempoOffRoadS_ = 0;
        uscitaContata_ = false;
    }

    // 6) Inattivita': 10 s senza tasti in gara; una volta per pausa (si riarma
    //    solo con un input). Il fuoco avviene sotto, con tutte le guardie.
    if (!in.inGara) {
        tempoIdleS_ = 0;
    } else if (in.inputAttivo) {
        tempoIdleS_ = 0;
        inattivitaArmata_ = true;
    } else if (tempoIdleS_ < std::numeric_limits<f32>::max()) {
        tempoIdleS_ += in.dt;
    }

    // 7) Crash: priorita' massima, sostituisce qualsiasi show (Gesu' interrompe
    //    chiunque). Fuori gara viene ignorato (menu/demo intatti, regola v87).
    if (crashPending_ || (crashAttesa_ && !scenaOccupata_)) {
        const bool nuovo = crashPending_; // false = Gesu' che aspettava l'uscita dell'UFO
        crashPending_ = false;
        crashAttesa_ = false;
        if (in.inGara) {
            offRoadPending_ = false;
            tempoOffRoadS_ = 0;
            if (coerente_ && nuovo) esc_.notificaCrash(in.frame); // V49: l'incidente e' un errore
            // V49 (19/12): Gesu' prende il posto di chi e' a schermo, ma non
            // arriva subito dopo un altro personaggio (pausa minima).
            // Giro 3: sostituisce solo uno show periodico, e Gesu' non torna di
            // fila a ogni incidente (pausaOkPer).
            // Uno show periodico che non si vede (escalation bassa) si sostituisce.
            const bool sostituisce = show_.attivo && show_.origine == OrigineShow::Periodico &&
                                     esc_.livello() < LIVELLO_PERIODICO_VISTO;
            if (!coerente_ || ((!show_.attivo || sostituisce) && pausaOkPer(Personaggio::Gesu, PAUSA_CRASH_S))) {
                if (coerente_ && scenaOccupata_) crashAttesa_ = true;
                else avviaShow(tempoS_, Personaggio::Gesu, OrigineShow::Crash, fraseCrash());
            }
        }
        ufo_.aggiorna(tempoS_, show_.attivo);
        return show_;
    }

    // Con l'UFO a schermo gli show che si vedono aspettano (Andrea 29/12).
    const bool libera = !coerente_ || !scenaOccupata_;

    // V49 personaggi_fumetti: auto ferma in gara. Solo se il nucleo ha
    // chiamato fermo() (chiave accesa); l'incidente ha la precedenza.
    if (fermoPending_ && libera && (!coerente_ || pausaOk(PAUSA_FERMO_S))) {
        fermoPending_ = false;
        if (in.inGara && !(show_.attivo && show_.origine == OrigineShow::Crash)) {
            const bool gesu = (rotFermo_++ & 1u) != 0u;
            if (gesu)
                avviaShow(tempoS_, Personaggio::Gesu, OrigineShow::Fermo,
                          coerente_ ? pesca(tabelle::ftab, 4)
                                    : sel_.scegli(TabId::Ftab, tabelle::ftab, 4)); // "tutto a posto?
            else
                avviaShow(tempoS_, Personaggio::Gianni, OrigineShow::Fermo, fraseInattivita());
            ufo_.aggiorna(tempoS_, show_.attivo);
            return show_;
        }
    }

    // V49 (Andrea 19/12): dopo una serie di urti di fianco Gianni consiglia.
    // Solo se il nucleo l'ha chiesto (chiave accesa); passa sopra a uno show
    // periodico o a un'uscita di strada, non a un incidente.
    if (urtiPending_ && libera) {
        urtiPending_ = false;
        if (in.inGara && pausaOkPer(Personaggio::Gianni, PAUSA_S) && !(show_.attivo && show_.origine == OrigineShow::Crash)) {
            avviaShow(tempoS_, Personaggio::Gianni, OrigineShow::Urti, pesca(tabelle::atab, 4));
            ufo_.aggiorna(tempoS_, show_.attivo);
            return show_;
        }
    }

    // V49 coerente: l'inattivita' passa sopra a uno show periodico.
    if (coerente_ && libera && in.inGara && inattivitaArmata_ && tempoIdleS_ >= cfg_.inattivitaSoglia &&
        prontoPerShow(tempoS_) && (!show_.attivo || show_.origine == OrigineShow::Periodico) &&
        pausaOk(PAUSA_S)) {
        inattivitaArmata_ = false;
        tempoIdleS_ = 0;
        avviaShow(tempoS_, Personaggio::Gianni, OrigineShow::Inattivita, fraseInattivita());
        ufo_.aggiorna(tempoS_, show_.attivo);
        return show_;
    }

    // 8) Nessun show a schermo, gara in corso, guardie di partenza OK.
    if (!show_.attivo && in.inGara && prontoPerShow(tempoS_) && !ufo_.attivo()) {
        // Con un evento off-road in attesa il cooldown di 0.48 s non vale (v87).
        const bool cooldownOk = (tempoS_ - tempoUltimoShowS_) >= cfg_.cooldownShow;
        if (offRoadPending_ && !pausaOkPer(Personaggio::Gianni, PAUSA_S) &&
            tempoS_ - tempoOffRoadAttesaS_ >= PAUSA_S) {
            offRoadPending_ = false; // V49 19/12: troppo vecchia, si lascia perdere
        } else if (offRoadPending_ && libera && pausaOkPer(Personaggio::Gianni, PAUSA_S) &&
            tempoS_ - tempoOffRoadAttesaS_ >= cfg_.offRoadAttesa) {
            offRoadPending_ = false;
            tempoOffRoadAttesaS_ = 0;
            avviaShow(tempoS_, Personaggio::Gianni, OrigineShow::UscitaStrada,
                      fraseOffRoad());
        } else if (cooldownOk &&
                   tempoS_ - tempoUltimoShowS_ >= prTab(in.stage) &&
                   (esc_.livello() < LIVELLO_PERIODICO_VISTO || (libera && pausaOk(PAUSA_STESSO_S)))) {
            Personaggio p = Personaggio::Nessuno;
            TabId tab = TabId::Ph;
            const u32* ids = tabelle::ptab;
            u32 n = 32;
            frasePeriodica(esc_.livello(), p, tab, ids, n);
            // V49 (19/12): a caso tra l'escalation e le frasi del primo gioco
            // mai usate; Gesu' breve e saggio; Gianni ricorda l'UFO appena passato.
            u32 id = 0;
            if (coerente_ && p == Personaggio::Gianni && ufoVisto_) {
                ufoVisto_ = false;
                id = pesca(tabelle::utab, 2);
            } else if (coerente_ && p == Personaggio::Gianni) {
                // Escalation (Andrea 19/12): al livello 3 solo le frasi dure.
                id = esc_.livello() >= 3 ? pesca(tabelle::g3t, 6, tabelle::g2t, 6)
                                         : pesca(ids, n, tabelle::gextra, 48);
            } else if (coerente_) {
                id = fraseGesu(esc_.livello());
            } else {
                id = sel_.scegli(tab, ids, n);
            }
            avviaShow(tempoS_, p, OrigineShow::Periodico, id);
        } else if (cooldownOk && libera && inattivitaArmata_ &&
                   tempoIdleS_ >= cfg_.inattivitaSoglia && pausaOk(PAUSA_S)) {
            inattivitaArmata_ = false;
            tempoIdleS_ = 0;
            avviaShow(tempoS_, Personaggio::Gianni, OrigineShow::Inattivita,
                      fraseInattivita());
        }
    }

    // 9) UFO: passaggio senza frase; se parte uno show esce in pochi frame.
    ufo_.aggiorna(tempoS_, show_.attivo);
    return show_;
}

} // namespace sgl::gameplay
