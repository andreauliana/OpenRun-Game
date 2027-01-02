// SPDX-License-Identifier: MIT
#pragma once
#include "core/frame_counter.h"
#include "core/rng.h"
#include "core/replay.h"
#include "core/state.h"
#include "road/road.h"
#include "render/framebuffer.h"
#include "render/palette.h"
#include "render/renderer.h"
#include "input/pad.h"
#include "audio/mixer.h"
#include "render/visualizzatore.h"
#include "player/player.h"
#include "gameplay/show.h"
#include "gameplay/disegno_show.h" // scena show: personaggio/fumetto/UFO in px
#include "gameplay/testi_frasi.h"  // testi frasi.json per i fumetti
#include "game/fasi.h"             // blocco R2: macchina a stati di gioco
#include "game/paesaggio.h"        // paesaggio a zone (Andrea 06/11)
#include "render/partenza.h"        // conto alla rovescia della partenza (Andrea 08/11)
#include "render/segnale_personaggi.h" // segnale dei personaggi da fermo (Andrea 11/11)
#include "render/menu_decorato.h"     // V49 menu_decorato: sfondo con gli skyline di Andrea
#include "game/pausa_menu.h"          // V49 V1 pausa_menu: voci CONTINUE/MENU in pausa
#include "game/carattere_rivali.h"    // V49 V2 carattere_rivali: profili aggiuntivi
#include "game/curva_pulita.h"        // V49 V4 curva_pulita: suono di curva tenuta al limite
#include "game/guida_leggibile.h"     // V49 V5 guida_leggibile: stridio e testacoda leggibili
#include "game/scenografia.h"         // V49 V9 scenografia: oggetti in piu' da livello.json (chiave)
#include <array>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// Dichiarazioni anticipate per prova_gate.cpp (definizioni locali statiche
// in prova_gate.cpp; queste dichiarazioni servono solo prima della riga 256).
sgl::i32 leggiFrequenzaHz();
sgl::i32 impostaFrequenzaHzTemporanea(sgl::i32 hz);

namespace sgl {
struct JsonValue; // core/json_mini.h (usato solo in game.cpp)
using gameplay::ShowManager;
using gameplay::DatiShow;
using gameplay::StatoGameplayInput;
using gameplay::Ufo;
using gameplay::DisegnoShow;
using gameplay::TestiFrasi;
using gameplay::ScenaShow;
using gameplay::ShowLayout;

// Gioco: tiene insieme stato, strada, rendering, audio, input e replay.
// E' l'interfaccia usata sia dal runner SDL2 che (in futuro) dal core libretro.
// Deterministico: nessun orologio di sistema, tutto deriva da frame + seed.
class Game {
public:
    static constexpr f32 CARTELLO_INCROCIO_PRIMA = 14000.0f; // cartello di pericolo prima dell'incrocio
    static constexpr i32 AUDIO_FRAME_SAMPLES = 44100 / 60; // campioni per frame a 60 Hz (frequenza di default)

    Game();
    explicit Game(u32 seed);

    // Inizializza il tracciato e lo stato (chiamato una volta all'avvio).
    // livelloId: id della cartella in motore_nuovo/dati/livelli/<id>/ (default "lv_01_neon");
    // legge "cartelloni_sponsor" da <id>/livello.json (tutte le allocazioni qui).
    void init(const std::string& livelloId = "lv_01_neon");

    // Gara a tappe (dati/percorso_gara.json): parte dalla tappa di partenza con
    // gli avversari in griglia; a fine tappa un bivio porta, a sinistra o a
    // destra, alla tappa seguente; una tappa senza rami e' l'arrivo.
    // Senza avviaGara() il livello di init() gira in tondo (test, prove).
    // soloPrimaTappa (corsa singola del menu, Andrea 27/10): stessa partenza,
    // stessi tracciati, rivali e tempo limite della gara, ma senza bivio: la
    // prima tappa finisce con l'arrivo.
    // tappaScelta (Andrea 11/11): la corsa singola puo' partire da un'altra
    // tappa dell'albero (livello scelto nel menu); vuota = la partenza solita.
    bool avviaGara(const std::string& fileTappe = "motore_nuovo/dati/percorso_gara.json",
                   bool soloPrimaTappa = false, const std::string& tappaScelta = "");
    // Livelli dell'albero delle tappe (menu: scelta del livello della corsa singola).
    std::vector<std::string> elencoTappe(const std::string& fileTappe = "motore_nuovo/dati/percorso_gara.json") const;
    bool corsaSingola() const { return corsaSingola_; }
    const std::string& tappaCorrente() const { return tappaId_; }

    // Cartella dati (sglavinated_src) da usare al posto della cartella corrente:
    // serve al core libretro e a chi lancia il gioco da altre cartelle. Prima di init().
    void setRadiceDati(std::string radice) { radiceDati_ = std::move(radice); }

    // Passa gli input del frame corrente (dal runner o dal core libretro).
    void setInput(const Pad& pad);

    // Carica i cartelloni sponsor (chiamato dal runner PRIMA di init(): le
    // posizioni bordo strada vengono fissate durante init()).
    // Ogni sprite e' accompagnato dal suo sponsor_id (catalogo: v. sponsor_loader.h);
    // init() abbina lo sponsor_id di livello.json allo sprite corrispondente.
    void setSponsorSprites(std::vector<std::pair<std::string, Sprite>> sprites);
    // Sprite dello skyline della tappa in corso (DECO1 2a), consegnato dal runner
    // prima di init(); vuoto = cielo piatto. Il core resta senza SDL.
    void setSkylineSprite(Sprite sprite);
    // RIV punto b: consegna gli sprite delle auto rivali (decodati dal runner/test
    // dai raw di png_a_raw.py) prima di init()/avviaGara().
    void setRivaliSprites(std::vector<Sprite> sprites);
    // Traffico comune (Andrea 27/10): sprite dei veicoli civili, prima di avviaGara().
    void setTrafficoSprites(std::vector<Sprite> sprites);
    // Imposta la posa dritta dell'auto del giocatore da fuori (oggi nessuno la usa:
    // le pose di Andrea le carica init). Il Renderer la disegna al
    // posto del rettangolo sintetico. Se manca il raw resta la sagoma sintetica.
    void impostaGiocatoreSprite(Sprite sprite);
    // Numero di cartelloni posizionati bordo strada nella pista corrente.
    size_t numeroCartelloni() const { return cartelloni_.size(); }
    // Oggetti decorativi della tappa (posizioni fisse; per i gate).
    const std::vector<SpriteInstance>& oggettiStrada() const { return oggettiStrada_; }
    // Sola lettura, per la mappa dei percorsi (test/esporta_mappa.cpp, 27/12).
    const std::vector<SpriteInstance>& cartelloni() const { return cartelloni_; }
    const std::vector<SpriteInstance>& oggettiPonte() const { return oggettiTerra_; }
    const std::vector<SpriteInstance>& oggettiViale() const { return lampioni_; }
    const std::vector<SpriteInstance>& oggettiBivioViale() const { return verdeBivio_; }
    const std::vector<f32>& rotatorieZ() const { return isoleZ_; }
    // Tratto a doppia carreggiata del viale; 0 e 0 se il livello non ce l'ha.
    f32 vialeDaZ() const { return viale_.attivo ? vialePienoDa_ : 0.0f; }
    f32 vialeFinoZ() const { return viale_.attivo ? vialePienoFino_ : 0.0f; }
    // Zona del paesaggio alla posizione z (Nessuna se il livello non ha zone).
    Zona zonaPaesaggioAt(f32 z) const {
        if (zonaSeg_.empty()) return Zona::Nessuna;
        const i32 i = road_.indiceSegmento(z);
        return (i >= 0 && i < (i32)zonaSeg_.size()) ? (Zona)zonaSeg_[(size_t)i] : Zona::Nessuna;
    }

    // Traffico comune in gara (Andrea 27/10): pochi veicoli civili lenti nelle
    // corsie, deterministici (seme fisso). x e' laterale in unita' mondo dal
    // centro della carreggiata; al bivio ogni veicolo segue il suo ramo.
    struct Veicolo {
        f32 z = 0.0f;     // posizione nella tappa corrente
        f32 x = 0.0f;     // laterale (unita' mondo)
        f32 passo = 0.0f; // unita' di strada al secondo
        i32 corsia = 1;   // -2, -1 = corsie a sinistra; 1, 2 = a destra (2 solo su strada larga)
        i32 ramo = 1;     // ramo preso al bivio (-1 / +1)
        i32 spriteIdx = -1;
        bool attivo = false;
        f32 passoOra = -1.0f; // V49 coda_traffico: passo tenuto nell'ultimo aggiornamento (-1 = non ancora)
        i32 variante = 0;     // traffico_colori (Andrea 20/12): 0 = colore disegnato, 1..3 = carrozzeria ricolorata
    };
    static constexpr i32 TRAFFICO = 4;
    const Veicolo& veicolo(i32 i) const { return traffico_[i]; }
    // Il giocatore tocca un'auto (avversario o traffico): stesso test del bump.
    bool collisioneConAuto() const { return collisioneRivaleVicino(); }
    // Centro della corsia di un veicolo alla posizione z (unita' mondo).
    f32 xCorsia(i32 corsia, f32 z) const;

    // --- Blocco R2: macchina a stati di gioco ---
    FaseId faseCorrente() const { return fasi_.attuale(); }
    // Dati per la schermata risultati (distanza, tappa, tempo residuo in secondi).
    f32 distanzaKm() const { return km_; }
    i32 numeroTappa() const { return numeroTappa_; }
    f32 tempoResiduoS() const { return tempoResiduoS_; }
    // Derapata in corso 0..1 (Andrea 08/11): per prove e HUD futuri, sola lettura.
    f32 derapata() const { return derapata_; }
    // Prove (Andrea 11/11): sovrasterzo (-1..1), pattinamento (0..1), testacoda in corso.
    f32 sovrasterzo() const { return sovrasterzo_; }
    f32 pattinamento() const { return pattinamento_; }
    bool testacoda() const { return testacodaS_ > 0.0f; }
    bool arrivato() const { return arrivo_; }
    // Posizione del giocatore nella gara (1 = primo). In arrivo riporta la
    // posizione registrata al traguardo (blocco FIN).
    i32 posizioneArrivo() const { return arrivo_ ? posizioneArrivo_ : posizioneGiocatore(); }
    // Dopo il traguardo l'auto frena da sola: secondi da quando e' ferma (-1 = si muove ancora).
    f32 fermoDopoArrivoS() const { return fermoS_; }
    // Memoria delle botte della gara (Andrea 29/10): auto urtate e tocchi del ciglio.
    i32 urtiGara() const { return urtiGara_; }
    // Prove (MIG1 J3): secondi di sbandata rimasti al rivale i (0 = normale).
    f32 rivaleSbandataS(i32 i) const { return i >= 0 && i < RIVALI ? rivali_[i].sbandataS : 0.0f; }
    static constexpr i32 numeroRivali() { return RIVALI; }
    i32 toccateCiglio() const { return toccateCiglio_; }
    // Partenza cinematografica (Andrea 08/11): auto ferme in griglia, gruppi
    // di supporto ai lati, conto alla rovescia 3-2-1-START, poi via tutti
    // insieme con la musica. Il runner e il core libretro la accendono prima
    // di avviaGara(); senza (gate, prove) la gara parte subito come prima.
    void abilitaPartenza(bool on) { partenzaAbilitata_ = on; }
    // Vero mentre si aspetta lo START: auto, rivali, traffico e cronometro fermi.
    bool inPartenza() const { return partenzaT_ >= 0.0f && partenzaT_ < PARTENZA_VIA_S; }
    // Secondi dall'avvio della partenza (-1 = nessuna partenza in corso).
    f32 partenzaS() const { return partenzaT_; }
    // Gruppi di supporto a bordo strada alla partenza (per le prove).
    const std::vector<SpriteInstance>& gruppiSupporto() const { return supporto_; }
    // Apre lo Splash (poi Menu): il runner lo chiama all'avvio, dopo avviaGara().
    // Senza questa chiamata init()/avviaGara() partono subito in Gara (gate, --subito).
    void mostraMenu() { fasi_.cambia(FaseId::Splash, *this); }
    // Voce ESCI del menu: il runner legge il flag e chiude la finestra.
    void richiediUscita() { uscitaRichiesta_ = true; }
    bool uscitaRichiesta() const { return uscitaRichiesta_; }

    // Contatto tra auto (Andrea 29/10). La telecamera sta dietro l'auto del
    // giocatore: a schermo la sua carrozzeria copre le auto tra URTO_Z_MIN e
    // URTO_Z_MAX unita' davanti alla telecamera. Li' due auto si toccano se
    // |dx| < URTO_LARGHEZZA. Prima il contatto era a meno di 120 unita' (sotto
    // la telecamera) e a schermo le auto si attraversavano prima di toccarsi.
    static constexpr f32 URTO_Z_MIN = 750.0f;
    static constexpr f32 URTO_Z_MAX = 1250.0f;
    static constexpr f32 URTO_LARGHEZZA = 240.0f;
    static constexpr f32 INCROCIO_SCALA_AUTO = 3.6f; // auto di traverso agli incroci (game.cpp, auto_visibili.cpp)

    // Classifica d'arrivo (Andrea 29/10): tempo di ognuno sul traguardo,
    // ordinata dal piu' veloce. Vuota finche' il giocatore non arriva.
    struct Classificato {
        const char* nome = "";
        f32 tempoS = 0.0f;
        bool giocatore = false;
    };
    const std::vector<Classificato>& classificaArrivo() const { return classifica_; }
    f32 tempoTotaleS() const { return (f32)frameGara_ / (f32)frequenzaHz_; }

    // Radio: brani tracker (.xm) di dati/audio/playlist.json, uno per il menu e
    // quelli della gara (Andrea 29/10). In gara il tasto R (o Start+B) passa al prossimo.
    void nextBranoRadio() { if (radioInGara_) ++radioGara_; }
    const InfoMusica& musica() const { return mixer_.info(); } // per lo spettro e i tocchi a ritmo
    i32 branoRadio() const { return mixer_.currentTrack(); }    // indice 0-based del brano in corso
    i32 numBraniRadio() const { return mixer_.numTracks(); }    // totale brani caricati (0 se radio assente)

    // Avanza di un frame: logica + audio. Deterministico.
    void update();

    // Disegna il frame corrente nel framebuffer interno.
    void render();
    void impostaColoriMegadrive(bool attivo) { coloriMegadrive_ = attivo; }

    // Scena show del frame corrente (dopo update()): posizioni e visibilita'
    // di personaggio, fumetto e UFO. Finche' mancano gli sprite veri non si
    // disegna (Andrea 06/11), quindi i test la leggono da qui e non dai pixel.
    const ScenaShow& scenaShow() const { return disegnoShow_.scena(); }
    bool ufoDisegnato() const { return ufoDisegnato_; } // V49 personaggi_fumetti (19/12)
    bool personaggioDisegnato() const { return personaggioDisegnato_; } // Gianni/Gesu' a schermo
    i32 ufoX() const { return ufoX_; }

    // Esporta lo stato (per HUD, moduli fx, replay, test).
    const GameState& state() const { return state_; }
    // Frequenza logica (Hz) di dati/config.json: il runner fa un tick ogni 1/frequenza s.
    i32 frequenzaHz() const { return frequenzaHz_; }
    const Road& road() const { return road_; } // tracciato (per i test di percorso)
    const std::vector<SpriteInstance>& traffico() const { return sprites_; } // avversari/traffico del frame
    const Pad& input() const { return input_; }
    Framebuffer& fb() { return fb_; }
    const std::vector<i16>& audio() const { return audioBuf_; } // stereo interleaved

    // Hash del frame: usato dai test di replay (ogni N frame identico su esecuzioni uguali).
    u32 frameHash() const;

private:
    u32 seed_;
    FrameClock clock_;
    Rng rng_;
    Replay replay_;
    Pad input_;
    Road road_;
    Framebuffer fb_;
    Palette pal_;
    Renderer ren_;
    Mixer mixer_;
    Player player_;
    ShowManager showManager_; // gameplay (blocco D): show, escalation, UFO
    DisegnoShow disegnoShow_; // disegno scena show (personaggio, fumetto, UFO) in px
    TestiFrasi testiFrasi_;   // testi frasi.json caricati una volta in init()
    GameState state_;

    const TestiFrasi& testiFrasi() const { return testiFrasi_; }
    std::vector<i16> audioBuf_; // stereo interleaved, riempito ogni update
    // Radio: brani caricati una volta; aggiornaRadio sceglie quello della fase/tappa.
    void caricaMusica();
    void aggiornaRadio();
    bool musicaCaricata_ = false;
    i32 branoMenu_ = -1;      // indice nel mixer del brano del menu (-1 = nessuno)
    i32 primoBranoGara_ = 0;  // i brani della gara vengono dopo
    i32 branoUltimaTappa_ = -1; // playlist "ultima_tappa" (Andrea 16/11): brano della tappa d'arrivo
    i32 numBraniGara_ = 0;     // brani della lista "gara" (a giro)
    i32 radioGara_ = -1;      // avanza a ogni gara e con R / Start+B
    bool radioInGara_ = false;
    void drawMusica(); // spettro e battito in gara
    // Urti con le altre auto (Andrea 29/10): nessuna compenetrazione, urto
    // diverso per il traffico (botta forte, clacson) e per i rivali (sportellata).
    std::vector<i32> spritesFonte_; // parallelo a sprites_ in gara: >= 0 rivale, < 0 traffico (-1 - indice)
    f32 passoFonte(i32 fonte) const;
    void urto(i32 fonte, f32 dx, bool tamponamento);
    f32 urtoEffettoS_ = 0.0f, urtoEffettoDurataS_ = 1.0f;
    bool urtoTraffico_ = false;
    // Memoria delle botte (Andrea 29/10): restano ammaccature sull'auto, il
    // conteggio va nei risultati. Ciglio: il primo tocco rallenta, un altro
    // tocco a velocita' alta mentre si ricorda il primo e' un incidente.
    i32 urtiGara_ = 0, toccateCiglio_ = 0;
    // Sorpasso (Andrea 29/10): la POS dell'HUD si evidenzia per SORPASSO_S secondi.
    i32 posizionePrec_ = 0;
    f32 sorpassoS_ = 0.0f;
    static constexpr f32 SORPASSO_S = 1.0f;
    f32 dallUrtoS_ = -1.0f;      // secondi dall'ultima botta (scintille, lampo)
    i32 latoUrto_ = 0;
    void segnaBotta(i32 lato);
    bool offroadPrec_ = false;
    f32 ciglioMemoriaS_ = 0.0f;  // > 0: il tocco precedente e' ancora "ricordato"
    void toccaCiglio();
    void abbattiPali(f32 zPrima); // paletti del bordo abbattuti (Andrea 06/11 sera)
    // urti_bordo (Andrea 31/12, game/bordo_strada.cpp): paletti che frenano,
    // uscita leggera dalla strada, palazzi e decorazioni solidi.
    bool urtiBordo_ = false;
    f32 contattoPaliS_ = 0.0f, insisteS_ = 0.0f, frenoBordoS_ = 0.0f, uscitaExtra_ = 0.0f;
    f32 vPali_ = 0.0f, rientraS_ = 0.0f; // velocita' lasciata dai paletti presi; rientro piano dopo il tocco
    i32 tocchiPali_ = 0;
    bool palettiGraduali_ = false; // config paletti_graduali (Andrea 1/1)
    bool terzoTocco();
    bool rimbalzoLeggero(i32 lato);
    bool ostacoloToccato_ = false;
    bool bordoAperto(f32 z) const;
    bool uscitaLibera() const;
    bool palettiVicini(f32 z) const;
    bool toccaFilaPaletti(i32 lato) const;
    void urtoCordolo();
    void urtoPaletto();
    void aggiornaBordo(f32 dt);
    f32 fermaSuOstacoli(f32 passo, f32 dt);
    void azzeraBordo() {
        contattoPaliS_ = insisteS_ = frenoBordoS_ = uscitaExtra_ = player_.uscitaExtra = vPali_ = rientraS_ = 0.0f;
        ostacoloToccato_ = false;
    }
    f32 colpiMemoria_ = 0.0f;     // memoria delle sportellate (incidente a COLPI_INCIDENTE)
    f32 serieUrti_ = 0.0f;        // V49 19/12: urti di fianco di fila (Gianni consigliere)
    bool consiglioDato_ = false;  // Gianni ha gia' parlato in questa serie
    static constexpr f32 URTI_CONSIGLIO = 2.0f;
    void urtoDiFianco();
    f32 rientroS_ = -1.0f;        // secondi dal rientro in strada (sobbalzo), -1 = niente
    bool cartelloneToccato_ = false;
    // MIG1 D1: paletto abbattuto in coordinate mondo. Abbattuto a bordo strada
    // (x0) vola di lato e atterra sull'erba (x1), restandoci: scorre via da
    // solo perche' z resta fissa mentre l'auto avanza.
    struct Detrito { f32 t = -1.0f; i32 lato = 1; f32 v = 0.0f; f32 z = 0.0f; f32 x0 = 0.0f; f32 x1 = 0.0f; };
    Detrito detriti_[12];
    void ribalta();
    void liberaRipartenza();
    f32 ciglioRallenta_ = 0.7f;      // config.json ciglio_rallenta
    // V49 VELOCITA (Andrea 13/12): chiavi bool di config.json, spente = come sempre.
    bool bandeLunghe_ = false;       // config.json bande_lunghe (bande da 3 segmenti)
    void disegna();                  // tutto il fotogramma, prima di colori_megadrive
    bool coloriMegadrive_ = false;   // config.json colori_megadrive (512 colori della console)
    bool contagiriPulito_ = false;   // config.json contagiri_pulito (tacche a colore pieno)
    bool paliVariabili_ = false;     // config.json pali_variabili (road/paletti_variabili.h)
    i32 cordoli_ = 0;                // config.json cordoli: "bianchi" 0, "tema" 1, "pieni" 2
    f32 ciglioMemoriaDurataS_ = 6.0f; // config.json ciglio_memoria_s
    f32 ciglioCrashVelocita_ = 0.45f; // config.json ciglio_crash_velocita (frazione della punta)
    std::vector<Classificato> classifica_;
    void calcolaClassifica();
    void scuotiScena(i32 dx, i32 dy);
    std::vector<u32> scossaBuf_;
    Visualizzatore visualizzatore_;
    // Salto sui dossi ad alta velocita' (quota dell'auto sopra la strada, unita' mondo).
    void aggiornaSalto(f32 dt);
    f32 saltoAltezza_ = 0.0f, saltoVY_ = 0.0f;
    f32 saltoQuotaPrec_ = -1e9f, saltoVStradaPrec_ = 0.0f;
    f32 tempoExtraS_ = 0.0f; // avviso "TEMPO EXTRA" dopo un checkpoint
    // Arrivo sulla strada (Andrea 29/10): linea a scacchi, pubblico ai lati
    // dietro le transenne, l'auto frena da sola e si ferma, poi la classifica.
    void preparaArrivo();     // sulla tappa d'arrivo: linea e pubblico
    // Scala dei gruppi di pubblico: a schermo restano grandi uguali qualunque sia
    // la misura del PNG (Andrea 27/12: disegni da 80x52, prima 40x26).
    static f32 scalaPubblico(const Sprite& s) { return 3.3f * 40.0f / (f32)s.width; }
    void caricaSpriteFolla(); // dati/sprite_raw/pubblico/ (PNG in GRAFICA/sprite/pubblico/)
    void frenataArrivo(f32 dt);
    // La strada si disegna e si aggiorna in gara, a fine tempo e sotto i
    // pannelli di fine gara (Andrea 11/11: anche dopo il tempo scaduto, come
    // dopo l'arrivo, cosi' le due fini si somigliano).
    bool scenaStrada() const {
        const FaseId f = fasi_.attuale();
        return f == FaseId::Gara || f == FaseId::FineTempo || f == FaseId::Risultati;
    }
    std::array<Sprite, 4> spriteFolla_; // gruppi a, b x pose giu', su
    // Partenza (Andrea 08/11): le stesse persone dell'arrivo, in capannelli
    // senza transenna (supporto_<a|b>_<relax|parla|esulta>).
    std::array<Sprite, 6> spriteSupporto_;
    std::vector<SpriteInstance> supporto_; // ordinata per worldZ
    void preparaPartenza();
    void aggiornaPartenza(f32 dt);
    bool partenzaAbilitata_ = false;
    f32 partenzaT_ = -1.0f;
    i32 contoPrec_ = -1; // ultimo numero suonato (bip una volta sola)
    // Segnale dei personaggi (Andrea 11/11): fermo in gara per qualche
    // secondo -> cubetti verde/blu e fumetto "..." (render/segnale_personaggi).
    void aggiornaSegnale(f32 dt);
    f32 segnaleFermoS_ = 0.0f; // secondi consecutivi da fermo
    f32 segnaleT_ = 0.0f;      // secondi di animazione del segnale
    f32 segnaleK_ = 0.0f;      // 0..1 comparsa/uscita
    // V49 personaggi_fumetti (Andrea 13/12, chiave di config.json): gli show
    // di Gianni e Gesu' (incidente, uscita di strada, inattivita', auto ferma)
    // si disegnano col fumetto (render/scena_personaggi). Spenta = come sempre:
    // la logica degli show gira uguale e non si disegna nulla.
    bool personaggiFumetti_ = false;
    bool fermoAvvisato_ = false;      // show "fermo" gia' chiesto in questa sosta
    f32 periodicoInizioS_ = -1.0f;    // inizio dell'ultimo show visto
    bool periodicoDisegnabile_ = false; // periodico partito con escalation >= 1
    bool posePersonaggiCercate_ = false;
    f32 vialePienoDa_ = 0.0f, vialePienoFino_ = 1e9f; // viale lv_03: tratto a doppia carreggiata piena
    i32 autoSchermoX_ = 160;          // centro dell'auto sullo schermo (ultimo render)
    Sprite poseGianni_[8];            // pose di Andrea, se ci sono (sprite_raw/personaggi/)
    Sprite poseGesu_[4];
    Sprite ufoFrame_[2];              // UFO (19/12, spec v85c): 2 fotogrammi, sprite_raw/personaggi/ufo/
    bool fumettiItaliano_ = false;    // chiave fumetti_italiano (19/12): testi it1/it2 di frasi.json
    bool ufoDisegnato_ = false;       // UFO disegnato nell'ultimo render
    bool personaggioDisegnato_ = false; // Gianni o Gesu' disegnati nell'ultimo render
    // Andrea 19/12 (game/auto_visibili.cpp): le auto in strada restano visibili
    // anche dove passano personaggio, fumetto o UFO (prima coprivano un rivale
    // davanti e l'urto arrivava senza vederlo).
    void fotoPrimaDelloShow();
    void scansaDaDietro(i32 fonte, f32 worldZ, f32 dx); // auto sotto il bordo dello schermo: si scansa lei
    void autoSopraLoShow();
    std::vector<u32> fotoShow_, fotoDopo_, stratoAuto_;
    std::vector<SpriteInstance> autoStrato_;
    void disegnaUfo();
    void disegnaRaggioUfo(i32 ux, i32 uy, i32 w, i32 h, f32 k, i32 gx, i32 gy, f32 scala);
    // Andrea 20/12: l'UFO rapisce uno del pubblico vero (gruppi agli incroci o
    // all'arrivo), non uno spettatore a caso. Il bersaglio si sceglie all'inizio
    // durante il passaggio; senza pubblico davanti il passaggio e' normale.
    struct BersaglioUfo {
        bool trovato = false, attivo = false, fatto = false, preso = false;
        f32 t0 = 0.0f;                       // ufoGaraS_ all'inizio del rapimento
        f32 x = 0.0f, z = 0.0f, unita = 0.0f; // worldX, worldZ, unita' mondo per pixel di sprite
        bool transenna = false;              // gruppo dell'arrivo, dietro la transenna
        i32 presaX = 0, presaY = 0;          // punto a schermo (a terra) dove viene preso
        f32 scala = 1.0f;                    // pixel di schermo per pixel di sprite
    };
    BersaglioUfo ufoBersaglio_;
    bool cercaBersaglioUfo();
    bool pubblicoDavantiUfo() const;
    // Andrea 29/12: imprevisto, non a orario. A ogni gruppo di pubblico in arrivo
    // si sorteggia (1 su UFO_CASO_SU); 1 passaggio su UFO_VUOTO_SU non rapisce.
    void aggiornaSorpresaUfo(f32 dt, bool showVisto);
    f32 ufoPausaS_ = 0.0f;         // secondi prima che possa (ri)passare
    bool ufoPubblicoPrima_ = false; // al frame prima c'era gia' pubblico in arrivo
    bool ufoChiamato_ = false;     // prove: passa di sicuro al prossimo pubblico
    bool ufoPassaEBasta_ = false;  // questo passaggio non rapisce nessuno
    static constexpr f32 UFO_PAUSA_S = 30.0f;   // pausa minima fra due passaggi
    static constexpr u32 UFO_CASO_SU = 2;
    static constexpr u32 UFO_VUOTO_SU = 12;
    static constexpr f32 UFO_V_MIN = 12000.0f;  // unita'/s: piu' piano di cosi' non parte
    static constexpr f32 UFO_TIRO = 11000.0f;   // distanza a cui il raggio prende
    bool puntoBersaglioUfo(i32& gx, i32& gy, f32& scala) const;
    Sprite spriteRapito_[2];                    // l'omino: fuma, rapito (sprite_raw/pubblico/rapito_*)
    static constexpr f32 RAPITO_POSTO_PX = 14.0f;  // posto libero a destra del centro del gruppo
    static constexpr f32 TRANSENNA_PX = 13.0f;     // altezza della transenna nello sprite 80x52
    static constexpr f32 RAPITO_SCALA_MAX = 1.0f;
    static constexpr f32 RAPITO_SCALA_SU = 0.9f;   // quanto e' grande quando sale nel raggio
    bool ufoRapisce_ = false;         // chiave ufo_rapisce (19/12): raggio traente sul pubblico
    gameplay::Ufo ufoVisivo_;         // UFO da vedere: segue solo gli show disegnati
    f32 ufoGaraS_ = 0.0f;             // secondi di gara per l'UFO (da init)
    i32 ufoX_ = 0;                    // x dell'UFO nell'ultimo render (prove)
    static constexpr f32 UFO_PRIMO_S = 8.0f;       // mai prima di 8 s dal via
    static constexpr i32 UFO_Y = 40;               // quota (px) del bordo alto
    static constexpr f32 UFO_FUGA_ACCEL = 2400.0f; // px/s^2 verso sinistra in fuga
    static constexpr f32 UFO_FUGA_SALITA = 60.0f;  // px/s verso l'alto in fuga
    // ufo_rapisce: tratto del passaggio in cui rapisce e quanto scende.
    // Andrea 20/12: parte quando c'e' pubblico davanti, fra CERCA_DA e CERCA_A
    // del passaggio, e dura RAPIMENTO_S (come il tratto fisso di prima).
    static constexpr f32 RAPIMENTO_CERCA_DA = 0.12f, RAPIMENTO_CERCA_A = 0.70f;
    static constexpr f32 RAPIMENTO_S = 1.3f;
    static constexpr f32 UFO_PICCHIATA_PX = 22.0f;
    void preparaPersonaggiFumetti();
    bool disegnaShowPersonaggi();     // true se ha disegnato uno show
public:
    // Come la chiave "personaggi_fumetti", per i gate (dopo init()).
    void impostaPersonaggiFumetti(bool attivi);
    void impostaUfoRapisce(bool s) { ufoRapisce_ = s; } // chiave ufo_rapisce (prove)
    void chiamaUfo() { ufoChiamato_ = true; }            // passa di sicuro al prossimo pubblico (prove)
    bool personaggiFumetti() const { return personaggiFumetti_; }
    // Per i gate: livello di escalation (0-3) e show in corso.
    i32 livelloEscalationShow() const { return showManager_.livelloEscalation(); }
    const DatiShow& showInCorso() const { return showManager_.datiShow(); }

    // V49 menu (Andrea 13/12): chiavi "menu_decorato" (sfondo con lo skyline
    // della route), "menu_radio" (voce OPENRUN RADIO: si sceglie il brano nel
    // menu e la gara parte con quello) e "jingle_radio" (jingle 8 bit tra un
    // brano e l'altro). Spente = menu e radio di sempre.
    bool menuDecorato() const { return menuDecorato_ && sfondoMenu_.pronto(); }
    bool menuRadio() const { return menuRadio_ && mixer_.numTracks() > 0; }
    void impostaRouteMenu(i32 route) { routeMenu_ = route; }
    void radioMenuPasso(i32 passo);            // LEFT/RIGHT sulla voce radio
    const char* titoloRadioMenu() const;       // brano che si sente nel menu
    void impostaMenuV49(bool decorato, bool radio, bool jingle); // come le chiavi, per i gate
    void impostaAudioV49(bool wickedChiara, bool botto) { voceWickedChiara_ = wickedChiara; bottoIncidente_ = botto; }
    void impostaCameraMobile(bool c) { cameraMobile_ = c; road_.impostaCameraMobile(c); }
    void impostaPubblicoIncroci(bool p) { pubblicoIncroci_ = p; preparaPubblicoIncroci(); }
    void impostaEffettiRivali(bool e) { effettiRivali_ = e; preparaEffettiRivali(); }
    void impostaRivaleFuori(bool si) { rivaleFuori_ = si; }
    void impostaUrtiRivali(bool si) { urtiRivali_ = si; }
    void impostaSciaVisibile(bool v) { sciaVisibile_ = v; }
    bool curveImpegnative() const { return curveImpegnative_; } // per i piloti dei test
    void impostaCurvaPulita(bool c) { curvaPulita_ = c; } // V49 V4: chiave accesa senza toccare config.json
    void impostaGuidaLeggibile(bool c) { guidaLeggibile_ = c; } // V49 V5: come la chiave
    void impostaCarattereRivali(bool c); // V51 U6: come la chiave, senza toccare config.json
    void impostaUrtiLeggibili(bool c) { urtiLeggibili_ = c; } // V51 U4a: come la chiave
    void impostaUrtiASchermo(bool c) { urtiASchermo_ = c; }   // V51 U4b: come la chiave
    void impostaUrtiTraRivali(bool c) { urtiTraRivali_ = c; } // V52 S1: come la chiave
    void impostaDannoATempo(bool c) { dannoATempo_ = c; }     // come la chiave
    void impostaCieloMusica(bool c) { cieloMusica_ = c; ren_.impostaCieloMusica(c); } // V49 V6: come la chiave
    // Andrea 20/12 (video OutRun "finto 3D"): come le chiavi di config.
    void impostaPalazziProfondi(bool c) { palazziProfondi_ = c; ren_.impostaPalazziProfondi(c); }
    void impostaTrafficoColori(bool c) { trafficoColori_ = c; }
    // Sprite di traffico (originali, poi VARIANTI_TRAFFICO varianti per ognuno): per i fogli di prova.
    const Sprite* spriteTraffico(i32 i) const { return ren_.trafficoSprite(i); }
    // V49 V9: come la chiave, ma da chiamare PRIMA di init (la disposizione
    // degli oggetti avviene al caricamento del livello).
    void impostaScenografia(bool c) { scenografia_ = c; scenografiaForzata_ = true; }
    void impostaFondiVariabili(bool f) { fondiVariabili_ = f; ren_.impostaFondiVariabili(f); }
    void impostaFondiCitta(bool lastricato, bool guado) {
        fondiLastricato_ = lastricato; fondiGuado_ = guado; ren_.impostaFondiCitta(lastricato, guado);
    }
    void impostaPontiCinema(bool p) { pontiCinema_ = p; ren_.impostaPontiCinema(p); }
    void impostaCittaViva(bool c) { cittaViva_ = c; } // vale dal prossimo caricaLivello (tracciato)
    void impostaCodaTraffico(bool c) { codaTraffico_ = c; }
    bool nelGuado() const { return nelGuado_; } // V49 fondi_variabili: ruote nel tratto allagato
    i32 rivaliMandatiFuori() const { return rivaliFuori_; } // V49 rivale_fuori: in questa gara
    i32 botteAiRivali() const { i32 n = 0; for (const Rivale& r : rivali_) n += r.urti; return n; } // per i gate
    const std::vector<SpriteInstance>& pubblicoIncroci() const { return pubblicoIncrocio_; }
private:
    bool menuDecorato_ = false, menuRadio_ = false, jingleRadio_ = false;
    SfondoMenu sfondoMenu_;
    i32 routeMenu_ = -1; // -1 = fondo semplice; >= 0 anteprima della route (SINGLE RACE)
    i32 sceltaRadio_ = -1;          // brano scelto nel menu (-1 = nessuno: radio di sempre)
    bool radioScelta_ = false;      // la gara in corso parte col brano scelto
    i32 tappaScelta_ = 0, radioGaraScelta_ = 0; // finche' non cambiano (tappa o tasto R)
    void preparaSfondoMenu();
private:

    std::vector<SpriteInstance> folla_; // ordinata per worldZ
    f32 arrivoS_ = 0.0f;      // secondi dal traguardo
    f32 fermoS_ = -1.0f;      // secondi da fermo dopo il traguardo
    f32 velocitaArrivo_ = 0.0f;
    std::vector<SpriteInstance> sprites_; // traffico base (placeholder)
    // Cartelloni sponsor: gli sprite sono di proprieta' del Renderer
    // (setSponsorSprites li registra li); qui si tengono solo gli indici.
    std::vector<i32> sponsorSpriteIdx_;   // indice per ren_.sponsorSprite() (caricati una volta)
    std::vector<std::string> sponsorId_;  // sponsorId_[i] e' l'id di sponsorSpriteIdx_[i] (per abbinare livello.json)
    Sprite skylineSprite_;                // skyline della tappa in corso (DECO1 2a), svuotato dopo caricaLivello
    std::vector<SpriteInstance> cartelloni_;   // posizioni bordo strada fissate in init(), nessun alloc dopo
    // Ordina cartelloni e oggetti per worldZ (dopo ogni caricamento) e prenota scenaSprites_.
    void ordinaSpriteFissi();
    // Aggiunge a scenaSprites_ gli sprite fissi nel tratto visibile davanti all'auto.
    void aggiungiVisibili(const std::vector<SpriteInstance>& fissi);
    i32 idxFrecce_[4] = {-1, -1, -1, -1}; // cartelli delle curve: sempre a colori pieni
    std::vector<SpriteInstance> scenaSprites_; // riutilizzato per merge traffico + cartelloni
    std::vector<SpriteInstance> oggettiStrada_; // oggetti bordo strada (DECO1 2c), posizioni fisse
    std::vector<SpriteInstance> oggettiTerra_;  // sul terreno basso del ponte (Andrea 07/11), li disegna drawRoad
    bool inCollision_ = false; // fronte di salita collisione giocatore/traffico
    bool trafficoAttivo_ = true; // traffico sintetico visibile e collisioni nel percorso
    bool playerFlipping_ = false;
    // Sollevamento dell'auto vicino alla velocita' massima, sui rettilinei
    // (livello.json moduli_fx.sollevamento_auto_alta_velocita).
    // Passaggio assistito al bivio: 0 = guida normale, 1 = assistenza piena.
    // Sale entrando nel bivio e cala piano a inizio tappa nuova.
    f32 assistenzaBivio_ = 0.0f;
    // Ramo seguito a scelta aperta (-1/+1, 0 = nessuno) con isteresi: cambia
    // solo se l'auto e' chiaramente piu' vicina all'altro ramo (prova Andrea 27/10).
    i32 ramoProvvisorio_ = 0;
    // Sterzo del giocatore al bivio: -1 sinistra, +1 destra, 0 nessuno o entrambi.
    i32 sterzoBivio() const {
        const bool sx = (input_.held & Pad::Left) != 0, dx = (input_.held & Pad::Right) != 0;
        return sx == dx ? 0 : (sx ? -1 : 1);
    }
    f32 centroRamoPrec_ = 0.0f; // centro del ramo seguito al frame prima (l'auto si muove con lui)
    f32 playerXIncidente_ = 0.0f; // x al momento del ribaltamento (ramo su cui ripartire al bivio)
    bool sollevamentoAttivo_ = false;
    f32 sollevamento_ = 0.0f;      // 0..1, segue l'obiettivo con un ritardo
    f32 sollevamentoFaseS_ = 0.0f; // tempo per l'ondeggio mentre l'auto e' sollevata
    // Animazioni dell'auto (Andrea 07/11): razzo alla punta, sgommata in curva,
    // atterraggio dei salti. Solo grafica, non toccano la guida.
    f32 razzoAttesaS_ = 0.0f;      // secondi passati alla punta in rettilineo
    f32 sgommata_ = 0.0f;          // 0..1, segue l'obiettivo con un ritardo
    i32 latoSgommata_ = 0;         // lato esterno della curva
    // Derapata (Andrea 08/11): curva forte, sterzo pieno dentro, velocita'
    // alta: le gomme strisciano e fanno da contrappeso (meno spinta fuori,
    // un po' di velocita' persa). Questa invece tocca la guida.
    f32 derapata_ = 0.0f;          // 0..1, segue l'obiettivo con un ritardo
    // Sovrasterzo, testacoda, pattinamento e partenza (Andrea 11/11).
    f32 sovrasterzo_ = 0.0f;       // angolo della coda -1..1 (+ = muso a destra)
    // Centrifuga (Andrea 18/11): in curva veloce, sterzo mollato, l'auto
    // scivola verso l'esterno (0..1); arrivando al bordo cosi' e' incidente.
    f32 centrifuga_ = 0.0f;
    f32 sciolto_ = 0.0f;           // 0..1: sterzo mollato in curva (game/curve_impegnative.h)
    f32 avvisoPareggio_ = 0.0f;    // 0..1: stridio leggero vicino alla velocita' giusta della curva
    // Voce dello sterzo (Andrea 18/11): parte quando le gomme cominciano a
    // stridere sterzando forte; si riarma solo quando lo stridio si spegne.
    bool voceSterzoArmata_ = true;
    bool voceWickedChiara_ = false; // V49: voce a regola fissa (vedi WICKED_* in game.cpp)
    f32 sgommataTenutaS_ = 0.0f;    // V49: secondi di sgommata tenuta al limite
    bool bottoIncidente_ = false;   // V49: ogni incidente suona la botta
    bool cameraMobile_ = false;     // V49: orizzonte piu' mobile (road/camera_mobile.cpp)
    bool pubblicoIncroci_ = false;  // V49: gruppi riciclati agli incroci (game/pubblico_incroci.cpp)
    std::vector<SpriteInstance> pubblicoIncrocio_; // ordinata per worldZ
    f32 voceSterzoAttesaS_ = 0.0f; // secondi prima che possa ripartire
    Rng rndVoce_{0x2545F491u};     // tiro a sorte (mai riseminato: scorre tra le gare) della voce (evento raro, Andrea 18/11)
    f32 posaLivello_ = 0.0f;       // posa mostrata, -4..4: passa per le pose di mezzo (sx2/dx2)
    i32 latoSovra_ = 1;            // lato verso cui punta il muso (interno della curva)
    f32 testacodaS_ = 0.0f;        // secondi di testacoda rimasti
    f32 pattinamento_ = 0.0f;      // 0..1 ruote dietro che girano a vuoto
    f32 giriGriglia_ = 0.0f;       // 0..1 giri del motore in griglia
    bool grigliaPrec_ = false;     // il frame prima si era in griglia
    f32 lancioS_ = -1.0f;          // secondi dallo START (-1 = partenza finita)
    f32 lancioPresa_ = 1.0f;       // aderenza della partenza 0..1 (motore seduto < 1)
    void avviaLancio(f32 giri);
    f32 saltoMaxAltezza_ = 0.0f;   // quota massima del salto in corso
    f32 atterraggioS_ = -1.0f;     // secondi dall'ultimo atterraggio (< 0 = nessuno)
    f32 forzaAtterraggio_ = 0.0f;  // 0..1 altezza del salto appena finito
    u32 playerFlipFrame_ = 0;
    u32 offroadFrames_ = 0;
    bool playerBump_ = false;     // stato di bump dopo urto con un avversario (nessun ribaltamento)
    f32 playerBumpTimer_ = 0.0f;  // tempo restante del bump (secondi)
    f32 playerBumpSpintaX_ = 0.0f; // spinta laterale residua del bump (unita'/s)
    f32 sterzoPrec_ = 0.0f;        // MIG1 D2: sterzo del frame precedente (colpo rapido in affiancata)
    static constexpr f32 FLIP_ANIMATION_S = 1.5f;    // durata ribaltamento in secondi (indipendente dalla frequenza)
    static constexpr f32 OFFROAD_CRASH_S = 2.0f;     // secondi fuori strada prima del ribaltamento

    // Dati cartelloni da livello.json (letto una volta in init).
    // radice: livello.json gia' analizzato (nullptr se il file manca o non e' valido).
    // segmentoOccupato (dimensione nSeg del tracciato) viene segnato true per i
    // segmenti che ricevono un cartellone esplicito dal file.
    bool leggiCartelloniDaFile(const JsonValue* radice, std::vector<bool>& segmentoOccupato);
    // Segmenti del tracciato da livello.json (campo "segmenti"): curva/collina/lunghezza.
    // Ritorna false se il file e' illeggibile o il campo manca/vuoto (init usa il fallback).
    bool leggiSegmentiDaFile(const JsonValue* radice, std::vector<Road::SegmentDesc>& out) const;
    // Percorso di un file dati: relativo alla cartella corrente oppure a radiceDati_.
    std::string percorsoDati(const std::string& relativo) const;
    std::string radiceDati_; // vuota = cartella corrente (runner), es. sglavinated_src
    i32 risolviSponsorSprite(const std::string& sponsorId) const;
    i32 sponsorDelLivello(Rng& rnd) const; // indice in sponsorSpriteIdx_, solo fra gli sponsor della tappa

    // Accessori verso renderer/HUD/fx (dati show, nessun testo qui).
    const DatiShow& showDati() const { return showManager_.datiShow(); }
    bool showAttivo() const { return showManager_.showAttivo(); }
    i32 livelloEscalation() const { return showManager_.livelloEscalation(); }
    const Ufo& ufoDati() const { return showManager_.ufo(); }

    void spawnTraffic();
    bool collisioneOggettiVicini() const;
    bool collisioneRivaleVicino() const;   // RIV: contatto con un avversario (bump, non ribaltamento)
    // urti_a_schermo (game/urti_schermo.cpp): distanza laterale fra le auto dove si vedono.
    static constexpr f32 CURVA_DERIVA_SCHERMO = 140.0f; // Andrea 07/11: scivolata visiva verso l'esterno in curva (unita' di offsetX)
    f32 curvaMediaAuto() const;
    f32 forzaCurvaSchermo() const;
    // Visti dove sono davvero, 240 fa urtare con molta meno strada libera di prima
    // (a 300 dal centro l'auto si vede a 380): con URTO_LARGHEZZA_VISTA il passaggio
    // resta largo quanto prima e le carrozzerie si toccano bene quando c'e' la botta.
    static constexpr f32 URTO_LARGHEZZA_VISTA = 180.0f;
    f32 larghezzaUrto() const { return urtiASchermo_ ? URTO_LARGHEZZA_VISTA : URTO_LARGHEZZA; }
    f32 xAutoVista(f32 zRel) const;              // x di strada dove si vede l'auto del giocatore
    f32 dxUrto(f32 worldX, f32 zRel) const;      // a chiave spenta: worldX - player_.x
    f32 dxUrto(const SpriteInstance& s) const;
    f32 scartoPerDx(f32 manca, f32 zRel) const;
    bool collisioneCartelloneVicino() const; // RIV: contatto con un cartellone bordo strada (nessun ribaltamento)

    // Blocco R2: logica separata per fase di guida e fase di menu.
    void aggiornaGuida(f32 dt);
    void aggiornaMenu(f32 dt);

    // Tracciato, cartelloni e tema di una tappa (senza toccare auto e show).
    void caricaLivello(const std::string& livelloId); // tutti i passi, di seguito
    static constexpr i32 PASSI_LIVELLO = 6;
    void caricaLivelloPasso(const std::string& livelloId, i32 passo);
    void caricaTracciato(const std::string& livelloId); // livello.json, strada, cartelloni, skyline
    void sistemaOggettiStrada(const std::string& livelloId); // larghezza strada, distanze
    f32 msLivello_ = 0.0f; // ms di caricamento sommati fra i passi (log)
    void leggiTemaDaFile(const JsonValue* radice);
    void leggiHud(); // dati/ui/hud.json -> Renderer (una volta)
    void caricaOggettiStrada(const std::string& livelloId); // DECO1 2c: carica sprite oggetti bordo strada
    // V49 V9: registra gli sprite del campo "scenografia" e li dispone (solo
    // con la chiave accesa; vedi game/scenografia.h).
    void caricaScenografia(const std::string& livelloId);
    // Paesaggio a zone (Andrea 06/11): livello.json "paesaggio" (paesaggio.h).
    void leggiPaesaggio(const JsonValue* radice);
    bool paesaggioAttivo_ = false;
    Zona paesaggioBase_ = Zona::Aperto;
    std::map<std::string, Zona> paesaggioTratti_;        // "tratto" o "tratto#n" -> zona
    std::array<std::vector<std::string>, 4> paesaggioPezzi_; // id: ciuffi, cespugli, alberi, edifici
    f32 paesaggioDensitaAlberi_ = 1.0f;
    // Ritocchi di Andrea sulla mappa dei percorsi (29/12, game/ritocchi.cpp):
    // ritocchi.json del livello al posto delle posizioni a caso, solo nel suo tratto.
    void leggiSole(const JsonValue* radice); // blocco "sole" di livello.json (game/notte.cpp)
    void separaIngombri(const std::string& livelloId); // niente oggetti dentro palazzi o altri oggetti (game/ingombri.cpp)
    void applicaRitocchi(const std::string& livelloId);
    const Sprite* spriteOggetto(const std::string& nome) const;
    const Sprite* spriteViale(const std::string& nome) const;   // game/viale.cpp
    static bool vialeCasa(const std::string& nome);             // casa, condominio o capannone
    std::vector<std::string> pezziPerRuolo(size_t ruolo) const; // nomi in paesaggioPezzi_
    std::map<std::string, i32> oggettoPerNome_;                 // sprite del livello registrati nel Renderer
    f32 ritocchiDa_ = 0.0f, ritocchiA_ = 0.0f;                  // tratto coperto (z), vuoto senza file
    std::vector<u8> zonaSeg_;                              // zona di ogni segmento della Road
    i32 tempoLimiteTappaS_ = 60; // tempo_limite_s della tappa caricata
    // Tempo extra entrando in una tappa nuova = tempo_limite_s della tappa *
    // tempo_extra_fattore (config.json; Andrea 08/11: +tempo pieno era troppo generoso;
    // 0.8 con tempi delle tappe stretti, vedi REGOLE_AUTO_GIOCATORE.md "Tempi").
    f32 tempoExtraFattore_ = 0.8f;
    i32 tempoBonusS_ = 0; // secondi aggiunti all'ultimo cambio di tappa ("+N" a schermo)
    f32 tempoResiduoS_ = 0.0f;   // tempo rimasto in gara (secondi, frequenza indipendente)
    bool tempoScaduto_ = false;
    i32 frequenzaHz_ = 60;       // frequenza logica (Hz), letta da dati/config.json
f32 transizioneTemaS_ = 1.0f; // durata transizione graduale tema tra tappe (secondi, dati/config.json)
    // RIV (Andrea 27/10): contatto con un avversario = bump, non ribaltamento.
    f32 bumpRallentaFattore_ = 0.85f; // fattore velocita' dopo urto con rivale (0.85 = -15%, config.json)
    f32 bumpDurataS_ = 1.0f;          // durata stato bump (secondi, config.json)
    f32 bumpSpintaLaterale_ = 200.0f; // spinta laterale urto rivale (unita'/s, config.json)
    f32 km_ = 0.0f;              // distanza percorsa (contachilometri dell'HUD)
    f32 tempoGiocoS_ = 0;        // secondi di gioco accumulati (frequenza indipendente)
    std::vector<std::string> sponsorLivello_; // sponsor ammessi nella tappa (tema_grafico.sponsor); vuoto = tutti

    // Tema grafico della tappa (tema_grafico di livello.json): id del catalogo
    // dello skyline sopra l'orizzonte e degli oggetti a bordo strada. Letto una
    // volta in leggiTemaDaFile(); i sprite veri si disegnano quando @grafico
    // consegna le conversioni raw e il renderer le aggancia (DECO1 punto 1/2).
    std::string skylineId_;               // tema_grafico.skyline
    std::vector<std::string> oggettiBordoStrada_; // tema_grafico.oggetti_bordo_strada

    const std::string& skylineId() const { return skylineId_; }
    const std::vector<std::string>& oggettiBordoStrada() const { return oggettiBordoStrada_; }

    // --- Gara a tappe ---
    struct Tappa {
        std::string id, sinistra, destra; // rami vuoti = arrivo
    };
    static constexpr i32 RIVALE_MAX_TAPPE = 8; // profondita' massima del percorso di un rivale
    // MIG1 D3: carattere del rivale (seme fisso, deterministico).
    enum CarattereRivale : i32 {
        RIV_CAR_NORMALE = 0,
        RIV_CAR_AGGRESSIVO = 1,   // chiude la traiettoria
        RIV_CAR_PRUDENTE = 2,     // tiene piu' distanza
        RIV_CAR_VENDICATIVO = 3,  // dopo una sportellata del giocatore lo cerca
        RIV_CAR_SBAGLIA_CURVA = 4 // ogni tanto sbaglia in curva
    };
    struct Rivale {
        f32 progresso = 0.0f; // distanza percorsa dalla partenza (tutte le tappe)
        f32 oltreArrivo = 0.0f; // strada fatta dopo il traguardo (Andrea 16/11: resta visibile oltre la linea)
        f32 x = 0.0f, xObiettivo = 0.0f; // posizione nella corsia
        f32 passo = 0.0f, passoMax = 0.0f; // velocita' in unita' di strada al secondo
        i32 ramo = 1;   // ramo preso ai bivi (-1 sinistra, +1 destra)
        i32 colore = 9; // indice di palette della sagoma (solo sagoma sintetica)
        f32 bravura = 1.0f; // bravura propria (0.92..1.08, seme fisso), scala passoMax
        i32 spriteIdx = -1; // indice sprite rivale in Renderer (RIV punto b), -1 = rettangolo sintetico
        f32 ritmoFase = 0.0f, ritmoVel = 0.2f; // ritmo proprio: un po' piu' veloce o lento nel tempo
        // RIV punto 1 (05/11): ogni rivale ha il suo percorso nell'albero delle
        // tappe, scelto dal seme. Fuori dalla tappa del giocatore non si vede
        // (non guida la strada caricata); registra il proprio tempo d'arrivo.
        i32 percorso[RIVALE_MAX_TAPPE] = {};      // indici in tappe_
        i32 ramiPercorso[RIVALE_MAX_TAPPE] = {};  // ramo scelto per passare alla tappa k+1
        i32 nPercorso = 0;
        i32 passoPercorso = 0;     // indice in percorso[] della tappa corrente
        f32 progressoTappa = 0.0f; // distanza percorsa dentro la tappa corrente
        f32 tempoArrivoS = -1.0f;  // tempo totale al traguardo (s), -1 = ancora in corsa
        // Triangolo sopra il rivale (Andrea 05/11 sera): non sempre acceso, solo
        // alla partenza e per qualche secondo quando il rivale arriva vicino.
        f32 segnalinoS = 0.0f; // secondi rimasti di triangolo acceso
        bool vicino = false;   // era gia' vicino al frame prima (accende solo all'ingresso)
        i32 urti = 0;          // botte ricevute dal giocatore (memoria dei danni, Andrea 06/11 sera)
        f32 koS = 0.0f;        // secondi di KO rimasti (alla 4a botta)
        f32 sbandataS = 0.0f;  // MIG1 D2: secondi di sbandata dopo sportellata (~5 s poi torna normale)
        // Spunto alla partenza (Andrea 08/11): tutti partono insieme allo
        // START, ma ognuno accelera col suo tempo (s per ~63% della punta),
        // cosi' all'inizio il gruppo e' vicino e poi si sgrana.
        f32 spuntoS = 2.0f;
        // Partenza (Andrea 11/11): ogni rivale ha il suo spunto allo START.
        f32 lancioQ = 1.0f;        // aderenza della partenza (0.4 pattina .. 1.1 perfetta)
        f32 lancioPattinaS = 0.0f; // secondi di ruote a vuoto dopo lo START
        f32 lancioRitardoS = 0.0f; // riflessi: quanto tarda a partire
        f32 vLancio = 0.0f;        // velocita' della partenza (unita' del giocatore)
        i32 carattere = RIV_CAR_NORMALE; // MIG1 D3
        f32 vendettaS = 0.0f;            // MIG1 D3: cerca il giocatore dopo una sua sportellata
        // Andrea 18/11 ("anche i rivali possono rallentare e fare un incidente,
        // per esempio all'incrocio"): secondi d'incidente rimasti. L'auto
        // salta, gira (sprite specchiato a scatti) e si ferma, poi riparte.
        f32 incidenteS = 0.0f;
        // Andrea 18/11 ("il rivale non deve sparire in corsa stranamente"):
        // disegnato al frame prima. Un rivale che non era in vista entra solo
        // lontano (piccolo) o da sotto la telecamera, mai a meta' strada.
        bool mostrato = true;
        bool inCurvaForte = false; // gia' "tirato il dado" per questa curva (errori in curva, 18/11)
        f32 erroreS = 0.0f;        // secondi di curva sbagliata: largo, gomme che stridono, piu' lento
        bool disegnatoOra = false;
        f32 innestoS = 0.0f; // bivi_realistici: secondi rimasti di ingresso da un'altra strada
        // urti_rivali (Andrea 28/12, game/urti_rivali.cpp)
        f32 spintaX = 0.0f;       // spinta laterale ancora da scaricare
        bool incidenteDaBotta = false; // l'incidente in corso l'ha causato il giocatore
        f32 bottaVistaS = 0.0f;   // botta_piena: secondi di reazione rimasti a chi e' stato colpito
        f32 bottaS = 0.0f;        // urti_tra_rivali: pausa rimasta dopo una botta con un altro rivale
        f32 dannoS = 0.0f;        // danno_a_tempo: secondi rimasti prima di riprendersi
        f32 dannoFattore = 1.0f;  // danno_a_tempo: quanto di passoMax torna alla ripresa
        bool nervoso = false;     // rivali_nervosi: e' uno di quelli che ondeggiano se tallonati
        f32 nervosoS = 0.0f, nervosoX = 0.0f, nervosoFase = 0.0f; // da quanto e' seguito, centro e fase dell'onda
    };
    static constexpr i32 RIVALI = 7;
    // V49 effetti_rivali (game/effetti_rivali.cpp): scintille dell'ultima
    // sportellata di ogni rivale (t0 in tempoGiocoS_, lato -1/+1, 0 = dietro).
    struct ScintilleRivale { f32 t0 = -1.0f; i32 lato = 0; };
    std::array<ScintilleRivale, RIVALI> scintilleRiv_{};
    std::vector<Sprite> spriteScintille_, spriteFumo_; // generati a init, chiave accesa
    bool effettiRivali_ = false;
    void preparaEffettiRivali();
    void segnaScintilleRivale(i32 rivale, i32 lato);
    void aggiungiEffettiRivali();
    // V49 V2 carattere_rivali (chiave config, spenta di serie): profili di
    // guida aggiuntivi letti da dati/rivali_carattere.json. Solo aggiornamenti
    // dell'obiettivo laterale/passo dei rivali, mai dell'auto del giocatore.
    bool carattereRivali_ = false;
    CarattereRivaliStato carattereCR_;
    Sprite nuvolaCR_; // V49 V2: nuvoletta dal finestrino del rilassato (segnaposto)
    void preparaCarattereRivali(const char* const* nomi, int n);
    void aggiornaCarattereRivaliV2(f32 dt);
    void aggiungiCarattereRivali();
    void stampaContatoriCarattere() const;
    // V49 rivale_fuori (game/rivali_sfida.cpp)
    bool rivaleFuori_ = false;
    i32 rivaliFuori_ = 0; // rivali mandati fuori dal giocatore in questa gara
    void provaRivaleFuori(i32 fonte, f32 lato);
    // urti_rivali (game/urti_rivali.cpp): botte coi rivali riviste
    bool urtiRivali_ = false;
    // V53 D1 botta_piena: sterzando addosso il colpo parte anche in curva
    bool bottaPiena_ = false;
    std::array<f32, RIVALI> dxPrecBotta_{}; // scarto di lato di ogni rivale nel fotogramma prima
    void bottaPiena(f32 dt);
    void restaInVista(Rivale& r, f32 dietroLocale, f32 dt); // dopo la botta
    bool rivaleInVolo(i32 fonte) const; // sta saltando sopra la strada: non si tocca
    void urtoRivale(i32 fonte, f32 lato, bool tamponamento, f32 scala);
    void aggiornaBottaRivale(i32 i, f32 dt); // indice esplicito: niente differenza di puntatori
    bool moltoDanneggiato(const Rivale& r) const { return urtiRivali_ && r.urti >= 3 && (!dannoATempo_ || r.dannoS > 0.0f); }
    f32 tettoIncidente(const Rivale& r) const;
    f32 tettoSbandata(const Rivale& r) const;
    // V53 D3 rivali_attenti: difetti C8 (salti lato / traffico / fermi), uno per turno
    bool rivaliAttenti_ = false;
    void limitaSaltoLatoRivale(Rivale& r, f32 xPrima) const;
    void spintaEvitaTraffico(Rivale& r) const; // V53 D3: nudge extra quando e' gia' addosso al traffico
    // V54 P3 rivali_schivano: rallenta prima quando sta per affiancare il traffico (chiave spenta)
    bool rivaliSchivano_ = false;
    void frenaPerTraffico(Rivale& r, const Veicolo& v, f32 dz, f32 dx) const;
    // rivali_nervosi (Andrea 31/12, game/rivali_nervosi.cpp): chi e' tallonato ondeggia
    bool rivaliNervosi_ = false;
    bool rivaliRealistici_ = false; // Andrea 31/12: nessun rivale oltre la punta del giocatore
    // fisica_rivali (Andrea 01/01/2027, game/fisica_rivali.cpp): motore, freni e sterzo del giocatore
    bool fisicaRivali_ = false;
    f32 velocitaDaPasso(f32 passo) const;
    f32 frenataRivale(f32 passo) const;
    void spingiRivale(Rivale& r, f32 vuole, f32 dt) const;
    f32 passoPerFermarsi(f32 passoDavanti, f32 spazio) const;
    void sorpassaPiano(Rivale& r, f32 davanti, f32 dt) const;
    f32 sterzataRivale(const Rivale& r) const;
    bool scegliCorsia(i32 i, f32 larga, f32 dxGiocatore, f32 velocitaGiocatore);
    f32 passoInCurva(f32 curva) const;
    void inseguiAlBivio();
    f32 corriFinoAlTraguardo(i32 i) const;
    void limitaFrenataRivale(Rivale& r, f32 passoPrima, f32 dt) const;
    i32 colpiDati_ = 0; // botte di fianco date dal giocatore in questa gara: conteggio interno
    void nervosismoRivale(Rivale& r, f32 davanti, f32 dxGiocatore, bool puo, f32 dt);
    // V49 scia_visibile (game/scia_visibile.cpp)
    bool sciaVisibile_ = false, sciaSentita_ = false;
    void segnaScia();
    // V49 V4 curva_pulita (chiave config, spenta di serie): un suono breve
    // quando una curva forte e' tenuta al limite senza ciglio, fuori strada o
    // testacoda. Solo un effetto nuovo: la guida non cambia.
    bool curvaPulita_ = false;
    CurvaPulitaStato curvaPulitaStato_;
    // V49 V5 guida_leggibile (chiave config, spenta di serie): stridio solo
    // vicino al limite con sterzo a fondo; oltre il limite prima si allarga e
    // il testacoda arriva solo insistendo con sterzo e gas.
    bool guidaLeggibile_ = false;
    GuidaLeggibileStato guidaLeggibileStato_;
    // V51 U4a urti_leggibili (chiave config, accesa dal 29/12): ciglio e
    // testacoda non suonano come urto con un'auto e non scuotono.
    bool urtiLeggibili_ = false;
    bool urtiASchermo_ = false;
    // urti_tra_rivali (Andrea 29/12, game/urti_tra_rivali.cpp): rivali solidi fra loro.
    bool urtiTraRivali_ = false;
    f32 scartoX(const Rivale& r, const Rivale& q) const;
    bool stessaStrada(const Rivale& r, const Rivale& q) const;
    void tieniFila(i32 i);
    f32 davantiDi(i32 i, i32 j, bool mosso) const;
    void spostaRivale(i32 i, f32 xNuovo, f32 dt, bool mosso);
    void cercaContatto(i32 i);
    void bottaTraRivali(i32 chi, i32 altro, bool dietro);
    bool vuoleToccare(const Rivale& r, const Rivale& q) const;
    // danno_a_tempo (Andrea 29/12, game/danno_a_tempo.cpp): dopo un po' senza botte ci si riprende.
    bool dannoATempo_ = false;
    f32 dannoGiocatoreS_ = 30.0f, dannoRivaliS_ = 30.0f; // config: danno_giocatore_s, danno_rivali_s
    i32 dannoStato_ = 0; // 0 sana .. 3
    f32 dannoS_ = 0.0f;
    void azzeraDannoGiocatore();
    void danneggiaGiocatore();
    void aggiornaDannoGiocatore(f32 dt);
    bool fumaGiocatore() const;
    void danneggiaRivale(Rivale& r);
    void aggiornaDannoRivale(Rivale& r, f32 dt) const;
    bool fumaRivale(const Rivale& r) const { return r.urti > 0 && (!dannoATempo_ || r.dannoS > 0.0f); }
    // V49 V6 cielo_musica (chiave config, spenta di serie): finestre e fascia
    // di cielo che seguono la musica. Solo disegno: la guida non cambia.
    bool cieloMusica_ = false;
    bool palazziProfondi_ = false; // Andrea 20/12: parete laterale dei palazzi
    bool lontananzaTenue_ = false; // Andrea 29/12: toni piu' tenui per gli oggetti lontani
    bool trafficoColori_ = false;  // Andrea 20/12: carrozzerie ricolorate (palette swap)
    i32 nVariantiTraffico_ = 0;    // varianti pronte per ogni sprite di traffico (0 o VARIANTI_TRAFFICO)
    static constexpr i32 VARIANTI_TRAFFICO = 3;
    void coloraTrafficoDaLivello(const std::vector<const Sprite*>& pezzi); // traffico_colori
    void applicaColoriTraffico();
    u32 coloriTraffico_[VARIANTI_TRAFFICO] = {};
    i32 nColoriTraffico_ = -1; // -1 = il livello non li ha scelti
    // V49 V9 scenografia (chiave config, spenta di serie): oggetti di scenario
    // in piu' dal campo "scenografia" di livello.json. Chiave spenta = oggi.
    bool scenografia_ = false;
    bool scenografiaForzata_ = false; // impostaScenografia prima di init
    std::vector<VoceScenografia> scenografiaVoci_; // voci della tappa caricata
    // V49 fondi_variabili (game/guado.cpp; fondi disegnati da render/fondi_variabili.cpp)
    bool fondiVariabili_ = false, nelGuado_ = false;
    bool fondiLastricato_ = false, fondiGuado_ = false; // sotto-chiavi di fondi_variabili (Andrea 14/12)
    bool autoPesanti_ = false;    // Andrea 30/12: negli incidenti le auto restano sull'asfalto e vanno di lato
    f32 ribaltaVerso_ = 1.0f;     // lato verso cui rotola il giocatore (auto_pesanti)
    bool testacodaAttivo_ = true; // Andrea 30/12: spenta nel config, in curva l'auto va larga invece di fermarsi
    bool rilascioRealistico_ = false; // Andrea 31/12: senza gas l'auto si ferma in pochi secondi (Player::frenoMotore)
    bool curveImpegnative_ = false; // Andrea 29/12 (game/curve_impegnative.h): curve che chiedono di alzare il piede
    bool uscitaPonte_ = false; // V49 uscita_ponte (game/paesaggio.cpp disponiUscitaPonte), dal prossimo caricaLivello
    std::vector<u8> uscitaSeg_; // V49 uscita_ponte: discesa dopo il ponte per segmento (road/uscita_ponte.h)
    bool pontiCinema_ = false; // V49 ponti_cinema (render/ponti_cinema.cpp)
    f32 spruzziS_ = 0.0f, spruzziV_ = 0.0f;
    void aggiornaGuado();
    void disegnaSpruzziGuado(f32 offsetX);
    // Notte (Andrea 20/12, livello.json "notte", game/notte.cpp): viale di
    // notte con lampioni, sagome degli alberi e fari. Livello senza "notte":
    // nessun effetto.
    struct Notte {
        bool attiva = false;
        f32 lampioniOgni = 0.0f;           // passo dei lampioni ai lati (unita' mondo), 0 = niente
        u32 coloreLampioni = 0xFFFFA040u;  // sodio
        bool fari = true;
    };
    Notte notte_;
    f32 notteForza_ = 0.0f;
    bool fariNotte_ = true; // fari dell'ultima notte vista: si spengono con lei, non di colpo
    std::vector<SpriteInstance> lampioni_;  // lampioni e oggetti del viale, ordinati per worldZ
    std::vector<f32> lampioniZ_;            // z dei lampioni (pozze e aloni)
    Sprite spriteLampione_[2];              // 0 = a destra (braccio verso sinistra), 1 = a sinistra
    void leggiNotte(const JsonValue* radice);
    void preparaNotte(const std::string& livelloId); // in caricaLivello: lampioni (lo skyline notturno e' gia' nel PNG)
    void aggiornaNotte(f32 dt);
    Renderer::NotteFrame fotogrammaNotte() const; // luci e lampioni del frame (game/notte.cpp)
    void raccogliLuciNotte();
    void disegnaNotte();
    // Viale (Andrea 20/12, via Monsignor Nogara, livello.json "viale",
    // game/viale.cpp): doppia carreggiata, spartitraffico alberato, siepi,
    // case e rotatorie. Livello senza "viale": nessun effetto.
    struct Viale {
        bool attivo = false;
        f32 spartitraffico = 1400.0f, opposta = 2400.0f;
        f32 alberiOgni = 2400.0f, lampioniOgni = 8000.0f;
        std::vector<f32> rotatorie;          // frazioni della tappa
    };
    static constexpr i32 VIALE_SPRITE = 17;
    Viale viale_;
    Sprite spriteViale_[VIALE_SPRITE];
    std::vector<f32> isoleZ_;               // z delle isole delle rotatorie (urti)
    bool isolaToccata_ = false;
    // Verde e case lungo i due rami del bivio (Andrea 28/12: finale vuoto).
    // worldX = posizione a scelta aperta; a scelta fatta ognuno segue il suo
    // ramo (aggiungiVerdeBivio). Ordinati per worldZ; ramo 0 = fra i due rami.
    std::vector<SpriteInstance> verdeBivio_;
    std::vector<i8> verdeBivioRamo_;
    void preparaVerdeBivio();
    void aggiungiVerdeBivio();
    void leggiViale(const JsonValue* radice);
    void preparaViale(const std::string& livelloId); // dopo il paesaggio, prima di ordinaSpriteFissi
    void guidaRotatoria(f32 zPrima);        // entrando e uscendo l'auto tende ad andare dritta
    f32 isolaBordoDestro(f32& fronte) const; // bordo destro dell'isola toccata, -1e9 se nessuna
    void aggiornaViale();
    void disegnaFondoViale();                // dopo la strada, prima degli sprite
    Renderer::VialeFrame fotogrammaViale(f32 playerZ) const;
    void disegnaFondoVialeOltre(Renderer& ren, const Road& ora) const; // visto prima del checkpoint
    const Tappa* trovaTappa(const std::string& id) const;
    i32 indiceTappa(const std::string& id) const;
    // Lunghezza del tracciato di una tappa (somma dei segmenti di livello.json,
    // stessa regola di ripetizione di caricaLivello), senza costruire la Road.
    f32 lunghezzaNominaleTappa(const std::string& livelloId, std::vector<f32>* curve = nullptr) const;
    // bivi_realistici (Andrea 30/12, game/bivi_realistici.cpp)
    void profiloCurve(const JsonValue& radice, const std::vector<Road::SegmentDesc>& pattern, std::vector<f32>& curve) const;
    f32 curvaTappa(i32 tappa, f32 z) const;       // curva di una tappa qualsiasi dell'albero
    i32 ramoRivale(i32 rivale, i32 bivio) const;  // -1 / +1
    f32 distaccoGara(const Rivale& r) const;      // > 0 = il rivale e' davanti
    bool sceltaChiusa() const;                    // troppo tardi per cambiare ramo
    void sceltaRamo(const Road::Carreggiate& c, f32 dt);
    void tieniSulRamo(f32 dt);
    bool biviRealistici_ = false;
    f32 versoAltroRamoS_ = 0.0f;                  // da quanto si sterza verso l'altro ramo
    std::vector<std::vector<f32>> curveTappe_;    // curva ogni PASSO_CURVE segmenti, per tappa
    void avanzaTappaRivale(Rivale& r); // cambio tappa o arrivo del rivale
    // Rivali gia' oltre la check line (Andrea 16/11): quota sulla strada del
    // giocatore (lunghezza tappa + progresso nella nuova), -1 se non visibile.
    f32 zOltreCheckLine(const Rivale& r, i32 tappaGiocatore, i32 tappaDopo, bool& mioRamo, i32& ramo) const;
    void aggiungiSpriteRivale(Rivale& r, i32 i, f32 zLocale, bool mioRamo = false, i32 ramo = 0);
    void incidenteRivale(Rivale& r); // Andrea 18/11: il rivale va a sbattere e riparte
    std::vector<f32> lunghezzeTappe_;  // parallelo a tappe_
    void preparaBivio();
    // Bivio leggibile e checkpoint (Andrea 11/11): colori delle due mete
    // (per il terreno oltre il checkpoint) e ingresso graduale degli oggetti
    // della tappa nuova.
    TemaColori temaMeta_[2];
    TemaColori temaDiTappa(const std::string& id) const;
    void sfoltisciIngressoTappa();
    void inizializzaRivali();
    void aggiornaRivali();
    void fineTappa(f32 avanzo);
    // Passaggio fra due tappe (Andrea 29/12, game/passaggio_tappa.cpp): scelto
    // il ramo, la tappa seguente si carica a parte in pochi fotogrammi, si vede
    // oltre il checkpoint e al checkpoint si prende gia' fatta.
    std::unique_ptr<Game> prossima_;
    i32 passoProssima_ = 0;           // passi di caricamento fatti (PASSI_PROSSIMA = pronta)
    bool sfondoAnticipato_ = false;   // cielo, skyline e notte stanno gia' cambiando
    static constexpr i32 PASSI_PROSSIMA = PASSI_LIVELLO + 2;
    bool tappaPronta(const std::string& id) const;
    bool prossimaInVista() const { return prossima_ && passoProssima_ >= PASSI_PROSSIMA; }
    void preparaProssimaTappa(const std::string& id); // un passo
    void mostraProssimaTappa();
    void avvicinaProssimaTappa(f32 dt);
    void prendiProssimaTappa();
    i32 posizioneGiocatore() const;
    void aggiornaStatoGara();
    std::vector<Tappa> tappe_;
    std::string tappaId_;
    bool gara_ = false;
    bool corsaSingola_ = false; // avviaGara(..., true): una tappa, niente bivio
    // V47 V1: scia (slipstream).
    f32 sciaS_ = 0.0f;
    // La tappa id finisce con un bivio (gara a tappe, non corsa singola).
    bool tappaConBivio(const std::string& id) const;
    bool arrivo_ = false;
    i32 numeroTappa_ = 1;
    i32 latoBivio_ = 0; // 0 = scelta aperta, -1 sinistra, +1 destra
    i32 posizioneArrivo_ = 0;
    u32 frameGara_ = 0;
    f32 progressoTappePrecedenti_ = 0.0f;
    f32 passoGiocatore_ = 0.0f; // strada percorsa dal giocatore nell'ultimo frame
    f32 secondiDaSceltaBivio_ = 0.0f; // secondi dalla scelta del ramo al bivio (fattore ramp)
    Rivale rivali_[RIVALI];
    Rng rndRivali_{1u};
    i32 nSpriteRivali_ = 0; // sprite rivali caricati (RIV punto b)
    Veicolo traffico_[TRAFFICO];
    Rng rndTraffico_{1u};
    // Incroci a 90 gradi (Andrea 08/11, citta'): auto che attraversano da
    // sinistra a destra e viceversa sull'incrocio davanti. Danno la
    // precedenza: entrano sulla strada principale solo se chi arriva (giocatore,
    // traffico, rivali) e' abbastanza lontano da non incontrarle.
    struct AutoIncrocio {
        f32 x = 0.0f;      // laterale rispetto al centro della strada principale
        f32 passo = 0.0f;  // unita' mondo al secondo
        i32 verso = 1;     // +1 verso destra (corsia vicina), -1 verso sinistra (lontana)
        i32 sprite = 0;
        bool colpita = false; // gia' urtata dal giocatore in questo passaggio
        u8 rivaliColpiti = 0; // un bit per rivale gia' urtato
    };
    static constexpr i32 AUTO_INCROCIO = 6;
    AutoIncrocio autoIncrocio_[AUTO_INCROCIO];
    i32 incrocioAttivo_ = -1;
    Sprite semaforo_; // semaforo sempre verde agli angoli dell'incrocio (disegnato dal codice)
    Sprite cartelloIncrocio_; // triangolo "incrocio pericoloso" prima dell'incrocio (disegnato dal codice)
    Rng rndIncrocio_{7u};
    void aggiornaIncroci(f32 dt);
    void aggiungiSpriteIncroci();
    void preparaPubblicoIncroci();  // V49 pubblico_incroci
    void aggiungiPubblicoIncroci();
    // V49 citta_viva (game/citta_viva.cpp): isolato in piu' e fumo ai capannelli.
    bool cittaViva_ = false;
    // V49 coda_traffico: chi si accoda tiene il passo vero di chi ha davanti
    // (prima quello di crociera: due auto finivano una dentro l'altra dietro
    // un rivale lento, al limite della coda).
    bool codaTraffico_ = false;
    std::vector<Sprite> spriteCannone_;        // 4 sbuffi + brace accesa/spenta
    std::vector<SpriteInstance> fumoIncroci_;  // capannelli che fumano, per worldZ
    void applicaCittaViva(std::vector<Road::SegmentDesc>& descs) const;
    void preparaCittaViva();
    void aggiungiFumoIncroci();
    void urtoIncrocio(AutoIncrocio& a);
    // Pausa (Andrea 08/11): Start da solo (pad) o Invio (tastiera) in gara.
    // Si decide al rilascio di Start, cosi' Start+B (radio) e Select+Start
    // (uscita) non mettono in pausa.
    bool pausa_ = false;
    bool startSolo_ = false;
    // V49 V1 pausa_menu (chiave config): menu pausa con CONTINUE/MENU.
    bool pausaMenu_ = false;
    PausaMenuStato pausaMenuStato_;
public:
    bool inPausa() const { return pausa_; }
    // V49 V1: prova scriptata (prova_gate ... pausa). Accende la chiave
    // pausa_menu senza toccare dati/config.json.
    void impostaPausaMenu(bool acceso) { pausaMenu_ = acceso; }
private:
    f32 zCorsiaIncrocio(i32 verso) const;
    i32 nSpriteTraffico_ = 0;
    void inizializzaTraffico();
    void aggiornaTraffico(f32 dt);
    // Mette il veicolo davanti, oltre la vista e dopo il veicolo piu' avanti;
    // nessun veicolo nuovo nella zona del bivio.
    void piazzaVeicolo(Veicolo& v, f32 zMin);
    // Aggiunge a sprites_ i veicoli visibili (dopo i rivali).
    void aggiungiSpriteTraffico();
    bool uscitaRichiesta_ = false; // voce ESCI del menu (blocco R2)
public:
    // --- Demo dal menu (Andrea 04/12) ---
    // Se nel menu nessuno tocca niente per DEMO_ATTESA_S parte una corsa
    // guidata da sola (come le console in vetrina); qualsiasi tasto o stick
    // la chiude e torna al menu, e dopo DEMO_DURATA_S torna al menu da sola.
    // Codice in game/demo.cpp; la demo non arriva mai ai risultati e non
    // salva nulla. Costo per frame: quello della gara (60 fps come in gioco).
    static constexpr f32 DEMO_ATTESA_S = 30.0f;  // menu fermo prima della demo
    static constexpr f32 DEMO_DURATA_S = 45.0f;  // durata massima di una demo
    static constexpr i32 DEMO_Y = 108;           // riga di PRESS START nella demo (centro di 320x224)
    void avviaDemo();                 // chiamata dal menu (fasi.cpp)
    bool inDemo() const { return demo_; }
private:
    void aggiornaDemo(f32 dt);        // a inizio update(): uscita e pilota automatico
    void disegnaDemo();               // PRESS START sopra la scena (non HUD)
    Pad pilotaDemo() const;           // input del pilota automatico
    bool demo_ = false;
    bool demoUscita_ = false;         // ritorno al menu gia' chiesto
    f32 demoT_ = 0.0f;                // secondi dall'avvio della demo
    u32 demoNumero_ = 0;              // ogni demo usa la tappa seguente
    GestoreFasi fasi_; // blocco R2: Splash -> Menu -> Gara -> FineTempo -> Risultati
};

// Dichiarazioni anticipate per prova_gate.cpp (definizioni locali statiche
// in prova_gate.cpp; servono prima della definizione locale alla riga 256).
sgl::i32 leggiFrequenzaDaConfig();
sgl::i32 impostaFrequenzaDaConfig(sgl::i32 hz);

} // namespace sgl
