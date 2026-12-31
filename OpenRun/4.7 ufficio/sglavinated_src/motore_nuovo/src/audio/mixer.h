// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include <vector>
#include <string>

namespace sgl {

// Quello che la musica sta facendo adesso, letto dal player tracker a ogni
// frame: alimenta l'equalizzatore del menu e i tocchi a ritmo in gara
// (primo passo verso il visualizzatore interattivo).
struct InfoMusica {
    static constexpr i32 MAX_CANALI = 32;
    bool attiva = false;          // un brano .xm sta suonando
    const char* titolo = "";      // nome del brano (playlist.json o titolo del modulo)
    i32 canali = 0;               // canali del modulo
    i32 pattern = 0, riga = 0;    // posizione nel brano
    i32 bpm = 0;
    f32 battito = 0.0f;           // 1 sul primo tempo della battuta, poi cala
    f32 energia = 0.0f;           // volume medio della musica (0..1, smorzato)
    f32 livello[MAX_CANALI] = {}; // 1 quando un canale suona una nota, poi cala
    i32 nota[MAX_CANALI] = {};    // nota che il canale sta suonando (0..119), -1 = muto
};

// Mixer audio int16 stereo, deterministico.
// Suono motore sintetico + musica tracker (.xm di Andrea) suonata da
// libxmp-lite, inclusa nel progetto (terzeparti/): niente da installare.
class Mixer {
public:
    Mixer(u32 sampleRate = 44100);
    ~Mixer();
    Mixer(const Mixer&) = delete;
    Mixer& operator=(const Mixer&) = delete;

    // Aggiunge un brano tracker (.xm, .mod, .s3m) alla radio. Il file resta in
    // memoria; titolo vuoto = nome scritto nel modulo. false se manca o non si legge.
    bool aggiungiBrano(const std::string& path, const std::string& titolo);

    // Seleziona il brano corrente (indice 0-based) e lo fa ripartire. Fuori range: niente.
    void selezionaBrano(i32 indice);

    // Effetto di un urto: botta secca; con clacson = il traffico suona (Andrea 29/10).
    // Anche la musica reagisce (Andrea 07/11): un canale a caso si spegne per
    // un attimo e il brano cala di tono come un nastro schiacciato.
    void suonaUrto(bool clacson) {
        urtoN_ = 0; clacson_ = clacson;
        scuotiMusica(clacson ? URTO_FORZA_TRAFFICO : URTO_FORZA_LEGGERO);
    }

    bool urtoInCorso() const { return urtoN_ >= 0; } // V49 botto_incidente
    // Musica che reagisce alla guida, tutto dal vivo sul .xm che suona.
    // forza 0..1: 1 = incidente (calo di tono lungo, "tape stop" quasi fermo).
    void scuotiMusica(f32 forza);
    // 0 = musica piena, 1 = ovattata (fuori strada, incidente). Il mixer ci
    // arriva in modo graduale, senza scatti.
    void setOvattato(f32 q) { ovattatoVoluto_ = q; }
    // Stridio delle gomme in derapata (Andrea 08/11), 0..1. Sale e scende
    // in modo graduale; non tocca la musica.
    void setSgommata(f32 q) { stridioVoluto_ = q; }
    // Ruote che pattinano in partenza (Andrea 21/12: un suono suo), 0..1.
    void setPattinata(f32 q) { pattinataVoluta_ = q; }
    bool haPattinata() const { return !pattinataCampione_.dati.empty(); }
    // Partenza (Andrea 08/11): bip del conto alla rovescia 3, 2, 1 (via =
    // false) e del START (via = true, un'ottava sopra e piu' lungo). Onda quadra retro.
    void suonaBip(bool via) { bipN_ = 0; bipVia_ = via; }
    // Checkpoint (Andrea 11/11): due note che salgono, passando sotto il portale.
    void suonaCheckpoint() { checkN_ = 0; }
    // Paletto abbattuto (Andrea 31/12: prima sembrava plastica).
    void suonaPaletto() { palettoN_ = 0; }
    // Voce dello sterzo (Andrea 18/11, effetto nuovo): jingle vocale 8 bit
    // (dati/audio/effetti/voce_sterzo.wav) che suona insieme allo stridio.
    // Se sta gia' suonando non riparte da capo. false = file assente: niente voce.
    bool caricaPattinata(const std::string& path); // WAV in giro continuo
    bool caricaStridio(const std::string& path); // WAV in giro continuo, al posto della sintesi
    // Botta e paletto (Andrea 31/12): registrazioni vere, un colpo solo. Senza file: sintesi.
    bool caricaBotta(const std::string& path);
    bool caricaPaletto(const std::string& path);
    bool caricaVoceSterzo(const std::string& path);
    void suonaVoceSterzo() { if (!voceSterzo_.dati.empty() && posVoce_ < 0.0) posVoce_ = 0.0; }
    bool voceSterzoInCorso() const { return posVoce_ >= 0.0; }
    // V49 jingle_radio (Andrea 13/12): "jingle radio tra un brano e l'altro,
    // leggero e dinamico a 8 bit mono, che non appesantisce". Sintetizzato
    // qui (nessun file): fruscio di sintonia + arpeggio a onda quadra, la
    // musica sotto si abbassa e risale. Mai chiamato = audio di sempre.
    void suonaJingleRadio() { jingleN_ = 0; }
    bool jingleRadioInCorso() const { return jingleN_ >= 0; }
    static constexpr f32 JINGLE_DURATA_S = 0.78f;
    // V49 scia_visibile (Andrea 13/12): soffio leggero quando si entra in
    // scia. Rumore filtrato che sale e scende (0.45 s), mono, sintetizzato.
    void suonaScia() { sciaN_ = 0; }
    static constexpr f32 SCIA_DURATA_S = 0.45f;
    // V49 fondi_variabili (Andrea 13/12): splash entrando nel tratto allagato.
    // Rumore che parte aperto e si chiude scendendo (0.6 s), mono, sintetizzato.
    void suonaGuado() { guadoN_ = 0; }
    static constexpr f32 GUADO_DURATA_S = 0.6f;
    // V49 curva_pulita (Andrea 17/12): curva forte tenuta al limite senza
    // ciglio, fuori strada o testacoda. Due note morbide che salgono (una
    // quinta), mono, sintetizzate: solo un effetto nuovo.
    void suonaCurvaPulita() { curvaPulitaN_ = 0; }
    static constexpr f32 CURVA_PULITA_DURATA_S = 0.24f;
    // Musica ferma durante il conto alla rovescia: al ritorno (false) il brano
    // riparte dall'inizio, cosi' la traccia comincia insieme allo START.
    void setMusicaFerma(bool ferma) {
        if (musicaFerma_ && !ferma) avviaBrano();
        musicaFerma_ = ferma;
    }
    bool musicaFerma() const { return musicaFerma_; }

    static constexpr f32 URTO_FORZA_LEGGERO = 0.45f;  // rivale, ciglio
    static constexpr f32 URTO_FORZA_TRAFFICO = 0.7f;  // traffico, cartellone piano
    static constexpr f32 URTO_FORZA_INCIDENTE = 1.0f; // ribaltamento

    // Riempie `out` (interleaved L/R, int16) per `frames` campioni stereo.
    void mix(i16* out, i32 frames, f32 engineRpm);

    void setEnabled(bool e) { enabled_ = e; }
    void setMusicVolume(f32 v) { musicVol_ = v; } // 0.0 - 1.0
    void setEngineVolume(f32 v) { engineVol_ = v; }
    // Motore campionato (Andrea 13/11): accensione.wav, minimo.wav, pieno.wav (mono 16 bit)
    // nella cartella data, tagliati da strumenti_py/taglia_motore.py. false = resta il sintetico.
    bool caricaMotore(const std::string& cartella);

    i32 currentTrack() const { return curTrack_; }
    i32 numTracks() const { return (i32)brani_.size(); }
    const char* titoloBrano(i32 i) const;
    const InfoMusica& info() const { return info_; }

private:
    struct Brano {
        std::vector<u8> dati; // file .xm intero
        std::string titolo;
    };

    void avviaBrano();
    void aggiornaInfo(const i16* musica, i32 frames);

    u32 sampleRate_;        // output: 44100 Hz
    f32 phase_ = 0.0f;      // fase accumulata del suono motore
    // Motore campionato: due giri (minimo e pieno) letti a velocita' variabile e mescolati.
    struct Campione { std::vector<f32> dati; u32 rate = 0; };
    Campione motAcc_, motMin_, motPieno_;
    f64 posAcc_ = -1.0, posMin_ = 0.0, posPieno_ = 0.0; // posAcc_ < 0: accensione ferma
    f32 motLiv_ = 0.0f;     // volume del motore (segue i giri senza scatti)
    f32 motRpm_ = 0.0f;     // giri filtrati (cambio di tono morbido)
    f32 motSpentoS_ = 10.0f; // secondi a motore spento (riaccendendo suona l'accensione)
    f32 motoreCampionato(f32 rpm);
    bool enabled_ = true;
    f32 musicVol_ = 0.65f;
    f32 engineVol_ = 0.35f;

    void* xmp_ = nullptr;   // xmp_context (opaco: xmp.h resta nel .cpp)
    bool suona_ = false;
    std::vector<Brano> brani_;
    i32 curTrack_ = 0;
    std::vector<i16> bufMusica_;
    i32 urtoN_ = -1;        // campioni dall'ultimo urto (-1 = nessuno)
    bool clacson_ = false;
    u32 rumore_ = 0x1234567u;
    f32 sfxUrto();
    i32 rigaPrec_ = -1;
    InfoMusica info_;

    // --- Musica che reagisce (Andrea 07/11) ---
    void renderMusica(i32 frames);         // riempie bufMusica_ con frames campioni stereo
    void aggiornaMute(f32 dt);             // dissolvenza e ritorno del canale spento
    f32 rapportoTono(f32 t) const;         // velocita' di lettura del nastro all'istante t
    std::vector<i16> sorgente_;            // musica di libxmp non ancora letta (L/R)
    f64 letturaPos_ = 0.0;                 // posizione frazionaria in sorgente_ (campioni stereo)
    f32 tonoT_ = -1.0f;                    // secondi dall'inizio del calo (-1 = nastro normale)
    f32 tonoForza_ = 0.0f;
    f32 tonoDurata_ = 0.0f;                // attacco + tenuta + rilascio
    f32 tonoR0_ = 1.0f;                    // velocita' del nastro quando e' partito il calo
    i32 muteCanale_ = -1;                  // canale spento adesso (-1 = nessuno)
    f32 muteS_ = 0.0f;                     // secondi che restano prima di riaccenderlo
    f32 muteVol_ = 100.0f;                 // volume del canale spento/che si riaccende (0..100)
    i32 muteRiga_ = -1;                    // riga quando e' scaduto: si riaccende alla riga dopo
    bool muteRientro_ = false;             // sta tornando su
    u32 caso_ = 0x9E3779B9u;               // generatore per il canale a caso
    f32 ovattatoVoluto_ = 0.0f, ovattato_ = 0.0f;
    f32 filtro_[4] = {};                   // passa-basso a due poli: L1, R1, L2, R2
    // --- Stridio delle gomme (Andrea 08/11) ---
    f32 stridioVoluto_ = 0.0f, stridio_ = 0.0f;
    Campione stridioCampione_;             // registrazione in giro continuo (vuota: sintesi)
    f64 posStridio_ = 0.0;
    f32 pattinataVoluta_ = 0.0f, pattinata_ = 0.0f;
    Campione pattinataCampione_;           // gomme che bruciano a ruote ferme
    f64 posPattinata_ = 0.0;
    f32 stridioBasso_[2] = {}, stridioBanda_[2] = {}; // le due risonanze della sintesi
    f32 stridioDeriva_ = 0.0f;             // il tono sale e scende a caso
    f32 stridioRumore_ = 0.0f;             // rumore filtrato (fruscio dell'asfalto)
    f32 sfxStridio();
    // --- Partenza (Andrea 08/11) ---
    i32 bipN_ = -1;          // campioni dall'inizio del bip (-1 = nessuno)
    bool bipVia_ = false;
    i32 checkN_ = -1;        // campioni dall'inizio del suono di checkpoint
    f32 sfxCheckpoint();
    bool musicaFerma_ = false;
    f32 sfxBip();
    // --- MIG1 D5: paletto che vola ---
    i32 palettoN_ = -1;
    f32 sfxPaletto();
    Campione bottaCampione_, palettoCampione_; // registrazioni (vuote: sintesi)
    // --- Voce dello sterzo (Andrea 18/11) ---
    Campione voceSterzo_;
    f64 posVoce_ = -1.0;     // posizione nel campione (-1 = zitta)
    // --- V49 jingle radio (Andrea 13/12) ---
    i32 jingleN_ = -1;       // campioni dall'inizio del jingle (-1 = zitto)
    u16 jingleLfsr_ = 0xACE1u; // rumore 8 bit della sintonia (deterministico)
    f32 jingleRumore_ = 0.0f;  // campione di rumore tenuto (sample & hold)
    f32 jingleTenuta_ = 0.0f;  // fase del sample & hold
    f32 sfxJingleRadio();
    f32 duckJingle() const;    // 0..1: volume della musica mentre suona il jingle
    // --- V49 soffio della scia (Andrea 13/12) ---
    i32 sciaN_ = -1;            // campioni dall'inizio del soffio (-1 = zitto)
    u16 sciaLfsr_ = 0xB5A3u;    // rumore deterministico
    f32 sciaFiltro_ = 0.0f;     // passa-basso a un polo
    f32 sfxScia();
    // --- V49 splash del guado (Andrea 13/12) ---
    i32 guadoN_ = -1;           // campioni dall'inizio dello splash (-1 = zitto)
    u16 guadoLfsr_ = 0x4E21u;   // rumore deterministico
    f32 guadoFiltro_ = 0.0f;    // passa-basso a un polo
    f32 sfxGuado();
    // --- V49 curva pulita (Andrea 17/12) ---
    i32 curvaPulitaN_ = -1;    // campioni dall'inizio del suono (-1 = zitto)
    f32 sfxCurvaPulita();
};

} // namespace sgl
