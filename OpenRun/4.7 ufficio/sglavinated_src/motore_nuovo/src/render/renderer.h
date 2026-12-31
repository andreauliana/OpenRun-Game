// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "render/framebuffer.h"
#include "render/palette.h"
#include "render/sprite.h" // Sprite (usato da SpriteInstance e dagli sprite sponsor)
#include "render/cielo_musica.h" // V49 V6 cielo_musica (fascia e finestre sulla musica)
#include "road/road.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace sgl {

struct SpriteInstance {
    f32 worldX = 0.0f; // posizione laterale rispetto alla strada
    f32 worldZ = 0.0f; // posizione assoluta sulla strada
    f32 scale = 1.0f;
    const Sprite* sprite = nullptr;
    i32 paletteBase = 0; // offset di palette (per variazioni colore auto)
    // Rivali (Andrea 29/10, "piu' evidenti"): freccia del colore dell'auto
    // sopra il tetto, niente nomi. 0 = nessuna freccia.
    u32 segnalino = 0;
    // Oggetti a terra del ponte (Andrea 07/11, "che si muovano leggermente"):
    // 0 fermo, 1 barca a vela (deriva e dondola), 2 motoscafo (naviga),
    // 3 boa (ondeggia), 4 faro (luce che lampeggia e fascio), 5 gabbiano (vola,
    // senza sprite; scale = quota in unita' mondo), 6 pesce che salta (senza sprite).
    u8 anima = 0;
    f32 fase = 0.0f;
    // Rivale in incidente (Andrea 18/11): salto in aria (unita' mondo, sopra
    // la strada) e sprite specchiato a scatti mentre gira su se stesso.
    f32 alza = 0.0f;
    bool specchia = false;
    // Palazzi con profondita' (Andrea 20/12, chiave palazzi_profondi): il
    // paesaggio segna i palazzi; con la chiave accesa drawSprites disegna anche
    // la parete laterale verso la strada. Chiave spenta: nessun effetto.
    bool palazzo = false;
    // Profondita' della parete (unita' mondo); 0 = PROFONDITA_PALAZZO. Le case
    // del viale (Andrea 20/12) sono profonde quasi quanto larghe.
    f32 profondita = 0.0f;
    // Andrea 20/12 sera ("la prospettiva di questo building e' strana",
    // "sembra tagliato"): le case del viale hanno il tetto a falde, e la parete
    // copiava il profilo del tetto visto di fronte, che sul fianco saliva verso
    // il retro. Con fiancoPiatto la linea del tetto del fianco resta all'altezza
    // della gronda (lo spigolo verso la strada), come un muro vero.
    bool fiancoPiatto = false;
    bool scena = false; // oggetto del paesaggio: in lontananza prende i toni dell'orizzonte
};

// Memoria degli urti sull'auto del giocatore (Andrea 29/10): ammaccature che
// restano per tutta la gara, scintille e lampo al momento della botta, fumo
// dal cofano quando le botte sono tante.
struct DanniAuto {
    i32 segni = 0;          // ammaccature visibili (0..DANNI_MAX)
    f32 dallUrtoS = -1.0f;  // secondi dall'ultima botta (< 0 = nessuna)
    i32 lato = 0;           // lato della botta: -1 sinistra, +1 destra, 0 dietro/davanti
    bool fumo = false;      // fumo dal cofano
    f32 tempoS = 0.0f;      // orologio per animare il fumo
    static constexpr i32 DANNI_MAX = 8;
};

// Animazioni dell'auto del giocatore (Andrea 07/11: "curve, ponti, salti,
// velocita' massima, elevazione a mo' di razzo"). Le calcola Game, le disegna
// drawPlayerCar attorno all'auto; nessuno stato nel Renderer (tutto da tempoS).
struct EffettiAuto {
    f32 tempoS = 0.0f;       // orologio di gioco (sfarfallii, sbuffi)
    f32 razzo = 0.0f;        // 0..1 modalita' razzo: sollevamento alla punta (niente scie: Andrea 21/12)
    f32 sgommata = 0.0f;     // 0..1 fumo dalle gomme in curva veloce
    i32 latoSgommata = 0;    // lato esterno della curva: -1 sinistra, +1 destra
    f32 polvere = 0.0f;      // 0..1 fuori strada: zolle che schizzano dalle ruote
    f32 atterraggioS = -1.0f;// secondi dall'atterraggio di un salto (< 0 = nessuno)
    f32 forzaAtterraggio = 0.0f; // 0..1 quanto era alto il salto
    bool capelliMossi = false;   // Andrea 18/11: fotogramma con i capelli mossi dal vento
};

// RIV punto 3 (finto 3D alla OutRun): fotogrammi dell'auto del giocatore,
// scelti dal Game in base allo sterzo e alla pendenza del tratto. L'ordine e'
// quello dell'array in Renderer; cataloghi auto.giocatore.* (stato "pronto"),
// tutti 64x32 con la stessa sagoma e l'ancoraggio a terra.
// Andrea 06/11: le pose sono quelle disegnate da lui (sprite/giocatore_pose/,
// TOOLS/converti_pose_auto.py); i fotogrammi degli agenti restano come riserva.
// Inclinazione in curva quando manca la posa di sterzo (radianti a sterzo pieno).
constexpr f32 STERZO_IMBARDATA = 0.09f;

// Scala a schermo dei fotogrammi dell'auto del giocatore (64x32 -> 64x32 px).
constexpr f32 AUTO_GIOCATORE_SCALA = 1.0f;
// Larghezza a schermo cercata per le pose dell'auto (scala intera piu' vicina).
// BLOCCATO (Andrea 06/11): valori dell'auto del giocatore in REGOLE_AUTO_GIOCATORE.md, gli agenti non li cambiano.
constexpr i32 AUTO_GIOCATORE_TERRA_Y = 219; // riga delle ruote; Andrea 07/11: 3 righe piu' su per far vedere l'ombra di contatto sotto
constexpr i32 AUTO_OMBRA_RIGHE = 3;        // righe d'ombra sotto la riga delle ruote
constexpr i32 AUTO_GIOCATORE_LARGHEZZA = 50;  // Andrea 07/11: 100 px era il doppio dei rivali; 50 = grande come un rivale alla stessa riga (44 px x 1.1), scala intera 2

enum PosaGiocatore : i32 {
    // Andrea 06/11: pose in tre quarti dall'alto, 4 per lato (1 = appena
    // girata, 4 = sterzo pieno) + salita/discesa. Le pose destre, se mancano,
    // sono lo specchio delle sinistre.
    POSA_GIOCATORE_DRITTA = 0,
    POSA_GIOCATORE_SX_1, POSA_GIOCATORE_SX_2, POSA_GIOCATORE_SX_3, POSA_GIOCATORE_SX_4,
    POSA_GIOCATORE_DX_1, POSA_GIOCATORE_DX_2, POSA_GIOCATORE_DX_3, POSA_GIOCATORE_DX_4,
    POSA_GIOCATORE_SALITA,
    POSA_GIOCATORE_DISCESA,
    POSA_GIOCATORE_COUNT,
    // Nomi delle pose del 05-06/11 (agenti), tenuti come alias.
    POSA_GIOCATORE_STERZO_SX_LEGGERO = POSA_GIOCATORE_SX_2,
    POSA_GIOCATORE_STERZO_SX_FORTE = POSA_GIOCATORE_SX_4,
    POSA_GIOCATORE_STERZO_DX_LEGGERO = POSA_GIOCATORE_DX_2,
    POSA_GIOCATORE_STERZO_DX_FORTE = POSA_GIOCATORE_DX_4,
};

// Colori di ambiente della tappa (da livello.json "colori"); i default sono
// quelli storici della palette del motore.
struct TemaColori {
    u32 cielo = 0xFF202040;
    u32 erba = 0xFF00AA00;
    u32 erbaAlt = 0xFF008C00;
    u32 rumbleAlt = 0xFFFF00FF;
    u32 acqua = 0xFF1A3A8C;     // ponte (tratto "ponte"): acqua ai lati
    u32 acquaAlt = 0xFF14306E;
    u32 sabbia = 0xFFD8C08Au;   // riva sotto le rampe del ponte (Andrea 07/11)
};

// Un elemento dell'HUD da dati/ui/hud.json (striscia in alto, senza box).
// tipo: "testo" | "barra"; l'id lega l'elemento a un dato vivo.
struct HudElemento {
    std::string id, tipo, label, testo;
    i32 x = 0, y = 0, w = 0, h = 0;   // barra (barra_pos, barra_w, barra_h)
    i32 lx = -1, ly = -1, vx = -1, vy = -1, tx = -1, ty = -1; // label_pos, valore_pos, pos
    i32 scalaValore = 1, scala = 1;
    i32 scalaLabel = 0;     // 0 = font mini 3x5 (etichette piccole e coerenti)
    bool valoreTitolo = false; // "font_valore": "titolo": numero col font grassetto (Andrea 09/11)
    bool destra = false;    // "allinea": "destra": le x sono il bordo destro del testo
    u32 colore = 0xFFFFFFFF, coloreLabel = 0xFFA0A0A0, coloreBordo = 0xFFFFFFFF, coloreRiempimento = 0xFF787878;
};

// Dati vivi dell'HUD per il frame (nessuna allocazione: solo numeri).
struct HudDati {
    i32 kmh = 0;          // velocita' mostrata
    f32 km = 0.0f;        // distanza percorsa
    f32 giri = 0.0f;      // 0..1 contagiri
    bool gara = false;    // tempo, tappa e posizione solo in gara
    i32 tempoS = 0;       // secondi rimasti (conto alla rovescia)
    f32 totaleS = 0.0f;   // tempo totale di gara (secondi)
    i32 tempoExtra = 0;   // > 0: secondi aggiunti al checkpoint (avviso a schermo)
    i32 tappa = 1, tappe = 3, posizione = 0, concorrenti = 0;
    f32 sorpasso = 0.0f;  // 1 -> 0 dopo un sorpasso: la POS si accende e torna normale
    bool marciaAlta = false;
    bool fuoristrada = false;
    i32 bivio = 0;        // 1 = bivio in vista e scelta aperta: frecce SX / DX
    bool arrivo = false, tempoScaduto = false;
    u64 frame = 0;        // per i lampeggi
};

class Renderer {
public:
    // Unita' mondo coperte da un pixel sprite: un cartellone da 128 px e' largo
    // ~640 unita' (la carreggiata e' larga 2400).
    static constexpr f32 SPRITE_WORLD_PX = 5.0f;
    Renderer(Framebuffer& fb, const Palette& pal);

    // Disegna la strada (segmenti proiettati) con rumble laterali e fondo cielo.
    // latoBivio: ramo scelto al bivio di fine tappa (0 = ancora da scegliere).
    void drawRoad(const Road& road, f32 playerX, f32 playerZ, i32 latoBivio = 0);
    // Traguardo (Andrea 29/10): linea a scacchi per terra dove il tracciato
    // finisce, solo sulla tappa d'arrivo.
    void setLineaArrivo(bool attiva) { lineaArrivo_ = attiva; }
    // Bivio leggibile (Andrea 11/11): colori dei due rami sui cartelli a
    // portale (tipo 5) e sulla cuspide. I nomi dei tragitti restano interni
    // (Andrea 11/11): sui cartelli solo frecce.
    void impostaColoriBivio(u32 coloreSx, u32 coloreDx) { meteColSx_ = coloreSx; meteColDx_ = coloreDx; }
    // Oltre la fine della tappa (dopo il checkpoint) il terreno e i cordoli
    // hanno gia' i colori della tappa scelta: il cambio di colore e' un
    // confine sulla strada, non una dissolvenza su tutto lo schermo.
    void impostaTemaOltre(const TemaColori& t) { temaOltre_ = t; temaOltreAttivo_ = true; }
    void togliTemaOltre() { temaOltreAttivo_ = false; }
    // Strada della tappa scelta gia' caricata (nullptr = non ancora): i paletti
    // oltre il checkpoint sono gia' i suoi, uguali prima e dopo la linea.
    void impostaStradaOltre(const Road* r) { stradaOltre_ = r; }
    void impostaTema(const TemaColori& t) { tema_ = t; temaA_ = t; transizioneT_ = 1.0f; }
    const TemaColori& tema() const { return tema_; }
    // Avvia la transizione graduale del tema: da `da` (tema della tappa che
    // finisce) al tema attuale (impostato con impostaTema, tema della tappa
    // che comincia) in durataSecondi secondi (FORK1 punto 6). Durante la
    // transizione drawRoad disegna con i colori interpolati canale per canale.
    void iniziaTransizioneTema(const TemaColori& da, f32 durataSecondi);
    // Avanza la transizione di dt secondi (Game::update, frequenza indipendente).
    // Ritorna true mentre la transizione e' in corso.
    bool aggiornaTransizioneTema(f32 dt);
    // Interpolazione lineare di due colori 0xAARRGGBB, canale per canale.
    static u32 lerpColore(u32 da, u32 a, f32 t);

    // Orologio dei lampeggi (luci del ponte, porte, archi): avanzato da
    // Game::update con il dt logico, quindi deterministico.
    void avanzaTempo(f32 dt) { tempoS_ += dt; }
    // Oggetti appoggiati al terreno basso del ponte (boe, barche, scogli, faro;
    // Andrea 07/11): disegnati dentro drawRoad nell'ordine dei segmenti, cosi'
    // l'impalcato piu' vicino li copre. Il vettore resta del Game.
    void impostaOggettiTerra(const std::vector<SpriteInstance>* v) { oggettiTerra_ = v; }
    // Galleria (PERC1 G2 del grafico): indici in oggettoSprite() della trama
    // parete_galleria (32x32) e della plafoniera luce_galleria (16x8); -1 =
    // disegno a codice. Indici e non puntatori: il vettore puo' crescere.
    // Andrea 19/12 ("dalla galleria si vedono elementi grafici"): il cielo si
    // vede in (x, y)? Dentro la galleria solo dalla bocca d'uscita; fuori sempre.
    // Punto a terra di un oggetto a zRel davanti alla telecamera, con la stessa
    // proiezione di drawSprites (dopo drawRoad). false = fuori vista.
    bool puntoATerra(f32 worldX, f32 zRel, f32& sx, f32& sy, f32& proj) const {
        if (zRel < Road::Z_NEAR || projs_.empty()) return false;
        const auto it = std::lower_bound(projs_.begin(), projs_.end(), zRel,
                                         [](const Road::ProjectedSeg& p, f32 v) { return p.worldZ < v; });
        if (it == projs_.end() || it->screenY < 0.0f) return false;
        proj = Road::DEPTH / zRel * (f32)Framebuffer::WIDTH * 0.5f;
        f32 cx;
        puntoStrada((size_t)(it - projs_.begin()), zRel, cx, sy);
        sx = cx + proj * worldX;
        return true;
    }
    // Centro strada e base a zRel, dove k e' il primo campione con
    // worldZ >= zRel. Andrea 29/12 (gioco che "sta in piedi" anche piano): i
    // campioni sono ogni 50 unita' e agganciarsi al piu' vicino faceva tremare
    // di qualche pixel le auto che ci corrono accanto. Fra due campioni si
    // interpola in 1/z, cioe' in linea retta sullo schermo.
    void puntoStrada(size_t k, f32 zRel, f32& cx, f32& sy) const {
        const Road::ProjectedSeg& b = projs_[k];
        cx = b.screenX;
        sy = b.screenY;
        if (k == 0) return;
        const Road::ProjectedSeg& a = projs_[k - 1];
        const f32 t = (b.worldZ - zRel) * a.worldZ / ((b.worldZ - a.worldZ) * zRel); // 0 = b, 1 = a
        cx += (a.screenX - b.screenX) * t;
        sy += (a.screenY - b.screenY) * t;
    }
    bool cieloVisibile(i32 x, i32 y) const {
        if (!dentroGalleria_) return true;
        return clipGalleria_ && !fuoriBocca(x, y);
    }
    void impostaGalleriaSprites(i32 parete, i32 luce) { galleriaParete_ = parete; galleriaLuce_ = luce; texGalleriaOk_ = false; }
    // Disegna gli sprite ordinati per distanza (piu' lontani prima).
    // totalLen: lunghezza totale del tracciato (per il wrap di zRel quando
    // playerZ avvolge sul giro; gli sprite usano worldZ assoluto).
    void drawSprites(std::vector<SpriteInstance>& sprites, f32 playerZ, f32 totalLen);

    // Disegna l'auto del giocatore al centro dello schermo (proporzionale alla velocita').
    // frena: luci rosse accese. fumoS: secondi di frenata con fumo dalle gomme (< 0 = niente).
    // distanzaM: metri percorsi (AUTO1 A2: passo delle ruote del componente).
    void drawPlayerCar(f32 speed, f32 offsetX, bool offroad, f32 rollAngle = 0.0f, f32 sollevamentoPx = 0.0f,
                       bool frena = false, f32 fumoS = -1.0f, const DanniAuto* danni = nullptr,
                       i32 posa = POSA_GIOCATORE_DRITTA, f32 distanzaM = 0.0f,
                       const EffettiAuto* fx = nullptr);

    // Pannello di info (tappa 1): velocita (barra 0..1), marcia (quadrati),
    // fuoristrada (rosso). Nessun font: solo barre della palette HUD.
    void drawHud(f32 speedPct, i32 gear, bool offroad);
    // Effetti attorno all'auto (EffettiAuto): getti del razzo sotto la
    // carrozzeria (sotto=true, prima dell'auto) oppure fumo, zolle, polvere
    // dell'atterraggio (sotto=false, dopo l'auto).
    void drawEffettiAuto(const EffettiAuto& fx, i32 cx, i32 cy, i32 w, i32 h, bool sotto);

    // HUD da hud.json: se impostato, sostituisce drawHud/drawGara.
    void impostaHud(std::vector<HudElemento> elementi) { hud_ = std::move(elementi); }
    bool haHud() const { return !hud_.empty(); }
    void drawHudDati(const HudDati& d);
    // Testo col font pixel dell'HUD (font_hud.h); scala intera, ombra nera di 1 px.
    // scala 0 = font mini 3x5 (etichette), 1..n = font 5x7 ingrandito.
    void drawTesto(i32 x, i32 y, const char* testo, u32 colore, i32 scala = 1, bool ombra = true);
    static i32 larghezzaTesto(const char* testo, i32 scala = 1);
    // Stesso font 5x7 ma a passo proporzionale: ogni lettera occupa solo le sue
    // colonne piu' 1 px. Per i testi fermi di menu e schermate (Andrea 29/12);
    // l'HUD resta a passo fisso, cosi' i numeri non ballano. \xA9 = C cerchiata. ombra: colore pieno, 0 = niente.
    void drawTestoStretto(i32 x, i32 y, const char* testo, u32 colore, u32 ombra = 0u);
    static i32 larghezzaTestoStretto(const char* testo);
    // Font grassetto Born2bSporty (font_titolo.h, Andrea 09/11): titoli di
    // menu e schermate e numeri grandi dell'HUD. Proporzionale, alto 14 righe
    // (lettere e cifre 9-10 px), stessa ombra di 1 px di drawTesto.
    // cifreFisse: cifre e spazi a passo fisso, cosi' un numero che cambia non balla.
    void drawTitolo(i32 x, i32 y, const char* testo, u32 colore, i32 scala = 1, bool ombra = true,
                    bool cifreFisse = false);
    static i32 larghezzaTitolo(const char* testo, i32 scala = 1, bool cifreFisse = false);

    // Scritte START, PAUSE e WINNER in corsivo disegnate da Andrea (30/12, lettering.cpp):
    // centrate su cx, y = riga alta, un quadretto del foglio = scala px.
    enum class Lettering { Start, Pause, Winner };
    // Disegno in GRAFICA/ui/font/corsivo/corsivo.png. lettera >= 0: solo quella.
    void drawLettering(Lettering quale, i32 cx, i32 y, u32 colore, i32 scala, i32 lettera = -1);
    static i32 larghezzaLettering(Lettering quale, i32 scala);
    static i32 lettereLettering(Lettering quale); // quante lettere ha la parola

    // Gara: posizione (un quadratino per concorrente, il giocatore evidenziato),
    // tappa raggiunta e, all'arrivo, bandiera a scacchi lampeggiante.
    void drawGara(i32 posizione, i32 concorrenti, i32 tappa, bool arrivo, u64 frame);

    Framebuffer& fb() { return fb_; }
    const Palette& pal() const { return pal_; }

    // Aggiunge uno sprite sponsor caricato una volta all'avvio (dal runner,
    // che decodifica i PNG; il core resta senza SDL). Ritorna l'indice da
    // assegnare a SpriteInstance::sprite per disegnarlo come oggetto bordo strada.
    i32 aggiungiSponsorSprite(Sprite sprite);
    const Sprite* sponsorSprite(i32 indice) const {
        if (sponsorDi_) return sponsorDi_->sponsorSprite(indice);
        return indice >= 0 && indice < (i32)sponsorSprites_.size() ? &sponsorSprites_[indice] : nullptr;
    }
    // Resetta i cartelloni sponsor: va invocato prima di una nuova registrazione
    // (es. test ripetuti nello stesso processo) per non accumulare sprite e non
    // lasciare puntatori appesi dopo riallocazioni del vettore.
    void clearSponsorSprites() { sponsorSprites_.clear(); dimenticaTabelleColori(); }
    // Sprite delle auto rivali (RIV punto b): caricati una volta (runner o test),
    // proprietario il Renderer; indice valido dopo la chiusura della carica.
    i32 aggiungiRivaleSprite(Sprite sprite) {
        rivaleSprites_.push_back(std::move(sprite));
        return (i32)rivaleSprites_.size() - 1;
    }
    const Sprite* rivaleSprite(i32 indice) const {
        return indice >= 0 && indice < (i32)rivaleSprites_.size() ? &rivaleSprites_[indice] : nullptr;
    }
    void clearRivaliSprites() { rivaleSprites_.clear(); dimenticaTabelleColori(); }
    // Traffico comune (Andrea 27/10): veicoli civili, caricati una volta.
    i32 aggiungiTrafficoSprite(Sprite sprite) {
        trafficoSprites_.push_back(std::move(sprite));
        return (i32)trafficoSprites_.size() - 1;
    }
    const Sprite* trafficoSprite(i32 indice) const {
        return indice >= 0 && indice < (i32)trafficoSprites_.size() ? &trafficoSprites_[indice] : nullptr;
    }
    void clearTrafficoSprites() { trafficoSprites_.clear(); dimenticaTabelleColori(); }
    // traffico_colori (Andrea 20/12): le varianti si rifanno a ogni livello.
    void sostituisciTrafficoSprite(i32 indice, Sprite sprite) {
        dimenticaTabelleColori();
        if (indice >= 0 && indice < (i32)trafficoSprites_.size()) trafficoSprites_[indice] = std::move(sprite);
    }
    // Auto viste di lato per gli incroci (muso a destra); la copia specchiata
    // per chi va a sinistra si fa qui, una volta.
    void aggiungiIncrocioSprite(const Sprite& s) {
        if (s.width <= 0) return;
        Sprite m = s;
        for (i32 y = 0; y < s.height; ++y)
            for (i32 x = 0; x < s.width; ++x)
                m.pixels[(size_t)y * s.width + x] = s.pixels[(size_t)y * s.width + (s.width - 1 - x)];
        incrocioSprites_.push_back(s);
        incrocioSprites_.push_back(std::move(m));
    }
    i32 nIncrocioSprites() const { return (i32)incrocioSprites_.size() / 2; }
    const Sprite* incrocioSprite(i32 k, i32 verso) const {
        const i32 i = 2 * k + (verso < 0 ? 1 : 0);
        return i >= 0 && i < (i32)incrocioSprites_.size() ? &incrocioSprites_[(size_t)i] : nullptr;
    }
    // Auto del giocatore (P1 punto 4 + RIV punto 3): un fotogramma per posa
    // (sterzo leggero/forte a sinistra e destra, salita, discesa), caricati una
    // volta; vuoto = rettangolo sintetico in drawPlayerCar. La variante senza
    // posa scrive il fotogramma dritto (retrocompatibile con i test esistenti).
    void impostaGiocatoreSprite(Sprite sprite) {
        impostaGiocatoreSprite(POSA_GIOCATORE_DRITTA, std::move(sprite));
    }
    void impostaGiocatoreSprite(i32 posa, Sprite sprite) {
        if (posa < 0 || posa >= POSA_GIOCATORE_COUNT) return;
        giocatoreSprites_[posa] = std::move(sprite);
    }
    const Sprite* giocatoreSprite(i32 posa = POSA_GIOCATORE_DRITTA) const {
        if (posa < 0 || posa >= POSA_GIOCATORE_COUNT) posa = POSA_GIOCATORE_DRITTA;
        return &giocatoreSprites_[posa];
    }
    // AUTO1 A2 (componenti, G-A1 @grafico): ruote, luci stop e fumo sono
    // sprite separati caricati una volta in Game::init; le posizioni per
    // fotogramma (centri in texel della griglia di auto_giocatore.json)
    // arrivano con impostaPuntiComponenti. Le pose di Andrea hanno ruote e
    // fanali gia' disegnati: per esse valgono solo le posizioni dello scarico,
    // per il fumo. Se un componente manca vale il disegno sintetico di oggi.
    void impostaRuotaSprite(i32 passo, Sprite sprite) {
        if (passo >= 0 && passo < 3) ruotaSprites_[passo] = std::move(sprite);
    }
    void impostaLuciStopSprite(Sprite sprite) { luciStopSprite_ = std::move(sprite); }
    void impostaFumoSprite(i32 passo, Sprite sprite) {
        if (passo >= 0 && passo < 3) fumoSprites_[passo] = std::move(sprite);
    }
    // Posizioni di un fotogramma: centri in texel della griglia (oggi 64x32).
    struct PuntiComponenti {
        f32 ruotaSx[2] = {0.0f, 0.0f}, ruotaDx[2] = {0.0f, 0.0f};
        f32 fanaleSx[2] = {0.0f, 0.0f}, fanaleDx[2] = {0.0f, 0.0f};
        f32 scaricoSx[2] = {0.0f, 0.0f}, scaricoDx[2] = {0.0f, 0.0f};
        bool validi = false;
    };
    void impostaPuntiComponenti(i32 posa, const PuntiComponenti& p) {
        if (posa >= 0 && posa < POSA_GIOCATORE_COUNT) punti_[posa] = p;
    }
    void impostaGrigliaComponenti(i32 w, i32 h) {
        if (w > 0 && h > 0) { grigliaW_ = w; grigliaH_ = h; }
    }
    // Fotogramma da disegnare per una posa: se manca usa la posa piu' vicina
    // dello stesso lato, poi lo specchio dell'altro lato, poi la dritta.
    // `specchia` = disegnare a specchio; `sterzoResiduo` (-1..1) = sterzo che il
    // fotogramma scelto non mostra (lo rende l'inclinazione del motore).
    // Pezzo che vola via (paletto abbattuto): rettangolo w x h ruotato di
    // `angolo` attorno al centro (x, y), con il cappuccio scuro in cima.
    void drawDetrito(i32 x, i32 y, i32 w, i32 h, f32 angolo, u32 colore);
    // MIG1 D1 (Andrea 08/11): paletti abbattuti in coordinate mondo, proiettati
    // con la stessa proiezione della strada. Atterrano sull'erba a fianco della
    // strada e scorrono via con essa; mai sotto la riga delle ruote.
    struct DetritoRender { f32 zRel = 0.0f; f32 worldX = 0.0f; f32 k = 1.0f; f32 v = 0.0f; i32 lato = 1; };
    void drawDetriti(const DetritoRender* v, i32 n);
    // Paletti gia' abbattuti (Andrea 18/11): quota assoluta e lato; il
    // paletto in piedi li' non si disegna piu' (vola via, non si sdoppia).
    static constexpr i32 PALI_ABBATTUTI_MAX = 12;
    void impostaPaliAbbattuti(const f32* z, const i32* lato, i32 n) {
        nPaliAbbattuti_ = std::min(n, PALI_ABBATTUTI_MAX);
        for (i32 i = 0; i < nPaliAbbattuti_; ++i) { paliAbbattutiZ_[i] = z[i]; paliAbbattutiLato_[i] = lato[i]; }
    }
    // V49 VELOCITA (Andrea 13/12), chiavi di dati/config.json lette da Game::init.
    // Spente (default, o chiave assente) il disegno e' quello di sempre.
    // bande_lunghe: bande di asfalto/erba/rumble da 3 segmenti invece di 2
    //   (periodo 1200 invece di 800): a 290 km/h non sembrano piu' tornare indietro.
    //   Anche il puntino sulle pareti della galleria passa da ogni 2 a ogni 6 segmenti.
    // pali_variabili: paletti ogni 1200 o piu', a intensita' che cambia per
    //   tratti (road/paletti_variabili.h, la stessa regola dell'urto in Game).
    void impostaBandeLunghe(bool attive) { bandeLunghe_ = attive; }
    // contagiri_pulito (Andrea 19/12): tacche del contagiri a colore pieno.
    void impostaContagiriPulito(bool attivo) { contagiriPulito_ = attivo; }
    void impostaPaliVariabili(bool attivi) { paliVariabili_ = attivi; }
    // V49 chiave "cordoli" (Andrea 13/12: "le strisce bianche ai lati ad alta
    // velocita' non mi piacciono"): 0 bianchi (di sempre: bianco e colore del
    // tema a bande), 1 tema (colore del tema e la sua ombra, niente bianco),
    // 2 pieni (solo colore del tema). Ponti e rampe restano col parapetto.
    void impostaCordoli(i32 tipo) { cordoli_ = (tipo >= 0 && tipo <= 2) ? tipo : 0; }
    // V49 chiave "fondi_variabili" (render/fondi_variabili.cpp, zone in
    // road/fondi_variabili.h): lastricato attorno agli incroci, cemento sul
    // ponte, tratto allagato prima dell'incrocio. Spenta: asfalto di sempre.
    void impostaFondiVariabili(bool attivi) { fondiVariabili_ = attivi; }
    // V49 (Andrea 14/12: "rimuovi acqua e texture lastricato marrone per adesso"):
    // lastricato e tratto allagato in citta', ognuno dietro la sua chiave.
    void impostaFondiCitta(bool lastricato, bool guado) { fondiLastricato_ = lastricato; fondiGuado_ = guado; }
    // V49 chiave "ponti_cinema" (render/ponti_cinema.cpp): il ponte alto
    // diventa sospeso, cavi accesi e tiranti fra le torri. Spenta: come sempre.
    void impostaPontiCinema(bool attivi) { pontiCinema_ = attivi; }
    // V49 chiave "uscita_ponte" (render/uscita_ponte.cpp, segni in
    // road/uscita_ponte.h): sulla discesa dopo il ponte, sopra spiaggia e
    // prato, paletti ai lati e barriera all'esterno della curva. nullptr
    // (chiave spenta): discesa senza paletti, come sempre.
    void impostaUscitaPonte(const std::vector<u8>* segni) { uscitaSeg_ = segni; }
    const Sprite* risolviPosa(i32 posa, bool& specchia, f32& sterzoResiduo) const;
    void clearGiocatoreSprite() {
        for (Sprite& s : giocatoreSprites_) s = Sprite{};
        for (Sprite& s : stopSprites_) s = Sprite{};
        for (Sprite& s : capelliSprites_) s = Sprite{};
        for (Sprite& s : ruotaSprites_) s = Sprite{};
        luciStopSprite_ = Sprite{};
        for (Sprite& s : fumoSprites_) s = Sprite{};
        for (PuntiComponenti& p : punti_) p = PuntiComponenti{};
    }
    // Stop accesi (Andrea 06/11): per ogni posa un disegno della stessa misura
    // con solo i fanali accesi, sovrapposto quando si frena. Facoltativo: se
    // manca, la posa resta com'e'. Una posa specchiata usa lo stop specchiato.
    void impostaStopSprite(i32 posa, Sprite sprite) {
        if (posa < 0 || posa >= POSA_GIOCATORE_COUNT) return;
        stopSprites_[posa] = std::move(sprite);
    }
    // Capelli mossi (Andrea 18/11): per ogni posa un secondo disegno intero
    // della stessa misura (auto_<posa>_b) con le ciocche della passeggera
    // spostate. Il gioco lo alterna alla posa quando l'auto corre.
    // Facoltativo: se manca, la posa resta ferma.
    void impostaCapelliSprite(i32 posa, Sprite sprite) {
        if (posa < 0 || posa >= POSA_GIOCATORE_COUNT) return;
        capelliSprites_[posa] = std::move(sprite);
    }
    // Aggiunge uno sprite decorativo a bordo strada caricato una volta (DECO1 2c).
    // Il Renderer ne e' proprietario; il chiamante memorizza solo l'indice.
    i32 aggiungiOggettoSprite(Sprite sprite);
    const Sprite* oggettoSprite(i32 indice) const {
        return indice >= 0 && indice < (i32)oggettoSprites_.size() ? &oggettoSprites_[indice] : nullptr;
    }
    // Logo del menu (Andrea 08/11): sprite a schermo, centrato in cx, alto y.
    // Vuoto = il menu scrive solo il testo di riserva.
    void impostaLogo(Sprite s) { logo_ = std::move(s); }
    void impostaLogoGrande(Sprite s) { logoGrande_ = std::move(s); } // schermata iniziale
    bool haLogo() const { return logo_.width > 0; }
    void drawLogo(i32 cx, i32 y, bool grande = false);
    // Insegna al neon (Andrea 31/12): dentro l'area (x0, y0, x1, y1 in pixel del
    // disegno) le lettere si accendono e si spengono ogni ogniS secondi; con alterna
    // partono spente. attive = false: tutte accese, come nel disegno.
    void aggiungiInsegna(i32 indice, const i32 area[4], f32 ogniS, bool alterna);
    void aggiornaInsegne(bool attive, f32 tempoS);
    void clearOggettoSprites() { insegne_.clear(); oggettoSprites_.clear(); dimenticaTabelleColori(); galleriaParete_ = galleriaLuce_ = -1; texGalleriaOk_ = false; }
    // Imposta lo skyline della tappa in corso (DECO1 2b): sprite vuoto = cielo piatto.
    // Il Renderer conserva una copia (skylineSprite_ e skylineA_); va invocato in
    // init()/fineTappa(), mai nel ciclo di gioco.
    void impostaSkyline(Sprite sprite);
    // Avanza lo scorrere orizzontale dello skyline (unita' schermo per frame,
    // chiamato da Game ogni frame: parallasse leggero in curva, DECO1 2e).
    void scorrereSkyline(f32 dx);
    // V49 V6 cielo_musica (chiave config, spenta di serie): finestre dello
    // skyline accese sul battito e fascia di cielo che pulsa coi colori del
    // tema, solo sopra l'orizzonte. impostaCieloMusica accende il disegno (in
    // init); aggiornaCieloMusica riceve il brano che suona una volta per frame.
    void impostaCieloMusica(bool attivo) { cieloMusicaAttivo_ = attivo; }
    // Palazzi con profondita' (Andrea 20/12): parete laterale finta 3D.
    void impostaPalazziProfondi(bool attivo) { palazziProfondi_ = attivo; }
    void impostaLontananzaTenue(bool attivo) { lontananzaTenue_ = attivo; }
    // Profondita' della parete (unita' mondo): ben meno del passo fra due
    // palazzi in fila (800), cosi' fra un palazzo e l'altro resta un vicolo e
    // la facciata del palazzo dopo (disegnata da Andrea) si vede ancora.
    static constexpr f32 PROFONDITA_PALAZZO = 450.0f;
    static f32 profonditaPalazzo(const SpriteInstance& s) { return s.profondita > 0.0f ? s.profondita : PROFONDITA_PALAZZO; }
    // Sole del livello (Andrea 29/12, livello.json "sole", render/sole.cpp).
    struct Sole {
        i32 lato = 0;          // -1 sole a sinistra, +1 a destra, 0 = nessun sole (notte)
        f32 ombra = 0.0f;      // quanto scurisce l'ombra a terra (0..1)
        f32 lunghezza = 1.0f;  // moltiplica la lunghezza dell'ombra
    };
    void impostaSole(const Sole& s) { sole_ = s; }
    // Ombre dei palazzi a terra: dopo la strada, prima degli sprite. fissi ordinato per worldZ.
    void disegnaOmbreSole(const std::vector<SpriteInstance>& fissi, f32 playerZ);
    void aggiornaCieloMusica(const InfoMusica& m, f32 dt) { cieloMusica_.aggiorna(m, dt); }
    // Notte (Andrea 20/12, livello.json "notte", render/notte.cpp): passata
    // sul framebuffer dopo strada e sprite, prima dell'auto e dell'HUD.
    struct NotteFrame {
        f32 forza = 0.0f;              // 0 = giorno (nessun effetto), 1 = notte piena
        f32 playerZ = 0.0f;
        f32 tempo = 0.0f;              // secondi di gioco (auto in senso opposto)
        const f32* lampioniZ = nullptr; // z dei lampioni (ordinati)
        i32 nLampioni = 0;
        f32 teste[2] = {1100.0f, -1100.0f}; // x delle due lampade dal centro strada (unita' mondo)
        f32 testaY = 880.0f;           // altezza delle lampade da terra
        u32 coloreLampioni = 0xFFFFA040u;
        f32 fari = 0.0f;               // 0..1 fari del giocatore
        i32 fariX = 160, fariFugaX = 160, fariBaseY = 196, fariCimaY = 138;
        f32 controManoDa = 0.0f, controManoFino = 1e9f; // viale pieno: solo qui le auto opposte
        f32 fariSterzo = 0.0f;         // -1..1 posa dell'auto: i fari girano con lei (Andrea 20/12 sera)
        bool controMano = false;       // viale: fari delle auto sulla carreggiata opposta
        f32 xControMano = -3500.0f;
    };
    void applicaNotte(const NotteFrame& n);
    // Lampade e fari opposti del frame: dopo drawRoad e prima di drawSprites,
    // che segna quelli coperti da oggetti piu' vicini. applicaNotte li disegna.
    void raccogliLuciNotte(const NotteFrame& n);
    static bool coloreAcceso(u32 c);
    static u32 coloreNotte(u32 c);
    // Viale (Andrea 20/12, via Monsignor Nogara, render/notte.cpp): cordoli
    // dello spartitraffico, carreggiata opposta e triangoli di precedenza
    // davanti alle rotatorie. Dopo drawRoad, prima degli sprite.
    struct VialeFrame {
        f32 playerZ = 0.0f;
        f32 spartitraffico = 1400.0f, opposta = 2400.0f;
        const f32* isoleZ = nullptr;
        i32 nIsole = 0;
        f32 zFine = 1e9f;              // da qui il bivio: niente viale
        // Rotatoria vera (Andrea 20/12): isola tonda centrata oltre il nostro
        // bordo sinistro (sullo spartitraffico), anello a due corsie attorno.
        f32 isolaDalBordo = 1000.0f;   // centro dell'isola a sinistra del nostro bordo
        f32 isolaR = 1350.0f, anello = 1100.0f;
        // Strada di traverso che entra da destra ed esce a sinistra della
        // rotonda (Andrea 20/12 sera): mezza larghezza in unita' mondo.
        static constexpr f32 TRAVERSA_META = 950.0f;
        // Il viale c'e' pieno solo fra pienoDa e pienoFino; fuori, strada
        // singola come negli altri livelli (Andrea 20/12). Andrea 28/12 ("come
        // si apre la doppia corsia mi sembra un po' strano"): la carreggiata
        // opposta non si allarga piu' da zero contro il nostro bordo. E' una
        // strada larga sempre uguale che arriva da sinistra in curva, si mette
        // parallela alla nostra in RAMPA unita' e in fondo se ne va allo stesso modo.
        f32 pienoDa = 0.0f, pienoFino = 1e9f;
        // Viale della tappa seguente visto prima del checkpoint: la sua strada
        // (playerZ negativo, solo le righe oltre la linea).
        const Road* stradaOltre = nullptr;
        static constexpr f32 RAMPA = 20000.0f;  // lunghezza della curva (~0,7 s alla punta)
        static constexpr f32 SVASO = 14000.0f;  // quanto si allontana di lato
        static constexpr f32 LONTANO = 1.0e6f;  // bordo esterno dove la strada corre di traverso
        // Distanza dal tratto pieno: 0 dentro, > RAMPA dove il viale non c'e'.
        f32 fuoriPieno(f32 z) const { return std::max(0.0f, std::max(pienoDa - z, z - pienoFino)); }
        // Quarto di ellisse: 0 (parallela) .. a (di traverso) per d in 0..r.
        static f32 curvaVia(f32 d, f32 r, f32 a) {
            const f32 u = std::min(1.0f, d / r);
            return a * (1.0f - std::sqrt(1.0f - u * u));
        }
        // Bordi della carreggiata opposta a z, come distanza a sinistra del
        // nostro bordo sinistro; false dove non c'e'.
        bool bordiOpposta(f32 z, f32& vicino, f32& lontano) const {
            const f32 d = fuoriPieno(z);
            if (opposta <= 0.0f || d >= RAMPA) return false;
            const f32 r = RAMPA - opposta;
            vicino = spartitraffico + curvaVia(d, RAMPA, SVASO);
            lontano = d < r ? spartitraffico + opposta + curvaVia(d, r, SVASO - opposta) : LONTANO;
            return true;
        }
    };
    void disegnaFondoViale(const VialeFrame& v);
    // Skyline della tappa corrente fuori transizione: usato per fotografare lo
    // skyline della tappa che finisce prima del cambio tappa (FORK1 punto 6).
    const Sprite& skylineCorrente() const { return skylineSprite_; }
    // Avvia la transizione graduale del tema: da `da` (tema della tappa che finisce)
    // al tema attuale (impostato con impostaTema, tema della tappa che comincia)
    // in durataSecondi secondi (FORK1 punto 6). `daSkyline` e' lo skyline della
    // tappa che finisce, fotografato prima del cambio: durante la transizione lo
    // skyline incrocia daSkyline -> skylineA_ (impostato da impostaSkyline per la
    // tappa nuova), sincronizzato con l'interpolazione di tema_, cosi' non c'e'
    // scatto visibile al cambio tappa.
    void iniziaTransizioneTema(const TemaColori& da, const Sprite& daSkyline, f32 durataSecondi);
    // La stessa transizione cominciata prima del checkpoint (Andrea 29/12):
    // cambiano solo cielo e skyline, il terreno resta della tappa che finisce.
    void anticipaTransizioneTema(u32 cieloNuovo, Sprite skylineNuovo, f32 durataSecondi);
    // Al checkpoint: terreno, cordoli e acqua della tappa nuova; cielo e
    // skyline continuano da dove sono arrivati.
    void proseguiTransizioneTema(const TemaColori& nuovo);
    // Sprite, sole e galleria della tappa preparata a parte (game/passaggio_tappa.cpp).
    // Gli sprite cambiano proprietario ma non indirizzo.
    void prendiTappa(Renderer& r);
    // Tappa preparata a parte: gli sprite sponsor sono quelli del Renderer del gioco.
    void usaSponsorDi(const Renderer* r) { sponsorDi_ = r; }

private:
    Framebuffer& fb_;
    const Palette& pal_;

    // Bande alternate (asfalto, erba, rumble) ancorate al segmento del mondo.
    static constexpr i32 BAND_SEGS = 2;
    static constexpr i32 HORIZON_Y = 112;       // riga dell'orizzonte: cielo sopra, terra sotto
    i32 orizzonte_ = HORIZON_Y;                 // orizzonte del frame (HORIZON_Y + beccheggio in salita/discesa)
    void drawSegmentTrapezoid(const Road::ProjectedSeg& cur, const Road::ProjectedSeg& next, bool band, f32 playerZ);
    void drawTerraSospesa(const Road::ProjectedSeg& cur, const Road::ProjectedSeg& next, bool band, f32 playerZ);
    // Torri del ponte alto (Andrea 31/10): dall'acqua a sopra la strada, con trave.
    void drawPilone(const Road::ProjectedSeg& p);
    // V49 ponti_cinema (render/ponti_cinema.cpp): cavi e tiranti del ponte sospeso.
    // Il cavo e' una funzione sola della posizione lungo il ponte (quotaCavo):
    // sale dall'ancoraggio d'inizio alla prima torre, fa le campate fra le
    // torri e ridiscende all'ancoraggio di fine (Andrea 14/12: "i cavi non
    // partono e finiscono correttamente").
    void drawCampataPonte(size_t j0);     // dal campione projs_[j0] (torre o ancoraggio) alla struttura dopo
    void drawCampataVicina();             // dalla telecamera alla prima struttura davanti
    void drawTirante(const Road::ProjectedSeg& p, i32 lato, i32 x, i32 y);
    void strutturaPonte(size_t i, bool torre, bool visibile); // confine projs_[i-1]/projs_[i]
    void drawAncoraggio(const Road::ProjectedSeg& p);
    // Torri del ponte sospeso dentro la strada (Andrea 14/12: "i piloni devono
    // stare DENTRO la strada, non esterni"): sul cordolo, al posto di drawPilone.
    void drawPiloneDentro(const Road::ProjectedSeg& p);
    // Torri, ancoraggi e cavi: lato esterno sul bordo della strada.
    static constexpr f32 SUPPORTO_LARGHEZZA = 150.0f;  // unita' mondo (il cordolo e' largo 168)
    static constexpr f32 SUPPORTO_DISTANZA = 1.0f - 0.5f * SUPPORTO_LARGHEZZA / Road::ROAD_HALF_WORLD;
    bool trovaPonte(i32 idx);             // ponteRun_ = tratto d'acqua di idx; false se senza torri
    f32 posPonte(const Road::ProjectedSeg& p) const; // posizione in segmenti (frazionaria)
    f32 quotaCavo(f32 s) const;           // frazione di TORRE_SOPRA
    f32 prossimaStruttura(f32 s) const;   // torre o ancoraggio dopo s
    struct TrattoPonte { i32 a = -1, e = -1, t0 = 0, tn = -1; }; // acqua in [a, e), torri t0..tn
    TrattoPonte ponteRun_;
    f32 zPonte_ = 0.0f;                   // playerZ del frame
    size_t strutturaVicina_ = 0;          // confine della struttura piu' vicina (0 = nessuna)
    bool strutturaCavo_ = false, strutturaVista_ = false; // ne parte un cavo / e' stata disegnata
    bool pontiCinema_ = false;            // V49 chiave "ponti_cinema"
    static constexpr i32 PILONE_OGNI_SEG = 60;      // un portale ogni 60 segmenti (12000 unita')
    // Galleria (PERC1 D4, Claude 08/11): sezione larga come il portale (1.08 la
    // mezza strada) e alta fino alla trave del portale (2400 - 360 unita').
    static constexpr f32 GALLERIA_LARGHEZZA = 1.08f;
    static constexpr i32 GALLERIA_ADATTAMENTO_SEG = 40;      // segmenti per abituare gli occhi al buio
    static constexpr f32 GALLERIA_LUCE_USCITA_Z = 14000.0f;  // da quanto prima dell'uscita entra la luce del giorno
    static constexpr f32 GALLERIA_ALTEZZA = 2040.0f;
    // Dentro la galleria quello che sta oltre l'uscita si vede solo dalla bocca
    // d'uscita: gli sprite oltre clipGalleriaZ_ si ritagliano a quel rettangolo.
    bool clipGalleria_ = false;
    f32 clipGalleriaZ_ = 0.0f;
    i32 clipGx0_ = 0, clipGx1_ = 0, clipGy0_ = 0;
    bool clipAttivo_ = false; // per lo sprite che si sta disegnando
    // Pixel coperti da pareti/soffitto della galleria (telecamera dentro):
    // quello che sta oltre l'uscita si disegna solo dove la bocca si vede
    // davvero (Andrea 11/11: in curva sbucavano pezzi esterni sulle pareti).
    std::vector<u8> tubo_;
    void segnaTubo(i32 x0, i32 x1, i32 y) {
        if (!dentroGalleria_ || y < 0 || y >= Framebuffer::HEIGHT) return;
        x0 = std::max(0, x0); x1 = std::min(Framebuffer::WIDTH - 1, x1);
        // V48 W2 (02/12, Turno 2, Pi 400): la riga di tubo_ veniva marcata con un
        // ciclo scalare byte per byte (fino a WIDTH scritture per riga, due volte
        // per trapezio dentro la galleria, lv_02 e lv_05). std::fill scrive
        // esattamente gli stessi byte 1 nello stesso intervallo [x0,x1], ma il
        // compilatore puo' vettorizzarlo (memset-like) su Mac ARM e su Pi 400.
        // Il guard x0 > x1 preserva il caso di intervallo vuoto dopo il clamp
        // (prima il ciclo non scriveva nulla; std::fill con first>last e' UB).
        // Stessi byte in tubo_, stessi pixel di clip, resa e replay IDENTICI;
        // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        if (x0 > x1) return;
        u8* riga = tubo_.data() + (size_t)y * Framebuffer::WIDTH;
        std::fill(riga + x0, riga + x1 + 1, (u8)1);
        // Andrea 19/12: distanza della parete in quel pixel (l'ultima scritta,
        // cioe' la piu' vicina: i segmenti vanno dal lontano al vicino).
        f32* rigaZ = tuboZ_.data() + (size_t)y * Framebuffer::WIDTH;
        std::fill(rigaZ + x0, rigaZ + x1 + 1, tuboZCorr_);
    }
    // Andrea 19/12 ("da dentro la galleria si vedono ancora elementi grafici"):
    // nella galleria in curva le auto oltre la svolta passavano sopra le
    // pareti piu' vicine. tuboZ_ = distanza della parete per pixel; uno sprite
    // dentro la galleria non si disegna dove una parete piu' vicina lo copre.
    std::vector<f32> tuboZ_;
    f32 tuboZCorr_ = 0.0f;     // distanza del segmento che si sta disegnando
    f32 tuboZSoglia_ = 1e30f;  // sprite corrente: parete piu' vicina di cosi' = coperto
    bool inTubo(i32 x, i32 y) const {
        return dentroGalleria_ && x >= 0 && y >= 0 && x < Framebuffer::WIDTH && y < Framebuffer::HEIGHT &&
               tubo_[(size_t)y * Framebuffer::WIDTH + (size_t)x] != 0;
    }
    bool dentroGalleria_ = false; // telecamera dentro: clipGalleriaZ_ = uscita
    // Andrea 19/12: un pixel ritagliato come gli sprite oltre la bocca della
    // galleria (fuori dalla bocca o coperto da pareti e soffitto).
    bool fuoriBocca(i32 x, i32 y) const {
        return x < clipGx0_ || x > clipGx1_ || y < clipGy0_ || inTubo(x, y);
    }
    f32 occhiGalleria_ = 0.0f;    // 1 appena entrati (occhi non abituati), 0 dopo ~40 segmenti
    i32 galleriaParete_ = -1, galleriaLuce_ = -1;
    // Colore della trama della galleria in (u, v) (unita' texel, si ripete),
    // gia' tinta del tema e scurita di `buio` (0 = piena luce, 1 = nero).
    u32 texGalleria(i32 u, i32 v, f32 buio) const;
    // V48 W2 (28/11): `lerpColore(c, cieloChiaro, 0.30f)` e' identico per tutti i
    // pixel della galleria (cieloChiaro = tema_.cielo, t fissato). Tabella a 3 canali
    // per valore di canale di `c`, costruita con gli STESSI conti di lerpColore:
    // stessi u32 -> resa e replay IDENTICI, senza 3 mul float + 3 cast per pixel.
    u32 lerpLuceGalleria(u32 c, u32 cielo) const;
    mutable u32 lutLuceGalleria_[3][256] = {};
    mutable u32 lutLuceGalleriaColore_ = 0;
    mutable bool lutLuceGalleriaOk_ = false;
    // V48 W2 (28/11): l'alone del neon sulla parete della galleria e'
    // `lerpColore(c, neonColore, 0.35f)` con neonColore costante per trapezio
    // (solo 2 valori per tema: neonSx tinto del tema, neonDx ciano fisso).
    // Stessa LUT a 3 canali di lerpLuceGalleria, con t=0.35f: stessi u32,
    // resa e replay IDENTICI, senza 3 mul float + 3 cast per pixel dell'alone.
    // Gallerie lente (04/12): i muri alternano neonSx e neonDx, quindi con una
    // sola tabella la si ricostruiva a ogni cambio di muro (~2.900 volte per
    // frame in lv_05_spray). Due tabelle, una per colore: zero ricostruzioni
    // a regime, stessi u32, resa e replay IDENTICI.
    u32 lerpAloneGalleria(u32 c, u32 neon) const;
    mutable u32 lutAloneGalleria_[2][3][256] = {};
    mutable u32 lutAloneGalleriaColore_[2] = {};
    mutable bool lutAloneGalleriaOk_[2] = {};
    mutable u8 lutAloneGalleriaProssima_ = 0; // tabella da riscrivere se nessuna corrisponde
    // Tabella della trama della galleria (16/11, prestazioni): per ogni texel
    // il colore gia' tinto del tema e scurito nei 7 livelli di buio (0..6/6).
    // Stessi conti di prima fatti una volta per tappa invece che per pixel:
    // l'immagine resta identica. Si rifa' se cambiano trama o colore del tema.
    void preparaTexGalleria() const;
    static constexpr i32 TEX_GALLERIA_LIVELLI = 7;
    mutable std::vector<u32> texGalleriaLut_;
    mutable i32 texGalleriaW_ = 0, texGalleriaH_ = 0;
    mutable u32 texGalleriaTema_ = 0;
    mutable bool texGalleriaOk_ = false;
    // Graffiti throw-up: maschera a bolle del testo (0 muro, 1 bordo nero,
    // 2 contorno, 3 riempimento, 4 lucido, 5 estrusione), calcolata una volta.
    struct MascheraGraffito { const char* testo = nullptr; i32 w = 0, h = 0; std::vector<u8> px, ombra; };
    // Colore del graffito nel punto (mx, my) della maschera, 0 = muro. ombra
    // 0..16: sfumatura a trama Bayer fra tre toni (Andrea 08/11 sera).
    // V9 ∞ (25/11, lv_02_atomico giro 38): i tre toni derivati (contorno
    // scuro, luce e ombra del riempimento) dipendono solo da riempi/contorno,
    // invarianti per tutto il trapezio. Calcolati una volta dal chiamante e
    // passati qui invece di rifare 3 lerpColore a ogni pixel del graffito.
    u32 coloreGraffito(const MascheraGraffito& m, i32 mx, i32 my, i32 px, i32 py,
                       u32 riempi, u32 contorno, u32 contornoScuro, u32 luce, u32 scuro) const;
    std::vector<MascheraGraffito> graffiti_;
    const MascheraGraffito& mascheraGraffito(const char* testo);
    // Imbocco della galleria visto da fuori: collina del tema con la fronte di
    // cemento, la bocca resta aperta sull'interno.
    void drawImboccoGalleria(const Road::ProjectedSeg& p, f32 coperto);
    void drawLuceGalleria(i32 cx, i32 cy, i32 w, bool accesa = true);
    static constexpr f32 TORRE_LARGHEZZA = 240.0f;  // unita' mondo
    static constexpr f32 TORRE_DISTANZA = 1.25f;    // centro torre / mezza carreggiata
    static constexpr f32 TORRE_SOPRA = 3200.0f;     // altezza della torre sopra la strada
    static constexpr f32 TORRE_TRAVE = 260.0f;      // spessore della trave in alto
    static constexpr f32 ONDA_PASSO_Z = 260.0f;     // righe di onde sull'acqua (unita' mondo)
    static constexpr f32 ONDA_PASSO_X = 520.0f;     // larghezza di una cella di riflesso
    void drawRoadsideMarkers(f32 playerZ);
    f32 paliAbbattutiZ_[PALI_ABBATTUTI_MAX] = {};
    i32 paliAbbattutiLato_[PALI_ABBATTUTI_MAX] = {};
    i32 nPaliAbbattuti_ = 0;
    bool bandeLunghe_ = false;   // V49 chiave "bande_lunghe"
    bool contagiriPulito_ = false; // chiave "contagiri_pulito"
    bool paliVariabili_ = false; // V49 chiave "pali_variabili"
    const std::vector<u8>* uscitaSeg_ = nullptr; // V49 chiave "uscita_ponte"
    bool palettiUscita(i32 idx) const;           // paletti sulla discesa del ponte (sopra la terra)
    i32 latoBarriera(i32 idx) const;             // lato della barriera sulla discesa, 0 nessuna
    void drawBarrieraUscita(const Road::ProjectedSeg& vicino, const Road::ProjectedSeg& lontano, bool confine, f32 playerZ);
    i32 cordoli_ = 0;            // V49 chiave "cordoli": 0 bianchi, 1 tema, 2 pieni
    bool fondiVariabili_ = false; // V49 chiave "fondi_variabili"
    bool fondiLastricato_ = false, fondiGuado_ = false; // V49 chiavi "fondi_lastricato", "fondi_guado"
    static constexpr u8 FONDO_CITTA = 255; // trapezio in citta': il fondo si sceglie riga per riga
    // Riga di strada col fondo della zona; false = nessun fondo speciale qui
    // (il chiamante disegna l'asfalto di sempre).
    bool disegnaFondoRiga(u8 tipo, i32 lx, i32 rx, i32 y, f32 cx, f32 pxW, f32 z, f32 dzRiga);
    // Colori di un fondo, ricalcolati solo quando cambiano asfalto o tema.
    struct ColoriFondo {
        u32 asfalto[2] = {0, 0}, acquaTema = 0, neonTema = 0;
        bool pronto = false;
        u32 base = 0, giunto = 0, chiaro = 0, schiuma = 0, neon = 0;
        u32 toni[16] = {};
    };
    ColoriFondo coloriFondo_[4];
    const ColoriFondo& coloriFondo(u8 tipo);
    static constexpr i32 BAND_SEGS_LUNGHE = 3;   // bande lunghe: periodo 6 segmenti (1200 unita')
    // Dintorni del ponte e transizioni (Andrea 07/11).
    void drawPila(const Road::ProjectedSeg& p);                 // pila del viadotto sotto le rampe
    void drawFianco(const Road::ProjectedSeg& p);               // spessore dell'impalcato
    void drawPortale(const Road::ProjectedSeg& p, u8 tipo, f32 coperto);     // porta del ponte, autostrada, citta'
    // Pannello con testo in prospettiva: font HUD alla scala intera piu'
    // grande che ci sta; troppo piccolo = righe chiare al posto delle lettere.
    void drawPannelloTesto(i32 x0, i32 y0, i32 x1, i32 y1, const char* testo, u32 fondo, u32 bordo, u32 colTesto);
    void drawPannelloFreccia(i32 x0, i32 y0, i32 x1, i32 y1, i32 verso, u32 bordo); // cartello del bivio
    void drawCuspideBivio(const Road::ProjectedSeg& p, f32 coperto); // cuscino e frecce dove i rami si staccano
    void drawLuciTerra(const Road::ProjectedSeg& p);            // luci di avvicinamento a terra
    void drawLampada(i32 x, i32 y, i32 r, u32 colore, bool accesa);
    // Oggetto a terra del ponte alla profondita' zr: base e centro gia' proiettati.
    void drawOggettoTerra(const SpriteInstance& o, f32 cx, f32 base, f32 scl);
    static constexpr i32 PILA_OGNI_SEG = 12;        // pile del viadotto sotto le rampe
    static constexpr f32 VIADOTTO_VISTA_Z = 9000.0f; // pile e fianco dell'impalcato solo entro questa distanza
    static constexpr i32 LUCI_OGNI_SEG = 3;         // una coppia di luci a terra ogni 3 segmenti
    static constexpr i32 RIVA_ACQUA = Road::RIVA_ACQUA;
    static constexpr i32 RIVA_SABBIA = Road::RIVA_SABBIA;
    static constexpr i32 RIVA_SFUMA = Road::RIVA_SFUMA;
    f32 tempoS_ = 0.0f;
    const std::vector<SpriteInstance>* oggettiTerra_ = nullptr;
    std::vector<std::pair<f32, const SpriteInstance*>> terraOrdine_; // riusato (zero alloc a regime)
    std::vector<std::pair<f32, i32>> spriteOrd_; // ordine di disegno sprite: {zRel, indice} (riusato)
    std::vector<f32> copertura_; // per campione: riga piu' alta della strada piu' vicina (riusato)
    // V9 ∞ (19/11, lv_03_foglie giro 23): i quattro valori per-colonna usati
    // dal campionamento di drawSprite (tx0/tx1, texel centrale, flag area>1)
    // stavano in quattro array separati, quindi il loop delle colonne toccava
    // quattro zone di memoria distanti. Li raccolgo in un'unica tabella di
    // record: un solo puntatore avanza e tutti i campi di una colonna stanno
    // nella stessa cache line. Stessi valori, stesso ordine, stessa immagine.
    struct ColCamp { i32 tx0, tx1, txMid, largh; bool cerca; };
    ColCamp colCamp_[Framebuffer::WIDTH];
    // V9 ∞ (21/11, lv_06_desktop giro 26): colonna sorgente dello skyline
    // (parallasse). `tx` dipende solo da x (skylineScrollX_ e' costante per
    // tutto drawSkyline), quindi viene calcolato una volta per colonna e
    // riusato su ogni riga: stessi indici, stessa immagine, replay identico.
    i32 skylineTx_[Framebuffer::WIDTH];
    // V48 W2 (02/12, Pi 400): la tabella qui sopra dipende solo da
    // (skylineScrollX_, larghezza dello skyline). Sui rettilinei lo scroll non
    // cambia: si ricostruisce solo quando uno dei due operandi cambia. Stessa
    // tabella, stessi tx, resa e replay identici.
    bool skylineTxValida_ = false;
    f32 skylineTxScroll_ = 0.0f;
    i32 skylineTxLarghezza_ = -1;
    // V9 ∞ (20/11, lv_06_desktop giro 24): LUT colore-indice da 256 voci,
    // ricalcolata solo quando cambia la configurazione della palette (puntatore
    // palette propria, offset paletteBase, numero colori). Rimuove dal loop piu'
    // caldo di drawSprite il ramo `if (spPal)`, il modulo `% nPalette` e la
    // maschera `& 255`: resta una sola lettura in tabella per texel. La resa e'
    // identica perche' la LUT contiene esattamente i valori di coloreIdx(idx).
    u32 colLut_[256]{};
    const u32* colLutPal_ = nullptr; // palette propria (spPal) usata per la LUT
    i32 colLutBase_ = -1;            // paletteBase usata per la LUT (motore)
    i32 colLutNPal_ = -1;            // nPalette usato per la LUT (propria)
    // V9 ∞ (25/11, lv_06_desktop giro 38): LUT colore-indice da 256 voci anche
    // per lo skyline, ricalcolata solo quando cambia la configurazione della
    // palette. Prima veniva ricostruita a ogni frame (256 iterazioni, con modulo
    // se la palette e' propria); lo skyline e' costante dentro la tappa, quindi
    // la si riutilizza. Stessi valori di colore, resa e replay IDENTICI.
    u32 skylineLut_[256]{};
    const u32* skylineLutPal_ = nullptr;
    i32 skylineLutBase_ = -1;
    i32 skylineLutNPal_ = -1;
    // V48 W2 (29/11, Pi 400): LUT colore-indice per la lampada della galleria
    // (drawLuceGalleria). `idx % palSN` (palette propria) veniva rifatto a ogni
    // pixel di ogni lampada (decine di lampade per trapezio in lv_02/lv_05).
    // LUT da 256 voci, ricalcolata solo al cambio di palette: stessi colori,
    // resa e replay IDENTICI. drawPlayerCar/pose/D20 intoccate.
    u32 lucePalLut_[256]{};
    const u32* lucePalLutPal_ = nullptr;
    i32 lucePalLutNPal_ = -1;
    // Le tre tabelle qui sopra riconoscono la palette dal puntatore e dal numero
    // di colori. Cambiando livello la memoria si riusa: una palette nuova puo'
    // trovarsi allo stesso indirizzo di quella vecchia, con lo stesso numero di
    // colori, e la tabella vecchia restava in uso (Andrea 29/12: cielo sbagliato
    // alla seconda corsa). Va chiamata ogni volta che si cambiano gli sprite.
    void dimenticaTabelleColori() { foschiaOk_ = false; colLutNPal_ = skylineLutNPal_ = lucePalLutNPal_ = -1; }
    // Toni di lontananza (toni.h): gradino dello sprite in disegno, quello della
    // tabella colori, e colore dell'orizzonte (si rifa' quando cambia lo sfondo).
    i32 lontano_ = 0, colLutLontano_ = 0;
    u32 foschia_ = 0;
    bool foschiaOk_ = false;
    u32 coloreOrizzonte();
    void drawSprite(const SpriteInstance& s, f32 screenX, f32 screenY, f32 scale);
    void drawFiancoPalazzo(const SpriteInstance& s, f32 zRel);
    void drawSkyline(const Sprite& s, f32 visibile = 1.0f); // visibile < 1: sfuma nel cielo
    // Crossfade dello skyline durante la transizione di tema: t = 0 disegna solo
    // da (tappa che finisce), t = 1 solo a (tappa nuova); i pixel trasparenti
    // lasciano vedere il cielo di tema_, gia' interpolato da drawRoad.
    void drawSkylineTransizione(const Sprite& da, const Sprite& a, f32 t);

    std::vector<Road::ProjectedSeg> projs_; // riutilizzato frame su frame (zero alloc a regime)
    // Mappa riga schermo -> segmento strada (distanza/scala/centro), riusata da
    // viale e notte nello stesso frame (stessi projs_/orizzonte_ -> stesso risultato).
    struct RigheStrada {
        static constexpr i32 H = Framebuffer::HEIGHT;
        f32 z[H];
        f32 scala[H];
        f32 centro[H];
        bool salta[H]; // galleria o bivio a due rami: niente viale su questa riga
    };
    void mappaRigheStrada();
    RigheStrada righeStrada_{};
    bool righeStradaOk_ = false;
    // Frecce dei rivali del frame: disegnate dopo tutti gli sprite, cosi'
    // un cartello o un'auto piu' vicina non le copre (array fisso, zero alloc).
    // clip (Andrea 19/12): il rivale sta oltre la bocca della galleria; la
    // freccia segue lo stesso ritaglio dello sprite (bocca e pareti del tubo).
    struct Segnalino { i32 x = 0, y = 0, h = 0; u32 colore = 0; bool clip = false; f32 sogliaTubo = 1e30f; };
    static constexpr i32 SEGNALINI_MAX = 8;
    Segnalino segnalini_[SEGNALINI_MAX];
    void drawSegnalino(const Segnalino& e);
    std::vector<Sprite> sponsorSprites_;    // cartelloni 128x64, caricati una volta (zero alloc in gioco)
    struct Insegna { i32 sprite, prima; std::vector<u32> accesi; u32 spento; f32 ogniS; bool alterna, accesa; };
    std::vector<Insegna> insegne_;            // voci di palette accese o spente in oggettoSprites_
    std::vector<Sprite> oggettoSprites_;      // oggetti decorativi bordo strada (DECO1 2c)
    Sprite stopSprites_[POSA_GIOCATORE_COUNT];      // stop accesi per posa (facoltativi)
    Sprite capelliSprites_[POSA_GIOCATORE_COUNT];   // posa con i capelli mossi (facoltativa, Andrea 18/11)
    Sprite giocatoreSprites_[POSA_GIOCATORE_COUNT]; // auto del giocatore per posa (P1 punto 4, RIV punto 3); vuoto = rettangolo sintetico
    Sprite ruotaSprites_[3];                        // componenti ruota_1..3 (AUTO1 A2)
    const Road* roadCorr_ = nullptr;               // strada del frame (incroci), impostata da drawRoad
    Sprite logoGrande_;                             // lo stesso, per la schermata iniziale
    Sprite logo_;                                   // logo del menu (segnaposto OPEN RUN)
    Sprite luciStopSprite_;                         // componente luci_stop (AUTO1 A2)
    Sprite fumoSprites_[3];                         // componenti fumo_1..3 dello scarico (AUTO1 A2)
    PuntiComponenti punti_[POSA_GIOCATORE_COUNT];   // posizioni componenti per fotogramma (auto_giocatore.json)
    i32 grigliaW_ = 64, grigliaH_ = 32;             // griglia dei componenti (auto_giocatore.json)
    std::vector<Sprite> rivaleSprites_;       // auto rivali (RIV punto b)
    std::vector<Sprite> incrocioSprites_;     // auto di lato degli incroci (dritta, specchiata)
    std::vector<Sprite> trafficoSprites_;     // traffico comune
    Sprite skylineSprite_;                  // skyline della tappa in corso (DECO1 2b)
    Sprite skylineDa_;                      // skyline all'inizio della transizione di tema
    Sprite skylineA_;                       // skyline a fine transizione di tema
    f32 skylineScrollX_ = 0.0f;             // scorrere orizzontale skyline, parallasse in curva (DECO1 2e)
    // V49 V6 cielo_musica (chiave config): fascia e finestre dietro/sopra lo skyline.
    CieloMusica cieloMusica_;
    Sole sole_;
    bool palazziProfondi_ = false; // chiave palazzi_profondi (Andrea 20/12)
    bool lontananzaTenue_ = false; // chiave lontananza_tenue (Andrea 29/12)
    bool cieloMusicaAttivo_ = false;
    struct LuceNotte {
        i32 x, y, r;
        i32 riflesso;   // 0 = lampione, > 0 = faro con la sua scia
        f32 z;          // distanza dalla telecamera
        u32 sotto[3];   // pixel a sinistra, al centro e a destra prima degli sprite piu' vicini
        bool coperta;
    };
    static constexpr f32 LUCE_MARGINE_Z = 250.0f; // il lampione stesso non copre la sua luce
    static constexpr u32 MARCA_LUCE = 0x01000000u; // un passo di alfa
    void fotografaLuci(f32 zSprite);
    void chiudiLuci();
    std::vector<LuceNotte> luciNotte_; // dalla piu' lontana
    size_t luciViste_ = 0;
    f32 lastPlayerX_ = 0.0f;                // playerX dell'ultima drawRoad (per drawSprites)
    bool lineaArrivo_ = false;              // scacchi sul traguardo (fine del tracciato)
    u32 meteColSx_ = 0xFFFFFFFFu, meteColDx_ = 0xFFFFFFFFu; // colori dei rami sui cartelli del bivio
    const Road* stradaOltre_ = nullptr;
    const Renderer* sponsorDi_ = nullptr;
    TemaColori temaOltre_;                  // colori oltre il checkpoint (tappa scelta)
    bool temaOltreAttivo_ = false;
    f32 giro_ = 0.0f;                       // lunghezza del tracciato dell'ultima drawRoad
    TemaColori tema_;                       // colori di ambiente della tappa
    // Stato della transizione graduale di tema tra due tappe (FORK1 punto 6).
    TemaColori temaDa_;                     // tema di partenza (tappa che finisce)
    TemaColori temaA_;                      // tema di arrivo (tappa che comincia), fisso durante la transizione
    f32 transizioneT_ = 1.0f;               // 1.0 = transizione finita (tema_ e' il tema attuale)
    f32 transizioneDurataS_ = 0.0f;         // durata in secondi (0 = scatto immediato)
    std::vector<HudElemento> hud_;          // elementi di hud.json (caricati una volta)
};

} // namespace sgl
