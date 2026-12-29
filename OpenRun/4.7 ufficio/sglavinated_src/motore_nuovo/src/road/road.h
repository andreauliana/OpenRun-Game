// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "road/road_segment.h"
#include <algorithm>
#include <cmath>
#include <vector>

namespace sgl {

// Strada a segmenti con curve e salite.
// Genera il tracciato da una lista di descrittori (curve, colline) e
// proietta i segmenti visibili nello spazio dello schermo (320x224).
class Road {
public:
    static constexpr i32 SEG_LEN = 200;      // lunghezza di un segmento (unita' mondo)
    static constexpr i32 DRAW_DIST = 300;    // quanti segmenti disegnare davanti
    // --- Costanti di proiezione (da tarare su Pi 400) ---
    static constexpr f32 ROAD_WIDTH = 2400.0f;    // larghezza intera carreggiata, unita' mondo
    static constexpr f32 ROAD_HALF_WORLD = 1200.0f; // bordo strada; playerX clampato a ±900 (player.cpp) sta dentro
    static constexpr f32 DEPTH = 0.84f;           // 1/tan(FOV/2), FOV 100°; scala di proiezione s = DEPTH/z
    static constexpr f32 Z_NEAR = 60.0f;          // sotto questa distanza il segmento non si proietta (evita 1/z esploso)
    static constexpr f32 CAM_HEIGHT = 1000.0f; // altezza telecamera
    static constexpr f32 CAM_Z = 0.0f;       // (relativa all'auto, gestita in update)
    // curva di livello.json -> curvatura (variazione di pendenza laterale per unita').
    // Con curva 0.8 la strada all'orizzonte si sposta di circa mezzo schermo.
    static constexpr f32 CURVE_SCALE = 3.0e-4f;
    // collina di livello.json -> quota assoluta della strada (unita' mondo).
    static constexpr f32 HILL_HEIGHT = 6000.0f;
    // Bivio a fine tappa (solo in gara): la strada si apre in due rami.
    static constexpr i32 BIVIO_SEG = 1200;         // segmenti finali occupati dal bivio. Aumentato (FORK1 @developer, 25/10: raggio piu' ampio nell'apertura del bivio, i due rami si separano piu' dolcemente su piu' segmenti, senza scatti di prospettiva; alla scelta bloccata d == BIVIO_DIST e centro del ramo scelto == 0, coerente con il ricentramento in game.cpp).
    // Rettilineo in piano prima e dentro il bivio (Andrea 29/10): parte
    // BIVIO_RETTILINEO_PRIMA segmenti prima dell'apertura e finisce
    // BIVIO_RETTILINEO_DOPO segmenti dopo il blocco della scelta; curve e
    // quote entrano ed escono in BIVIO_RACCORDO segmenti (~1 s a tutta velocita').
    static constexpr i32 BIVIO_SEG_MIN = 600;     // sotto, l'apertura dei rami e' troppo brusca
    static constexpr i32 BIVIO_RETTILINEO_PRIMA = 200;
    static constexpr i32 BIVIO_RETTILINEO_DOPO = 0;
    static constexpr i32 BIVIO_RACCORDO = 120;
    static constexpr f32 BIVIO_DIST = 1900.0f;     // centro di ogni ramo a bivio aperto (unita' mondo)
    static constexpr f32 SVOLTA_RAMPA_S = 1.5f;     // la curva via del ramo non scelto entra in 1.5 s (Andrea 18/11)
    // Andrea 29/12 (passaggi fra livelli): 5.0e-5 invece di 4.0e-4, il ramo non
    // scelto si vede allontanarsi invece di sparire in circa 0,4 secondi.
    static constexpr f32 BIVIO_SVOLTA = 5.0e-5f;   // quanto il ramo non scelto si allontana (curva via). Aumentato (feedback Andrea 23/10, FORK1: prova runner Mac): i due rami del bivio divergono di piu' cosi' l'auto sul ramo scelto non tocca i bordi della parte centrale al bivio.

    Road();
    explicit Road(u32 seed);

    // Costruisce il tracciato con un segmento per valore (curva, collina).
    // seed per RNG eventuale.
    void build(std::vector<f32> curves, std::vector<f32> hills, u32 seed);

    // Descrittore di un segmento (dati di livello.json): curva/collina/lunghezza.
    // Usato da Game::init per costruire il tracciato da dati.
    struct SegmentDesc {
        f32 curva = 0.0f;
        f32 collina = 0.0f;
        i32 lunghezza = SEG_LEN;
        // Raccordo in entrata/uscita del tratto (segmenti). -1 = automatico:
        // min(lunghezza/3, 60). 0 disabilita il raccordo per quel lato.
        // L'uscita di un tratto raccorda alla curva del tratto successivo
        // (anello: l'ultimo torna al primo).
        i32 entrata = -1;
        i32 uscita = -1;
        // Larghezza della carreggiata (Andrea 27/10: strada che si allarga a piu'
        // corsie): 1 = 2 corsie, 2 = 4 corsie. Raccordata in LARGHEZZA_RACCORDO
        // segmenti; sempre 1 negli ultimi BIVIO_SEG segmenti (bivio).
        f32 larghezza = 1.0f;
        // Dune / rialzi (Andrea 27/10): `onde` dossi alti `dune` (stessa unita'
        // di collina) sopra la quota del tratto; tornano a zero ai due capi.
        // onde = 1 e' un dosso solo (cresta cieca), 3-5 sono dune.
        f32 dune = 0.0f;
        i32 onde = 0;
        // Campo `acqua` (0/1, default 0): quando 1, ai lati del tratto vengono usati
        // i colori `acqua` del tema al posto di `erba`/`erbaAlt` (regola PIST1 punto 1).
        f32 acqua = 0.0f;
        // Quota dell'acqua sotto il ponte (stessa unita' di collina, default 0):
        // con il ponte piu' alto (collina 0.6) l'acqua resta in basso e il
        // ponte si vede sospeso, con i piloni (Andrea 31/10).
        f32 acquaQuota = 0.0f;
        // Campo `sospeso` (0/1, default 0): strada su viadotto (rampe del ponte
        // alto). Il terreno ai lati resta a acqua_quota e non sale con la
        // strada: salendo e scendendo dal ponte si vede il vuoto sotto, non un
        // prato che si alza fino alla carreggiata (Andrea 06/11).
        f32 sospeso = 0.0f;
        // Campo `traffico` (PERC1 D2): moltiplicatore della densita' di traffico
        // del tratto (1.0 = normale, 1.6 = piu' auto, 0.5 = meno). La distanza fra
        // un veicolo e il successivo si divide per questo valore. Default 1.0.
        f32 traffico = 1.0f;
        // Campo `galleria` (0/1, default 0, PERC1 D4): tratto in galleria.
        f32 galleria = 0.0f;
        // Campo `incroci` (Andrea 08/11, default 0): quanti incroci a 90 gradi
        // tagliano il tratto, distribuiti a distanza uguale. Solo in citta'.
        i32 incroci = 0;
    };
    // Incroci a 90 gradi: strada perpendicolare larga 2*INCROCIO_MEZZA, con
    // marciapiedi e strisce pedonali sulla strada principale ai due lati.
    static constexpr f32 INCROCIO_MEZZA = 1100.0f;
    static constexpr f32 INCROCIO_MARCIAPIEDE = 220.0f;
    static constexpr f32 INCROCIO_STRISCE = 520.0f; // profondita' delle strisce pedonali
    static constexpr f32 INCROCIO_ZONA = INCROCIO_MEZZA + INCROCIO_MARCIAPIEDE + 160.0f + INCROCIO_STRISCE;
    // Centri degli incroci (z sulla tappa, unita' mondo), in ordine.
    const std::vector<f32>& incroci() const { return incrociZ_; }
    // Rotatorie vere del viale (Andrea 20/12): attorno a ogni centro zc la
    // strada si sposta di lato di `ampiezza` (piano per +-piano, raccordo lungo
    // `rampa`), poi torna. Solo disegno: la x dell'auto resta relativa alla
    // strada, quindi si gira attorno all'isola senza sterzare. Vuoto = niente.
    void impostaSpostamenti(const std::vector<f32>& centri, f32 ampiezza, f32 piano, f32 rampa) {
        spostCentri_ = centri; spostA_ = ampiezza; spostPiano_ = piano; spostRampa_ = rampa;
    }
    f32 spostamentoAt(f32 z) const {
        if (spostCentri_.empty() || spostRampa_ <= 0.0f) return 0.0f;
        const f32 giro = (f32)totalLen_;
        f32 s = 0.0f;
        for (f32 c : spostCentri_) {
            f32 d = std::fabs(z - c);
            if (giro > 0.0f && d > giro * 0.5f) d = giro - d;
            if (d >= spostPiano_ + spostRampa_) continue;
            if (d <= spostPiano_) return spostA_;
            const f32 t = 1.0f - (d - spostPiano_) / spostRampa_;
            s = std::max(s, spostA_ * t * t * (3.0f - 2.0f * t));
        }
        return s;
    }
    // Distanza con segno di z dal centro dell'incrocio vicino (1e9 se lontano).
    f32 incrocioD(f32 z) const;
    // Segmenti per allargare/stringere la strada: ~1 s a tutta velocita', cosi'
    // chi e' nella corsia esterna ha il tempo di rientrare.
    static constexpr i32 LARGHEZZA_RACCORDO = 150;

// Campo `acqua` (0/1, default 0): quando 1, ai lati del tratto vengono usati
// i colori `acqua` del tema al posto di `erba`/`erbaAlt` (regola PIST1 punto 1).
// Scritta in SegmentDesc e letta in leggiCampiTratto.
    f32 acqua = 0.0f;

    // Costruisce il tracciato da descrittori: ogni descrittore diventa
    // "lunghezza" segmenti da SEG_LEN, con curva e collina raccordate.
    void build(const std::vector<SegmentDesc>& descs, u32 seed);

    // Avanza la posizione "occhi" di dt unita' lungo la strada (chiamato ogni frame).
    void advance(f32 dt);

    // Restituisce la curva (seg.curve) del segmento che contiene la posizione
    // z (unita' mondo). Cammina le lunghezze cumulative con wrap sul tracciato
    // circolare. Restituisce 0 se il tracciato e' vuoto o z non e' trovato.
    // Zero alloc, deterministico, nessun orologio di sistema.
    f32 curvaAt(f32 z) const;
    // Quota della strada (unita' mondo) alla posizione z, interpolata nel segmento.
    f32 quotaAt(f32 z) const;
    // Larghezza della carreggiata (moltiplicatore di ROAD_WIDTH) alla posizione z.
    f32 larghezzaAt(f32 z) const;
    // Moltiplicatore della densita' di traffico (1.0 = normale) alla posizione z.
    f32 trafficoAt(f32 z) const;
    // true se z e' su un ponte (segmento con acqua ai lati).
    bool acquaAt(f32 z) const;
    // true se z e' su un tratto sospeso (ponte o sue rampe): niente oggetti ai lati.
    bool sospesoAt(f32 z) const;
    // true se z e' in galleria (PERC1 D4): niente oggetti, cartelloni o alberi.
    bool galleriaAt(f32 z) const;
    // Beccheggio della telecamera in pixel (Andrea 11/11): in salita l'orizzonte
    // scende, in discesa sale, di pochi pixel; zero in piano e sui dossi piccoli.
    // Dipende solo dalla posizione (niente stato: replay identici).
    f32 beccheggioPx(f32 z) const;
    static constexpr f32 BECCHEGGIO_PX_MAX = 7.0f;
    // V49 camera_mobile (Andrea 13/12: "la linea dell'orizzonte deve muoversi
    // durante il gioco se ci sono salite", "maggiore movimento di camera"):
    // stesso beccheggio, piu' ampio e che guarda avanti (road/camera_mobile.cpp).
    // Spenta = beccheggio di sempre.
    void impostaCameraMobile(bool c) { cameraMobile_ = c; }
    bool cameraMobile() const { return cameraMobile_; }
    f32 beccheggioMobilePx(f32 z) const;
    static constexpr f32 BECCHEGGIO_MOBILE_PX_MAX = 16.0f;
    // Indice del segmento che contiene z (con wrap): O(1), tutti i segmenti
    // sono lunghi SEG_LEN (prima si scorreva tutta la lista a ogni chiamata).
    i32 indiceSegmento(f32 z) const;

    // Dintorni del ponte (Andrea 07/11): segmenti di spiaggia/mare sotto le
    // rampe, luci di avvicinamento a terra prima e dopo il ponte e prima del bivio.
    static constexpr i32 RIVA_SEG = 90;        // fin dove la riva cambia il terreno sotto le rampe
    static constexpr i32 LUCI_PONTE_SEG = 90;  // luci a terra prima della rampa e dopo la discesa
    static constexpr i32 LUCI_BIVIO_SEG = 120; // luci prima che la strada si apra al bivio
    // Terreno sotto le rampe secondo riva: mare entro RIVA_ACQUA segmenti dal
    // ponte (a RIVA_ACQUA la battigia), poi spiaggia, poi spiaggia che sfuma nel prato.
    static constexpr i32 RIVA_ACQUA = 34;
    static constexpr i32 RIVA_SABBIA = 22;
    static constexpr i32 RIVA_SFUMA = 18;
    // Portale sopra la strada all'inizio del segmento idx (tipo come RoadSegment::portale).
    void impostaPortale(i32 idx, u8 tipo) {
        if (idx >= 0 && idx < (i32)segs_.size()) segs_[(size_t)idx].portale = tipo;
    }
    // Ricalcola riva, luci e porte del ponte (fine di build; bivio cambia le luci).
    void calcolaDintorni();
    // Bivio leggibile (Andrea 11/11: "segnalare il bivio, e alla fine
    // segnalazione e check del nuovo arrivo di livello"). Portali calcolati
    // da calcolaDintorni quando il bivio e' attivo:
    //   5 = cartello a portale con le due mete, CARTELLO_BIVIO_SEG prima
    //       dell'apertura e di nuovo PRESEGNALE_BIVIO_SEG prima (preavviso);
    //   6 = cuspide dello spartitraffico (cuscino a strisce e frecce), dove i
    //       due rami si staccano;
    //   7 = CHECKPOINT: portale sul ramo scelto alla fine della tappa, con la
    //       linea di check sull'asfalto (Renderer).
    static constexpr i32 CARTELLO_BIVIO_SEG = 40;
    static constexpr i32 PRESEGNALE_BIVIO_SEG = 190;
    // Zebratura dello spartitraffico: dove i due rami si sovrappongono meno
    // di questa larghezza (unita' mondo) l'asfalto fra i bordi interni e'
    // dipinto a strisce oblique (niente "centro" in cui restare).
    static constexpr f32 ZEBRA_LARGHEZZA = 1500.0f;
    // Profondita' della linea di check (unita' mondo) oltre la fine della tappa.
    static constexpr f32 CHECK_PROF = 400.0f;
    // z della cuspide (dove fra i rami si apre il varco); 0 senza bivio.
    f32 bivioNasoZ() const { return nasoZ_; }

    // Proietta i segmenti visibili a partire da playerZ e riempie out (max DRAW_DIST).
    // Carreggiate a una posizione del tracciato: una sola, o i due rami del bivio.
    // centro[] e' lo spostamento laterale dal centro strada (unita' mondo),
    // fattore la larghezza di ciascun ramo rispetto alla strada intera.
    struct Carreggiate {
        f32 centro[2] = {0.0f, 0.0f};
        f32 fattore = 1.0f;
        bool doppia = false;
    };
    // Attiva il bivio sugli ultimi BIVIO_SEG segmenti (gara a tappe). La scelta
    // si blocca a bivioBloccoZ(): da li' i rami sono separati dallo spartitraffico.
    void impostaBivio(bool attivo) {
        if (bivio_ != attivo) { bivio_ = attivo; calcolaDintorni(); }
    }
    bool bivioAttivo() const { return bivio_; }
    // Lunghezza del bivio della tappa (livello.json "bivio_segmenti"; Andrea
    // 28/12: finale di lv_03 troppo lungo). Senza campo BIVIO_SEG. Prima di build().
    void impostaBivioSeg(i32 seg) { bivioSeg_ = seg < BIVIO_SEG_MIN ? BIVIO_SEG_MIN : (seg > BIVIO_SEG ? BIVIO_SEG : seg); }
    i32 bivioSeg() const { return bivioSeg_; }
    f32 bivioInizioZ() const { return (f32)(totalLen_ - bivioSeg_ * SEG_LEN); }
    // Da qui, scelto il ramo, i paletti ci sono anche nel bivio: oltre la vista
    // che si aveva al blocco, cosi' nessuno compare gia' vicino (disegno e urti).
    f32 bivioPalettiZ() const { return bivioBloccoZ() + (f32)((DRAW_DIST + 4) * SEG_LEN); }
    f32 bivioBloccoZ() const { return bivioInizioZ() + 0.6f * (f32)(bivioSeg_ * SEG_LEN); }
    // zAbs: distanza dall'inizio della tappa (anche oltre la fine). lato: 0 = scelta
    // aperta (rami a -D e +D), -1/+1 = ramo scelto, ricentrato a 0 (l'altro curva via).
    Carreggiate carreggiate(f32 zAbs, i32 lato) const;
    // V48 W2: come carreggiate, ma con l'indice del segmento gia' noto al
    // chiamante (Road::project) quando zAbs e' strettamente dentro quel
    // segmento: evita la divisione intera di indiceSegmento (~4800/frame).
    // idxHint < 0 rientra esattamente nel percorso di carreggiate standard.
    Carreggiate carreggiate(f32 zAbs, i32 lato, i32 idxHint) const;
    // V48 W2 (30/11): come sopra, ma con la larghezza del segmento idxHint
    // gia' letta dal chiamante (Road::project la legge una volta per segmento
    // invece di una volta per campione). Stesso float, stesse carreggiate.
    Carreggiate carreggiate(f32 zAbs, i32 lato, i32 idxHint, f32 larghezzaIdx) const;
    // V48 W2 (30/11, Turno 2): come sopra, ma con inizio/blocco del bivio
    // gia' calcolati dal chiamante (Road::project li calcola una volta per
    // frame invece di ~4800 volte). Stessi operandi e stesso ordine nei rami
    // che li usano -> stesse carreggiate, resa e replay IDENTICI.
    Carreggiate carreggiate(f32 zAbs, i32 lato, i32 idxHint, f32 larghezzaIdx,
                            f32 inizioBivio, f32 bloccoBivio) const;
    f32 larghezzaAtIdx(i32 i) const;

    struct ProjectedSeg {
        i32 index;
        f32 worldX, worldY, worldZ;  // centro strada: x laterale rispetto alla telecamera, quota, distanza
        f32 scale;                   // scala di proiezione (cameraY / zRel)
        f32 screenX;                 // centro orizzontale sullo schermo
        f32 screenY;                 // base sullo schermo
        Carreggiate carr;            // rami del bivio a questa profondita'
        bool acqua = false;          // ponte: acqua ai lati
        f32 acquaY = 0.0f;           // riga dello schermo del pelo dell'acqua a questa distanza
        bool sospeso = false;        // terreno in basso (a acquaY): ponte o rampe
        u8 galleria = 0;             // 1 = segmento in galleria (PERC1 D4)
        i16 riva = -1;               // copie di RoadSegment (dintorni del ponte)
        i16 luci = -1;
        i8 versoLuci = 0;
        u8 portale = 0;
    };
    void project(f32 playerX, f32 playerZ, std::vector<ProjectedSeg>& out, i32 latoBivio = 0) const;

    const std::vector<RoadSegment>& segments() const { return segs_; }
    i32 totalLength() const { return totalLen_; }

    f32 playerX = 0.0f;   // offset laterale dell'auto (input del frame)
    f32 playerZ = 0.0f;   // posizione assoluta sul tracciato
    f32 cameraY = CAM_HEIGHT;

    // Tempo (secondi) trascorso dalla scelta del ramo al bivio. Serve a far
    // tornare gradualmente il fattore del ramo scelto a 1.0 (circa 1 secondo)
    // cosi' il cambio tappa non scatta in larghezza.
    f32 secondiDaSceltaBivio_ = 0.0f;
    void setSecondiDaSceltaBivio(f32 secondi) { secondiDaSceltaBivio_ = secondi; }

    // Curva/collina di inizio tappa: se impostate, build() le usa come punto di
    // partenza del raccordo della prima curva/collina, raccordando il nuovo
    // tracciato con la tappa che finisce (nessuno scatto di prospettiva).
    f32 curvaInizioTappa_ = 0.0f;
    bool curvaInizioTappaSet_ = false;
    f32 collinaInizioTappa_ = 0.0f;
    bool collinaInizioTappaSet_ = false;
    void setCurvaInizioTappa(f32 c) { curvaInizioTappa_ = c; curvaInizioTappaSet_ = true; }
    void setCollinaInizioTappa(f32 c) { collinaInizioTappa_ = c; collinaInizioTappaSet_ = true; }

private:
    std::vector<f32> spostCentri_;
    f32 spostA_ = 0.0f, spostPiano_ = 0.0f, spostRampa_ = 0.0f;
    bool cameraMobile_ = false;
    std::vector<RoadSegment> segs_;
    i32 totalLen_ = 0;
    f32 curX = 0.0f, curY = 0.0f, curZ = 0.0f; // cursore di costruzione
    u32 seed_ = 1;
    bool bivio_ = false;
    i32 bivioSeg_ = BIVIO_SEG;
    f32 nasoZ_ = 0.0f;
    std::vector<f32> incrociZ_;
};

} // namespace sgl
