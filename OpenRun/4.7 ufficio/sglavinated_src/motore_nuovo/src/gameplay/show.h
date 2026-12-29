// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "gameplay/escalation.h"
#include "gameplay/frasi.h"
#include "gameplay/personaggi.h"
#include "gameplay/ufo.h"

// Show di Gianni e Gesu': trigger, priorita', cooldown, escalation, fumetto.
// Specifica: motore_nuovo/dati/SPEC_GAMEPLAY.md (blocco D).
// Riferimenti di comportamento (non codice): hack v87, HANDOVER.md §0/§2/§4,
// SPEC_personaggi_v74.md §4-§7, dati/show_logica.md.
//
// Interfaccia verso il nucleo (una volta per frame):
//   1. il nucleo riempie StatoGameplayInput con i fatti del frame;
//   2. chiama crash() se c'e' stata una collisione/capottamento;
//   3. chiama aggiorna() e legge il DatiShow restituito (renderer della bolla).
// Deterministico: tempo in secondi con dt (1/frequenzaHz_), tabelle a rotazione
// spiazzate dal seed, nessun orologio di sistema, nessuna dipendenza da SDL.
//
namespace sgl::gameplay {

// Configurazione tutta in dati: i numeri della v87 sono valori di partenza,
// non limiti (SPEC_GAMEPLAY §6: ad es. pr_tab e' un dato, non un vincolo).
// Tutte le durate sono in SECONDI (indipendenti da 50/60 Hz) cosicche' il
// comportamento sia identico a entrambe le frequenze.
struct ShowConfig {
    f32 durataShow           = 4.333333f; // show in secondi (260 frame a 60 Hz)
    f32 cooldownShow         = 0.48f;     // minimo fra due show (24 frame a 50 Hz)
    f32 offRoadSoglia        = 0.16f;     // secondi fuori strada prima del trigger (8 frame a 50 Hz)
    f32 offRoadAttesa        = 5.0f;      // evento off-road in attesa se uno show e' a schermo (250 frame a 50 Hz)
    f32 offRoadTagliaPeriodico = 2.0f;    // show periodico di >= 2 s fa spazio (100 frame a 50 Hz)
    f32 inattivitaSoglia     = 10.0f;     // 10 s senza tasti (500 frame a 50 Hz) (id once per pausa)
    f32 decadimentoErrori    = 12.0f;     // secondi puliti per -1 errore (~20 s)
    f32 minGaraS             = 5.0f;      // guardia: gara avviata da >= 5 s (250 frame a 50 Hz)
    f32 minStageS            = 2.56f;     // guardia dopo il cambio stage (v77: 256 -> 128 frame a 50 Hz)
    f32 bollaAppare          = 0.6f;      // secondi di show in cui appare la bolla (30 frame a 50 Hz)
    f32 bollaNascondiGianni  = 0.6f;      // bolla nascosta con meno di N secondi rimasti
    f32 bollaNascondiGesu    = 1.1f;      // (55 frame a 50 Hz)
    // Intervallo periodico per stage (secondi; v77+: 4.0/3.6/3.3/3.0/2.8 a 50 Hz).
    // Dato: si cambia qui, non nel codice.
    f32 prTab[5] = { 4.0f, 3.6f, 3.3f, 3.0f, 2.8f };
};

// Fatti del frame, passati dal nucleo. Il modulo conta da solo i >= 8 frame
// off-road e i 10 s di inattivita': qui arrivano solo booleani grezzi.
struct StatoGameplayInput {
    u64 frame = 0;          // frame corrente (mantenuto per contatori esterni)
    f32 dt = 0;             // secondi trascorsi dal frame precedente (1/frequenzaHz_)
    i32 stage = 0;          // 0-4 (prTab si satura oltre)
    bool inGara = false;    // gara in corso (no menu, demo, pausa, caricamento)
    bool inputAttivo = false; // almeno un tasto premuto
    bool offRoad = false;   // ruote fuori dalla strada
};

// Stato dello show per il renderer e per i test.
struct DatiShow {
    bool attivo = false;
    Personaggio personaggio = Personaggio::Nessuno;
    OrigineShow origine = OrigineShow::Nessuna;
    u32 idFrase = 0;      // indice in dati/frasi.json
    f32 tempoInizio = 0;  // secondi di avvio dello show
    f32 durata = 0;       // durata dello show in secondi

    f32 tempoRimasto(f32 tempoCorrente) const {
        if (!attivo || tempoCorrente < tempoInizio) return 0;
        const f32 vissuti = tempoCorrente - tempoInizio;
        return (vissuti >= durata) ? 0 : static_cast<f32>(durata - vissuti);
    }
    f32 progresso(f32 tempoCorrente) const {
        if (!attivo || durata == 0) return 0.0f;
        return clamp(static_cast<f32>(tempoCorrente - tempoInizio) /
                     static_cast<f32>(durata), 0.0f, 1.0f);
    }
};

class ShowManager {
public:
    // Andrea 19/12: gli show periodici (senza un motivo di gioco) si vedono
    // solo con l'escalation almeno a 2, cioe' dopo parecchi errori.
    static constexpr i32 LIVELLO_PERIODICO_VISTO = 2;
    explicit ShowManager(u32 seed = 1) { reset(seed); }

    void setConfig(const ShowConfig& c) { cfg_ = c; }
    const ShowConfig& config() const { return cfg_; }
    void setUfoConfig(const UfoConfig& c) { ufo_.setConfig(c); }

    // Nuova partita: azzera tutto (chiamare con lo stesso seed per lo stesso run).
    void reset(u32 seed = 1);

    // Cambio stage: escalation e contatori azzerati, show attivo chiuso.
    void cambiaStage();

    // Il nucleo chiama su collisione/capottamento. Priorita' massima: al prossimo
    // aggiorna() sostituisce qualsiasi show in corso (crash -> sempre Gesu').
    void crash();

    // V49 personaggi_fumetti (Andrea 13/12, "a macchina ferma arriva Gesu'
    // oppure la foglia Gianni, come nella prima versione"): il nucleo chiama
    // una volta quando l'auto resta ferma in gara. Al prossimo aggiorna() parte
    // lo show "fermo" (Gianni con le frasi dell'inattivita', poi Gesu', a turno),
    // sopra a uno show periodico ma mai sopra a quello di un incidente.
    // Mai chiamata = comportamento di sempre.
    void fermo() { fermoPending_ = true; }
    // V49 (19/12): l'auto e' ripartita; una richiesta "fermo" in attesa della
    // pausa minima non serve piu'.
    void ripartito() { fermoPending_ = false; }

    // V49 personaggi_fumetti, show coerenti (Andrea 13/12: "togli le
    // incoerenze logiche di gioco"). Spento = regole di sempre. Acceso:
    // - l'incidente conta come errore per l'escalation (prima solo le uscite);
    // - l'oblio degli errori e' in secondi (decadimentoErrori), non in fotogrammi
    //   (prima 12.0 arrivava come 12 fotogrammi: l'escalation non saliva mai);
    // - "10 s senza tasti -> Gianni" scatta anche sopra uno show periodico
    //   (prima i periodici occupavano sempre la scena e non scattava mai);
    // - un'uscita di strada si conta una volta sola (prima a ogni frame fuori
    //   strada: bastava un'uscita per portare l'escalation al massimo).
    void impostaCoerente(bool c) { coerente_ = c; }
    // V49 (19/12): il nucleo segnala che l'UFO e' passato a schermo; il
    // prossimo Gianni (uscita di strada o periodico) parla dell'UFO.
    void ufoVisto() { ufoVisto_ = true; }
    // V49 (19/12): serie di urti di fianco -> Gianni consigliere (chiave accesa).
    void urtiLaterali() { urtiPending_ = true; }

    // Una scena alla volta (Andrea 29/12: "non vorrei che andassero in
    // conflitto"): il nucleo dice a ogni frame se l'UFO e' a schermo. Finche'
    // c'e', gli show che si vedono aspettano. Per un incidente l'UFO scappa
    // subito (gesuInAttesa) e Gesu' entra appena il cielo e' libero.
    void impostaScenaOccupata(bool o) { scenaOccupata_ = o; }
    bool gesuInAttesa() const { return crashAttesa_; }

    // Avanza di un frame e restituisce lo show attivo (o vuoto).
    const DatiShow& aggiorna(const StatoGameplayInput& in);

    bool showAttivo() const { return show_.attivo; }
    const DatiShow& datiShow() const { return show_; }

    // Bolla di testo: quando deve essere visibile per il renderer (SPEC_GAMEPLAY §5).
    bool bollaVisibile() const;

    // Per altri moduli (effetti colore post-crash, HUD, test).
    i32 livelloEscalation() const { return esc_.livello(); }
    u32 erroriEscalation() const { return esc_.errori(); }

    const Ufo& ufo() const { return ufo_; }

private:
    ShowConfig cfg_{};
    Escalation esc_;
    SelezioneFrasi sel_;
    Ufo ufo_;
    DatiShow show_{};

    f32 tempoS_ = 0;            // secondi di gioco accumulati (aggiornati con dt)
    f32 tempoGaraInizioS_ = 0;  // primi secondi con inGara (per la guardia minGaraS)
    f32 tempoStageS_ = 0;       // secondi dell'ultimo cambio stage
    f32 tempoUltimoShowS_ = 0;  // secondi di fine (o inizio, se primo) ultimo show
    f32 tempoOffRoadS_ = 0;     // secondi consecutivi fuori strada
    f32 tempoIdleS_ = 0;        // secondi consecutivi senza input
    bool offRoadPending_ = false;   // evento off-road in attesa (v85c SBORDATA)
    f32 tempoOffRoadAttesaS_ = 0;   // secondi in cui e' scattato l'evento in attesa
    bool crashPending_ = false;
    bool crashAttesa_ = false;      // Gesu' aspetta che l'UFO sia uscito
    bool scenaOccupata_ = false;    // UFO a schermo (impostaScenaOccupata)
    bool inattivitaArmata_ = false; // serve un input per riarmare (una volta per pausa)
    bool garaVista_ = false;
    u32 rotRampa_ = 0;         // contatore alternanza Gianni/Gesu' ai livelli 1-2
    bool fermoPending_ = false; // V49: show "fermo" richiesto dal nucleo
    bool coerente_ = false;     // V49: regole coerenti (impostaCoerente)
    bool uscitaContata_ = false; // V49 coerente: questa uscita di strada e' gia' contata
    u32 rotFermo_ = 0;          // V49: a turno Gianni (pari) e Gesu' (dispari)
    bool ufoVisto_ = false;     // V49 (19/12): l'UFO e' appena passato a schermo

    void avviaShow(f32 tempoS, Personaggio p, OrigineShow o, u32 idFrase);
    void chiudiShow();
    // Lo show in corso si vede (i periodici a escalation bassa no).
    bool showVisibile() const { return show_.attivo && tempoS_ < fineVistoS_; }

    f32 prTab(i32 stage) const {
        const u32 i = (stage < 0) ? 0u : (static_cast<u32>(stage) < 5u
                        ? static_cast<u32>(stage) : 4u);
        return cfg_.prTab[i];
    }
    bool prontoPerShow(f32 tempoS) const {
        return (tempoS - tempoGaraInizioS_) >= cfg_.minGaraS &&
               (tempoS - tempoStageS_) >= cfg_.minStageS;
    }

    // Scelte frase: crash / off-road / periodico / inattivita'.
    u32 fraseCrash();
    u32 fraseOffRoad() {
        if (coerente_ && ufoVisto_) { ufoVisto_ = false; return pesca(tabelle::utab, 2); }
        if (coerente_) return pesca(tabelle::otab, 32, tabelle::gextra, 48);
        return sel_.scegli(TabId::Otab, tabelle::otab, 32);
    }
    // V49 (Andrea 19/12, "i messaggi devono variare di volta in volta,
    // inaspettatamente"): pesca a caso (seme della gara, replay identico) da
    // una o due tabelle, mai una delle ultime RECENTI frasi dette.
    u32 pesca(const u32* a, u32 na, const u32* b = nullptr, u32 nb = 0);
    u32 fraseGesu(i32 livello);
    static constexpr u32 RECENTI = 12;
    u32 recenti_[RECENTI] = {};
    u32 nRecenti_ = 0;
    u32 rng_ = 1;
    bool urtiPending_ = false;  // V49 (19/12): serie di urti di fianco
    // V49 (Andrea 19/12: "non escano uno dietro l'altro, si affatica la
    // guida"): pausa minima fra la fine di un personaggio e il prossimo.
    static constexpr f32 PAUSA_S = 12.0f;
    static constexpr f32 PAUSA_FERMO_S = 8.0f; // auto ferma: non si guida, basta meno
    static constexpr f32 PAUSA_CRASH_S = 6.0f;
    // Andrea 19/12: lo stesso personaggio non torna di fila prima di 25 s
    // (niente Gesu' quattro volte di seguito a ogni incidente).
    static constexpr f32 PAUSA_STESSO_S = 25.0f;
    f32 fineVistoS_ = -1.0e9f;
    Personaggio ultimoVisto_ = Personaggio::Nessuno;
    bool pausaOk(f32 minimo) const { return !coerente_ || tempoS_ - fineVistoS_ >= minimo; }
    bool pausaOkPer(Personaggio p, f32 minimo) const {
        return pausaOk(minimo) && (!coerente_ || p != ultimoVisto_ || tempoS_ - fineVistoS_ >= PAUSA_STESSO_S);
    }
    u32 fraseInattivita() {
        return coerente_ ? pesca(tabelle::itab, 4) : sel_.scegli(TabId::Itab, tabelle::itab, 4);
    }
    bool parlaGesuPeriodico(i32 livello);
    void frasePeriodica(i32 livello, Personaggio& p, TabId& tab, const u32*& ids,
                        u32& n);
};

} // namespace sgl::gameplay
