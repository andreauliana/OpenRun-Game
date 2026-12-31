// SPDX-License-Identifier: MIT
#include "render/renderer.h"
#include "render/toni.h"
#include "render/dissolvenza.h"
#include "road/fondi_variabili.h" // V49 fondi_variabili
#include "render/font_hud.h"
#include "render/font_mini.h"
#include "render/font_titolo.h"
#include "road/paletti_variabili.h" // V49 pali_variabili
#include <cstdio>
#include <algorithm>
#include <array> // LUT ombra checkpoint (V48 W2)
#include <cmath> // std::fmod per il wrap di zRel
#include <utility> // std::move

namespace sgl {
namespace {
// Ciclo lungo (10 segmenti): a velocita' massima la pista avanza ~500 unita' a
// frame, con un ciclo di 800 le strisce sembravano ferme o all'indietro.
constexpr f32 LANE_DASH_CYCLE = 2000.0f;
constexpr f32 LANE_DASH_LENGTH = 1000.0f;
constexpr f32 LINEA_ARRIVO_PROF = 600.0f; // traguardo: 3 file di scacchi da 200 unita'
constexpr f32 ROADSIDE_MARKER_SPACING = 600.0f;
// Trama ordinata Bayer 4x4 (regole palette/dithering 29/10): riva del ponte.
constexpr u8 BAYER4[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

// V48 W2 (28/11, Pi 400): ombra del portale CHECKPOINT sul terreno, riga ~914:
// `lerpColore(c, 0xFF000000u, 0.55f)` per pixel nella banda d'ombra. Gli operandi
// sono fissi (a = nero in tutti i canali, t = 0.55f): ogni canale d'uscita
// dipende SOLO dal canale corrispondente di c, con la stessa formula
// mix(x, 0, t) = (i32)(x + (0 - x) * t) & 0xFF. Una LUT di 256 voci costruita
// chiamando lerpColore con lo stesso operando e lo stesso t, nello stesso ordine,
// restituisce bit per bit lo stesso u32 (stessi float, stessa cast). Costruita una
// volta (static const, zero lavoro per frame), elimina 3 mul float + 3 cast +
// overhead di lambda per pixel. Stessi pixel, resa e replay IDENTICI; la auto del
// giocatore e D20 restano intoccati.
inline u32 ombraCheckpoint(u32 c) {
    static const std::array<u8, 256> lut = [] {
        std::array<u8, 256> t{};
        for (i32 i = 0; i < 256; ++i)
            t[(size_t)i] = (u8)(Renderer::lerpColore((u32)i, 0xFF000000u, 0.55f) & 0xFFu);
        return t;
    }();
    return 0xFF000000u
         | ((u32)lut[(c >> 16) & 0xFFu] << 16)
         | ((u32)lut[(c >> 8) & 0xFFu] << 8)
         |  (u32)lut[c & 0xFFu];
}

// V48 W2 (28/11, Pi 400): bande di sporco nel paesaggio della galleria
// (~riga 2019/2040): `lerpColore(c, nero, 0.25f)` e `... 0.2f` hanno operandi
// fissi (a = nero in tutti i canali, t costante): ogni canale d'uscita dipende
// SOLO dal canale corrispondente di c, con mix(x,0,t)=(i32)(x - x*t)&0xFF.
// LUT da 256 voci costruite una volta (static const) chiamando lerpColore con
// lo stesso operando e lo stesso t, nello stesso ordine -> u32 bit-identico.
// Tolti 3 mul float + 3 cast + overhead lambda per pixel. Stessi pixel, resa e
// replay IDENTICI; auto del giocatore e D20 intoccati.
inline u32 sporcoCemento(u32 c) {
    static const std::array<u8, 256> lut = [] {
        std::array<u8, 256> t{};
        for (i32 i = 0; i < 256; ++i)
            t[(size_t)i] = (u8)(Renderer::lerpColore((u32)i, 0xFF000000u, 0.25f) & 0xFFu);
        return t;
    }();
    return 0xFF000000u
         | ((u32)lut[(c >> 16) & 0xFFu] << 16)
         | ((u32)lut[(c >> 8) & 0xFFu] << 8)
         |  (u32)lut[c & 0xFFu];
}
inline u32 sporcoRoccia(u32 c) {
    static const std::array<u8, 256> lut = [] {
        std::array<u8, 256> t{};
        for (i32 i = 0; i < 256; ++i)
            t[(size_t)i] = (u8)(Renderer::lerpColore((u32)i, 0xFF000000u, 0.2f) & 0xFFu);
        return t;
    }();
    return 0xFF000000u
         | ((u32)lut[(c >> 16) & 0xFFu] << 16)
         | ((u32)lut[(c >> 8) & 0xFFu] << 8)
         |  (u32)lut[c & 0xFFu];
}

// V48 W2 (28/11, Pi 400): vetro spento della plafoniera della galleria,
// `lerpColore(c, 0xFF101018u, 0.6f)` per pixel in drawLuceGalleria. Gli operandi
// sono fissi (a = 0xFF101018u in tutti i canali, t = 0.6f): ogni canale d'uscita
// dipende SOLO dal canale corrispondente di c. La tabella a 3 canali e' costruita
// una volta (static const) chiamando lerpColore con gli STESSI operandi, lo
// STESSO t e lo STESSO ordine -> u32 bit per bit identico. Tre lookup al posto
// di 3 mul float + 3 cast + overhead di lambda per pixel; stessi pixel, resa e
// replay IDENTICI; auto del giocatore e D20 intoccati.
inline u32 vetroSpento(u32 c) {
    static const std::array<std::array<u8, 256>, 3> lut = [] {
        std::array<std::array<u8, 256>, 3> t{};
        for (i32 i = 0; i < 256; ++i) {
            t[0][(size_t)i] = (u8)((Renderer::lerpColore((u32)i << 16, 0xFF101018u, 0.6f) >> 16) & 0xFFu);
            t[1][(size_t)i] = (u8)((Renderer::lerpColore((u32)i << 8,  0xFF101018u, 0.6f) >> 8)  & 0xFFu);
            t[2][(size_t)i] = (u8)((u32)Renderer::lerpColore((u32)i,       0xFF101018u, 0.6f)        & 0xFFu);
        }
        return t;
    }();
    return 0xFF000000u
         | ((u32)lut[0][(c >> 16) & 0xFFu] << 16)
         | ((u32)lut[1][(c >> 8) & 0xFFu] << 8)
         |  (u32)lut[2][c & 0xFFu];
}
}

Renderer::Renderer(Framebuffer& fb, const Palette& pal) : fb_(fb), pal_(pal) {
    // Preallocato una volta: zero allocazioni per frame nel ciclo di gioco.
    projs_.reserve(Road::DRAW_DIST);
    copertura_.reserve(Road::DRAW_DIST);
    // V47 V7/V9: buffer per-frame di drawRoad/drawSprites con capienza piena
    // per evitare riallocazioni nel ciclo (oggetti terra/scena variano per livello).
    terraOrdine_.reserve(2048);
    luciNotte_.reserve(256);   // lampade e fari in vista di notte
    spriteOrd_.reserve(2048);  // scena completa: rivali + traffico + incroci + fissi visibili
    // V47 V9 (18/11, lv_05 turno18): sprite di sponsor/oggetti caricati una
    // volta per livello; reserve evita riallocazioni del vettore in carica.
    sponsorSprites_.reserve(64);
    oggettoSprites_.reserve(64);
    // V47 V9 (18/11, lv_06 turno18): maschere graffito create al volo in galleria
    // (max 3 testi base); reserve evita riallocazioni durante il render.
    graffiti_.reserve(8);
    // V47 V9 (18/11, lv_02 turno19): buffer tubo galleria (pixel coperti da
    // pareti/soffitto) preallocato a piena capienza schermo; evita riallocazione
    // al primo ingresso in galleria.
    tubo_.reserve((size_t)Framebuffer::WIDTH * Framebuffer::HEIGHT);
    // V47 V9 (18/11, lv_01 turno19): sprite di rivali/traffico/incroci caricati
    // una volta all'avvio; reserve evita riallocazioni del vettore in carica.
    rivaleSprites_.reserve(8);
    trafficoSprites_.reserve(16);
    incrocioSprites_.reserve(16);
}

i32 Renderer::aggiungiSponsorSprite(Sprite sprite) {
    // Caricato una volta all'avvio: lo sprite resta di proprieta' del Renderer;
    // SpriteInstance ne memorizza solo il puntatore (nessuna copia per frame).
    sponsorSprites_.push_back(std::move(sprite));
    return (i32)sponsorSprites_.size() - 1;
}

i32 Renderer::aggiungiOggettoSprite(Sprite sprite) {
    // Caricato una volta in caricaLivello: lo sprite resta di proprieta' del
    // Renderer; SpriteInstance ne memorizza solo il puntatore.
    oggettoSprites_.push_back(std::move(sprite));
    return (i32)oggettoSprites_.size() - 1;
}

void Renderer::aggiungiInsegna(i32 indice, const i32 area[4], f32 ogniS, bool alterna) {
    if (indice < 0 || indice >= (i32)oggettoSprites_.size()) return;
    Sprite& s = oggettoSprites_[(size_t)indice];
    const i32 x0 = std::max(0, area[0]), y0 = std::max(0, area[1]);
    const i32 x1 = std::min(s.width - 1, area[2]), y1 = std::min(s.height - 1, area[3]);
    const i32 nPal = (i32)s.palette.size();
    if (nPal < 2 || nPal > 128) return;
    // Il colore piu' usato dell'area e' il fondo, gli altri sono le lettere:
    // contarli qui lascia Andrea libero di ricolorare il disegno.
    i32 conta[256] = {};
    for (i32 y = y0; y <= y1; ++y)
        for (i32 x = x0; x <= x1; ++x) ++conta[s.pixels[(size_t)y * (size_t)s.width + (size_t)x]];
    conta[0] = 0; // trasparente
    const i32 fondo = (i32)(std::max_element(conta, conta + 256) - conta);
    // Lettere spente: il colore piu' scuro del disegno.
    auto luce = [](u32 c) { return 2 * ((c >> 16) & 255) + 5 * ((c >> 8) & 255) + (c & 255); };
    u32 spento = s.palette[1];
    for (i32 i = 2; i < nPal; ++i) if (luce(s.palette[(size_t)i]) < luce(spento)) spento = s.palette[(size_t)i];
    // Voci di palette solo per l'insegna: il resto del palazzo non cambia.
    Insegna n{indice, nPal, {}, spento, ogniS, alterna, true};
    i32 nuova[256] = {};
    for (i32 i = 1; i < nPal; ++i) {
        if (i == fondo || conta[i] == 0) continue;
        nuova[i] = (i32)s.palette.size();
        n.accesi.push_back(s.palette[(size_t)i]);
        s.palette.push_back(n.accesi.back());
    }
    if (n.accesi.empty()) return;
    for (i32 y = y0; y <= y1; ++y)
        for (i32 x = x0; x <= x1; ++x) {
            u8& p = s.pixels[(size_t)y * (size_t)s.width + (size_t)x];
            if (nuova[p]) p = (u8)nuova[p];
        }
    insegne_.push_back(std::move(n));
    dimenticaTabelleColori();
}

void Renderer::aggiornaInsegne(bool attive, f32 tempoS) {
    for (Insegna& n : insegne_) {
        const bool accesa = !attive || (((i32)(tempoS / n.ogniS) & 1) != 0) == n.alterna;
        if (accesa == n.accesa) continue;
        n.accesa = accesa;
        std::vector<u32>& pal = oggettoSprites_[(size_t)n.sprite].palette;
        for (size_t i = 0; i < n.accesi.size(); ++i) pal[(size_t)n.prima + i] = accesa ? n.accesi[i] : n.spento;
        dimenticaTabelleColori(); // stesso indirizzo, colori nuovi
    }
}

void Renderer::impostaSkyline(Sprite sprite) {
    // Skyline della tappa in corso (DECO1 2b). Copia una volta: zero alloc nel
    // ciclo di gioco. Sprite vuoto ripristina il cielo piatto. skylineA_ e' il
    // bersaglio di una eventuale transizione di tema (FORK1 punto 6).
    skylineA_ = std::move(sprite);
    skylineSprite_ = skylineA_;
    dimenticaTabelleColori(); // stesso indirizzo, colori nuovi
}

void Renderer::scorrereSkyline(f32 dx) {
    skylineScrollX_ += dx; // accumulato, il wrap avviene in drawSkyline (zero alloc)
}

void Renderer::drawRoad(const Road& road, f32 playerX, f32 playerZ, i32 latoBivio) {
    const auto& segs = road.segments();
    if (segs.empty()) return;

    projs_.clear();
    righeStradaOk_ = false;
    roadCorr_ = &road;
    road.project(playerX, playerZ, projs_, latoBivio);
    if (projs_.empty()) return;

    // playerX del frame: drawSprites riusa la stessa proiezione della strada.
    lastPlayerX_ = playerX; // (riservato; drawSprites usa il centro strada proiettato)
    if (pontiCinema_) { // V49 ponti_cinema: stato del frame per i cavi
        zPonte_ = playerZ;
        ponteRun_ = TrattoPonte{};
        strutturaVicina_ = 0;
    }
    giro_ = (f32)road.totalLength();

    // Cielo (parte superiore dello schermo) e terra (sotto l'orizzonte).
    // Orizzonte che si muove un poco in salita e in discesa (Andrea 11/11):
    // la telecamera segue la pendenza della strada sotto l'auto.
    orizzonte_ = HORIZON_Y + (i32)std::lround(road.beccheggioPx(playerZ));
    fb_.fillRect(0, 0, Framebuffer::WIDTH - 1, orizzonte_ - 1, tema_.cielo);
    // V49 V6 cielo_musica (chiave config): fascia che pulsa, sotto lo skyline.
    if (cieloMusicaAttivo_) cieloMusica_.disegnaFascia(fb_, orizzonte_, tema_.cielo, tema_.rumbleAlt);
    // Skyline sopra l'orizzonte (DECO1 2b: ogni tappa il suo skyline; durante la
    // transizione di tema si incrocia con il precedente, FORK1 punto 6).
    if (transizioneT_ < 1.0f) drawSkylineTransizione(skylineDa_, skylineA_, transizioneT_);
    else if (skylineSprite_.width > 0) drawSkyline(skylineSprite_);
    // V49 V6 cielo_musica: finestre accese sopra lo skyline appena disegnato.
    if (cieloMusicaAttivo_) cieloMusica_.disegnaFinestre(fb_, orizzonte_, tema_.cielo, tema_.rumbleAlt);
    // Sotto l'orizzonte, oltre l'ultimo segmento: con il checkpoint in vista e'
    // gia' il terreno della tappa scelta (restava una riga di quello vecchio).
    const bool fondoOltre = temaOltreAttivo_ && playerZ + projs_.back().worldZ > giro_;
    fb_.fillRect(0, orizzonte_, Framebuffer::WIDTH - 1, Framebuffer::HEIGHT - 1, fondoOltre ? temaOltre_.erba : tema_.erba);
    // Telecamera in galleria (Claude 08/11): fra la telecamera e la prima
    // sezione disegnata ci sono ancora pareti e soffitto, niente cielo.
    clipGalleria_ = false;
    dentroGalleria_ = false;
    occhiGalleria_ = 0.0f;
    if (projs_.front().galleria && projs_.size() > 1 && projs_[1].galleria) {
        dentroGalleria_ = true;
        tubo_.assign((size_t)Framebuffer::WIDTH * Framebuffer::HEIGHT, 0);
        tuboZ_.assign((size_t)Framebuffer::WIDTH * Framebuffer::HEIGHT, 0.0f); // Andrea 19/12
        // Andrea 11/11: entrando dal giorno il tubo sembra piu' buio, poi gli
        // occhi si abituano. Segmenti gia' percorsi dentro la galleria.
        {
            const i32 nS = (i32)segs.size();
            i32 dentro = 0;
            for (i32 i = projs_.front().index; dentro < GALLERIA_ADATTAMENTO_SEG; ++dentro) {
                i = (i - 1 + nS) % nS;
                if (!segs[(size_t)i].galleria) break;
            }
            occhiGalleria_ = 1.0f - (f32)dentro / (f32)GALLERIA_ADATTAMENTO_SEG;
        }
        clipGalleriaZ_ = 1e9f; // senza uscita in vista: niente luce del giorno
        // Fondo buio (in fondo al tubo): grigio cemento appena tinto del tema.
        const u32 fondo = lerpColore(lerpColore(0xFF5A5A64u, tema_.rumbleAlt, 0.12f), 0xFF000000u, 0.78f);
        // Bocca d'uscita: prima sezione fuori dalla galleria. Dentro la bocca
        // restano cielo, skyline e terra gia' dipinti (Claude 11/11: prima la
        // bocca era riempita di cielo piatto e negli ultimi segmenti lo skyline
        // spariva e poi ricompariva di colpo fuori); il buio va solo attorno.
        bool bocca = false;
        for (size_t k = 1; k < projs_.size(); ++k) {
            if (projs_[k].galleria) continue;
            const Road::ProjectedSeg& u = projs_[k];
            const f32 px = u.scale * (Framebuffer::WIDTH / 2.0f);
            const f32 hw = px * Road::ROAD_HALF_WORLD * u.carr.fattore * GALLERIA_LARGHEZZA;
            clipGalleria_ = true;
            clipGalleriaZ_ = u.worldZ;
            clipGx0_ = (i32)(u.screenX - hw);
            clipGx1_ = (i32)(u.screenX + hw);
            clipGy0_ = (i32)(u.screenY - GALLERIA_ALTEZZA * u.scale * 112.0f);
            // Dalla bocca d'uscita si vede il giorno: cielo e terra del tema.
            const i32 bx0 = std::max(0, clipGx0_), bx1 = std::min(Framebuffer::WIDTH - 1, clipGx1_);
            const i32 by0 = std::max(0, clipGy0_), by1 = std::min(Framebuffer::HEIGHT - 1, (i32)u.screenY);
            if (bx1 >= bx0 && by1 >= by0) {
                constexpr i32 W1 = Framebuffer::WIDTH - 1, H1 = Framebuffer::HEIGHT - 1;
                if (by0 > 0) fb_.fillRect(0, 0, W1, by0 - 1, fondo);
                if (by1 < H1) fb_.fillRect(0, by1 + 1, W1, H1, fondo);
                if (bx0 > 0) fb_.fillRect(0, by0, bx0 - 1, by1, fondo);
                if (bx1 < W1) fb_.fillRect(bx1 + 1, by0, W1, by1, fondo);
                bocca = true;
            }
            break;
        }
        if (!bocca) fb_.fillRect(0, 0, Framebuffer::WIDTH - 1, Framebuffer::HEIGHT - 1, fondo);
    }

    // Galleria davanti, vista da fuori: la bocca si riempie prima di buio, cosi'
    // fra le fette lontane del tubo non filtra il cielo.
    if (!projs_.front().galleria) {
        for (size_t k = 1; k < projs_.size(); ++k) {
            if (!projs_[k].galleria) continue;
            const Road::ProjectedSeg& e = projs_[k - 1];
            const f32 px = e.scale * (Framebuffer::WIDTH / 2.0f);
            const f32 hw = px * Road::ROAD_HALF_WORLD * std::max(e.carr.fattore, 0.5f) * GALLERIA_LARGHEZZA;
            const i32 y0 = std::max(0, (i32)(e.screenY - GALLERIA_ALTEZZA * e.scale * 112.0f));
            const i32 y1 = std::min(Framebuffer::HEIGHT - 1, (i32)e.screenY);
            const i32 x0 = std::max(0, (i32)(e.screenX - hw)), x1 = std::min(Framebuffer::WIDTH - 1, (i32)(e.screenX + hw));
            if (x1 >= x0 && y1 >= y0)
                fb_.fillRect(x0, y0, x1, y1, lerpColore(lerpColore(0xFF5A5A64u, tema_.rumbleAlt, 0.12f), 0xFF000000u, 0.78f));
            break;
        }
    }

    // Disegna i segmenti dal piu' LONTANO al piu' VICINO: projs_ e' ordinato
    // vicino->lontano (i=0 e' il segmento piu' vicino), quindi si itera a ritroso.
    // Il vicino, disegnato per ultimo, copre correttamente il lontano (painter).
    // Oggetti a terra (boe, barche, faro): ordinati dal piu' lontano, si
    // disegnano man mano che la strada arriva alla loro profondita'.
    terraOrdine_.clear();
    if (oggettiTerra_ && giro_ > 0.0f) {
        const f32 zMax = projs_.back().worldZ;
        const f32 zVicino = projs_.front().worldZ;
        // V9 ∞ (24/11, lv_03_foglie giro 34): std::fmod veniva chiamato per TUTTI
        // gli oggetti a terra del livello (4041 in lv_03) a ogni frame, anche
        // quando la profondita' relativa e' gia' in [0, giro_): li' fmod
        // restituisce l'argomento esattamente. Fast-path (stesso schema del giro
        // 34 lv_02 in drawSprites); zVicino hoistato fuori dal ciclo. Stesso zr,
        // stessi oggetti in terraOrdine_, resa e replay IDENTICI.
        // V48 W2 (29/11, Turno 1, Pi 400): `tempoS_ * 0.22f` e' costante del frame
        // (tempoS_ non cambia durante drawRoad), ma veniva ricalcolato per ogni
        // oggetto a terra del livello (4041 in lv_03) nel ramo motoscafo. Hoistato
        // una volta fuori dal ciclo con gli STESSI operandi e lo STESSO ordine in
        // `std::sin(faseMoto + o.fase)`: stesso float, stessa corsa, stessi oggetti
        // in terraOrdine_, resa e replay IDENTICI. Nessuna costante di gameplay
        // toccata; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        const f32 faseMoto = tempoS_ * 0.22f;
        for (const SpriteInstance& o : *oggettiTerra_) {
            // Il motoscafo naviga avanti e indietro lungo il suo tratto di mare.
            const f32 corsa = o.anima == 2 ? 5000.0f * std::sin(faseMoto + o.fase) : 0.0f;
            const f32 zRelMondo = o.worldZ + corsa - playerZ;
            f32 zr;
            if (zRelMondo >= 0.0f && zRelMondo < giro_) {
                zr = zRelMondo; // gia' in range: stesso valore di fmod
            } else {
                zr = std::fmod(zRelMondo, giro_);
                if (zr < 0.0f) zr += giro_;
            }
            if (zr > zVicino && zr < zMax) terraOrdine_.push_back({zr, &o});
        }
        std::sort(terraOrdine_.begin(), terraOrdine_.end(),
                  [](const auto& a, const auto& b) { return a.first > b.first; });
    }
    // Copertura: per ogni campione, la riga piu' alta raggiunta dalla strada
    // piu' vicina (da li' in giu' lo schermo e' gia' strada o terreno vicino).
    if (copertura_.size() != projs_.size()) copertura_.resize(projs_.size());
    f32 cop = (f32)Framebuffer::HEIGHT;
    for (size_t k = 0; k < projs_.size(); ++k) {
        copertura_[k] = cop;
        cop = std::min(cop, projs_[k].screenY);
    }
    // V48 W2 (30/11, Turno 2, Pi 400): i tre `%` su lontano.index
    // (PILONE_OGNI_SEG, PILA_OGNI_SEG, LUCI_OGNI_SEG) venivano calcolati a ogni
    // confine di segmento (~300/frame in tutti e 6 i livelli) con tre divisioni
    // intere, costose su ARM. projs_ e' ordinata vicino->lontano e l'indice
    // avanza di uno ogni 4 campioni: andando a ritroso resta uguale o cala di
    // uno (con wrap). I tre resti si portano avanti per sottrazione; se
    // l'indice salta si ricalcolano con `%`, quindi il valore e' sempre
    // esattamente `lontano.index % modulo`. Stessi booleani, resa e replay
    // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    i32 restoPilone = (i32)projs_.back().index % PILONE_OGNI_SEG;
    i32 restoPila = (i32)projs_.back().index % PILA_OGNI_SEG;
    i32 restoLuci = (i32)projs_.back().index % LUCI_OGNI_SEG;
    i32 idxLontanoPrec = (i32)projs_.back().index;
    size_t prossimoTerra = 0;
    const bool bandeLunghe = bandeLunghe_;
    for (size_t i = projs_.size() - 1; i > 0; --i) {
        const auto& vicino = projs_[i - 1];
        const auto& lontano = projs_[i];
        const bool confine = lontano.index != vicino.index;
        // Salta se il segmento vicino non e' sotto il lontano (degenero/contigui).
        // V49 bande_lunghe: stessa formula con 3 segmenti; spenta resta quella di sempre.
        const bool banda = bandeLunghe ? ((vicino.index / BAND_SEGS_LUNGHE) & 1) == 0
                                       : ((vicino.index / BAND_SEGS) & 1) == 0;
        // V48 W2 (05/12, Pi 400): `vicino.sospeso && lontano.sospeso` era
        // valutato due volte per segmento (terra sospesa + fianco). Hoist in
        // locale: stessi bool, stessa resa e replay IDENTICI.
        const bool entrambiSospesi = vicino.sospeso && lontano.sospeso;
        if (entrambiSospesi) drawTerraSospesa(vicino, lontano, banda, playerZ);
        if (lontano.screenY < vicino.screenY) {
            // Bande alternate ancorate ai segmenti del mondo, non allo schermo.
            drawSegmentTrapezoid(vicino, lontano, banda, playerZ);
            // Ponte e rampe: il fianco dell'impalcato sotto il bordo vicino
            // (le fette piu' vicine lo coprono dove la strada passa davanti).
            // Solo da vicino: lontano, visto di taglio, sembrava una sbarra scura.
            if (entrambiSospesi && vicino.worldZ < VIADOTTO_VISTA_Z &&
                vicino.screenY <= copertura_[i - 1] + 1.0f)
                drawFianco(vicino);
        }
        // Oggetti a terra in questa fetta: sopra il loro terreno, sotto la
        // strada piu' vicina (disegnata dopo).
        // V48 W2 (28/11, lv_04_cromo): a, b e le loro combinazioni, insieme ai
        // termini di interpolazione di acquaY/screenX, servono SOLO se c'e'
        // ancora un oggetto a terra da disegnare in questa fetta. Prima venivano
        // calcolati per ogni trapezio (~1200/frame) anche quando il while qui
        // sotto era gia' vuoto (oggetti esauriti, o nessun oggetto visibile):
        // due divisioni float + letture/sottrazioni sprecate. Rinviandoli dietro
        // lo stesso guard del while (condizione identica, valori identici quando
        // usati) non cambia nessun pixel: resa e replay IDENTICI.
        if (prossimoTerra < terraOrdine_.size() &&
            terraOrdine_[prossimoTerra].first >= vicino.worldZ) {
            // V9 ∞ (25/11, lv_04_cromo giro 38): a, b e le loro combinazioni
            // dipendono solo da lontano/vicino (la fetta corrente), non dall'oggetto
            // a terra: prima venivano ricalcolati (2 divisioni + un confronto + una
            // sottrazione) per ogni oggetto dentro il while (2696 oggetti in lv_04).
            // Calcolati una volta per fetta; stessi operandi e stesso ordine in `t`,
            // resa e replay IDENTICI.
            const f32 a = 1.0f / lontano.worldZ, b = 1.0f / vicino.worldZ;
            const bool bGtA = b > a;
            const f32 bMinusA = b - a;
            // V9 ∞ (25/11, lv_01_neon giro 38): i termini dell'interpolazione
            // verticale/orizzontale dell'oggetto a terra dipendono solo dalla fetta
            // lontano/vicino, non dall'oggetto. Prima `lontano.acquaY`,
            // (vicino.acquaY - lontano.acquaY), `lontano.screenX` e
            // (vicino.screenX - lontano.screenX) venivano ricalcolati (4 letture di
            // membro + 2 sottrazioni) per ogni oggetto nel while. Calcolati una
            // volta per fetta, con gli stessi operandi e lo stesso ordine in
            // `base`/`cx`: stessi float, resa e replay IDENTICI (completa il giro 38
            // lv_04, che aveva hoistato solo a/b/bGtA/bMinusA).
            const f32 acquaYFar = lontano.acquaY;
            const f32 acquaYDelta = vicino.acquaY - lontano.acquaY;
            const f32 screenXFar = lontano.screenX;
            const f32 screenXDelta = vicino.screenX - lontano.screenX;
            const f32 zVicino = vicino.worldZ;
            while (prossimoTerra < terraOrdine_.size() && terraOrdine_[prossimoTerra].first >= zVicino) {
                const f32 zr = terraOrdine_[prossimoTerra].first;
                const SpriteInstance& o = *terraOrdine_[prossimoTerra].second;
                ++prossimoTerra;
                const f32 t = bGtA ? std::clamp((1.0f / zr - a) / bMinusA, 0.0f, 1.0f) : 1.0f;
                const f32 base = acquaYFar + acquaYDelta * t;
                const f32 cx = screenXFar + screenXDelta * t;
                const f32 scl = Road::DEPTH / zr;
                if (base < (f32)orizzonte_ - 1.0f) continue;
                drawOggettoTerra(o, cx, base, scl);
            }
        } // V48 W2: fine del guard "oggetti a terra pending"
        // V49 uscita_ponte: barriera all'esterno della curva della discesa,
        // sopra la sua fetta di strada e gli oggetti a terra della fetta.
        if (uscitaSeg_ && lontano.screenY < vicino.screenY && vicino.screenY <= copertura_[i - 1] + 1.0f)
            drawBarrieraUscita(vicino, lontano, confine, playerZ);
        if (!confine) continue;
        const i32 idxL = (i32)lontano.index;
        if (idxL != idxLontanoPrec) {
            // Giunto di fine tappa (0 -> nSeg-1): (0-1) mod m vale (nSeg-1) % m
            // solo se nSeg e' multiplo di m, quindi li' si ricalcola col `%`
            // (rilievo WJ2 30/11: piloni e luci spostati in lv_01/02/03/04/06).
            // V48 W2 (01/12, Pi 400): aggiornamento spostato qui, al confine
            // reale: i resti servono solo per piloni/pile/luci, e su campioni non
            // di confine (~75%) il lavoro era sprecato. Se l'indice salta si usa
            // il `%` (stesso valore), quindi stessa resa e replay IDENTICI.
            // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
            if (idxLontanoPrec > 0 && idxL == idxLontanoPrec - 1) {
                if (--restoPilone < 0) restoPilone += PILONE_OGNI_SEG;
                if (--restoPila < 0) restoPila += PILA_OGNI_SEG;
                if (--restoLuci < 0) restoLuci += LUCI_OGNI_SEG;
            } else {
                restoPilone = idxL % PILONE_OGNI_SEG;
                restoPila = idxL % PILA_OGNI_SEG;
                restoLuci = idxL % LUCI_OGNI_SEG;
            }
            idxLontanoPrec = idxL;
        }
        // Andrea 07/11 sera: all'uscita dal ponte comparivano rettangoli neri.
        // Erano pile di tratti nascosti dietro la cresta della discesa: il
        // pittore dal lontano al vicino non le copriva. Una struttura si
        // disegna solo se la sua base e' visibile (sopra la strada piu' vicina),
        // e le colonne si tagliano alla riga dove comincia la strada vicina.
        const f32 coperto = copertura_[i - 1];
        const bool visibile = vicino.screenY <= coperto + 1.0f;
        // Piloni del ponte: al confine fra due segmenti, ogni PILONE_OGNI_SEG,
        // dai bordi dell'impalcato giu' fino all'acqua.
        if (vicino.acqua && lontano.acqua && restoPilone == 0) {
            // V49 ponti_cinema: torri sul cordolo, dentro la strada (Andrea 14/12).
            if (visibile) { if (pontiCinema_) drawPiloneDentro(vicino); else drawPilone(vicino); }
            if (pontiCinema_) strutturaPonte(i, true, visibile); // V49: cavi fino alla struttura dopo
        }
        // Rampe del ponte: pile del viadotto fino al terreno basso.
        else if (visibile && vicino.worldZ < VIADOTTO_VISTA_Z && vicino.sospeso && lontano.sospeso && !lontano.acqua &&
                 restoPila == 0)
            drawPila(vicino);
        // V49 ponti_cinema: ancoraggi dei cavi alle due teste del tratto d'acqua.
        if (pontiCinema_ && vicino.acqua != lontano.acqua) strutturaPonte(i, false, visibile);
        if (visibile && lontano.luci >= 0 && restoLuci == 0 && !vicino.carr.doppia)
            drawLuciTerra(vicino);
        // V9 ∞ (20/11, lv_01_neon giro 24): road.segments() e' un getter inline
        // che ritorna una const reference; qui veniva richiamato a ogni segmento
        // del ciclo pur avendo `segs` gia' in scope all'inizio di drawRoad.
        // Riuso `segs`: stessi segmenti, stessa imboccatura di galleria, nessun
        // cambiamento alla resa o al replay.
        const bool imbocco = lontano.portale == 4 && !lontano.galleria && !projs_.front().galleria && !segs.empty() &&
                             segs[(size_t)((lontano.index + 1) % (i32)segs.size())].galleria;
        if (imbocco)
            drawImboccoGalleria(vicino, coperto); // entrata vista da fuori
        else if (lontano.portale == 6) drawCuspideBivio(vicino, coperto);
        else if (lontano.portale) drawPortale(vicino, lontano.portale, coperto);
    }
    if (pontiCinema_) drawCampataVicina(); // V49 ponti_cinema: la campata sopra la telecamera
    drawRoadsideMarkers(playerZ);
}

// Terreno basso sotto ponte e rampe (mare, battigia, spiaggia, prato a
// quota acqua) per una fetta. Claude 11/11 (Andrea: all'uscita dal ponte la
// spiaggia compariva tardi e si vedevano zone verdi piatte): si dipinge anche
// quando la strada della fetta e' nascosta dietro la cresta della discesa.
// Il terreno e' piu' in basso della telecamera, quindi le sue fasce restano
// in ordine sullo schermo anche dove la strada non si vede.
void Renderer::drawTerraSospesa(const Road::ProjectedSeg& cur, const Road::ProjectedSeg& next,
                                bool band, f32 playerZ) {
    const bool ponte = cur.acqua && next.acqua;
    const i32 a0 = std::max((i32)next.acquaY, orizzonte_);
    const i32 a1 = std::min((i32)cur.acquaY, Framebuffer::HEIGHT - 1);
    // Riva sotto le rampe (Andrea 07/11): avvicinandosi al ponte il prato
    // diventa spiaggia (trama Bayer dove sfuma), poi la schiuma e il mare;
    // si vola sopra la costa prima di arrivare sull'acqua.
    const i32 riva = cur.riva;
    const bool mare = ponte || (riva >= 0 && riva < RIVA_ACQUA);
    const bool schiuma = !ponte && riva == RIVA_ACQUA;
    const bool spiaggia = !mare && riva >= 0 && riva < RIVA_ACQUA + RIVA_SABBIA + RIVA_SFUMA;
    const f32 sfuma = spiaggia ? std::clamp((f32)(riva - RIVA_ACQUA - RIVA_SABBIA) / (f32)RIVA_SFUMA, 0.0f, 1.0f) : 1.0f;
    // V9 ∞ (21/11, lv_04_cromo giro 26): `sfuma` non dipende ne' da x ne' da y,
    // quindi la soglia della trama Bayer della spiaggia e' invariante per tutta
    // la fetta. Prima la divisione `/16.0f` veniva rifatta a ogni pixel delle
    // righe di battigia; confronto `(BAYER4+0.5) < sfuma*16` con la soglia
    // calcolata una volta. Sia la divisione per 16 che il prodotto per 16 sono
    // esatti (potenze di 2): il confronto `<` da' lo stesso esito, stessi pixel,
    // resa e replay IDENTICI.
    const f32 sogliaBayerSfuma = sfuma * 16.0f;
    // V9 ∞ (21/11, lv_04_cromo giro 27): lo scorrimento della trama della
    // schiuma `(i32)(tempoS_*4)` dipende solo dal tempo del frame, non da x
    // ne' da y, ma veniva ricalcolato a ogni pixel di ogni riga di battigia.
    // Precalcolato una volta per fetta: stesso i32, stessi indici Bayer,
    // stessi pixel, resa e replay IDENTICI.
    const i32 shiftSchiuma = (i32)(tempoS_ * 4.0f);
    const u32 prato = band ? tema_.erba : tema_.erbaAlt;
    const u32 sabbia = band ? tema_.sabbia : lerpColore(tema_.sabbia, 0xFF000000u, 0.1f);
    const u32 acqua = mare ? (band ? tema_.acqua : tema_.acquaAlt) : prato;
    const u32 riflesso = lerpColore(tema_.acqua, 0xFFFFFFFFu, 0.35f);
    const f32 ya = next.acquaY, yb = cur.acquaY;
    // V9 ∞ (22/11, lv_01_neon giro 29): il denominatore della proiezione
    // orizzontale dei riflessi sull'acqua (Road::DEPTH * WIDTH/2) e' costante
    // per tutta la fetta; prima veniva moltiplicato a ogni riga di onde.
    // constexpr: stesso valore, stessa resa e replay IDENTICI.
    constexpr f32 kDepthMezzaLarg = Road::DEPTH * (Framebuffer::WIDTH / 2.0f);
    for (i32 y = a0; y <= a1; ++y) {
        if (spiaggia && !schiuma) {
            if (sfuma <= 0.0f) fb_.hline(0, Framebuffer::WIDTH - 1, y, sabbia);
            else {
                u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                // V9 ∞ (21/11, lv_04_cromo giro 28): BAYER4[y & 3] e' invariante
                // per tutta la riga di spiaggia (come per la battigia qui sotto).
                // Prima l'indirizzo della riga della trama veniva ricalcolato a
                // ogni pixel della battigia sfumata; precalcolato una volta per
                // riga: stessi indici Bayer, stessi pixel, resa e replay IDENTICI.
                const u8* bayerRigaSpiaggia = BAYER4[y & 3];
                // V48 W2 (03/12, Pi 400): l'esito di `(f32)bayerRigaSpiaggia[x&3]
                // + 0.5f < sogliaBayerSfuma` dipende solo dalla classe x&3 (4
                // celle): operandi costanti per riga. Calcolato una volta in
                // spiaggiaPx, STESSA espressione stessi operandi -> stesso bool
                // per x; anche la scelta `? prato : sabbia` e' costante per
                // cella, precalcolata nella tabella u32. Per pixel resta una
                // sola lettura, niente branch. Stesso u32 per x, stessi pixel,
                // resa e replay IDENTICI. Nessuna costante di gameplay;
                // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
                const u32 spiaggiaPx[4] = {
                    ((f32)bayerRigaSpiaggia[0] + 0.5f < sogliaBayerSfuma) ? prato : sabbia,
                    ((f32)bayerRigaSpiaggia[1] + 0.5f < sogliaBayerSfuma) ? prato : sabbia,
                    ((f32)bayerRigaSpiaggia[2] + 0.5f < sogliaBayerSfuma) ? prato : sabbia,
                    ((f32)bayerRigaSpiaggia[3] + 0.5f < sogliaBayerSfuma) ? prato : sabbia};
                for (i32 x = 0; x < Framebuffer::WIDTH; ++x)
                    riga[x] = spiaggiaPx[x & 3];
            }
            continue;
        }
        if (schiuma) { // battigia: schiuma bianca a trama sul mare
            u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            // V9 ∞ (21/11, lv_03_foglie giro 28): la riga della trama Bayer
            // (`BAYER4[y & 3]`) e' invariante per tutta la riga di schiuma, e
            // `tema_.acqua` e' costante per tutto il frame. Prima venivano
            // riletti a ogni pixel della battigia (fino a 320 pixel per riga,
            // piu' righe per fetta). Precalcolati una volta per riga: stessi
            // indici Bayer, stesso colore, resa e replay IDENTICI.
            const u8* bayerRiga = BAYER4[y & 3];
            const u32 acquaCol = tema_.acqua;
            // V48 W2 (03/12, Pi 400): l'esito di `bayerRiga[(x + shiftSchiuma)
            // & 3] < 8` ha solo 4 possibilita' per riga (cella x&3; `bayerRiga`
            // e `shiftSchiuma` costanti per riga, stessa cella -> stesso bool).
            // Precalcolato una volta in schiumaCelle[4]; `(x + shiftSchiuma) & 3
            // == (x&3 + shiftSchiuma) & 3`. Per pixel resta una sola lettura.
            // STESSA espressione, stessi operandi, stesso ordine -> stesso bool,
            // stessi pixel, resa e replay IDENTICI. Nessuna costante di gameplay;
            // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
            const bool schiumaCelle[4] = {
                bayerRiga[(shiftSchiuma + 0) & 3] < 8,
                bayerRiga[(shiftSchiuma + 1) & 3] < 8,
                bayerRiga[(shiftSchiuma + 2) & 3] < 8,
                bayerRiga[(shiftSchiuma + 3) & 3] < 8};
            // V48 W2 (03/12, Pi 400): anche il colore finale ha solo 4 valori
            // per riga; la scelta `schiuma ? 0xFFF0F4F8u : acquaCol` e' costante
            // per cella. Precalcolata in schiumaPx[4]: per pixel resta una sola
            // lettura, niente branch. STESSO u32 per x, stessi pixel, resa e
            // replay IDENTICI. Nessuna costante di gameplay; drawPlayerCar/pose/
            // REGOLA BLOCCATA/D20 intoccate.
            const u32 schiumaPx[4] = {
                schiumaCelle[0] ? 0xFFF0F4F8u : acquaCol,
                schiumaCelle[1] ? 0xFFF0F4F8u : acquaCol,
                schiumaCelle[2] ? 0xFFF0F4F8u : acquaCol,
                schiumaCelle[3] ? 0xFFF0F4F8u : acquaCol};
            for (i32 x = 0; x < Framebuffer::WIDTH; ++x)
                riga[x] = schiumaPx[x & 3];
            continue;
        }
        fb_.hline(0, Framebuffer::WIDTH - 1, y, acqua);
        if (!mare) continue; // erba sotto le rampe: niente onde
        // Riflessi sulle onde in prospettiva: piccoli dall'alto, danno la
        // misura dell'altezza. Ancorati al mondo (z e x), deterministici.
        const f32 t = yb > ya ? ((f32)y - ya) / (yb - ya) : 1.0f;
        const f32 invZ = (1.0f - t) / next.worldZ + t / cur.worldZ;
        if (invZ <= 0.0f) continue;
        const f32 zw = 1.0f / invZ;
        const i32 fila = (i32)std::floor((playerZ + zw) / ONDA_PASSO_Z);
        if ((fila & 1) == 0) continue;
        const f32 xPerPx = zw / kDepthMezzaLarg; // unita' mondo per pixel
        // V9 ∞ (21/11, lv_01_neon giro 27): il termine `fila` dell'hash delle
        // onde dipende dalla riga y, non dal pixel x, ma la moltiplicazione
        // veniva rifatta a ogni pixel del mare. Calcolata una volta per riga in
        // hshFila: lo XOR col termine di `cella` dà gli stessi bit (XOR
        // associativo), stessi riflessi, resa e replay IDENTICI.
        const u32 hshFila = (u32)(fila * 73856093);
        // V9 ∞ (21/11, lv_01_neon giro 28): x scorre gia' in [0,WIDTH) e la
        // riga e' gia' stata dipinta da hline qui sopra, quindi fb_.put(x,y,..)
        // rifarebbe due controlli di bounds e il prodotto y*WIDTH a ogni
        // riflesso. Calcolo la base della riga una volta fuori dal ciclo e
        // scrivo direttamente (guard di y fuori dal ciclo). Stessi pixel,
        // stessa resa e replay IDENTICI.
        if (y >= 0 && y < Framebuffer::HEIGHT) {
            u32* rigaOnde = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            // V48 W2 (04/12, Pi 400): la cella del riflesso (cellaF =
            // xw/ONDA_PASSO_X, xw cresce di xPerPx a ogni pixel) resta la stessa
            // per run di piu' pixel: l'hash `hshFila ^ (cella*19349663)` e il
            // `% 7u` dipendono SOLO da `cella`, ma venivano ricalcolati a ogni
            // pixel delle righe di mare (fino a 320 per riga, in lv_03/lv_04/
            // lv_06). Ora hash e modulo si rifanno solo quando `cella` cambia
            // rispetto al pixel precedente e il bool `dipingi` si porta avanti;
            // cellaF e `dentro` restano calcolati per-pixel come prima.
            // STESSI operandi/ordine -> stesso hsh, stesso esito del `% 7`,
            // stessi pixel, resa e replay IDENTICI. drawPlayerCar/pose/REGOLA
            // BLOCCATA/D20 intoccate.
            i32 cellaPrec = 0;
            bool cellaNota = false;
            bool dipingi = false;
            for (i32 x = 0; x < Framebuffer::WIDTH; ++x) {
                const f32 xw = ((f32)x - Framebuffer::WIDTH / 2.0f) * xPerPx + lastPlayerX_;
                const f32 cellaF = xw / ONDA_PASSO_X;
                const i32 cella = (i32)std::floor(cellaF);
                if (!cellaNota || cella != cellaPrec) {
                    cellaNota = true;
                    cellaPrec = cella;
                    const u32 hsh = hshFila ^ (u32)(cella * 19349663);
                    dipingi = (hsh % 7u) == 0u;
                }
                if (!dipingi) continue;
                const f32 dentro = cellaF - (f32)cella;
                if (dentro < 0.45f) rigaOnde[x] = riflesso;
            }
        }
    }
}

void Renderer::drawSegmentTrapezoid(const Road::ProjectedSeg& cur,
                                    const Road::ProjectedSeg& next,
                                    bool band, f32 playerZ) {
    // cur = bordo VICINO (y maggiore), next = bordo LONTANO (y minore).
    tuboZCorr_ = cur.worldZ; // Andrea 19/12: distanza delle pareti segnate in tubo_
    // Riferimento tecnico: bande alternate di colore per segmento come nei racer
    // pseudo-3D (Lou's Pseudo 3d Page, Cannonball come riferimento di resa) — solo idea.
    const i32 cy = (i32)cur.screenY;
    const i32 ny = (i32)next.screenY;
    // Strada sospesa (ponte e sue rampe): il terreno ai lati e' un piano piu'
    // in basso, a quotaAcqua. Ogni tratto dipinge prima la sua fascia di
    // terreno (acqua sul ponte, erba sulle rampe: Andrea 06/11, prima l'erba
    // saliva con la rampa fino alla carreggiata), poi la strada sopra; dal
    // lontano al vicino, quindi la strada vicina copre il terreno.
    const bool sospeso = cur.sospeso && next.sospeso;
    // PERC1 D4: galleria - pareti scure del tema ai lati, soffitto sopra la strada.
    const bool galleria = cur.galleria && next.galleria;
    // V9 ∞ (24/11, lv_01_neon giro 37): condizione terreno laterale invariante
    // per tutto il trapezio; hoistata fuori dal loop per riga, stesso valore,
    // resa e replay IDENTICI.
    const bool terraLaterale = !sospeso && !galleria;
    const i32 dy = cy - ny;
    // V48 W2 (13/12, Pi 400): flag carreggiata singola/doppia hoistati una sola
    // volta (prima cur/next.carr.doppia letti 2 volte ciascuno in solaParete,
    // rami e pareteScura). Stesso bool/stesso ramo, resa e replay IDENTICI.
    const bool doppiaCarreggiata = cur.carr.doppia || next.carr.doppia;
    const bool singolaCarreggiata = !doppiaCarreggiata;
    // Fetta piu' sottile di un pixel: niente strada, ma in galleria le pareti
    // si disegnano lo stesso (Andrea 11/11: in curva, lontano, le fette sono
    // basse ma larghe e saltarle lasciava colonne nere sulle pareti).
    const bool solaParete = dy <= 0 && galleria && singolaCarreggiata && cy >= ny;
    if (dy <= 0 && !solaParete) return;

    // Mezza larghezza strada in px, coerente con Road::project (W/2 * scala * ROAD_HALF_WORLD).
    // Al bivio ci sono due rami: stesso disegno, centro spostato e larghezza ridotta.
    const f32 pxNear = cur.scale  * (Framebuffer::WIDTH / 2.0f);
    const f32 pxFar  = next.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hwNear = pxNear * Road::ROAD_HALF_WORLD * cur.carr.fattore;
    const f32 hwFar  = pxFar  * Road::ROAD_HALF_WORLD * next.carr.fattore;
    // V9 ∞ (20/11, lv_04_cromo giro 25): le pendenze delle due interpolazioni
    // lineari per riga — hw = hwFar + (hwNear-hwFar)*t e
    // fattore = fFar + (fNear-fFar)*t — non dipendono dalla riga y del trapezio.
    // Calcolarle una volta per trapezio invece che a ogni riga evita una
    // sottrazione per riga nel loop caldo. Stessi operandi e stesso ordine:
    // hw e fattore restano gli stessi float, resa e replay IDENTICI.
    const f32 hwDelta = hwNear - hwFar;
    const f32 fattoreDelta = cur.carr.fattore - next.carr.fattore;
    // V48 W2 (05/12, Pi 400): quando la larghezza strada e' costante nel
    // segmento (caso comune: fattore uguale a vicino/lontano), fattoreDelta==0
    // e `next.carr.fattore + 0.0f*t` e' bit-identico a `next.carr.fattore`
    // (t finito in [0,1], 0*t==0, +0). Si evita mul+add per riga; ramo preso
    // sempre uguale nel segmento. Stesso float, stessa resa e replay IDENTICI.
    const bool fattoreCostante = (fattoreDelta == 0.0f);
    const f32 fattoreCostanteVal = next.carr.fattore;
    const i32 rami = doppiaCarreggiata ? 2 : 1;
    // V48 W2 (12/12, Pi 400): quando il fattore e' costante nel segmento
    // (caso comune), anche "strada singola allargata" (rami==1 && fattore>1)
    // e' costante per tutto il trapezio. Hoistato: evita 2 confronti per riga.
    // Stesso bool quando usato, stessi valori, resa e replay IDENTICI.
    const bool stradaAllargataCostante = fattoreCostante && (rami == 1) && (fattoreCostanteVal > 1.0f);
    // V9 ∞ lv_04_cromo giro 24: il centro proiettato di ogni ramo (cNear/cFar)
    // dipende solo da cur/next e da r, non dalla riga y del trapezio. Calcolarlo
    // una volta per trapezio invece che a ogni riga evita 2 moltiplicazioni e
    // 2 addizioni per ramo per riga nel loop caldo. Stessi valori in virgola
    // mobile: lx/rx (troncature a intero) e la resa restano identici.
    f32 centroNear[2], centroFar[2], centroDelta[2];
    for (i32 r = 0; r < rami; ++r) {
        centroNear[r] = cur.screenX + cur.carr.centro[r] * pxNear;
        centroFar[r]  = next.screenX + next.carr.centro[r] * pxFar;
        // V9 ∞ (20/11, lv_06_desktop giro 25): la differenza cNear-cFar non
        // dipende dalla riga y. Prima veniva ricalcolata a ogni riga in tre
        // punti (cxRiga del bivio, cx fuori bivio, ombra del portale), con
        // una sottrazione per ramo/riga. Calcolata una volta per trapezio,
        // stessi operandi e stesso ordine -> stessi float, resa e replay
        // IDENTICI.
        centroDelta[r] = centroNear[r] - centroFar[r];
    }

    // Strada sospesa: parapetto basso grigio/bianco al posto del rumble; ai
    // lati niente erba alla quota della strada (il terreno e' gia' stato
    // dipinto piu' in basso, sopra).
    // Galleria (PERC1 D4): pareti scure del tema ai lati, soffitto sopra la strada.
    // Claude 08/11: a bande come la strada, cosi' in galleria si sente la velocita'.
    // V9 ∞ (24/11, lv_04_cromo giro 36): colore parete calcolato solo quando
    // serve (galleria a ramo singolo), evita 2 lerpColore per trapezio fuori
    // galleria; stesso valore quando usato, resa e replay IDENTICI.
    const u32 pareteScura = (galleria && singolaCarreggiata)
                                ? lerpColore(lerpColore(0xFF4A4A54u, tema_.rumbleAlt, 0.14f), 0xFF000000u,
                                             std::clamp(cur.worldZ / 36000.0f, 0.0f, 0.75f) + (band ? 0.15f : 0.25f))
                                : 0u;
    const u32 grassQui  = band ? tema_.erba : tema_.erbaAlt;
    const u32 road   = band ? pal_[2] : pal_[3];
    // V49 "cordoli": 0 = bianco e tema a bande (di sempre), 1 = tema e la sua
    // ombra, 2 = tema pieno. Il parapetto dei ponti non cambia.
    auto cordolo = [&](bool b, u32 alt) -> u32 {
        if (cordoli_ == 1) return b ? tonoOmbra(alt, 2) : alt;
        if (cordoli_ == 2) return alt;
        return b ? pal_[5] : alt;
    };
    const u32 rumbleQui = sospeso ? (band ? pal_[5] : 0xFF9A9AA6) : cordolo(band, tema_.rumbleAlt);
    // V9 ∞ (24/11, lv_02_atomico giro 36): la condizione di attivazione del
    // mix di tema e' invariante per tutto il trapezio (temaOltreAttivo_ e giro_
    // non cambiano durante drawRoad). Hoistata fuori dal loop per riga: stesso
    // ramo, stessi float, resa e replay IDENTICI.
    const bool calcolaMisto = temaOltreAttivo_ && giro_ > 0.0f;
    // V48 W2 (04/12, Turno 3, Pi 400): quando il mix di tema non e' attivo o la
    // strada e' sospesa, il cordolo resta rumbleQui per tutta la riga del
    // trapezio (!calcolaMisto => misto==0 => oltre==false; sospeso => ramo
    // rumbleQui). Prima si rifaceva il select a ogni riga; hoistato il flag, in
    // quel caso si usa rumbleQui direttamente. Stessi valori, stessi pixel,
    // resa e replay IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const bool rumbleMisto = calcolaMisto && !sospeso;
    // V9 ∞ (25/11, lv_01_neon giro 38): il cordolo della tappa oltre il
    // checkpoint (`band ? pal_[5] : temaOltre_.rumbleAlt`) dipende solo da band
    // e dallo stato del renderer, invarianti per tutto il trapezio. Prima veniva
    // selezionato a ogni riga nella fascia di cambio tema; calcolato una volta
    // qui: stesso u32 per riga, resa e replay IDENTICI.
    // V48 W2 (05/12, Pi 400): letto solo con rumbleMisto true (select riga);
    // altrimenti 0 mai letto. Stesso valore quando usato, resa/replay IDENTICI.
    const u32 rumbleOltre = rumbleMisto ? cordolo(band, temaOltre_.rumbleAlt) : 0u;    // Bivio: estremi dei due rami per riga (cordoli interni nascosti dove un
    // ramo e' sopra l'altro: prima si incrociavano a X in mezzo alla strada).
    const bool bivioAperto = rami == 2;
    // V9 ∞ (24/11, lv_05_spray giro 36): nasoZ serve solo nei rami bivio
    // (isola/spartitraffico e zebratura), entrambi guardati da bivioAperto.
    // Prima veniva letto a ogni trapezio; calcolato solo a bivio aperto, stesso
    // valore nei rami che lo usano, resa e replay IDENTICI.
    const f32 nasoZ = bivioAperto ? (roadCorr_ ? roadCorr_->bivioNasoZ() : 0.0f) : 0.0f;
    const u32 lane   = pal_[1];
    // V9 ∞ (20/11, lv_02_atomico giro 25): il fondo della zebratura del bivio
    // non dipende dalla riga y: `road` e' costante per tutto il trapezio e
    // `bivioAperto` pure. Prima lerpColore(road, nero, 0.18f) veniva richiamato
    // a ogni riga della fascia di zebratura (solo nei tratti con bivio), con
    // 3 mix float + overhead di lambda per riga. Calcolandolo una volta per
    // trapezio si risparmia quel lavoro; stesso colore, stessa immagine,
    // replay identico.
    const u32 zebraFondo = bivioAperto ? lerpColore(road, 0xFF000000u, 0.18f) : 0u;
    // V9 lv_02 turno47: se calcolare la distanza dall'incrocio dipende solo
    // da cur/next e dallo stato del livello (invarianti per tutto il trapezio),
    // non dalla riga y. Lo valutiamo una volta fuori dal ciclo per riga invece
    // di rivalutare roadCorr_->incroci().empty() a ogni riga. Stessi valori.
    const bool calcolaIncrocio = roadCorr_ && !sospeso && !galleria && rami == 1
                                 && !roadCorr_->incroci().empty();
    // V9 ∞ (20/11, lv_01_neon giro 26): la soglia `giro_ - FASCIA_TERRENO`
    // della fascia di cambio tema e' invariante per tutto il trapezio. Prima
    // veniva ricalcolata a ogni riga dentro `misto`; precalcolandola una volta
    // si risparmia una sottrazione per riga in tappa 2+. Stessi operandi e
    // stesso ordine -> stessi float, resa e replay IDENTICI.
    constexpr f32 FASCIA_TERRENO = 9000.0f;
    const f32 giroMenoFascia = giro_ - FASCIA_TERRENO;
    // V48 W2 (29/11, Pi 400): le due soglie della fascia d'ombra del portale
    // CHECKPOINT dipendono solo da giro_ (costante del frame), non dalla riga y
    // del trapezio. Prima venivano ricalcolate (`giro_ - 900.0f` e
    // `giro_ - 250.0f`) a ogni riga nel ramo d'ombra. Hoistate qui una volta per
    // trapezio con gli STESSI operandi e lo STESSO ordine -> stessi float,
    // stessa fascia, resa e replay IDENTICI. drawPlayerCar/pose/D20 intoccate.
    // V48 W2 (12/12): calcolo spostato dopo checkLineaAttiva (guardato).
    // V9 ∞ (21/11, lv_03_foglie giro 27): le soglie dell'incrocio sono
    // costanti del tracciato, invarianti per tutta la riga e per tutto il
    // trapezio. Prima venivano ricombinate a ogni riga (addizioni float
    // ripetute nel loop caldo anche fuori dai rami incrocio). Calcolate una
    // volta per trapezio: stessi valori, stessa resa e replay IDENTICI.
    const f32 incMarcFine = Road::INCROCIO_MEZZA + Road::INCROCIO_MARCIAPIEDE;
    const f32 inizioStrisce = incMarcFine + 160.0f;
    const f32 fineStrisce = inizioStrisce + Road::INCROCIO_STRISCE;
    // V9 ∞ (22/11, lv_03_foglie giro 29): il clip del terreno dentro la galleria
    // dipende solo da dentroGalleria_, next.worldZ e clipGalleriaZ_/clipGx0_/clipGx1_
    // (stato e trapezio), non dalla riga y. Prima veniva rivalutato a ogni riga
    // nel ramo terra; precalcolato una volta per trapezio. Stessi valori, stessa resa.
    const bool clipTerraGalleria = dentroGalleria_ && next.worldZ >= clipGalleriaZ_;
    const i32 terraClipX0 = clipTerraGalleria ? std::max(0, clipGx0_) : 0;
    const i32 terraClipX1 = clipTerraGalleria ? std::min(Framebuffer::WIDTH - 1, clipGx1_) : Framebuffer::WIDTH - 1;
    // V9 ∞ (24/11, lv_03_foglie giro 36): il colore erba del tema oltre,
    // per la banda corrente, non dipende dalla riga y. Hoistato fuori dal
    // loop per riga: stesso valore, resa e replay IDENTICI.
    // V48 W2 (05/12, Pi 400): usato solo se calcolaMisto && terraLaterale
    // (misto>0 solo con calcolaMisto; prato solo in terraLaterale). Altrimenti
    // 0 mai letto. Stesso valore quando usato, resa/replay IDENTICI.
    const u32 grassNuovoBand = (calcolaMisto && terraLaterale)
                                   ? (band ? temaOltre_.erba : temaOltre_.erbaAlt)
                                   : 0u;
    // V9 ∞ (24/11, lv_06_desktop giro 36): l'attivazione della linea di
    // check dipende solo da stato renderer/strada, invarianti per tutto il
    // trapezio. Prima bivioAttivo() veniva richiamato a ogni riga; hoistata
    // fuori dal loop per riga: stesso valore, resa e replay IDENTICI.
    const bool checkLineaAttiva = temaOltreAttivo_ && roadCorr_ && roadCorr_->bivioAttivo();
    // V48 W2 (12/12, Pi 400): soglia fine linea di check (giro_ + CHECK_PROF)
    // invariante per trapezio; usata solo quando checkLineaAttiva e' true.
    // Stesso float/stesso confronto, resa e replay IDENTICI.
    const f32 giroPiuCheck = checkLineaAttiva ? (giro_ + Road::CHECK_PROF) : 0.0f;
    // V48 W2 (12/12, Pi 400): soglie ombra portale usate solo quando
    // checkLineaAttiva e' true (portale checkpoint). Guardate per evitare
    // due sottrazioni per trapezio fuori checkpoint. Stesso valore quando
    // usate, stessi pixel, resa e replay IDENTICI. drawPlayerCar/pose/REGOLA
    // BLOCCATA/D20 intoccate.
    const f32 giroMeno900 = checkLineaAttiva ? (giro_ - 900.0f) : 0.0f;
    const f32 giroMeno250 = checkLineaAttiva ? (giro_ - 250.0f) : 0.0f;
    // V9 ∞ (24/11, lv_02_atomico giro 37): l'attivazione del traguardo
    // dipende solo da lineaArrivo_ e giro_, invarianti per tutto il trapezio.
    // Hoistata fuori dal loop per riga: stesso valore, resa e replay IDENTICI.
    const bool traguardoAttivo = lineaArrivo_ && giro_ > 0.0f;
    // V49 fondi_variabili (render/fondi_variabili.cpp): fondo del trapezio,
    // 0 = asfalto a bande di sempre. Ponte (acqua ai lati) = cemento; in
    // citta' (stesse condizioni degli incroci) si sceglie riga per riga.
    // fondoPassoInv: d(1/z)/dy, per la strada coperta da una riga (z^2 * passo).
    u8 fondoTrapezio = 0;
    f32 fondoPassoInv = 0.0f;
    if (fondiVariabili_) {
        if (cur.acqua && next.acqua && rami == 1 && !galleria) fondoTrapezio = fondi::CEMENTO;
        else if (calcolaIncrocio && (fondiLastricato_ || fondiGuado_)) fondoTrapezio = FONDO_CITTA;
        if (fondoTrapezio) fondoPassoInv = (1.0f / cur.worldZ - 1.0f / next.worldZ) / (f32)std::max(1, dy);
    }

    for (i32 y = ny; y <= cy && dy > 0; ++y) {
        // t = 0 sul bordo lontano (y = ny), 1 sul bordo vicino (y = cy).
        const f32 t  = (f32)(y - ny) / (f32)dy;
        const f32 hw = hwFar + hwDelta * t; // V9 ∞ giro 25: pendenza precalcolata
        // In galleria niente prato: fuori dalle pareti c'e' la montagna (o il
        // fondo buio visto da dentro), il prato filtrava fra le fette.
        // Incrocio a 90 gradi (Andrea 08/11, citta'): a z costante la strada
        // perpendicolare e' una fascia orizzontale da bordo a bordo dello
        // schermo; marciapiedi ai due lati, strisce pedonali sulla strada
        // principale prima e dopo. dInc = distanza dal centro dell'incrocio.
        const f32 invZi = (1.0f - t) / next.worldZ + t / cur.worldZ;
        const f32 distI = invZi > 0.0f ? 1.0f / invZi : next.worldZ;
        // V9 ∞ (20/11, lv_06_desktop giro 24): zAvanti = playerZ + distI e'
        // invariante in tutto il corpo di riga. Prima veniva ricalcolato qui
        // (incrocioD), a riga 408 (dichiarazione) e come `playerZ + distance`
        // per dashPhase e zPista: tre addizioni in piu' per riga nel loop caldo.
        // Calcolato una volta subito dopo distI e riuso' in tutti i punti,
        // stessi operandi e stesso ordine -> stessi float, stessa resa.
        const f32 zAvanti = playerZ + distI;
        // V48 W2 (02/12, Pi 400): calcolaIncrocio e' invariante per trapezio
        // (false fuori citta'/galleria/bivio/sospeso o senza incroci). Quando
        // false, il vecchio codice produceva sempre dIncS=1e9f, dInc=1e9f,
        // incStrada/incMarc/incStrisce=false: stessi valori e stessi rami, ma
        // con incrocioD+fabs+4 confronti per riga sprecati. Si calcola solo
        // dove serve; resa e replay IDENTICI. drawPlayerCar/pose/REGOLA
        // BLOCCATA/D20 intoccate.
        f32 dIncS = 1e9f, dInc = 1e9f;
        bool incStrada = false, incMarc = false, incStrisce = false;
        if (calcolaIncrocio) {
            dIncS = roadCorr_->incrocioD(zAvanti);
            dInc = std::fabs(dIncS);
            incStrada = dInc < Road::INCROCIO_MEZZA;
            incMarc = !incStrada && dInc < incMarcFine;
            incStrisce = dInc >= inizioStrisce && dInc < fineStrisce;
        }
        // Oltre il checkpoint (fine della tappa, bivio gia' scelto) terreno e
        // cordoli sono gia' della tappa scelta (Andrea 11/11: il cambio di
        // colori come confine sulla strada, non una dissolvenza generica).
        // zAvanti e' gia' stato calcolato all'inizio della riga (V9 ∞ giro 24).
        // Andrea 11/11 sera: non un taglio netto, i due terreni si incrociano
        // a trama Bayer in una fascia prima della linea (lunga FASCIA_TERRENO).
        // Oltre la linea e' tutto nuovo, cosi' al cambio tappa niente scatti.
        const f32 misto = calcolaMisto
                              ? std::clamp((zAvanti - giroMenoFascia) / FASCIA_TERRENO, 0.0f, 1.0f) : 0.0f;
        // V48 W2 (04/12, Turno 3): select rumble per riga solo quando il mix
        // di tema puo' cambiarlo (rumbleMisto hoistato); altrimenti rumbleQui.
        // Stesso risultato di prima, resa e replay IDENTICI.
        const u32 rumble = rumbleMisto ? ((misto >= 0.5f) ? rumbleOltre : rumbleQui) : rumbleQui;
        // V48 W2 (12/12, Pi 400): bx0/bx1/cxRiga erano inizializzati a {0} ma
        // subito sovrascritti (bivio: entrambi gli indici) o letti solo su [0]
        // (ramo singolo: cxRiga[0] assegnato sotto, bx0/bx1 mai letti). Init
        // rimossa: stessi valori letti, resa e replay IDENTICI.
        f32 bx0[2];
        f32 bx1[2];
        // V9 ∞ (20/11, lv_03_foglie giro 25): a bivio aperto il centro
        // proiettato di ogni ramo (c = cF + (cN-cF)*t) veniva calcolato due
        // volte per riga: qui per bx0/bx1 e di nuovo nel ciclo sottostante per
        // cx/lx/rx. Stessi operandi e stesso ordine -> lo salvo in cxRiga[] e
        // lo riuso sotto. Stessi float, lx/rx e cx identici, resa e replay
        // IDENTICI.
        // V48 W2 (02/12, Turno 2, Pi 400): lo stesso cx del ramo singolo serve
        // anche al prato spezzato qui sotto (che salta la fascia della
        // carreggiata): calcolato qui una volta per riga, il ciclo rami lo
        // riusa senza rifare mul/add. Stessa espressione, stessi operandi e
        // stesso ordine del vecchio `cFar + centroDelta[r] * t`.
        f32 cxRiga[2];
        if (bivioAperto) {
            for (i32 r = 0; r < 2; ++r) {
                const f32 cF = centroFar[r]; // V9 ∞ lv_04_cromo giro 24: precalcolato
                const f32 c = cF + centroDelta[r] * t; // V9 ∞ lv_06 giro 25: delta precalcolato
                cxRiga[r] = c;
                bx0[r] = c - hw;
                bx1[r] = c + hw;
            }
        } else {
            cxRiga[0] = centroFar[0] + centroDelta[0] * t; // V9 ∞ lv_06 giro 25
        }
        // V48 W2 (04/12, Turno 2): a ramo singolo lx/rx della carreggiata sono
        // gli stessi usati dal prato ai lati e dal disegno strada: calcolati una
        // volta per riga (stesso cxRiga[0], stesso hw), riusati sotto. A bivio
        // aperto restano inutilizzati (il loop rami calcola per ramo).
        i32 carrLx = 0, carrRx = -1;
        if (!bivioAperto) {
            carrLx = (i32)(cxRiga[0] - hw);
            carrRx = (i32)(cxRiga[0] + hw);
        }
        if (y >= orizzonte_ && terraLaterale) {
            // V48 W2 (04/12, Turno 2, Pi 400): grass/grassNuovoTema servono solo
            // per disegnare il prato laterale (questo blocco). Sopra l'orizzonte o
            // fuori terraLaterale (galleria/ponte) non erano mai letti, ma venivano
            // calcolati a ogni riga. Calcolati qui: stessi valori quando usati,
            // stessi pixel, resa e replay IDENTICI. drawPlayerCar/pose/REGOLA
            // BLOCCATA/D20 intoccate.
            // V51 U3 (21/12): grass/grassNuovoTema calcolati solo nei rami che li
            // usano. Prima si calcolavano a ogni riga terraLaterale anche per
            // incStrada/incMarc e per la fascia di transizione (che usa
            // grassNuovoBand/grassQui). Dentro la transizione misto>0, quindi
            // grassNuovoTema == grassNuovoBand (stesso valore). Stessi pixel,
            // resa e replay IDENTICI.
            // Dentro la galleria il terreno oltre l'uscita si vede solo nella
            // bocca (Andrea 11/11: faceva una riga chiara sulle pareti).
            const i32 tx0 = terraClipX0;
            const i32 tx1 = terraClipX1;
            // V48 W2 (02/12, Turno 2, Pi 400): il prato veniva dipinto a tutta
            // larghezza (~320 px per riga di ogni trapezio, la scrittura piu'
            // ripetuta del render) e poi la carreggiata lo ricopriva subito dopo
            // con `fb_.hline(lx, rx, y, road)`. A ramo singolo il centro della
            // carreggiata e' esattamente `centroFar[0] + centroDelta[0]*t`, gli
            // STESSI operandi e lo STESSO ordine del `cx` del ciclo rami qui
            // sotto, quindi lx/rx sono gli stessi: si dipinge il prato solo a
            // sinistra e a destra della fascia [lx,rx], che la strada (e i suoi
            // cordoli/strisce, tutti dentro la banda) riscrive comunque. Stessi
            // pixel, resa e replay IDENTICI. Solo con la riga intera senza clip
            // di galleria (tx0=0, tx1=WIDTH-1): li' `hline` non puo' scambiare
            // gli estremi e il prato resta esattamente fuori dalla carreggiata.
            if (tx1 < tx0) {}
            else if (incStrada) fb_.hline(tx0, tx1, y, road);
            else if (incMarc) {
                // Marciapiede: lastre grigie chiare, cordolo scuro verso la strada.
                const bool cordolo = dInc < Road::INCROCIO_MEZZA + 50.0f;
                fb_.hline(tx0, tx1, y, cordolo ? 0xFF55555Eu : (band ? 0xFF9A9AA4u : 0xFF8E8E98u));
            } else if (misto > 0.0f && misto < 1.0f && y < Framebuffer::HEIGHT) {
                u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                // V9 ∞ (21/11, lv_03_foglie giro 26): `misto` non dipende da x,
                // quindi la soglia di confronto della trama Bayer e' invariante
                // per riga. Prima la divisione `/16.0f` veniva rifatta a ogni
                // pixel; confronto `(BAYER4 + 0.5)` con `misto*16` calcolato una
                // volta per riga. Sia la divisione per 16 che il prodotto per 16
                // sono esatti (potenze di 2), quindi il confronto (`<`) da' lo
                // stesso esito: stessi pixel, resa e replay IDENTICI.
                // V9 ∞ (22/11, lv_05_spray giro 28): la riga della trama Bayer
                // `BAYER4[y & 3]` e' invariante per tutta la riga di transizione
                // prato, come gia' fatto per battigia/spiaggia; prima l'indice di
                // riga veniva ricalcolato a ogni pixel. Precalcolato una volta per
                // riga: stessi indici Bayer, resa e replay IDENTICI.
                const f32 sogliaBayer = misto * 16.0f;
                const u8* bayerRigaMisto = BAYER4[y & 3];
                // V48 W2 (03/12, Pi 400): l'esito di `(f32)bayerRigaMisto[x&3] +
                // 0.5f < sogliaBayer` dipende solo dalla classe x&3 (4 celle):
                // i due operandi sono costanti per riga e la cella ha solo 4
                // valori possibili. Calcolata una volta per riga in bayerCelle,
                // ogni pixel fa una sola lettura invece di conversione+add+compare.
                // STESSA espressione, stessi operandi -> stesso bool per x,
                // stessi pixel, resa e replay IDENTICI. Nessuna costante di
                // gameplay; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
                const bool bayerCelle[4] = {
                    (f32)bayerRigaMisto[0] + 0.5f < sogliaBayer,
                    (f32)bayerRigaMisto[1] + 0.5f < sogliaBayer,
                    (f32)bayerRigaMisto[2] + 0.5f < sogliaBayer,
                    (f32)bayerRigaMisto[3] + 0.5f < sogliaBayer};
                // V48 W2 (04/12, Pi 400): anche il colore finale della fascia di
                // cambio tema ha solo 4 valori per riga (cella x&3, come per
                // battigia/spiaggia/arena). La scelta
                // `bayerCelle[x&3] ? grassNuovoTema : grassQui` veniva rifatta
                // per ognuno dei pixel dei due lati della carreggiata (fino a
                // 320 per riga in ogni tappa oltre la prima); la precalcolo una
                // volta per riga in bayerPx[4]. STESSI bool e STESSI due colori,
                // per pixel resta la sola lettura `bayerPx[x & 3]`: stessi
                // pixel, resa e replay IDENTICI. Nessuna costante di gameplay;
                // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
                const u32 bayerPx[4] = {
                    bayerCelle[0] ? grassNuovoBand : grassQui,
                    bayerCelle[1] ? grassNuovoBand : grassQui,
                    bayerCelle[2] ? grassNuovoBand : grassQui,
                    bayerCelle[3] ? grassNuovoBand : grassQui};
                // V48 W2 (02/12, Pi 400): nella fascia di cambio tema, a ramo
                // singolo e senza clip galleria, la carreggiata [carrLx,carrRx]
                // viene riscritta subito dopo da hline road (riga 891): il blend
                // Bayer su quei pixel e' sovrascritto. Come il caso prato pieno
                // (sotto), si blendano solo i lati; stessi pixel finali, resa e
                // replay IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
                if (carrRx >= carrLx && !clipTerraGalleria) {
                    const i32 lxPrato = std::min(tx1, carrLx - 1);
                    const i32 rxPrato = std::max(tx0, carrRx + 1);
                    for (i32 x = tx0; x <= lxPrato; ++x)
                        riga[x] = bayerPx[x & 3];
                    for (i32 x = rxPrato; x <= tx1; ++x)
                        riga[x] = bayerPx[x & 3];
                } else {
                    for (i32 x = tx0; x <= tx1; ++x)
                        riga[x] = bayerPx[x & 3];
                }
            } else {
                // V51 U3 (21/12): prato pieno calcolato qui (misto>=1 => tema oltre,
                // altrimenti tema corrente). Stesso valore di prima.
                const u32 grass = (misto >= 1.0f) ? grassNuovoBand : grassQui;
                if (carrRx >= carrLx && !clipTerraGalleria) {
                    // Prato solo ai lati della carreggiata (vedi sopra): la fascia
                    // [lx,rx] viene riscritta dalla strada nella stessa riga.
                    fb_.hline(tx0, std::min(tx1, carrLx - 1), y, grass);
                    fb_.hline(std::max(tx0, carrRx + 1), tx1, y, grass);
                } else fb_.hline(tx0, tx1, y, grass);
            }
        }
        // Strada allargata (fattore > 1, una sola carreggiata): rumble e strisce
        // restano della misura della strada normale.
        const f32 fattore = fattoreCostante ? fattoreCostanteVal : (next.carr.fattore + fattoreDelta * t); // V9 ∞ giro 25: pendenza precalcolata
        // V48 W2 (05/12, Pi 400): condizione "strada singola allargata" usata sia
        // per hwBase sia per le corsie extra; stessa espressione, valutata una sola
        // volta per riga. Stessi valori, resa e replay IDENTICI.
        // V48 W2 (12/12, Pi 400): a fattore costante (caso comune) il bool e'
        // hoistato fuori dal loop per riga; altrimenti formula identica a prima.
        const bool stradaAllargata = fattoreCostante ? stradaAllargataCostante : (rami == 1 && fattore > 1.0f);
        const f32 hwBase = stradaAllargata ? hw / fattore : hw;
        // Fase ancorata alla pista (playerZ + distanza), come i paletti: le
        // strisce scorrono con la velocita' invece di restare ferme sullo schermo.
        // V9 ∞ giro 24: si riusa zAvanti (= playerZ + distI, gia' calcolato a
        // inizio riga) al posto dell'alias `distance` e della somma ripetuta.
        // V48 W2 (12/12, Pi 400): visibilita' tratteggio centrale calcolata
        // direttamente da zAvanti senza conservare dashPhase (usato solo qui).
        // Per zAvanti in [0,LANE_DASH_LENGTH) visibile (true); per
        // [LANE_DASH_LENGTH,LANE_DASH_CYCLE) non visibile (false) senza fmod;
        // per zAvanti >= LANE_DASH_CYCLE si usa fmod come prima. Stesso bool
        // per ogni riga, stessi pixel, resa e replay IDENTICI.
        const bool dashVisibile = (zAvanti < LANE_DASH_CYCLE)
            ? (zAvanti < LANE_DASH_LENGTH)
            : (std::fmod(zAvanti, LANE_DASH_CYCLE) < LANE_DASH_LENGTH);
        // Corsie larghe come quelle della strada normale (mezza strada = una
        // corsia): strisce al centro e ogni hwBase verso i bordi. Le corsie
        // nuove nascono dai bordi mentre la strada si allarga (2 -> 4 corsie).
        i32 stricePerLato = 0;
        // V48 W2 (04/12, Pi 400): corsie extra esistono solo quando la strada
        // singola si allarga (rami==1 && fattore>1, stesso caso che da hwBase!=hw).
        // V48 W2 (12/12, Pi 400): calcolate solo quando il tratteggio e' visibile
        // (dashVisibile): quando non lo e' stricePerLato non e' letto (il disegno
        // delle corsie e' dentro if(dashVisibile)). Stesso valore quando usato,
        // stessi pixel, resa e replay IDENTICI. drawPlayerCar/pose/REGOLA
        // BLOCCATA/D20 intoccate.
        if (dashVisibile && stradaAllargata) {
            const f32 limiteStrisce = hw - 0.25f * hwBase;
            while ((f32)(stricePerLato + 1) * hwBase < limiteStrisce) ++stricePerLato;
        }
        // Rumble: larghezza proporzionale alla larghezza locale, quindi continua
        // fra segmenti contigui (nessun gradino ai confini).
        i32 rw = (i32)(hwBase * 0.14f);
        if (rw < 1) rw = 1;
        // V48 W2 (05/12, Pi 400): rwMezzo (mezza larghezza cordolo) serve solo a
        // isola spartitraffico e zebratura del bivio (entrambi guardati da
        // bivioAperto); fuori bivio il valore non e' letto. Calcolato solo li':
        // stessa espressione/stesso i32 quando usato, resa e replay IDENTICI.
        const i32 rwMezzo = bivioAperto ? std::max(1, rw / 2) : 0;
        // Traguardo: tre file di scacchi appena dopo la fine del tracciato.
        i32 filaScacchi = -1;
        if (traguardoAttivo) {
            // V9 ∞ (24/11, lv_03_foglie giro 35): zAvanti = playerZ + distI,
            // playerZ in [0, giro_) e distI <= DRAW_DISTANCE*SEG_LEN << giro_,
            // quindi zAvanti < 2*giro_: fmod e' un confronto + al piu' una sottrazione.
            // zAvanti e giro_ >= 0 -> risultato >= 0. Stesso valore, resa/replay IDENTICI.
            f32 zPista = zAvanti < giro_ ? zAvanti : zAvanti - giro_;
            if (zPista < LINEA_ARRIVO_PROF) filaScacchi = (i32)(zPista * 3.0f / LINEA_ARRIVO_PROF);
        }
        // Linea di check (Andrea 11/11, "Race Checkpoints"): due file di
        // caselle bianche e del colore della tappa scelta, oltre la fine.
        i32 filaCheck = -1;
        if (checkLineaAttiva && zAvanti >= giro_ && zAvanti < giroPiuCheck)
            filaCheck = (i32)((zAvanti - giro_) * 2.0f / Road::CHECK_PROF);
        // V48 W2 (Pi 400): larghezza mezza striscia centrale `lw` dipende solo da
        // hwBase (fisso per riga, definito sopra) e non da r ne' da k; prima
        // veniva ricalcolata per ogni ramo in ogni riga. Hoistata una volta per
        // riga con STESSA espressione e STESSO ordine -> stesso i32, stessi
        // pixel, resa e replay IDENTICI. Calcolata solo quando il tratteggio e'
        // visibile (dashVisibile): quando non lo e' il valore non e' letto.
        // Nessuna costante di gameplay; drawPlayerCar/pose/REGOLA BLOCCATA/D20
        // intoccate.
        i32 lwStrisce = 1;
        if (dashVisibile) {
            lwStrisce = (i32)(hwBase * 0.02f);
            if (lwStrisce < 1) lwStrisce = 1;
        }
        for (i32 r = 0; r < rami; ++r) {
            // V48 W2 (02/12, Turno 2): cx gia' calcolato per la riga (bivio e
            // ramo singolo), stesso valore di prima.
            const f32 cx = cxRiga[r];
            // V48 W2 (04/12, Turno 2): a ramo singolo carrLx/carrRx sono gia'
            // stati calcolati sopra (stesso cxRiga[0], stesso hw) per disegnare
            // il prato ai lati: riuso diretto, niente due cast float->int e
            // due add/sottrazioni per riga. A bivio aperto formula identica a
            // prima. Stessi lx/rx, stessi pixel, resa e replay IDENTICI.
            const i32 lx = bivioAperto ? (i32)(cx - hw) : carrLx;
            const i32 rx = bivioAperto ? (i32)(cx + hw) : carrRx;
            if (rx < 0 || lx >= Framebuffer::WIDTH) continue; // ramo fuori schermo
            if (galleria && rami == 1) {
                // Piede delle pareti: dal bordo della strada alla parete di
                // questa profondita' (fuori resta l'erba, si vede da fuori).
                const f32 pw = hw * GALLERIA_LARGHEZZA;
                // V48 W2 (04/12, Pi 400): bordi interni della parete usati sia per
                // hline sia per segnaTubo: calcolati una volta per riga. Stesse
                // espressioni, stessi int, stessi pixel, resa e replay IDENTICI.
                const i32 pareteL = (i32)(cx - pw) - 1;
                const i32 pareteR = (i32)(cx + pw) + 1;
                fb_.hline(std::max(0, pareteL), lx - 1, y, pareteScura);
                fb_.hline(rx + 1, std::min(Framebuffer::WIDTH - 1, pareteR), y, pareteScura);
                segnaTubo(pareteL, lx - 1, y);
                // WJ2 (04/12): x0/x1 nell'ordine corretto (rx + 1 < pareteR):
                // segnaTubo scarta x0 > x1, quindi il vecchio ordine invertito
                // lasciava non marcata la parete destra in tubo_.
                segnaTubo(rx + 1, pareteR, y);
            }
            if (fondoTrapezio == 0 ||
                !disegnaFondoRiga(fondoTrapezio, lx, rx, y, cx, hw / std::max(0.01f, Road::ROAD_HALF_WORLD * fattore),
                                  zAvanti, distI * distI * fondoPassoInv))
                fb_.hline(lx, rx, y, road); // V49 fondi_variabili: altrimenti fondo della zona
            if (incStrada || incMarc || incStrisce) {
                // Dentro l'incrocio niente cordoli ne' linee: asfalto pieno.
                // Mezzeria tratteggiata della strada perpendicolare, fuori
                // dalla carreggiata principale; strisce pedonali sulla
                // principale (bande parallele alla strada, ancorate al mondo).
                // V48 W2 (04/12, Pi 400): pxW (pixel per unita' mondo) serve solo
                // per disegnare l'incrocio. calcolaIncrocio richiede rami==1, quindi
                // questo blocco gira al piu' una volta per riga; prima pxW veniva
                // calcolato (div+max) a ogni riga anche senza incrocio. Stesso
                // valore, stessi pixel, resa e replay IDENTICI. drawPlayerCar/pose/
                // REGOLA BLOCCATA/D20 intoccate.
                const f32 pxW = hw / std::max(0.01f, Road::ROAD_HALF_WORLD * fattore);
                // V9 ∞ (20/11, lv_05_spray giro 25): x scorre gia' su tutto
                // [0,WIDTH) e y e' la riga corrente, quindi i due controlli di
                // bounds di fb_.put a ogni pixel sono ridondanti. Calcolo la base
                // della riga una volta e scrivo direttamente; il guard di y resta
                // fuori dal ciclo (se y non e' visibile fb_.put non scriveva e ora
                // si salta il blocco). Stessi pixel, stessa resa, replay identico.
                if (incStrada && dInc < 45.0f && y >= 0 && y < Framebuffer::HEIGHT) {
                    u32* rigaInc = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                    // V9 ∞ (24/11, lv_05_spray giro 34): xw e' sempre >= 0 (fabs) e
                    // pxW > 0. Per xw in [0,900) std::fmod(xw,900) restituisce xw
                    // esattamente (trunc(xw/900)=0 -> xw - 0*900 = xw). Il ramo rapido
                    // evita una divisione float per pixel nella mezzeria dell'incrocio
                    // (lv_05 ha incroci in citta'); per xw >= 900 si usa comunque fmod.
                    // Stesso resto, stessi pixel, resa e replay IDENTICI.
                    // V48 W2 (12/12, Pi 400): mezzeria solo fuori dalla carreggiata
                    // principale [lx,rx] (dentro e' gia' asfalto road). Due range
                    // invece del continue per pixel: stesso risultato, meno branch.
                    const i32 incSx1 = std::min(Framebuffer::WIDTH - 1, lx - 1);
                    for (i32 x = 0; x <= incSx1; ++x) {
                        const f32 xw = std::fabs(((f32)x - cx) / pxW);
                        const f32 resto = xw < 900.0f ? xw : std::fmod(xw, 900.0f);
                        if (resto < 450.0f) rigaInc[x] = lane;
                    }
                    const i32 incDx0 = std::max(0, rx + 1);
                    for (i32 x = incDx0; x < Framebuffer::WIDTH; ++x) {
                        const f32 xw = std::fabs(((f32)x - cx) / pxW);
                        const f32 resto = xw < 900.0f ? xw : std::fmod(xw, 900.0f);
                        if (resto < 450.0f) rigaInc[x] = lane;
                    }
                }
                // Linee di stop della strada perpendicolare (Andrea 08/11): a x
                // fissa nel mondo, quindi in prospettiva corrono verso il
                // fondo come i bordi della strada. Chi va a destra (corsia
                // vicina) si ferma a sinistra, chi va a sinistra a destra.
                // Fra le due linee il riquadro dell'incrocio resta libero.
                if (incStrada && dInc > 60.0f && dInc < Road::INCROCIO_MEZZA - 60.0f) {
                    const f32 bordoW = Road::ROAD_HALF_WORLD * fattore + 150.0f;
                    const f32 xs = dIncS < 0.0f ? cx - bordoW * pxW : cx + bordoW * pxW;
                    const i32 sw = std::max(1, (i32)(110.0f * pxW));
                    fb_.hline((i32)xs - sw / 2, (i32)xs + sw / 2, y, 0xFFE6E6EAu);
                }
                if (incStrisce) {
                    // V9 ∞ (21/11, lv_05_spray giro 27): x scorre gia' dentro
                    // [0,WIDTH); il solo controllo che faceva fb_.put era quello
                    // su y. Precalcolo la base della riga una volta e scrivo
                    // direttamente, tenendo il guard di y fuori dal ciclo: stessi
                    // pixel, stessa resa e replay IDENTICI (come per la mezzeria
                    // dell'incrocio qui sopra, giro 25).
                    // V48 W2 (12/12, Pi 400): bordi interni cordolo nelle strisce
                    // pedonali usati 3 volte (loop pixel + due hline rumble); stessi
                    // interi, stessa resa e replay IDENTICI.
                    const i32 lxR = lx + rw;
                    const i32 rxR = rx - rw;
                    if (y >= 0 && y < Framebuffer::HEIGHT) {
                        u32* rigaStrisce = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                        for (i32 x = std::max(0, lxR); x <= std::min(Framebuffer::WIDTH - 1, rxR); ++x) {
                            const f32 xw = ((f32)x - cx) / pxW + 10000.0f;
                            // V9 ∞ (24/11, lv_02_atomico giro 35): xw >= 0 nella stragrande
                            // maggioranza dei casi (offset +10000); per xw in [0,300) fmod
                            // restituisce xw esattamente, altrimenti si usa fmod.
                            const f32 restoStrisce = (xw >= 0.0f && xw < 300.0f) ? xw : std::fmod(xw, 300.0f);
                            if (restoStrisce < 170.0f) rigaStrisce[x] = 0xFFE6E6EAu;
                        }
                    }
                    fb_.hline(lx, lxR - 1, y, rumble);
                    fb_.hline(rxR + 1, rx, y, rumble);
                }
                continue;
            }
            {
                // Cordolo dentro l'altro ramo: non si disegna.
                // V48 W2 (12/12, Pi 400): fuori bivio (caso comune) i cordoli si
                // disegnano sempre; si evita o + 2 bool + confronti float per riga.
                // Stesso risultato, stessa resa e replay IDENTICI.
                if (!bivioAperto) {
                    fb_.hline(lx, lx + rw - 1, y, rumble);
                    fb_.hline(rx - rw + 1, rx, y, rumble);
                } else {
                    const i32 o = 1 - r;
                    const bool dentroSx = (f32)lx > bx0[o] + 1.0f && (f32)lx < bx1[o] - 1.0f;
                    const bool dentroDx = (f32)rx > bx0[o] + 1.0f && (f32)rx < bx1[o] - 1.0f;
                    if (!dentroSx) fb_.hline(lx, lx + rw - 1, y, rumble);
                    if (!dentroDx) fb_.hline(rx - rw + 1, rx, y, rumble);
                }
            }
            if (filaCheck >= 0) {
                const f32 casella = (f32)(rx - lx + 1) / 12.0f;
                for (i32 c = 0; c < 12; ++c) {
                    const i32 x0 = lx + (i32)((f32)c * casella), x1 = lx + (i32)((f32)(c + 1) * casella) - 1;
                    fb_.hline(x0, x1, y, ((c + filaCheck) & 1) ? 0xFFF4F4F4u : temaOltre_.rumbleAlt);
                }
                continue;
            }
            if (filaScacchi >= 0) {
                // 16 caselle da bordo a bordo, alternate a ogni fila.
                const f32 casella = (f32)(rx - lx + 1) / 16.0f;
                for (i32 c = 0; c < 16; ++c) {
                    const i32 x0 = lx + (i32)((f32)c * casella), x1 = lx + (i32)((f32)(c + 1) * casella) - 1;
                    fb_.hline(x0, x1, y, ((c + filaScacchi) & 1) ? 0xFFF4F4F4u : 0xFF141414u);
                }
                continue;
            }
            if (dashVisibile) {
                // `lw` hoistato per riga in lwStrisce (stesso i32, stessi pixel).
                const i32 lw = lwStrisce;
                for (i32 k = -stricePerLato; k <= stricePerLato; ++k) {
                    const i32 sx = (i32)(cx + hwBase * (f32)k);
                    fb_.hline(sx - lw, sx + lw, y, lane);
                }
            }
        }
        // Isola dello spartitraffico (Andrea 11/11 sera: "base di appoggio
        // del cartello, tipo spartitraffico"): dalla cuspide in poi il varco
        // fra i rami e' un'isola rialzata, cordoli bianchi e rossi ai lati e
        // cemento a trama Bayer in mezzo, per ISOLA_Z unita'.
        constexpr f32 ISOLA_Z = 14000.0f;
        if (bivioAperto && nasoZ > 0.0f && zAvanti >= nasoZ - 150.0f && zAvanti < nasoZ + ISOLA_Z && filaCheck < 0) {
            const i32 a = bx0[0] <= bx0[1] ? 0 : 1, b = 1 - a;
            const i32 L = (i32)bx1[a] + 1, R = (i32)bx0[b] - 1;
            if (R >= L) {
                const i32 kerb = rwMezzo;
                const u32 kerbCol = band ? 0xFFF4F4F4u : 0xFFD02828u;
                const u32 cem1 = 0xFFA8A8B0u, cem2 = 0xFF8A8A94u;
                // V9 ∞ (22/11, lv_06_desktop giro 28): BAYER4[y & 3] e' invariante
                // per riga; prima veniva indicizzato a ogni pixel del cemento
                // dell'isola. Precalcolo la riga una volta: stessi indici Bayer,
                // resa e replay IDENTICI.
                const u8* bayerRigaIsola = BAYER4[y & 3];
                // V9 ∞ (25/11, lv_05_spray giro 38): x e' gia' clampato a
                // [0,WIDTH) e y e' la riga corrente; fb_.put rifarebbe due
                // controlli di bounds per pixel dell'isola. Con il guard su y
                // fuori dal ciclo si scrive direttamente nella riga: stessi
                // pixel (fb_.put non scriveva fuori y), resa e replay IDENTICI
                // (stesso schema dell'incrocio piu' sopra).
                if (y >= 0 && y < Framebuffer::HEIGHT) {
                    u32* rigaIsola = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                    for (i32 x = std::max(0, L); x <= std::min(Framebuffer::WIDTH - 1, R); ++x) {
                        u32 col;
                        if (x - L < kerb || R - x < kerb) col = kerbCol;
                        else col = bayerRigaIsola[x & 3] < 6 ? cem2 : cem1;
                        rigaIsola[x] = col;
                    }
                }
            }
        }
        // Zebratura del bivio (Andrea 11/11): fra i due rami, fino alla
        // cuspide, l'asfalto e' dipinto a frecce oblique bianche dentro due
        // linee piene che si aprono a V: il centro si legge come "non qui".
        if (bivioAperto && zAvanti < nasoZ && filaCheck < 0) {
            const f32 mezzaRamo = Road::ROAD_HALF_WORLD * std::max(0.3f, fattore);
            const f32 pxW = hw / mezzaRamo; // pixel per unita' mondo a questa riga
            const f32 ca = 0.5f * (bx0[0] + bx1[0]), cb = 0.5f * (bx0[1] + bx1[1]);
            const f32 mid = 0.5f * (ca + cb);
            const f32 dW = std::fabs(cb - ca) * 0.5f / pxW;
            // Le due linee della V si richiudono sulla testata dell'isola
            // (larga ~2*NASO_MEZZA): convergono negli ultimi metri invece di
            // finire tagliate a rettangolo davanti al cuscino (Andrea 11/11).
            constexpr f32 NASO_MEZZA = 300.0f;
            const f32 chiusura = NASO_MEZZA + (nasoZ - zAvanti) * 0.07f;
            const f32 hz = std::min({dW - 380.0f, dW - 0.45f * mezzaRamo, chiusura});
            if (hz > 0.0f) {
                const i32 x0 = std::max(0, (i32)(mid - hz * pxW));
                const i32 x1 = std::min(Framebuffer::WIDTH - 1, (i32)(mid + hz * pxW));
                const i32 bordoL = rwMezzo;
                // V9 ∞ (25/11, lv_05_spray giro 38): x0/x1 sono gia' clampati a
                // [0,WIDTH); il guard su y sta fuori dal ciclo e si scrive
                // direttamente nella riga invece di fb_.put per pixel della
                // zebratura del bivio. Stessi pixel, resa e replay IDENTICI
                // (come per l'incrocio piu' sopra).
                if (y >= 0 && y < Framebuffer::HEIGHT) {
                    u32* rigaZeb = fb_.data() + (size_t)y * Framebuffer::WIDTH;
                    for (i32 x = x0; x <= x1; ++x) {
                        const f32 fx = (f32)x;
                        // Anche il varco sottile prima della cuspide e' zebrato
                        // (prima restava un cuneo d'erba davanti al cuscino).
                        u32 col = zebraFondo;
                        if (x - x0 < bordoL || x1 - x < bordoL) col = 0xFFF4F4F4u;
                        else {
                            const f32 xw = std::fabs(fx - mid) / pxW;
                            // V9 ∞ (24/11, lv_05_spray giro 35): zAvanti >= 0 e xw = fabs >= 0,
                            // quindi (zAvanti + xw*1.2f) >= 0 e fmod con divisore 800 > 0
                            // restituisce sempre [0,800): guard negativo morto, stesso valore.
                            // V48 W2 (28/11, Turno 1): come per dashPhase (riga 745), la
                            // mezzeria dell'incrocio (824) e le strisce (853), il fmod
                            // veniva ancora chiamato a ogni pixel della zebratura del
                            // bivio. Per l'argomento gia' in [0,800) std::fmod restituisce
                            // l'argomento esattamente (trunc(arg/800)=0 -> arg - 0*800):
                            // il ramo rapido evita una divisione float per pixel, lascia
                            // identici operandi e ordine -> stesso v, stessi pixel, resa e
                            // replay IDENTICI. drawPlayerCar/pose/D20 intoccati.
                            const f32 vArg = zAvanti + xw * 1.2f;
                            const f32 v = vArg < 800.0f ? vArg : std::fmod(vArg, 800.0f);
                            if (v < 220.0f) col = 0xFFE4E4E8u;
                        }
                        rigaZeb[x] = col;
                    }
                }
            }
        }
        // Ombra del portale CHECKPOINT sul terreno (Andrea 11/11: profondita'
        // percepita): banda a scacchiera scura poco prima della linea, larga
        // quanto il portale, come se la luce venisse da dietro.
        // V9 ∞ (25/11, lv_04_cromo giro 37): l'attivazione del checkpoint era
        // rivalutata qui a ogni riga (temaOltreAttivo_ && roadCorr_ &&
        // roadCorr_->bivioAttivo()), identica a `checkLineaAttiva` gia' hoistata
        // all'ingresso del trapezio. Riutilizzala: evita una call a bivioAttivo()
        // per riga; stessa condizione, resa e replay IDENTICI.
        if (checkLineaAttiva && y < Framebuffer::HEIGHT &&
            zAvanti >= giroMeno900 && zAvanti < giroMeno250) {
            // V9 ∞ (20/11, lv_01_neon giro 25): il centro proiettato del ramo 0
            // (cN/cF) e' lo stesso centroNear[0]/centroFar[0] calcolato una volta
            // per trapezio all'inizio della funzione. Ricalcolarlo qui a ogni
            // riga della fascia d'ombra costava 2 mul + 2 add per riga; riusare
            // i valori precalcolati dava gli stessi float -> stessa resa/replay.
            // V48 W2 (12/12, Pi 400): cxRiga[0] gia' calcolato per questa riga
            // (stesse espressioni/operandi/ordine); riuso, niente add+mul in fascia
            // ombra. Stesso float, stessi pixel, resa e replay IDENTICI.
            const f32 c = cxRiga[0];
            const i32 sx0 = std::max(0, (i32)(c - hw * 1.30f)), sx1 = std::min(Framebuffer::WIDTH - 1, (i32)(c + hw * 1.30f));
            u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            for (i32 x = sx0; x <= sx1; ++x)
                // V48 W2 (28/11): LUT byte-identica al vecchio lerpColore a operandi fissi.
                if (((x + y) & 1) == 0) riga[x] = ombraCheckpoint(riga[x]);
        }
    }
    // Galleria (PERC1 D4, rifatta da Claude 08/11): la sezione della galleria a
    // ogni profondita' e' un rettangolo (pareti verticali, soffitto a
    // GALLERIA_ALTEZZA). Fra il bordo lontano e quello vicino si dipinge
    // l'anello: soffitto sopra, pareti ai lati. Dal lontano al vicino, come la
    // strada: le sezioni vicine coprono quelle lontane e la strada resta visibile.
    if (galleria && rami == 1) {
        // V48 W2 (28/11, Turno 3): centro proiettato del ramo 0 (cN/cF) e'
        // esattamente centroNear[0]/centroFar[0], calcolati una volta per trapezio
        // all'ingresso della funzione con le STESSE espressioni/operandi/ordine
        // (`cur.screenX + cur.carr.centro[0]*pxNear` e
        //  `next.screenX + next.carr.centro[0]*pxFar`). Riusarli evita 2 mul + 2 add
        // per trapezio nel tubo: stessi float, stessi bordi parete/soffitto, resa e
        // replay IDENTICI (come gia' fatto per l'ombra del portale piu' sopra).
        const f32 cN = centroNear[0];
        const f32 cF = centroFar[0];
        // V48 W2 (12/12, Pi 400): mezza larghezza galleria vicino/lontano
        // (hw*GALLERIA_LARGHEZZA) usata 2 volte per bordo; calcolata una volta.
        // Stessi operandi e stesso ordine -> stessi float, stessi bordi, resa e
        // replay IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        const f32 gallHwNear = hwNear * GALLERIA_LARGHEZZA;
        const f32 gallHwFar = hwFar * GALLERIA_LARGHEZZA;
        const f32 xLn = cN - gallHwNear, xRn = cN + gallHwNear;
        const f32 xLf = cF - gallHwFar, xRf = cF + gallHwFar;
        // V48 W2 (29/11, Pi 400): xLf-xLn e xRf-xRn dipendono solo dal trapezio
        // (bordi parete vicino/lontano, costanti nel ciclo delle righe y), ma
        // venivano ricalcolati a ogni riga della galleria. Hoistati una volta per
        // trapezio con gli STESSI operandi e lo STESSO ordine -> stessi float di
        // xl/xr, stessi bordi parete/soffitto, resa e replay IDENTICI.
        const f32 xLDelta = xLf - xLn;
        const f32 xRDelta = xRf - xRn;
        const f32 ceilN = cur.screenY - GALLERIA_ALTEZZA * cur.scale * 112.0f;
        const f32 ceilF = next.screenY - GALLERIA_ALTEZZA * next.scale * 112.0f;
        const i32 y0 = std::max(0, (i32)ceilN);
        const i32 y1 = std::min(Framebuffer::HEIGHT - 1, ny - 1);
        // Trama del grafico (parete_galleria, Bayer): u lungo la galleria (un
        // riquadro ogni segmento), v sull'altezza delle pareti / larghezza del
        // soffitto. Piu' lontano = piu' buio: in fondo il tubo sfuma nel nero.
        // Pozze di luce sotto ogni plafoniera (ogni 10 segmenti): ritmo e velocita'.
        // Andrea 08/11 sera: zona un po' decadente. Una piccola parte di neon e
        // plafoniere e' rotta (spenta) o sfarfalla; lo stato dipende dal pezzo
        // (sempre lo stesso a ogni passaggio), lo sfarfallio dal tempo.
        // V48 W2 (29/11, Pi 400): la fase di sfarfallio `(u32)(tempoS_*18.0f)`
        // dipende solo da tempoS_ (costante del frame), ma veniva ricalcolata
        // dentro statoLuce a ogni chiamata (3 volte per trapezio: lampada piu'
        // neon sinistro/destro; ~1200 trapezi/frame in lv_02/lv_05). Calcolata
        // una volta qui e riusata con gli STESSI operandi e lo STESSO ordine ->
        // stesso u32, stesso hash, stessi stati delle luci, resa e replay
        // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        const u32 faseSfarfallio = (u32)(tempoS_ * 18.0f);
        auto statoLuce = [&](i32 pezzo, u32 seme) -> bool {
            u32 h = (u32)pezzo * 2654435761u ^ seme;
            h ^= h >> 13; h *= 0x5bd1e995u; h ^= h >> 15;
            const u32 r = h % 100u;
            if (r < 9u) return false;                       // rotta
            if (r < 19u) {                                  // difettosa: sfarfalla
                u32 f = faseSfarfallio * 0x9E3779B9u ^ h;
                f ^= f >> 16;
                return (f % 5u) != 0u && ((f >> 4) % 7u) != 0u;
            }
            return true;
        };
        // Plafoniere ogni 10 segmenti, un lato per volta (meno luci, piu' realistico).
        const i32 lampada = ((cur.index + 5) / 10) * 10;
        const bool lampadaAccesa = statoLuce(lampada, 0xA11CE5u);
        const i32 dl = std::abs(cur.index - lampada);
        const f32 pozza = lampadaAccesa ? 0.24f * std::max(0.0f, 1.0f - (f32)dl / 4.0f) : 0.0f;
        // Verso l'uscita il giorno entra nel tubo (Andrea 11/11: piu' luce
        // esterna): le ultime ~70 sezioni si schiariscono e prendono il colore
        // del cielo a trama Bayer, piu' fitta vicino alla bocca.
        auto giorno = [&](f32 z) {
            if (!dentroGalleria_ || !clipGalleria_) return 0.0f;
            const f32 f = std::clamp(1.0f - (clipGalleriaZ_ - z) / GALLERIA_LUCE_USCITA_Z, 0.0f, 1.0f);
            return f * f;
        };
        // Entrata: visto da fuori l'interno e' un buco scuro; appena dentro
        // gli occhi non sono abituati e tutto e' piu' scuro.
        const f32 entrata = dentroGalleria_ ? 0.22f * occhiGalleria_ : 0.30f;
        const f32 giornoN = giorno(cur.worldZ), giornoF = giorno(next.worldZ);
        const f32 buioN = std::clamp(cur.worldZ / 36000.0f - pozza + 0.12f + entrata - 0.6f * giornoN, 0.0f, 0.85f);
        const f32 buioF = std::clamp(next.worldZ / 36000.0f - pozza + 0.12f + entrata - 0.6f * giornoF, 0.0f, 0.85f);
        // V9 ∞ (22/11, lv_02_atomico giro 30): le differenze buio/giorno fra
        // bordo vicino e lontano non dipendono da parete, riga o pixel: solo
        // dal trapezio. Prima buioDelta/giornoDelta venivano ricalcolate in
        // ogni chiamata parete (2-3 volte per riga y) e in soffittoRiga in
        // forma inline; hoistate una volta per trapezio. Stessi operandi e
        // stesso ordine -> stessi float, resa e replay IDENTICI.
        const f32 buioDelta = buioF - buioN;
        const f32 giornoDelta = giornoF - giornoN;
        // V9 ∞ (23/11, lv_02_atomico giro 31): ceilDelta/terraDelta dipendono
        // solo dal trapezio (ceilF-ceilN e next.screenY-cur.screenY), non dalla
        // parete ne' dal pixel. Prima ricalcolate dentro parete (2-3 volte per
        // riga y, sinistra e destra); hoistate una volta per trapezio accanto a
        // buioDelta/giornoDelta. Stessi operandi e stesso ordine -> stessi float,
        // resa e replay IDENTICI.
        const f32 ceilDelta = ceilF - ceilN;
        const f32 terraDelta = next.screenY - cur.screenY;
        // V9 ∞ (22/11, lv_02_atomico giro 29): BAYER4[y & 3] e' invariante
        // per riga; bayerRiga precalcolata passata a parete/soffittoRiga.
        const f32 baseU = (f32)(cur.index % 256) * 8.0f;
        // V9 ∞ (23/11, lv_02_atomico giro 32): il colore del cielo usato per la
        // luce esterna sulla parete e sul soffitto e' un campo di tema_, costante
        // per tutto il trapezio. Prima letto da tema_.cielo a ogni pixel dei due
        // loop caldi della galleria (finche' la condizione Bayer scatta); letto
        // una volta qui e catturato dalle lambda. Stesso u32, stessi operandi e
        // stesso ordine -> resa e replay IDENTICI, frameHash invariato.
        const u32 cieloChiaro = tema_.cielo;
        // Neon (Andrea 08/11 sera): un tubo orizzontale per lato in alto sulla
        // parete, a tratti (3 segmenti accesi, 1 spento) cosi' scorre veloce;
        // a sinistra il colore della tappa, a destra un ciano freddo.
        const bool tratto = (cur.index % 4) != 3;          // tubi da 3 segmenti
        const bool neonSxOn = statoLuce(cur.index / 4, 0x51u), neonDxOn = statoLuce(cur.index / 4, 0xD7u);
        const u32 tuboSpento = 0xFF3A3A44u;
        const u32 neonSx = lerpColore(tema_.rumbleAlt, 0xFFFFFFFFu, 0.25f);
        const u32 neonDx = 0xFF60F0FFu;
        const f32 spessN = std::max(0.022f, 1.2f / std::max(1.0f, cur.screenY - ceilN));
        // V9 ∞ (22/11, lv_01_neon giro 30): spessore alone neon = spessN*3.5f
        // e' invariante per tutto il trapezio; prima ricalcolato a ogni pixel
        // del muro. Stesso valore, resa e replay IDENTICI.
        const f32 aloneSpess = spessN * 3.5f;
        // Graffiti (Andrea: "OPEN RUN" stile graffito sui muri enormi): una
        // pezzo ogni 96 segmenti, lato alternato.
        // Andrea 08/11 notte: "OPEN RUN" non sulla fronte ufficiale ma dentro,
        // abusivo: un pezzo lungo ogni tre graffiti, in mezzo tag corte.
        constexpr i32 GRAF_OGNI = 96, GRAF_INIZIO = 8;
        const i32 grafN = cur.index / GRAF_OGNI;
        // V9 ∞ (25/11, lv_05_spray giro 37): lo skew del corsivo dipende solo
        // da grafN (costante per trapezio), non dal pixel: prima il ternario
        // `grafN & 1 ? 0.10f : -0.08f` veniva rivalutato a ogni pixel dello
        // graffito. Hoistato una volta per trapezio: stesso float, stesse
        // coordinate, resa e replay IDENTICI.
        const f32 grafSkew = (grafN & 1) ? 0.10f : -0.08f;
        static const char* kGraf[3] = {"OPEN RUN", "RUN", "OR88"};
        const i32 grafK = grafN % 3;
        const char* testo = kGraf[grafK];
        // Andrea: "top to bottom", l'artista era arrabbiato: da terra al soffitto,
        // lettere larghe che si leggono anche a tutta velocita'.
        const i32 GRAF_LUNGO = grafK == 0 ? 80 : 40;
        const i32 gPos = cur.index % GRAF_OGNI - GRAF_INIZIO;
        const bool grafQui = gPos >= 0 && gPos < GRAF_LUNGO;
        const i32 grafLato = ((grafN / 3) & 1) ? 1 : -1;
        // Throw-up a bolle (Andrea 08/11 sera): lettere gonfie che si toccano,
        // riempimento fluo a due toni, contorno di colore, bordo nero, lucido
        // in alto a sinistra ed estrusione scura in basso a destra.
        const i32 variante = grafK == 0 ? 0 : (grafN / 3 + grafK) % 3;
        const u32 rosa = 0xFFFF2FB4u, ciano = 0xFF40F0FFu;
        const u32 riempi = variante == 0 ? rosa : variante == 1 ? ciano : lerpColore(tema_.rumbleAlt, 0xFFFFFFFFu, 0.2f);
        const u32 contorno = variante == 0 ? ciano : rosa;
        // V9 ∞ (25/11, lv_02_atomico giro 38): i tre toni derivati dipendono
        // solo da riempi/contorno, invarianti per tutto il trapezio. Prima
        // coloreGraffito li ricalcolava con 3 lerpColore a ogni pixel del
        // graffito; calcolati una volta qui e passati alla funzione: stessi
        // u32, stessi operandi e stesso ordine -> resa e replay IDENTICI.
        const u32 contornoScuro = lerpColore(contorno, 0xFF100828u, 0.45f);
        const u32 luceGraff = lerpColore(riempi, 0xFFFFFFFFu, 0.28f);
        const u32 scuroGraff = lerpColore(riempi, 0xFF200030u, 0.45f);
        const MascheraGraffito& mg = mascheraGraffito(testo);
        // V9 ∞ (25/11, lv_05_spray giro 37): mg.w/mg.h sono campi della
        // maschera costante per trapezio; i cast a float venivano rifatti a
        // ogni pixel del graffito. Hoistati una volta: stessi float, stesse
        // coordinate mx/my, resa e replay IDENTICI (come grafSkew qui sopra).
        const f32 mgW = (f32)mg.w, mgH = (f32)mg.h;
        auto graffito = [&](f32 gu, f32 gv, i32 px, i32 py) -> u32 {
            gu += (0.5f - gv) * 0.09f;                       // corsivo rabbioso
            gv += (gu - 0.5f) * grafSkew;                    // V9 ∞ giro 37: skew precalcolato (stesso valore)
            const i32 mx = (i32)(gu * mgW), my = (i32)(gv * mgH); // V9 ∞ giro 37: cast precalcolati
            return coloreGraffito(mg, mx, my, px, py, riempi, contorno,
                                  contornoScuro, luceGraff, scuroGraff); // V9 ∞ giro 38: toni precalcolati
        };
        // V9 ∞ (22/11, lv_05_spray giro 30): bayerRiga dipende solo da y
        // (riga schermo), non dal pixel x ne' dalla singola chiamata parete/soffitto.
        // Prima ricalcolato dentro parete e dentro soffittoRiga; hoistato una volta
        // per riga e catturato per riferimento dalle lambda. Stesso puntatore, resa
        // e replay IDENTICI.
        const u8* bayerRiga = nullptr;
        auto parete = [&](f32 xa, f32 xb, f32 xBordoN, f32 xBordoF, i32 y) {
            const i32 a0 = std::max(0, (i32)xa), b0 = std::min(Framebuffer::WIDTH - 1, (i32)xb);
            // V9 ∞ (23/11, lv_06_desktop giro 31): a0/b0 sono gia' clampati a
            // [0,WIDTH) e y arriva dal loop galleria clampato a [0,HEIGHT);
            // i due controlli di bounds di fb_.put a ogni pixel sono ridondanti.
            // Precalcolo la base della riga e scrivo direttamente (come per
            // hline/incrocio piu' sopra): stessi pixel, resa e replay IDENTICI.
            u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            // V9 ∞ (23/11, lv_04_cromo giro 31): (f32)y serve per la coordinata V
            // del muro a ogni pixel, ma y e' costante per questa chiamata parete.
            // Prima il cast veniva rifatto a ogni pixel del muro; hoistato una
            // volta per parete: stesso float, resa e replay IDENTICI.
            const f32 yf = (f32)y;
            const f32 den = xBordoF - xBordoN;
            // V9 ∞ (20/11, lv_02_atomico giro 25): sinistra e neonOn dipendono
            // solo dai bordi della parete e dallo stato dei neon del trapezio,
            // non dal pixel x. Prima venivano ricalcolati a ogni pixel del muro
            // della galleria (fino a 320 pixel per riga, piu' righe per fetta);
            // calcolandoli una volta per parete si risparmiano un confronto e
            // una selezione per pixel. Stessi bool -> stessi pixel, resa e
            // replay IDENTICI, frameHash invariato.
            const bool sinistra = xBordoF > xBordoN;
            const bool neonOn = sinistra ? neonSxOn : neonDxOn;
            // V9 ∞ (21/11, lv_05_spray giro 26): il colore del neon dipende solo
            // dal lato della parete (neonSx/neonDx sono costanti del trapezio),
            // non dal pixel x. Prima la selezione `sinistra ? neonSx : neonDx`
            // veniva rifatta in due punti dentro il ciclo per pixel (tubo e
            // alone); calcolandola una volta per parete si risparmiano due
            // selezioni per pixel nel tubo della galleria. Stesso u32 -> stessi
            // pixel, resa e replay IDENTICI, frameHash invariato.
            const u32 neonColore = sinistra ? neonSx : neonDx;
            // V9 ∞ (22/11, lv_03_foglie giro 30): colore tubo e flag "neon acceso
            // in questo tratto" dipendono solo da tratto/neonOn/neonColore/tuboSpento
            // (trapezio/parete), non dal pixel x. Prima il ternario del tubo era
            // valutato nel ramo tubo e `tratto && neonOn` veniva ricomposto nell'alone;
            // hoistati una volta per parete: stessi valori, resa e replay IDENTICI.
            const u32 tuboColore = neonOn ? neonColore : tuboSpento;
            const bool trattoNeonOn = tratto && neonOn;
            // V9 ∞ (21/11, lv_02_atomico giro 28; giro 30: buioDelta/giornoDelta
            // saliti a livello trapezio): il test su den e le differenze usate
            // per interpolare lungo la parete dipendono solo dal trapezio/bordi,
            // non dal pixel x. Calcolati una volta per parete/trapezio: stessi
            // operandi e stesso ordine -> stessi float, resa e replay IDENTICI.
            const bool denValido = std::abs(den) > 0.5f;
            // V9 ∞ (23/11, lv_02_atomico giro 31): ceilDelta/terraDelta saliti
            // a livello trapezio (vedi sopra); qui si usano gia' hoistati.
            // V9 ∞ (22/11, lv_05_spray giro 29): il test "questo graffito sta su
            // questa parete?" dipende da grafQui/grafLato (trapezio) e sinistra
            // (parete), non dal pixel x. Prima veniva rivalutato a ogni pixel del
            // muro; hoistato una volta per parete: stesso bool, resa e replay IDENTICI.
            const bool grafLatoOk = grafQui && (sinistra ? grafLato < 0 : grafLato > 0);
            for (i32 x = a0; x <= b0; ++x) {
                const f32 t = denValido ? std::clamp(((f32)x - xBordoN) / den, 0.0f, 1.0f) : 0.0f;
                const f32 cieloY = ceilN + ceilDelta * t;
                const f32 terraY = cur.screenY + terraDelta * t;
                const f32 v = terraY > cieloY ? (yf - cieloY) / (terraY - cieloY) : 0.0f;
                const f32 buio = buioN + buioDelta * t;
                // V9 ∞ (22/11, lv_04_cromo giro 30): |v-0.16f| serve sia per il tubo
                // sia per l'alone (quando tratto e' attivo). Prima ricalcolato nel
                // ramo alone dopo texGalleria; calcolato una volta per pixel nel
                // tratto attivo. Stesso valore, resa e replay IDENTICI.
                const f32 dvNeon = tratto ? std::abs(v - 0.16f) : 0.0f;
                if (tratto && dvNeon < spessN) {
                    riga[x] = tuboColore; // V9 ∞ lv_06 giro 31: scrittura diretta (bounds gia' noti)
                    continue;
                }
                u32 c = texGalleria((i32)(baseU + 8.0f * t), (i32)(v * 48.0f), buio);
                // V9 ∞ (22/11, lv_01_neon giro 31): bayerVal hoistato una volta per pixel
                // (prima letto in alone e in luceEsterna); luce esterna inline. Stessi
                // valori, resa e replay IDENTICI.
                const u8 bayerVal = bayerRiga[x & 3];
                // Alone del neon sul cemento: mezza luce a trama sotto e sopra il tubo.
                // V48 W2 (28/11): lerpColore(c, neonColore, 0.35f) via LUT per
                // canale (stesso u32, resa e replay IDENTICI, niente 3 mul float
                // per pixel dell'alone).
                if (trattoNeonOn && dvNeon < aloneSpess && bayerVal < 8)
                    c = lerpAloneGalleria(c, neonColore);
                if (grafLatoOk && v > 0.03f && v < 0.97f) {
                    // Sul muro di destra chi legge ha davanti il fondo alla sua
                    // sinistra: la scritta comincia dal lontano.
                    const f32 gu = ((f32)gPos + t) / (f32)GRAF_LUNGO;
                    const u32 g = graffito(sinistra ? gu : 1.0f - gu, (v - 0.03f) / 0.94f, x, y);
                    if (g) c = lerpColore(g, 0xFF000000u, std::min(0.7f, buio * 0.8f));
                }
                const f32 gLuce = giornoN + giornoDelta * t;
                // V48 W2 (28/11): lerpColore(c, cieloChiaro, 0.30f) via LUT per canale
                // (stesso u32, resa e replay IDENTICI, niente 3 mul float per pixel).
                if ((f32)bayerVal < gLuce * 12.0f) c = lerpLuceGalleria(c, cieloChiaro);
                riga[x] = c; // V9 ∞ lv_06 giro 31: scrittura diretta (bounds gia' noti)
            }
            // V9 ∞ (23/11, lv_05_spray giro 31): segnaTubo(x,x,y) veniva chiamato
            // una volta per pixel (sia nel ramo tubo "continue" sia a fondo loop):
            // ogni x in [a0,b0] restava marcato esattamente una volta. Equivalente
            // a una sola chiamata sull'intero intervallo dopo il loop (se a0>b0 e'
            // no-op in entrambi i casi): stessa tubo_, stessi pixel di clip, resa e
            // replay IDENTICI, frameHash invariato. Risparmia una chiamata con
            // bounds-check e write per pixel nel tubo della galleria.
            segnaTubo(a0, b0, y);
        };
        auto soffittoRiga = [&](f32 xl, f32 xr, f32 t, i32 y) {
            const i32 a0 = std::max(0, (i32)xl), b0 = std::min(Framebuffer::WIDTH - 1, (i32)xr);
            // V9 ∞ (23/11, lv_06_desktop giro 31): come in parete, a0/b0 e y sono
            // gia' in bounds; scrittura diretta invece di fb_.put per pixel:
            // stessi pixel, resa e replay IDENTICI.
            u32* rigaSoff = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            const f32 larg = std::max(1.0f, xr - xl);
            const f32 buio = std::min(0.9f, buioN + buioDelta * t + 0.18f);
            const f32 g = giornoN + giornoDelta * t;
            // V9 ∞ (22/11, lv_06_desktop giro 29): la coordinata V della texture
            // soffitto dipende solo da baseU e t (parametri della chiamata), non
            // dal pixel x. Prima veniva ricalcolata a ogni pixel; hoistata una
            // volta per riga: stesso valore, resa e replay IDENTICI.
            const i32 texV = (i32)(baseU + 8.0f * t);
            // V9 ∞ (22/11, lv_06_desktop giro 30): soglia luce esterna = g*12.0f
            // dipende solo da g (costante per questa riga soffitto), non dal pixel x.
            // Prima ricalcolata dentro luceEsterna a ogni pixel; hoistata una volta
            // per riga: stesso valore, resa e replay IDENTICI.
            const f32 sogliaLuceG = g * 12.0f;
            for (i32 x = a0; x <= b0; ++x) {
                u32 c = texGalleria((i32)(((f32)x - xl) / larg * 48.0f) + 100, texV, buio);
                // V48 W2 (28/11): stessa LUT della parete, stessi pixel.
                if ((f32)bayerRiga[x & 3] < sogliaLuceG) c = lerpLuceGalleria(c, cieloChiaro);
                rigaSoff[x] = c; // V9 ∞ lv_06 giro 31: scrittura diretta (bounds gia' noti)
            }
            segnaTubo(a0, b0, y);
        };
        for (i32 y = y0; y <= y1; ++y) {
            bayerRiga = BAYER4[y & 3];
            if ((f32)y < ceilF) {
                // Sopra il soffitto lontano: soffitto al centro, cima delle pareti ai lati.
                // V9 ∞ (23/11, lv_03_foglie giro 31): (ceilF - ceilN) e' lo stesso
                // ceilDelta hoistato una volta per trapezio (vedi sopra); prima
                // ricalcolato a ogni riga del soffitto. Stessi operandi e stesso
                // ordine -> stesso float, resa e replay IDENTICI.
                const f32 t = ceilF > ceilN ? ((f32)y - ceilN) / ceilDelta : 1.0f;
                const f32 xl = xLn + xLDelta * t, xr = xRn + xRDelta * t; // V48 W2: delta parete precalcolato
                soffittoRiga(xl, xr, t, y);
                parete(xLn, xl, xLn, xLf, y);
                parete(xr, xRn + 1.0f, xRn, xRf, y);
            } else {
                // Un pixel di sovrapposizione fra fette: niente fessure chiare.
                parete(xLn, xLf + 1.0f, xLn, xLf, y);
                parete(xRf - 1.0f, xRn + 1.0f, xRn, xRf, y);
            }
        }
        // Plafoniera del grafico ogni 10 segmenti, al centro del soffitto, e
        // una striscia di luce del tema lungo il piede delle pareti.
        // Andrea 08/11 sera: luci divise per lato, agli angoli del soffitto.
        if (cur.index % 10 == 0 && ceilN >= 0.0f) {
            const i32 w = std::clamp((i32)(pxNear * 520.0f), 2, 30);
            const i32 ly = (i32)ceilN + std::max(1, w / 8);
            const bool dx = ((cur.index / 10) & 1) != 0;
            drawLuceGalleria(dx ? (i32)(xRn - (f32)w * 0.7f) : (i32)(xLn + (f32)w * 0.7f), ly, w, lampadaAccesa);
        }
        // V49 bande_lunghe: il puntino ogni 2 segmenti (periodo 400) a 290 km/h
        // sembra tornare indietro; con la chiave accesa e' ogni 6 (periodo 1200).
        if ((bandeLunghe_ ? cur.index % 6 == 0 : (cur.index & 1) == 0) && cur.screenY < Framebuffer::HEIGHT) {
            const i32 ys = (i32)(cur.screenY - 220.0f * cur.scale * 112.0f);
            const u32 c = lerpColore(tema_.rumbleAlt, 0xFF000000u, std::min(0.85f, buioN));
            if (ys >= 0) {
                fb_.put(std::clamp((i32)xLn + 1, 0, Framebuffer::WIDTH - 1), ys, c);
                fb_.put(std::clamp((i32)xRn - 1, 0, Framebuffer::WIDTH - 1), ys, c);
            }
        }
    }
}

void Renderer::drawPilone(const Road::ProjectedSeg& p) {
    // Torri del ponte alto (Andrea 31/10, "piu' cinematografico"): due torri
    // fuori dalla carreggiata, dall'acqua fino a sopra la strada, unite in
    // alto da una trave (si passa sotto un portale). Solo se il ponte e' alto.
    const i32 deck = (i32)p.screenY;
    const i32 base = std::min((i32)p.acquaY, Framebuffer::HEIGHT - 1);
    if (base <= deck + 2) return; // ponte a filo d'acqua: niente torri
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const f32 pxY = p.scale * 112.0f; // pixel per unita' di quota a questa distanza
    const i32 cima = deck - (i32)(TORRE_SOPRA * pxY);
    const i32 w = std::clamp((i32)(pxUnita * TORRE_LARGHEZZA), 1, 60);
    const i32 xs[2] = {(i32)(p.screenX - hw * TORRE_DISTANZA), (i32)(p.screenX + hw * TORRE_DISTANZA)};
    // V48 W2 (Pi 400): w costante della chiamata; w/2, max(0,w/4) e w>=4 dipendono
    // solo da w, non da cx. Prima ricalcolati per torre e per la trave. Hoistati
    // una volta con gli STESSI operandi e lo STESSO ordine: stessi interi, stessi
    // pixel, resa e replay IDENTICI. drawPlayerCar/pose/D20 intoccate.
    const i32 w2 = w / 2;
    const i32 luceW = std::max(0, w / 4);
    const bool filo = w >= 4;
    for (i32 cx : xs) {
        if (cx + w < 0 || cx - w >= Framebuffer::WIDTH) continue;
        fb_.fillRect(cx - w2, cima, cx + w2, base, 0xFF3C3C4Au);
        fb_.fillRect(cx - w2, cima, cx - w2 + luceW, base, 0xFF707084u); // lato in luce
        if (filo) fb_.fillRect(cx, cima, cx, base, tema_.rumbleAlt); // filo di luce del tema
    }
    // Trave del portale e filo di luce del tema sotto.
    const i32 trave = std::max(1, (i32)(TORRE_TRAVE * pxY));
    fb_.fillRect(xs[0] - w2, cima, xs[1] + w2, cima + trave, 0xFF2E2E3Cu);
    fb_.hline(xs[0] + w2, xs[1] - w2, cima + trave, tema_.rumbleAlt);
}

void Renderer::drawLampada(i32 x, i32 y, i32 r, u32 colore, bool accesa) {
    // Lampada pixel: spenta = punto scuro del colore; accesa = nucleo bianco,
    // alone del colore e croce di luce corta (niente sfumature: pochi colori).
    if (r < 1) r = 1;
    // W2 output-identico: `r / 2` e `(r - 1) / 2` dipendono solo da `r`
    // (costante di tutta la chiamata, >= 1 dopo il clamp) e `alone` non cambia;
    // prima erano rifatti per ogni fillRect. Stessi interi, stessi pixel.
    const i32 r2 = r / 2;
    const i32 r1_2 = (r - 1) / 2;
    if (!accesa) {
        fb_.fillRect(x - r2, y - r2, x + r1_2, y + r1_2, lerpColore(colore, 0xFF000000u, 0.55f));
        return;
    }
    const i32 alone = r + std::max(1, r2);
    fb_.fillRect(x - alone, y, x + alone, y, colore);
    fb_.fillRect(x, y - alone, x, y + alone, colore);
    fb_.fillRect(x - r2 - 1, y - r2 - 1, x + r1_2 + 1, y + r1_2 + 1, colore);
    fb_.fillRect(x - r2, y - r2, x + r1_2, y + r1_2, 0xFFFFFFFFu);
}

void Renderer::drawOggettoTerra(const SpriteInstance& o, f32 cx, f32 base, f32 scl) {
    // Mare vivo (Andrea 07/11: barche che si muovono, elementi inattesi e
    // dinamici). Movimenti lenti e piccoli, orologio logico (deterministico).
    const f32 pxMondo = scl * (f32)Framebuffer::WIDTH / 2;   // pixel per unita' mondo
    const f32 t = tempoS_;
    // V48 W2 (30/11 11:15, Pi 400): i prodotti `t * <costante>` dipendono solo
    // da tempoS_, che e' costante per tutto il frame (avanzaTempo e' l'unico
    // punto che lo modifica); prima venivano rifatti per ogni oggetto a terra
    // disegnato (centinaia per frame in lv_03/lv_04). Li calcolo una volta per
    // valore di t e li riuso con gli STESSI operandi e lo STESSO ordine nelle
    // espressioni `fase + o.fase`: stessi float passati a sin/cast, stessi
    // movimenti di barche/gabbiani/faro, resa e replay IDENTICI.
    struct FasiOggetti {
        f32 t;
        f32 ondaX, ondaY, salta, altOnda;
        f32 gabbianoX, gabbianoY, ali, faro, faroLamp;
    };
    static FasiOggetti fasi{};
    if (fasi.t != t) {
        fasi.t = t;
        fasi.ondaX = t * 0.13f;
        fasi.ondaY = t * 1.5f;
        fasi.salta = t * 4.0f;
        fasi.altOnda = t * 2.1f;
        fasi.gabbianoX = t * 0.45f;
        fasi.gabbianoY = t * 0.9f;
        fasi.ali = t * 7.0f;
        fasi.faro = t * 1.8f;
        fasi.faroLamp = t * 20.0f;
    }
    f32 x = o.worldX, dy = 0.0f;
    switch (o.anima) {
    case 1: x += 700.0f * std::sin(fasi.ondaX + o.fase); dy = 70.0f * std::sin(fasi.ondaY + o.fase); break;
    case 2: dy = 40.0f * std::sin(fasi.salta + o.fase); break;
    case 3: dy = 50.0f * std::sin(fasi.altOnda + o.fase); break;
    default: break;
    }
    const f32 sx = cx + x * pxMondo;
    const f32 sy = base + dy * pxMondo;
    if (o.anima == 5) {
        // Gabbiano: una V che sbatte le ali, gira in tondo sopra l'acqua.
        // V48 W2 (13/12, Pi 400): calcolo Y prima e early return se sopra lo
        // schermo (Y < 0): evita sin/cast/loop ali quando il gabbiano e' fuori
        // vista. Stessi valori (stesse espressioni, solo ordine indipendente),
        // stessi pixel, resa e replay IDENTICI.
        const f32 gy = base - (o.scale + 300.0f * std::sin(fasi.gabbianoY + o.fase * 2.0f)) * pxMondo;
        const i32 Y = (i32)gy;
        if (Y < 0) return;
        const f32 gx = sx + 1800.0f * pxMondo * std::sin(fasi.gabbianoX + o.fase);
        const i32 a = std::clamp((i32)(260.0f * pxMondo), 2, 16);
        const bool su = ((i32)(fasi.ali + o.fase * 3.0f) & 1) != 0;
        const i32 X = (i32)gx;
        // V9 ∞ (25/11, lv_03_foglie giro 38b): `a / 2` e `a >= 6` dipendono
        // solo da `a` (costante del gabbiano), non da k: prima venivano
        // rivalutati a ogni passo del loop delle ali. Hoistati una volta fuori,
        // stessi operandi e stesso ordine in `h`/nel ramo -> stessi pixel,
        // resa e replay IDENTICI.
        const i32 metaA = a / 2;
        const bool aliSopra = a >= 6;
        for (i32 k = 0; k <= a; ++k) {
            const i32 h = su ? -(k * 2) / 3 : (k < metaA ? -k / 2 : -(a - k) / 2);
            fb_.put(X - k, Y + h, 0xFFF2F2EEu);
            fb_.put(X + k, Y + h, 0xFFF2F2EEu);
            if (aliSopra) { fb_.put(X - k, Y + h + 1, 0xFF7C7C8Cu); fb_.put(X + k, Y + h + 1, 0xFF7C7C8Cu); }
        }
        fb_.put(X, Y, 0xFF1C1C28u);
        return;
    }
    if (o.anima == 6) {
        // Pesce che salta ogni tanto: arco, spruzzo all'entrata e all'uscita.
        const f32 ciclo = 4.5f, salto = 0.7f;
        const f32 p = std::fmod(t + o.fase, ciclo);
        const bool salta = p < salto;
        const bool spruzza = p < 0.12f || (p > salto - 0.05f && p < salto + 0.15f);
        // V48 W2 (13/12, Pi 400): il pesce e' invisibile per la maggior parte del
        // ciclo (p >= 0.85). Prima X0/Y0/r venivano calcolati comunque per ogni
        // pesce a ogni frame. Early return output-identico: nessun pixel disegnato.
        if (!salta && !spruzza) return;
        const i32 X0 = (i32)sx, Y0 = (i32)base;
        const i32 r = std::clamp((i32)(90.0f * pxMondo), 1, 8);
        if (salta) {
            const f32 u = p / salto;
            const i32 X = X0 + (i32)((u - 0.5f) * 900.0f * pxMondo);
            const i32 Y = Y0 - (i32)(std::sin(u * 3.14159f) * 650.0f * pxMondo);
            const i32 l = std::max(2, r * 2);
            const i32 inc = u < 0.5f ? -1 : 1; // muso in su all'andata, in giu' al ritorno
            // V48 W2 (04/12, Pi 400): `l / 2` (estremi del corpo), `r > 1` e
            // `inc * l / 4` (coda) dipendono solo da l/r, non da k: prima l/2
            // veniva rifatto nel confronto del for e nei due fb_.put della coda,
            // e `inc * k / 2` due volte per pixel. Ora halfL/dueFili/codaY sono
            // calcolati una volta e `dorso` una volta per pixel (una divisione
            // intera invece di due, costosa su ARM). STESSE espressioni, stessi
            // interi, stessi pixel, resa e replay IDENTICI. Nessuna costante di
            // gameplay; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
            const i32 halfL = l / 2;
            const bool dueFili = r > 1;
            for (i32 k = -halfL; k <= halfL; ++k) {
                const i32 dorso = inc * k / 2;
                fb_.put(X + k, Y + dorso, 0xFFC8D8E8u);
                if (dueFili) fb_.put(X + k, Y + dorso + 1, 0xFF5A7A9Au);
            }
            const i32 codaY = inc * l / 4;
            fb_.put(X - halfL - 1, Y - codaY - 1, 0xFFC8D8E8u); // coda
            fb_.put(X - halfL - 1, Y - codaY + 1, 0xFFC8D8E8u);
        }
        if (spruzza) { // spruzzi
            const i32 X = X0 + (p < 0.12f ? -1 : 1) * (i32)(450.0f * pxMondo);
            // V48 W2 (04/12, Pi 400): il passo del for, max(1, r/2), dipende
            // solo da r (costante del pesce) e veniva ricalcolato a ogni pixel
            // del getto. Hoistato in `passo`: stessa sequenza di k, stessi
            // pixel, resa e replay IDENTICI.
            const i32 passo = std::max(1, r / 2);
            for (i32 k = -r; k <= r; k += passo) fb_.put(X + k, Y0 - std::abs(k) / 2 - 1, 0xFFF0F4F8u);
        }
        return;
    }
    // V48 W2 (13/12, Pi 400): scala sprite calcolata una volta (prima ricalcolata
    // per il faro, anima 4, che riusa la stessa scala dopo drawSprite). Stessi
    // operandi/stesso ordine, stesso float, stessi pixel, resa e replay IDENTICI.
    // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate (solo oggetti a terra).
    const f32 scalaSprite = pxMondo * SPRITE_WORLD_PX * o.scale;
    drawSprite(o, sx, sy, scalaSprite);
    if (o.anima == 4 && o.sprite) {
        // Faro: la lanterna pulsa e il fascio ruota (si allunga a destra e a sinistra).
        const f32 sc = scalaSprite;
        const i32 lx = (i32)sx, ly = (i32)(sy - (f32)o.sprite->height * sc + 11.0f * sc);
        const f32 giro = std::sin(fasi.faro + o.fase);
        // V9 ∞ (26/11, lv_03_foglie giro 38c): std::abs(giro) veniva calcolato
        // due volte (len e drawLampada); dipende solo da giro (costante del frame).
        // Hoistato in absGiro: stesso float, stessi rami/pixel, replay IDENTICO.
        const f32 absGiro = std::abs(giro);
        const i32 len = (i32)(absGiro * 60.0f * sc);
        const i32 dir = giro > 0.0f ? 1 : -1;
        // V9 ∞ (25/11, lv_03_foglie giro 38b): `(i32)(t*20.0f)` dipende solo
        // da `t` (= tempoS_, costante del frame), non da k: prima veniva
        // ricalcolato (mul + cast) a ogni passo del fascio. Hoistato una volta
        // fuori dal loop: stesso i32, stessi k scritti, resa e replay IDENTICI.
        // V48 W2 (30/11 11:15): ora il prodotto e' il `fasi.faroLamp` calcolato
        // una volta per frame (stesso t, stesso ordine) e riusato qui.
        const i32 t20 = (i32)fasi.faroLamp;
        // V48 W2 (04/12, Pi 400): `(k + t20) % 3` con t20 >= 0 e k >= 0 e' il
        // resto modulo 3 della somma: parte da `t20 % 3` e avanza di uno a ogni
        // passo del fascio (il `%` per pixel, costoso su ARM, sparisce). Stessa
        // sequenza di k dipinti, stessi pixel, resa e replay IDENTICI.
        i32 restoFaro = t20 % 3;
        for (i32 k = 0; k < len; ++k) {
            if (restoFaro != 0) fb_.put(lx + dir * k, ly + (k * 1) / 12 - 0, 0xFFFFE89Au);
            if (++restoFaro == 3) restoFaro = 0;
        }
        drawLampada(lx, ly, std::max(1, (i32)(4.0f * sc)), 0xFFFFD84Au, absGiro > 0.3f);
    }
}

void Renderer::drawFianco(const Road::ProjectedSeg& p) {
    // Spessore dell'impalcato (Andrea 07/11 sera, transizioni pulite): una
    // fascia scura sotto la strada con il filo di luce del tema, cosi' il
    // viadotto in curva si legge come una struttura unica.
    const i32 cy = (i32)p.screenY;
    const i32 terra = std::min((i32)p.acquaY, Framebuffer::HEIGHT) - 1;
    if (cy + 1 > terra) return;
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const i32 th = std::max(1, (i32)(p.scale * 112.0f * 260.0f));
    const i32 y1 = std::min(cy + th, terra);
    const i32 x0 = (i32)(p.screenX - hw), x1 = (i32)(p.screenX + hw);
    fb_.fillRect(x0, cy + 1, x1, y1, 0xFF4A4A58u);
    if (th >= 3 && y1 == cy + th) fb_.hline(x0, x1, y1, tema_.rumbleAlt);
}

void Renderer::drawPila(const Road::ProjectedSeg& p) {
    // Rampe del ponte (Andrea 07/11): l'impalcato poggia su una pila centrale
    // che scende fino al terreno basso (prato, spiaggia, mare). Una sola
    // colonna chiara, senza travi: vista di lato si legge come un viadotto,
    // non come una fila di portali scuri.
    const i32 deck = (i32)p.screenY;
    const i32 base = std::min((i32)p.acquaY, Framebuffer::HEIGHT - 1);
    if (base <= deck + 3) return; // impalcato quasi a terra: niente moncherini
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const i32 w = std::clamp((i32)(pxUnita * 300.0f), 1, 36);
    const i32 cx = (i32)p.screenX;
    if (cx + w < 0 || cx - w >= Framebuffer::WIDTH) return;
    // V48 W2 (Pi 400): `w` e' costante della chiamata; `w/2`, `(w-1)/2`, `w/3`
    // dipendono solo da `w` e venivano ricalcolati piu' volte. Hoistati una
    // volta in `w2`/`w1`/`w3` con la STESSA aritmetica intera: stessi pixel,
    // resa e replay IDENTICI. Nessuna costante di gameplay; drawPlayerCar/pose
    // e REGOLA BLOCCATA/D20 intoccate.
    const i32 w2 = w / 2, w1 = (w - 1) / 2, w3 = w / 3;
    fb_.fillRect(cx - w2, deck, cx + w1, base, 0xFF5E5E6Cu);
    if (w >= 3) fb_.fillRect(cx - w2, deck, cx - w2 + w3, base, 0xFF8E8E9Eu); // lato in luce
}

void Renderer::drawLuciTerra(const Road::ProjectedSeg& p) {
    // Luci di avvicinamento (Andrea 07/11): una fila di lampade basse ai due
    // lati; una luce piu' viva corre verso il ponte (o se ne allontana dopo la
    // discesa, o corre verso il bivio). Come le luci di una pista.
    if (p.screenY < orizzonte_ || p.screenY >= (f32)Framebuffer::HEIGHT) return;
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const i32 n = p.luci / LUCI_OGNI_SEG;
    const i32 corsa = (i32)(tempoS_ * 14.0f);
    const i32 fase = p.versoLuci >= 0 ? (n + corsa) % 6 : ((n - corsa) % 6 + 6) % 6;
    const bool accesa = fase == 0 || (fase == 1 && (corsa & 1));
    const i32 r = std::clamp((i32)(pxUnita * 150.0f), 1, 8);
    const i32 palo = std::clamp((i32)(pxUnita * 420.0f), 2, 26);
    const i32 y = (i32)p.screenY;
    // V48 W2 (Pi 400) output-identico: `hw + pxUnita * 380.0f`, `p.screenX` e
    // `tema_.rumbleAlt` sono invarianti della chiamata e non cambiano nel loop
    // (che non li modifica); `y - palo` e' intero e stabile per entrambi gli usi.
    // Hoistati una volta con gli STESSI operandi e lo STESSO ordine: stessi
    // interi, stessi pixel, resa e replay IDENTICI. Nessuna costante di
    // gameplay; drawPlayerCar/pose e REGOLA BLOCCATA/D20 intoccate.
    const f32 offX = hw + pxUnita * 380.0f;
    const f32 screenX = p.screenX;
    const u32 rumbleAlt = tema_.rumbleAlt;
    const i32 yPalo = y - palo;
    for (i32 lato : {-1, 1}) {
        const i32 x = (i32)(screenX + lato * offX);
        if (x < -8 || x > Framebuffer::WIDTH + 8) continue;
        fb_.fillRect(x, yPalo, x, y, 0xFF505060u);
        drawLampada(x, yPalo, r, rumbleAlt, accesa);
    }
}

void Renderer::drawPortale(const Road::ProjectedSeg& p, u8 tipo, f32 coperto) {
    // Strutture sopra la strada nei punti di passaggio (Andrea 07/11:
    // "transizioni dei diversi tracciati piu' interessanti"). Disegnate a
    // codice, pochi colori + il colore del tema, come le torri del ponte.
    if (p.screenY < orizzonte_ - 40 || p.scale <= 0.0f) return;
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 pxY = p.scale * 112.0f;
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * std::max(p.carr.fattore, 0.5f);
    // Piedi delle colonne nascosti dietro una cresta: si tagliano dove
    // comincia la strada piu' vicina; se e' nascosto anche il portale, niente.
    const i32 terra = std::min((i32)p.screenY, (i32)coperto);
    const bool lampo = ((i32)(tempoS_ * 2.5f) & 1) != 0;
    auto colonna = [&](i32 cx, i32 w, i32 cima, u32 scuro, u32 luce) {
        fb_.fillRect(cx - w / 2, cima, cx + (w - 1) / 2, terra, scuro);
        if (w >= 3) fb_.fillRect(cx - w / 2, cima, cx - w / 2 + w / 3, terra, luce);
    };
    if (tipo == 1) {
        // Porta del ponte: due torri alte, doppia trave, luci rosse in cima
        // che lampeggiano e una fila di lampade del tema sulla trave.
        const i32 w = std::clamp((i32)(pxUnita * 300.0f), 1, 70);
        const i32 cima = terra - (i32)(3600.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.32f), x1 = (i32)(p.screenX + hw * 1.32f);
        colonna(x0, w, cima, 0xFF2E2E3Au, 0xFF6E6E84u);
        colonna(x1, w, cima, 0xFF2E2E3Au, 0xFF6E6E84u);
        const i32 t1 = cima + (i32)(500.0f * pxY), sp = std::max(1, (i32)(220.0f * pxY));
        fb_.fillRect(x0, t1, x1, t1 + sp, 0xFF22222Cu);
        const i32 t2 = cima + (i32)(1100.0f * pxY);
        fb_.fillRect(x0, t2, x1, t2 + std::max(1, sp / 2), 0xFF22222Cu);
        fb_.hline(x0, x1, t1 + sp, tema_.rumbleAlt);
        const i32 r = std::clamp((i32)(pxUnita * 110.0f), 1, 7);
        // V48 W2 (29/11, Pi 400): la fase dei lampi `(i32)(tempoS_*8.0f)` dipende
        // solo da tempoS_ (costante del frame), non da k: prima veniva ricalcolata
        // a ogni lampada della trave del portale (7 per portale, in tutti e 6 i
        // livelli). Hoistata una volta fuori dal ciclo con gli STESSI operandi e lo
        // STESSO ordine in `(k + faseLampi) % 4`: stessa condizione, stesse lampade
        // accese, resa e replay IDENTICI. drawPlayerCar/pose/D20 intoccate.
        const i32 faseLampi = (i32)(tempoS_ * 8.0f);
        for (i32 k = 1; k < 8; ++k) {
            const i32 lx = x0 + (x1 - x0) * k / 8;
            drawLampada(lx, t1 + sp / 2, r, tema_.rumbleAlt, ((k + faseLampi) % 4) == 0);
        }
        drawLampada(x0, cima - r, r + 1, 0xFFFF3030u, lampo);
        drawLampada(x1, cima - r, r + 1, 0xFFFF3030u, lampo);
    } else if (tipo == 2) {
        // Portale dell'autostrada: pali grigi, trave a traliccio e un pannello
        // per corsia con la freccia bianca in giu' (niente testi).
        const i32 w = std::clamp((i32)(pxUnita * 120.0f), 1, 30);
        const i32 cima = terra - (i32)(2300.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.12f), x1 = (i32)(p.screenX + hw * 1.12f);
        colonna(x0, w, cima, 0xFF5A5A66u, 0xFF9A9AA8u);
        colonna(x1, w, cima, 0xFF5A5A66u, 0xFF9A9AA8u);
        const i32 sp = std::max(1, (i32)(140.0f * pxY));
        fb_.fillRect(x0, cima, x1, cima + sp, 0xFF5A5A66u);
        if (sp >= 4) // traliccio: diagonali a passo fisso
            for (i32 x = x0; x < x1; x += sp) fb_.fillRect(x, cima + 1, x + std::max(1, sp / 4), cima + sp - 1, 0xFF34343Cu);
        const i32 corsie = p.carr.fattore > 1.5f ? 4 : 2;
        const f32 corsia = 2.0f * hw / (f32)corsie;
        const i32 ph = std::max(2, (i32)(520.0f * pxY));
        const i32 pw = std::max(2, (i32)(corsia * 0.7f));
        for (i32 c = 0; c < corsie; ++c) {
            const i32 cx = (i32)(p.screenX - hw + corsia * ((f32)c + 0.5f));
            const i32 y0 = cima + sp;
            fb_.fillRect(cx - pw / 2, y0, cx + pw / 2, y0 + ph, 0xFFF0F0F0u);
            fb_.fillRect(cx - pw / 2 + 1, y0 + 1, cx + pw / 2 - 1, y0 + ph - 1, 0xFF0E5A34u);
            if (ph >= 6) { // freccia in giu'
                const i32 aw = std::max(1, pw / 5);
                fb_.fillRect(cx - aw / 2, y0 + ph / 5, cx + aw / 2, y0 + ph * 3 / 5, 0xFFF0F0F0u);
                for (i32 r = 0; r <= ph / 4; ++r)
                    fb_.hline(cx - ph / 4 + r, cx + ph / 4 - r, y0 + ph * 3 / 5 + r, 0xFFF0F0F0u);
            }
        }
    } else if (tipo == 3) {
        // Arco della citta': piloni del colore del tema, trave con file di
        // lampadine che si rincorrono (insegna da luna park, senza scritte).
        const i32 w = std::clamp((i32)(pxUnita * 200.0f), 1, 48);
        const i32 cima = terra - (i32)(2700.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.18f), x1 = (i32)(p.screenX + hw * 1.18f);
        const u32 scuro = lerpColore(tema_.rumbleAlt, 0xFF000000u, 0.6f);
        colonna(x0, w, cima, scuro, tema_.rumbleAlt);
        colonna(x1, w, cima, scuro, tema_.rumbleAlt);
        const i32 sp = std::max(2, (i32)(420.0f * pxY));
        fb_.fillRect(x0 - w / 2, cima, x1 + w / 2, cima + sp, 0xFF1A1A22u);
        fb_.hline(x0 - w / 2, x1 + w / 2, cima, tema_.rumbleAlt);
        fb_.hline(x0 - w / 2, x1 + w / 2, cima + sp, tema_.rumbleAlt);
        const i32 r = std::clamp((i32)(pxUnita * 70.0f), 1, 4);
        const i32 passo = std::max(r * 3, 3);
        const i32 corsa = (i32)(tempoS_ * 10.0f);
        for (i32 x = x0, k = 0; x <= x1; x += passo, ++k)
            drawLampada(x, cima + sp / 2, r, (k & 1) ? 0xFFFFD040u : tema_.rumbleAlt, ((k + corsa) % 3) == 0);
    } else if (tipo == 4) {
        // PERC1 D4: portale della galleria (entrata/uscita). Piloni scuri ai lati,
        // architrave sopra la carreggiata e luci del tema.
        const i32 w = std::clamp((i32)(pxUnita * 220.0f), 1, 56);
        const i32 cima = terra - (i32)(2400.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.08f), x1 = (i32)(p.screenX + hw * 1.08f);
        const u32 scuro = lerpColore(tema_.rumbleAlt, 0xFF000000u, 0.7f);
        const u32 luce = lerpColore(tema_.rumbleAlt, 0xFFFFFFFFu, 0.15f);
        colonna(x0, w, cima, scuro, luce);
        colonna(x1, w, cima, scuro, luce);
        const i32 sp = std::max(2, (i32)(360.0f * pxY));
        fb_.fillRect(x0, cima, x1, cima + sp, scuro);
        fb_.hline(x0, x1, cima, luce);
        fb_.hline(x0, x1, cima + sp, luce);
        const i32 r = std::clamp((i32)(pxUnita * 90.0f), 1, 5);
        drawLampada((x0 + x1) / 2, cima + sp / 2, r, tema_.rumbleAlt, true);
    } else if (tipo == 5) {
        // Cartello del bivio (Andrea 11/11: segnalare il bivio in anticipo,
        // senza nomi dei tragitti, che restano interni). Portale stradale con
        // due pannelli: freccia obliqua a sinistra e a destra, come un
        // cartello di biforcazione in corsa. Lampeggianti ambra in cima.
        const i32 w = std::clamp((i32)(pxUnita * 120.0f), 1, 30);
        const i32 cima = terra - (i32)(2500.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.14f), x1 = (i32)(p.screenX + hw * 1.14f);
        colonna(x0, w, cima, 0xFF4A4A56u, 0xFF8A8A98u);
        colonna(x1, w, cima, 0xFF4A4A56u, 0xFF8A8A98u);
        const i32 sp = std::max(1, (i32)(120.0f * pxY));
        fb_.fillRect(x0, cima, x1, cima + sp, 0xFF4A4A56u);
        const i32 ph = std::max(3, (i32)(760.0f * pxY));
        const i32 gap = std::max(1, (i32)(hw * 0.06f));
        const i32 cx = (i32)p.screenX;
        const i32 y0 = cima + sp + 1, y1 = y0 + ph;
        const i32 lx0 = (i32)(p.screenX - hw * 0.70f), rx1 = (i32)(p.screenX + hw * 0.70f);
        drawPannelloFreccia(lx0, y0, cx - gap, y1, -1, meteColSx_);
        drawPannelloFreccia(cx + gap, y0, rx1, y1, 1, meteColDx_);
        const i32 r = std::clamp((i32)(pxUnita * 90.0f), 1, 5);
        drawLampada(x0, cima - r, r, 0xFFFFB020u, lampo);
        drawLampada(x1, cima - r, r, 0xFFFFB020u, !lampo);
    } else if (tipo == 7) {
        // CHECKPOINT (Andrea 11/11, "Race Checkpoints"): portale sul ramo
        // scelto alla fine della tappa. Colonne a scacchi, trave con la
        // scritta e luci che corrono, bordo del colore della tappa nuova.
        const u32 colNuovo = temaOltreAttivo_ ? temaOltre_.rumbleAlt : tema_.rumbleAlt;
        const i32 w = std::clamp((i32)(pxUnita * 200.0f), 2, 48);
        const i32 cima = terra - (i32)(2900.0f * pxY);
        const i32 x0 = (i32)(p.screenX - hw * 1.16f), x1 = (i32)(p.screenX + hw * 1.16f);
        const i32 cell = std::max(1, w / 2);
        for (i32 lato = 0; lato < 2; ++lato) {
            const i32 cx = lato ? x1 : x0;
            for (i32 yy = cima, k = 0; yy <= terra; yy += cell, ++k) {
                const i32 ye = std::min(terra, yy + cell - 1);
                fb_.fillRect(cx - w / 2, yy, cx - w / 2 + cell - 1, ye, (k & 1) ? 0xFF141414u : 0xFFF4F4F4u);
                fb_.fillRect(cx - w / 2 + cell, yy, cx + (w - 1) / 2, ye, (k & 1) ? 0xFFF4F4F4u : 0xFF141414u);
            }
        }
        // Volume (Andrea 11/11: "sembra posticcio"): si vede il fianco
        // interno delle colonne, piu' scuro, e il fondo della trave.
        const i32 fianco = std::max(1, w / 3);
        fb_.fillRect(x0 + (w - 1) / 2 + 1, cima, x0 + (w - 1) / 2 + fianco, terra, 0xFF3A3A44u);
        fb_.fillRect(x1 - w / 2 - fianco, cima, x1 - w / 2 - 1, terra, 0xFF3A3A44u);
        const i32 ph = std::max(3, (i32)(620.0f * pxY));
        const i32 y0 = cima, y1 = cima + ph;
        const i32 fondoTrave = std::max(1, ph / 4);
        fb_.fillRect(x0 + (w - 1) / 2, y1 + 1, x1 - w / 2, y1 + fondoTrave, 0xFF24242Cu);
        fb_.hline(x0 + (w - 1) / 2, x1 - w / 2, y1 + fondoTrave, 0xFF15151Au);
        drawPannelloTesto(x0 - w / 2, y0, x1 + (w - 1) / 2, y1, "CHECKPOINT", 0xFF101018u, colNuovo, 0xFFFFD640u);
        fb_.hline(x0 - w / 2, x1 + (w - 1) / 2, y0, lerpColore(colNuovo, 0xFFFFFFFFu, 0.5f)); // spigolo in luce
        const i32 r = std::clamp((i32)(pxUnita * 70.0f), 1, 4);
        const i32 passo = std::max(r * 3, 3);
        const i32 corsa = (i32)(tempoS_ * 12.0f);
        for (i32 x = x0, k = 0; x <= x1; x += passo, ++k)
            drawLampada(x, y1 + fondoTrave + r + 1, r, (k & 1) ? 0xFFFFD640u : colNuovo, ((k + corsa) % 3) == 0);
    }
}

void Renderer::drawPannelloTesto(i32 x0, i32 y0, i32 x1, i32 y1, const char* testo, u32 fondo, u32 bordo, u32 colTesto) {
    if (x1 < x0 || y1 < y0) return;
    fb_.fillRect(x0, y0, x1, y1, bordo);
    if (x1 - x0 < 2 || y1 - y0 < 2) return;
    fb_.fillRect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, fondo);
    if (!testo || !*testo) return;
    const i32 lw = x1 - x0 - 3, lh = y1 - y0 - 3;
    for (i32 sc = 2; sc >= 1; --sc) { // al massimo 2x: da vicino non copre l'HUD
        const i32 tw = larghezzaTesto(testo, sc), th = FONT_HUD_H * sc;
        if (tw <= lw && th <= lh + sc) {
            drawTesto((x0 + x1 - tw) / 2 + 1, (y0 + y1 - th) / 2 + 1, testo, colTesto, sc, false);
            return;
        }
    }
    const i32 n = (i32)std::char_traits<char>::length(testo);
    if (n * FONT_MINI_W <= lw && FONT_MINI_H <= lh + 1) {
        drawTesto((x0 + x1 - n * FONT_MINI_W) / 2 + 1, (y0 + y1 - FONT_MINI_H) / 2 + 1, testo, colTesto, 0, false);
        return;
    }
    // Lontano: una riga chiara al posto della scritta.
    const i32 ym = (y0 + y1) / 2;
    const i32 m = std::max(1, (x1 - x0) / 5);
    fb_.hline(x0 + m, x1 - m, ym, lerpColore(fondo, colTesto, 0.6f));
}

void Renderer::drawPannelloFreccia(i32 x0, i32 y0, i32 x1, i32 y1, i32 verso, u32 bordo) {
    // Pannello verde da cartello stradale con freccia bianca obliqua verso
    // l'alto, a sinistra (verso -1) o a destra (+1). Bordo del colore del ramo.
    if (x1 < x0 || y1 < y0) return;
    fb_.fillRect(x0, y0, x1, y1, 0xFFF4F4F4u);
    if (x1 - x0 < 2 || y1 - y0 < 2) return;
    fb_.fillRect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, bordo);
    if (x1 - x0 >= 6 && y1 - y0 >= 6) fb_.fillRect(x0 + 2, y0 + 2, x1 - 2, y1 - 2, 0xFF0E5A34u);
    const i32 lato = std::min(x1 - x0, y1 - y0);
    if (lato < 5) return;
    const i32 cx = (x0 + x1) / 2, cy = (y0 + y1) / 2;
    const i32 m = lato * 3 / 10;                 // mezza diagonale della freccia
    const i32 sp = std::max(1, lato / 9);        // spessore
    const i32 punta = std::max(2, lato * 3 / 10); // lati della punta a L
    const i32 px = cx + verso * m, py = cy - m;  // punta in alto, verso l'esterno
    const i32 bx = cx - verso * m, by = cy + m;  // coda in basso, verso il centro
    const u32 bianco = 0xFFF4F4F4u;
    const i32 passi = std::max(1, std::abs(px - bx));
    // V48 W2 (Pi 400): sp/2, (sp-1)/2, px-bx, py-by e px-verso*punta sono
    // invarianti; prima ricalcolati per k e per i fillRect della punta. Hoistati
    // con gli STESSI operandi e lo STESSO ordine: stessi interi, stessi pixel,
    // resa e replay IDENTICI. drawPlayerCar/pose/D20 intoccate.
    const i32 sp2 = sp / 2, sp1 = (sp - 1) / 2;
    const i32 dxPx = px - bx, dyPy = py - by;
    const i32 puntaX = px - verso * punta;
    for (i32 k = 0; k <= passi; ++k) {
        const i32 x = bx + dxPx * k / passi, y = by + dyPy * k / passi;
        fb_.fillRect(x - sp2, y - sp2, x + sp1, y + sp1, bianco);
    }
    // Punta a L: un braccio orizzontale verso il centro e uno verticale in basso.
    fb_.fillRect(std::min(px, puntaX), py - sp2, std::max(px, puntaX), py + sp1, bianco);
    fb_.fillRect(px - sp2, py, px + sp1, py + punta, bianco);
}

void Renderer::drawCuspideBivio(const Road::ProjectedSeg& p, f32 coperto) {
    // Cuspide dello spartitraffico (Andrea 11/11: bivio visivamente piu'
    // interessante). Cuscino basso a strisce gialle e nere e sopra un
    // pannello con due frecce che si separano, lampeggianti ambra in cima.
    if (p.screenY < orizzonte_ - 40 || p.scale <= 0.0f || !p.carr.doppia) return;
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 pxY = p.scale * 112.0f;
    const i32 terra = std::min((i32)p.screenY, (i32)coperto);
    const i32 cx = (i32)(p.screenX + 0.5f * (p.carr.centro[0] + p.carr.centro[1]) * pxUnita);
    if (cx < -60 || cx > Framebuffer::WIDTH + 60) return;
    // Testata dell'isola: blocco di cemento con cuscino a strisce davanti.
    const i32 cw = std::max(2, (i32)(pxUnita * 300.0f));
    const i32 ch = std::max(2, (i32)(360.0f * pxY));
    const i32 bh = std::max(1, (i32)(140.0f * pxY)); // cordolo rialzato
    fb_.fillRect(cx - cw - 1, terra - bh, cx + cw + 1, terra, 0xFF6E6E78u);
    fb_.hline(cx - cw - 1, cx + cw + 1, terra - bh, 0xFFC8C8D0u);
    // Faccia superiore del cuscino vista dall'alto (profondita').
    const i32 sopra = std::max(1, ch / 3);
    fb_.fillRect(cx - cw + sopra / 2, terra - bh - ch - sopra, cx + cw - sopra / 2, terra - bh - ch - 1, 0xFFB89A30u);
    const i32 passo = std::max(2, cw / 3);
    // V9 ∞ (25/11, lv_05_spray giro 38b): `(terra - yy)` era costante dentro
    // il ciclo delle colonne, ma veniva ricalcolato a ogni pixel del cuscino;
    // in piu' fb_.put rifaceva quattro controlli di bounds per pixel anche se
    // l'intervallo e' noto. Hoistato `terra - yy` per riga e clampato una volta
    // l'intervallo x/y: stessi indici d, stessi pixel scritti, resa e replay
    // IDENTICI (scrittura diretta nella riga, come per hline/incrocio).
    const i32 yLo = std::max(0, terra - bh - ch);
    const i32 yHi = std::min(Framebuffer::HEIGHT - 1, terra - bh - 1);
    const i32 xLo = std::max(0, cx - cw);
    const i32 xHi = std::min(Framebuffer::WIDTH - 1, cx + cw);
    for (i32 yy = yLo; yy <= yHi; ++yy) {
        const i32 dyCuscino = terra - yy;
        u32* rigaCuscino = fb_.data() + (size_t)yy * Framebuffer::WIDTH;
        // V48 W2 (Pi 400): `x - cx + cw` (e `dyCuscino`) sono invarianti per
        // riga; la d `dyCuscino + (x - cx + cw)` per pixel ora si porta avanti
        // per somma +1 a ogni colonna invece di rifare due add per pixel.
        // Stessa sequenza di interi, stesso `d`, stesso `d / passo`, stessi
        // pixel, resa e replay IDENTICI. Nessuna costante di gameplay; cuspide
        // bivio, auto del giocatore/REGOLA BLOCCATA/D20 intoccate.
        for (i32 x = xLo, d = dyCuscino - cx + cw + xLo; x <= xHi; ++x, ++d) {
            rigaCuscino[x] = ((d / passo) & 1) ? 0xFF141414u : 0xFFFFC820u;
        }
    }
    // Due pali sopra il cuscino e pannello verde con le due frecce.
    const i32 palo = std::max(1, (i32)(pxUnita * 50.0f));
    const i32 cimaPalo = terra - (i32)(1500.0f * pxY);
    const i32 pw = std::max(3, (i32)(pxUnita * 560.0f));
    const i32 ph = std::max(3, (i32)(520.0f * pxY));
    for (i32 l : {-1, 1}) {
        const i32 xp = cx + l * pw / 2;
        fb_.fillRect(xp - palo / 2, cimaPalo, xp + palo / 2, terra - bh - ch, 0xFF7A7A88u);
    }
    const i32 py1 = cimaPalo, py0 = py1 - ph;
    drawPannelloFreccia(cx - pw, py0, cx, py1, -1, meteColSx_);
    drawPannelloFreccia(cx, py0, cx + pw, py1, 1, meteColDx_);
    const bool lampo = ((i32)(tempoS_ * 3.0f) & 1) != 0;
    const i32 r = std::clamp((i32)(pxUnita * 80.0f), 1, 5);
    drawLampada(cx - pw, py0 - r, r, 0xFFFFB020u, lampo);
    drawLampada(cx + pw, py0 - r, r, 0xFFFFB020u, !lampo);
}

const Renderer::MascheraGraffito& Renderer::mascheraGraffito(const char* testo) {
    for (const auto& m : graffiti_) if (m.testo == testo) return m;
    // Lettering nostro (Andrea 08/11 sera): forme estreme, larghezze diverse.
    // O larga, P stretta, E larga, N storta (gamba sinistra corta), R con
    // l'occhiello a triangolo. Tratto di 1 cella, poi gonfiato a bolla: per
    // ogni punto la distanza dal quadratino pieno piu' vicino (unita' cella).
    // < 0.45 riempimento, < 0.78 contorno di colore, < 1.05 bordo nero;
    // estrusione = bordo spostato in basso a destra. Le lettere si toccano.
    // Ai lati una scacchiera piccola e condensata. Altri caratteri: font HUD.
    struct Glifo { char c; const char* righe[8]; };
    static const Glifo kGlifi[] = {
        {'O', {" ####### ", "#       #", "#       #", "#       #", "#       #", "#       #", "#       #", " ####### "}},
        {'P', {"### ", "#  #", "#  #", "### ", "#   ", "#   ", "#   ", "#   "}},
        {'E', {"#######", "#      ", "#      ", "###### ", "#      ", "#      ", "#      ", "#######"}},
        {'N', {"#     #", "##    #", "# #   #", "#  #  #", "#   # #", "#    ##", "#     #", "      #"}},
        {'R', {"######", "#   # ", "#  #  ", "# #   ", "##    ", "# #   ", "#  #  ", "#   ##"}},
        {'U', {"#    #", "#    #", "#    #", "#    #", "#    #", "#    #", "#    #", " #### "}},
    };
    constexpr i32 R = 6, PAD = 2, H = 8, SCACCHI = 4; // scacchiera: 4 celle per lato
    std::vector<std::vector<bool>> col; // colonne di celle del testo
    col.reserve(std::char_traits<char>::length(testo) * (FONT_HUD_W + 1));
    for (const char* t = testo; *t; ++t) {
        if (!col.empty()) col.emplace_back(H, false); // una cella fra le lettere
        if (*t == ' ') { col.emplace_back(H, false); col.emplace_back(H, false); continue; }
        const Glifo* g = nullptr;
        for (const Glifo& q : kGlifi) if (q.c == *t) g = &q;
        if (g) {
            const i32 w = (i32)std::char_traits<char>::length(g->righe[0]);
            for (i32 c = 0; c < w; ++c) {
                std::vector<bool> v(H, false);
                for (i32 r = 0; r < H; ++r) v[(size_t)r] = g->righe[r][c] == '#';
                col.push_back(std::move(v));
            }
        } else {
            const i32 codice = (u8)*t;
            for (i32 c = 1; c < FONT_HUD_W; ++c) { // colonna 0 del font e' vuota
                std::vector<bool> v(H, false);
                if (codice >= 32 && codice <= 126)
                    for (i32 r = 0; r < H; ++r) v[(size_t)r] = ((FONT_HUD[codice - 32][r] >> (5 - c)) & 1) != 0;
                col.push_back(std::move(v));
            }
        }
    }
    const i32 nc = (i32)col.size();
    const i32 x0 = PAD + SCACCHI + 1; // prima colonna del testo
    const i32 cw = nc + 2 * (PAD + SCACCHI + 1), ch = H + 2 * PAD;
    MascheraGraffito m;
    m.testo = testo;
    m.w = cw * R;
    m.h = ch * R;
    m.px.assign((size_t)(m.w * m.h), 0);
    m.ombra.assign((size_t)(m.w * m.h), 0);
    auto pieno = [&](i32 c, i32 r) {
        c -= x0; r -= PAD;
        if (c < 0 || r < 0 || r >= H || c >= nc) return false;
        return (bool)col[(size_t)c][(size_t)r];
    };
    auto dist = [&](f32 x, f32 y) {
        f32 best = 9.0f;
        const i32 c0 = (i32)x, r0 = (i32)y;
        for (i32 r = r0 - 2; r <= r0 + 2; ++r)
            for (i32 c = c0 - 2; c <= c0 + 2; ++c) {
                if (!pieno(c, r)) continue;
                const f32 dx = std::max({(f32)c - x, 0.0f, x - (f32)(c + 1)});
                const f32 dy = std::max({(f32)r - y, 0.0f, y - (f32)(r + 1)});
                best = std::min(best, std::sqrt(dx * dx + dy * dy));
            }
        return best;
    };
    for (i32 y = 0; y < m.h; ++y)
        for (i32 x = 0; x < m.w; ++x) {
            const f32 fx = ((f32)x + 0.5f) / R, fy = ((f32)y + 0.5f) / R;
            const f32 d = dist(fx, fy);
            u8 v = 0;
            // V48 W2 (05/12, Pi 400) output-identico: dist(fx-0.6f, fy-0.6f) e'
            // una funzione pura degli STESSI argomenti (`col` non cambia nel
            // ciclo). Prima veniva chiamata DUE volte per lo stesso pixel: nel
            // ramo che assegna v=5 e, di nuovo, nel calcolo dell'ombra per
            // v==5 (ogni chiamata fa 25 distanze + sqrt). Calcolata una sola
            // volta in dBasso e riusata: stesso float, stessa decisione v=5,
            // stesso clamp `(dBasso-0.3f)/0.75f`, stessi byte di ombra, resa e
            // replay IDENTICI. Nessuna costante di gameplay; drawPlayerCar/pose
            // e REGOLA BLOCCATA/D20 intoccate.
            f32 dBasso = 0.0f;
            if (d < 0.45f) {
                v = 3;
                if (dist(fx + 0.3f, fy + 0.3f) > 0.45f && d > 0.05f) v = 4; // lucido in alto a sinistra
            } else if (d < 0.78f) v = 2;
            else if (d < 1.05f) v = 1;
            else if ((dBasso = dist(fx - 0.6f, fy - 0.6f)) < 1.05f) v = 5;
            m.px[(size_t)(y * m.w + x)] = v;
            // Sfumatura: piu' scuro in basso e verso il bordo della bolla
            // (volume), contorno piu' scuro in basso, estrusione che svanisce.
            const f32 vy = (f32)y / (f32)m.h;
            f32 sh = 0.0f;
            if (v == 3) sh = std::clamp(0.8f * vy + 0.7f * (d / 0.45f) - 0.2f, 0.0f, 1.0f);
            else if (v == 2) sh = std::clamp(vy * 1.1f - 0.2f, 0.0f, 1.0f);
            else if (v == 5) sh = std::clamp((dBasso - 0.3f) / 0.75f, 0.0f, 1.0f);
            m.ombra[(size_t)(y * m.w + x)] = (u8)(sh * 16.0f);
        }
    // Scacchiera ai lati (Andrea: piu' grossa e semplice): quadri da due
    // celle, 2 colonne x 3 righe, bianco e nero.
    for (i32 lato = 0; lato < 2; ++lato) {
        const i32 cx0 = (lato == 0 ? PAD : x0 + nc + 1) * R;
        const i32 cy0 = (PAD + 1) * R, cy1 = (PAD + H - 1) * R;
        for (i32 y = cy0; y < cy1; ++y)
            for (i32 x = cx0; x < cx0 + SCACCHI * R; ++x) {
                const size_t i = (size_t)(y * m.w + x);
                if (m.px[i] == 3 || m.px[i] == 4) continue;
                m.px[i] = (((x - cx0) / (2 * R) + (y - cy0) / (2 * R)) & 1) ? 6 : 1;
                m.ombra[i] = 0;
            }
    }
    graffiti_.push_back(std::move(m));
    return graffiti_.back();
}

u32 Renderer::coloreGraffito(const MascheraGraffito& m, i32 mx, i32 my, i32 px, i32 py,
                             u32 riempi, u32 contorno, u32 contornoScuro, u32 luce, u32 scuro) const {
    if (mx < 0 || my < 0 || mx >= m.w || my >= m.h) return 0u;
    const size_t i = (size_t)(my * m.w + mx);
    const i32 o = m.ombra[i];
    const i32 b = BAYER4[py & 3][px & 3];
    switch (m.px[i]) {
    case 1: return 0xFF0C0814u;
    case 2: return b < o / 2 ? contornoScuro : contorno;
    case 3: {
        // Tre toni: luce, pieno, ombra; fra uno e l'altro la trama Bayer.
        // V9 ∞ giro 38: luce/scuro passati dal chiamante (invarianti per trapezio).
        const i32 t = o * 2;               // 0..32
        if (t < 16) return b < t ? riempi : luce;
        return b < t - 16 ? scuro : riempi;
    }
    case 4: return 0xFFFFFFFFu;
    case 5: return b < o ? 0u : 0xFF2A1438u; // l'estrusione svanisce a trama
    case 6: return 0xFFF2F2F6u;            // quadretto bianco della scacchiera
    default: return 0u;
    }
}

void Renderer::preparaTexGalleria() const {
    // Colore base di ogni texel: trama del grafico (parete_galleria) o, senza
    // PNG, cemento a corsi con trama Bayer. Poi tinta del tema e 7 livelli di buio.
    const Sprite* t = oggettoSprite(galleriaParete_);
    const bool png = t && t->width > 0 && t->height > 0;
    texGalleriaW_ = png ? t->width : 32;
    texGalleriaH_ = png ? t->height : 32;
    texGalleriaTema_ = tema_.rumbleAlt;
    texGalleriaLut_.resize((size_t)texGalleriaW_ * (size_t)texGalleriaH_ * TEX_GALLERIA_LIVELLI);
    for (i32 ty = 0; ty < texGalleriaH_; ++ty)
        for (i32 tx = 0; tx < texGalleriaW_; ++tx) {
            u32 c;
            if (png) {
                const u8 idx = t->pixels[(size_t)(ty * t->width + tx)];
                c = !t->palette.empty() ? t->palette[idx % t->palette.size()] : pal_[t->paletteBase + idx];
                if ((c >> 24) == 0) c = 0xFF3A3A44u;
            } else {
                c = (ty < 2 || tx == 0) ? 0xFF26262Eu : (BAYER4[ty & 3][tx & 3] < 6 ? 0xFF4C4C58u : 0xFF5E5E6Au);
            }
            // Un filo del colore della tappa nel cemento: il tema resta riconoscibile.
            c = lerpColore(c, tema_.rumbleAlt, 0.10f);
            u32* dst = &texGalleriaLut_[((size_t)ty * (size_t)texGalleriaW_ + (size_t)tx) * TEX_GALLERIA_LIVELLI];
            for (i32 k = 0; k < TEX_GALLERIA_LIVELLI; ++k)
                dst[k] = lerpColore(c, 0xFF000000u, (f32)k / 6.0f);
        }
    texGalleriaOk_ = true;
}

u32 Renderer::texGalleria(i32 u, i32 v, f32 buio) const {
    if (!texGalleriaOk_ || texGalleriaTema_ != tema_.rumbleAlt) preparaTexGalleria();
    // V9 ∞ (23/11, lv_05_spray giro 33): il wrap `((u % W) + W) % W` faceva
    // DUE divisioni intere per coordinata, quattro per texel, e qui parete e
    // soffitto della galleria campionano decine di migliaia di texel al frame.
    // Per ogni intero vale esattamente `r = u % W; r < 0 ? r + W : r`: per
    // r in [0,W) la somma W non cambia il resto, per r < 0 la somma cade in
    // (0,W) e il secondo resto la restituisce identica. Con il ramo rapido
    // quando l'indice e' gia' nel range si scende a una divisione per
    // coordinata (spesso zero): stessi tx/ty, stesso indice in LUT, resa e
    // replay IDENTICI, frameHash invariato.
    const i32 wTex = texGalleriaW_, hTex = texGalleriaH_;
    i32 tx = (u >= 0 && u < wTex) ? u : u % wTex;
    if (tx < 0) tx += wTex;
    i32 ty = (v >= 0 && v < hTex) ? v : v % hTex;
    if (ty < 0) ty += hTex;
    // Buio a trama: due livelli vicini mescolati con la Bayer (niente sfumature piene).
    const f32 q = std::clamp(buio, 0.0f, 0.95f) * 6.0f;
    const i32 base = (i32)q;
    const bool su = (f32)BAYER4[v & 3][u & 3] / 16.0f < q - (f32)base;
    return texGalleriaLut_[((size_t)ty * (size_t)texGalleriaW_ + (size_t)tx) * TEX_GALLERIA_LIVELLI + (size_t)(base + (su ? 1 : 0))];
}

u32 Renderer::lerpLuceGalleria(u32 c, u32 cielo) const {
    // V48 W2 (28/11): la luce esterna della galleria e' `lerpColore(c, cielo, 0.30f)`
    // con cielo costante per la tappa. Ogni canale di `c` e' in [0,255]: una tabella
    // per canale, costruita chiamando lerpColore con lo stesso operando e lo stesso
    // t, restituisce esattamente lo stesso u32 (stessi float, stesso ordine).
    // Risparmia 3 moltiplicazioni float + 3 cast + overhead di lambda per pixel
    // su pareti/soffitto (decine di migliaia di pixel al frame nelle gallerie).
    if (!lutLuceGalleriaOk_ || lutLuceGalleriaColore_ != cielo) {
        lutLuceGalleriaColore_ = cielo;
        for (i32 i = 0; i < 256; ++i) {
            lutLuceGalleria_[0][i] = (lerpColore((u32)i << 16, cielo, 0.30f) >> 16) & 0xFFu;
            lutLuceGalleria_[1][i] = (lerpColore((u32)i << 8, cielo, 0.30f) >> 8) & 0xFFu;
            lutLuceGalleria_[2][i] = (u32)lerpColore((u32)i, cielo, 0.30f) & 0xFFu;
        }
        lutLuceGalleriaOk_ = true;
    }
    return 0xFF000000u |
           (lutLuceGalleria_[0][(c >> 16) & 0xFFu] << 16) |
           (lutLuceGalleria_[1][(c >> 8) & 0xFFu] << 8) |
           (lutLuceGalleria_[2][c & 0xFFu]);
}

u32 Renderer::lerpAloneGalleria(u32 c, u32 neon) const {
    // V48 W2 (28/11): l'alone del neon e' `lerpColore(c, neon, 0.35f)` con
    // neon costante per trapezio (neonSx/neonDx, 2 soli valori per tema).
    // Ogni canale di `c` e' in [0,255]: la tabella per canale, costruita
    // chiamando lerpColore con lo stesso operando e lo stesso t, restituisce
    // esattamente lo stesso u32 (stessi float, stesso ordine). Risparmia
    // 3 mul float + 3 cast + overhead di lambda per pixel dell'alone.
    // Gallerie lente (04/12): due tabelle, una per muro (neonSx/neonDx).
    // Prima ce n'era una sola e il passaggio da un muro all'altro la
    // ricostruiva ogni volta. Se nessuna corrisponde (cambio di tema) si
    // riscrive a turno; i valori restano quelli di lerpColore.
    i32 k = -1;
    if (lutAloneGalleriaOk_[0] && lutAloneGalleriaColore_[0] == neon) k = 0;
    else if (lutAloneGalleriaOk_[1] && lutAloneGalleriaColore_[1] == neon) k = 1;
    else {
        k = lutAloneGalleriaProssima_;
        lutAloneGalleriaProssima_ = (u8)(1 - k);
        lutAloneGalleriaColore_[k] = neon;
        for (i32 i = 0; i < 256; ++i) {
            lutAloneGalleria_[k][0][i] = (lerpColore((u32)i << 16, neon, 0.35f) >> 16) & 0xFFu;
            lutAloneGalleria_[k][1][i] = (lerpColore((u32)i << 8, neon, 0.35f) >> 8) & 0xFFu;
            lutAloneGalleria_[k][2][i] = (u32)lerpColore((u32)i, neon, 0.35f) & 0xFFu;
        }
        lutAloneGalleriaOk_[k] = true;
    }
    const u32 (*lut)[256] = lutAloneGalleria_[k];
    return 0xFF000000u |
           (lut[0][(c >> 16) & 0xFFu] << 16) |
           (lut[1][(c >> 8) & 0xFFu] << 8) |
           (lut[2][c & 0xFFu]);
}

void Renderer::drawLuceGalleria(i32 cx, i32 cy, i32 w, bool accesa) {
    const Sprite* s = oggettoSprite(galleriaLuce_);
    if (!s || s->width <= 0) {
        const i32 r = std::max(1, w / 6);
        drawLampada(cx, cy + r, r, accesa ? 0xFFFFF0C0u : 0xFF505058u, accesa);
        return;
    }
    const i32 h = std::max(1, w * s->height / s->width);
    const i32 x0 = cx - w / 2;
    const i32 y0 = cy;
    const i32 x1 = x0 + w - 1;
    const i32 y1 = y0 + h - 1;
    if (x1 < 0 || x0 >= Framebuffer::WIDTH || y1 < 0 || y0 >= Framebuffer::HEIGHT) return;
    const i32 xA = std::max(0, x0);
    const i32 xB = std::min(Framebuffer::WIDTH - 1, x1);
    const i32 yA = std::max(0, y0);
    const i32 yB = std::min(Framebuffer::HEIGHT - 1, y1);
    // V9 lv_02_atomico giro39: clamp al framebuffer e scrittura diretta in riga
    // (come drawPlayerCar), niente fb_.put/bounds per pixel. Stessi pixel.
    const bool usaPalettaSprite = !s->palette.empty();
    const u32* palS = usaPalettaSprite ? s->palette.data() : nullptr;
    const size_t palSN = s->palette.size();
    const i32 palBaseLuce = s->paletteBase;
    // V48 W2 (29/11, Pi 400): il modulo `idx % palSN` della palette propria e'
    // invariante per tutta la lampada (palS/palSN costanti della chiamata), ma
    // veniva rifatto a ogni pixel di ogni lampada (decine di lampade per trapezio
    // in lv_02/lv_05). Lo sposto in una LUT da 256 voci, ricalcolata solo quando
    // cambia la palette (stesso puntatore, stesso numero di colori): ogni voce
    // contiene ESATTAMENTE `palS[i % palSN]`, quindi la lettura `luceLut[idx]`
    // da' lo stesso colore di prima per ogni texel. Stessi pixel, resa e replay
    // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    if (usaPalettaSprite) {
        if (lucePalLutPal_ != palS || lucePalLutNPal_ != (i32)palSN) {
            lucePalLutPal_ = palS;
            lucePalLutNPal_ = (i32)palSN;
            for (i32 i = 0; i < 256; ++i) lucePalLut_[i] = palS[(size_t)i % palSN];
        }
    }
    // V48 W2 (28/11, Turno 1): l'indice di texel `x * s->width / w` era una
    // moltiplicazione e una divisione intere per ogni pixel di ogni lampada
    // (decine di lampade per trapezio in galleria). s->width e w sono costanti
    // della chiamata e x = px - x0 cresce di 1 a ogni passo: il numeratore
    // cresce esattamente di s->width.
    // V48 W2 (28/11, Turno 2): invece di rifare la divisione intera `num / w` a
    // ogni pixel, mantengo quoziente e resto di quella STESSA divisione sullo
    // STESSO numeratore (num = numQ*w + numR, numR in [0,w)). A ogni passo il
    // numeratore cresce di s->width: `numR += s->width; while (numR >= w)
    // { numR -= w; ++numQ; }` dà esattamente il quoziente e il resto del nuovo
    // numeratore (operandi non negativi, troncamento verso zero identico).
    // Stesso idx, stessi pixel, resa e replay IDENTICI (drawPlayerCar intoccata).
    const i32 numIniziale = (xA - x0) * s->width; // numeratore al primo pixel della riga
    // V48 W2 (30/11, Turno 3, Pi 400): `numIniziale` e `w` sono costanti di tutta
    // drawLuceGalleria, quindi quoziente e resto iniziali del campionamento in x
    // venivano ricalcolati (due divisioni intere) a OGNI riga della lampada.
    // Hoistati qui una volta fuori dal ciclo: stessi operandi e stessa divisione
    // intera troncata -> stessi numQ/numR di partenza per ogni riga, stessi texel,
    // resa e replay IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const i32 numQIniziale = numIniziale / w;
    const i32 numRIniziale = numIniziale % w;
    // V48 W2 (30/11, Pi 400): a ogni pixel il numeratore cresce sempre dello
    // STESSO `s->width`, ma il vecchio codice faceva `numR += s->width` e poi
    // tanti `numR -= w; ++numQ` quante le volte che il resto superava w (fino a
    // ~16 sottrazioni per pixel con w=2). Poiche' numR e' sempre in [0,w) e
    // s->width >= 0, `s->width = passoQ*w + passoR` con passoR in [0,w):
    // `numQ += passoQ; numR += passoR; while (numR >= w) ...` produce ESATTAMENTE
    // lo stesso quoziente e lo stesso resto della vecchia sequenza, quindi lo
    // stesso idx di texel per ogni pixel. Stessi colori, resa e replay IDENTICI;
    // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const i32 passoQ = s->width / w;
    const i32 passoR = s->width % w;
    // V48 W2 (03/12/2026, Pi 400): `usaPalettaSprite` e' costante per tutta la
    // chiamata; il ternario `usaPalettaSprite ? lucePalLut_[idx] :
    // (idx ? pal_[palBaseLuce + idx] : 0u)` veniva rivalutato a ogni pixel di
    // ogni lampada (decine di lampade per trapezio in lv_02/lv_05). Costruita
    // UNA volta una tabella di 256 colori bit-identica a quello che il vecchio
    // codice produceva per ogni idx, e per-pixel resta `colLuce[idx]`. Caso
    // `usaPalettaSprite`: copia di lucePalLut_ (i valori sono palS[i % palSN],
    // invarianti). Caso palette motore: `pal_` const non viene toccata
    // disegnando; `colLuceLoc[i] = pal_[palBaseLuce + i]` per i>=1 (maschera
    // &255 di Palette::operator[] inclusa), `colLuceLoc[0] = 0u` (idx==0
    // trasparente, come `idx ? ... : 0u`). Stessi colori u32 per idx, stessa
    // condizione `(c >> 24) != 0`, stessi pixel, resa e replay IDENTICI.
    // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const u32* colLuce;
    u32 colLuceLoc[256];
    if (usaPalettaSprite) {
        colLuce = lucePalLut_;
    } else {
        colLuceLoc[0] = 0u;
        for (i32 i = 1; i < 256; ++i) colLuceLoc[i] = pal_[palBaseLuce + i];
        colLuce = colLuceLoc;
    }
    // V48 W2 (30/11, Turno 3, Pi 400): il numeratore `y * s->height` della riga
    // sorgente cresce esattamente di `s->height` a ogni riga schermo (y = py-y0
    // avanza di 1). Lo porto avanti per somma e faccio la STESSA divisione intera
    // troncata sullo STESSO numeratore: stesso ty, stessa riga di texel, resa e
    // replay IDENTICI. Evita una divisione intera per riga di ogni lampada.
    i32 tyNum = (yA - y0) * s->height; // numeratore alla prima riga disegnata
    for (i32 py = yA; py <= yB; ++py) {
        const i32 ty = tyNum / h;
        tyNum += s->height;
        u32* riga = fb_.data() + (size_t)py * Framebuffer::WIDTH;
        const u8* src = s->pixels.data() + (size_t)ty * s->width;
        i32 numQ = numQIniziale, numR = numRIniziale;
        // V48 W2 (02/12, Turno 2, Pi 400): numR e' sempre in [0,w) e passoR
        // = s->width % w e' in [0,w), quindi numR+passoR < 2*w: il vecchio
        // `while (numR >= w) { ... }` non poteva mai eseguire piu' di UNA
        // sottrazione. Un `if` fa esattamente la stessa singola correzione
        // (quoziente e resto identici per ogni pixel), senza il test di
        // rientro del ciclo nel loop piu' caldo della lampada di galleria
        // (decine di lampade per trapezio in lv_02/lv_05). Stessi idx di
        // texel, stessi pixel, resa e replay IDENTICI; drawPlayerCar/pose/
        // REGOLA BLOCCATA/D20 intoccate.
        // V48 W2 (03/12, Pi 400): `accesa` e' costante per tutta la chiamata;
        // il ternario `accesa ? c : vetroSpento(c)` veniva rivalutato a ogni
        // pixel. Specializzati i due casi una volta per riga: accesa==true
        // scrive `c` (identico a `accesa ? c : ...`), accesa==false scrive
        // `vetroSpento(c)` (identico a `accesa ? ... : vetroSpento(c)`).
        // Stessi operandi (c per pixel invariato), stessa condizione
        // `(c >> 24) != 0`, stessi pixel, resa e replay IDENTICI.
        // V48 W2 (28/11): LUT bit-identica a lerpColore(c, 0xFF101018u, 0.6f).
        if (accesa) {
            for (i32 px = xA; px <= xB; ++px) {
                const u8 idx = src[numQ];
                numQ += passoQ;
                numR += passoR;
                if (numR >= w) { numR -= w; ++numQ; }
                const u32 c = colLuce[idx];
                if ((c >> 24) != 0) riga[px] = c;
            }
        } else {
            for (i32 px = xA; px <= xB; ++px) { // rotta: vetro spento
                const u8 idx = src[numQ];
                numQ += passoQ;
                numR += passoR;
                if (numR >= w) { numR -= w; ++numQ; }
                const u32 c = colLuce[idx];
                if ((c >> 24) != 0) riga[px] = vetroSpento(c);
            }
        }
    }
}

void Renderer::drawImboccoGalleria(const Road::ProjectedSeg& p, f32 coperto) {
    // Imbocco della galleria (Andrea 08/11: la galleria vista da fuori era una
    // scatola sospesa): una collina del tema scavalca la strada, la fronte di
    // cemento incornicia la bocca e dentro si vede il tubo con le sue luci.
    if (p.scale <= 0.0f) return;
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 pxY = p.scale * 112.0f;
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * std::max(p.carr.fattore, 0.5f);
    const f32 cx = p.screenX;
    const i32 terra = std::min((i32)p.screenY, (i32)coperto);
    const f32 bx0 = cx - hw * GALLERIA_LARGHEZZA, bx1 = cx + hw * GALLERIA_LARGHEZZA;
    const f32 bocca = p.screenY - GALLERIA_ALTEZZA * pxY;        // soffitto della bocca
    const f32 fronteW = hw * 1.75f;                              // fronte di cemento
    const f32 fronteTop = p.screenY - 3500.0f * pxY;
    const f32 collinaW = hw * 7.0f;                              // mezza larghezza della collina
    const f32 collinaH = 5200.0f * pxY;
    // Collina: profilo a campana con gobbe. Cresta d'erba chiara, poi strati
    // di roccia del tema a trama Bayer e qualche masso; si scurisce in basso.
    const u32 erbaChiara = lerpColore(tema_.erba, 0xFFFFFFFFu, 0.12f);
    const u32 erbaScura = lerpColore(tema_.erba, 0xFF000000u, 0.30f);
    const u32 rocciaA = lerpColore(lerpColore(tema_.erbaAlt, 0xFF6A6470u, 0.45f), 0xFF000000u, 0.20f);
    const u32 rocciaB = lerpColore(rocciaA, 0xFF000000u, 0.25f);
    const u32 masso = lerpColore(rocciaA, 0xFFFFFFFFu, 0.18f);
    // Fronte di cemento a conci: corsi orizzontali ogni 300 unita', giunti
    // sfalsati ogni 600, sporco che sale da terra, cornice chiara attorno
    // alla bocca con un neon del tema, pilastri ai lati in luce/ombra.
    const u32 cemento = lerpColore(0xFF8C8A90u, tema_.rumbleAlt, 0.08f);
    const u32 cementoScuro = lerpColore(cemento, 0xFF000000u, 0.30f);
    const u32 giunto = lerpColore(cemento, 0xFF000000u, 0.55f);
    const u32 cornice = lerpColore(cemento, 0xFFFFFFFFu, 0.25f);
    const u32 neon = lerpColore(tema_.rumbleAlt, 0xFFFFFFFFu, 0.3f);
    const f32 rim = std::max(1.0f, 160.0f * pxUnita);
    const f32 pil = std::max(1.0f, 260.0f * pxUnita);
    // V9 ∞ (25/11, lv_02_atomico giro38b): tre soglie del fronte di cemento
    // dipendono solo da pxY/pxUnita/rim, costanti per tutta la chiamata
    // (calcolati una volta sopra). Prima venivano ricalcolate a ogni pixel
    // della fronte (due divisioni e due max per pixel, piu' un max nel ramo
    // del neon): hoistate qui. Stessi operandi e stesso ordine -> stessi
    // float, resa e replay IDENTICI, frameHash invariato.
    const f32 sogliaFV = std::max(20.0f, 1.0f / pxY);
    const f32 sogliaFU = std::max(20.0f, 1.0f / pxUnita);
    const f32 rimNeon = std::max(1.0f, rim * 0.35f);
    // V48 W2 (28/11, Turno 3d): la soglia della fascia d'erba in cima alla
    // collina, `max(1.0f, 180.0f*pxY)`, dipende solo da pxY (costante di tutta
    // la chiamata) ma veniva ricalcolata a ogni pixel della collina. Stessi
    // operandi e stesso ordine -> stesso float, resa e replay IDENTICI.
    const f32 sogliaErba = std::max(1.0f, 180.0f * pxY);
    // V48 W2 (28/11, Turno 3): `wv = (p.screenY - y) / max(0.01f, pxY)` dipende
    // SOLO da y (p.screenY e pxY sono costanti di tutta la chiamata), ma veniva
    // ricalcolato dentro il doppio ciclo colonna x / riga y, cioe' una
    // sottrazione e una divisione float per pixel del fronte/collina. Lo
    // precalcolo una volta per riga in un array sullo stack (nessuna
    // allocazione): STESSA espressione, STESSI operandi e STESSO ordine ->
    // stesso float, stessi r2/c e scelte di colore, resa e replay IDENTICI.
    // V48 W2 (28/11, Turno 3b): anche corso/fv, strato, mv, fvMasso e la soglia
    // della trama sporco dipendono SOLO da `wv` (riga y), ma venivano ricalcolati
    // per ogni colonna x del fronte/collina (fino a ~300 volte per riga). Li
    // calcolo qui una volta per riga con le STESSE espressioni, operandi e
    // ordine: stessi interi/float, stessi r2/c e scelte di colore, resa e replay
    // IDENTICI. drawPlayerCar/pose intoccate (REGOLA BLOCCATA / D20).
    struct RigaGalleria {
        f32 wv, fv, fvMasso, sogliaSporco;
        f32 fvMassoR2; // V48 W2 Turno 2: (fvMasso-0.5)^2 * 1.8, dipende solo da wv (riga)
        i32 corso, mv, strato;
        u32 mvHash; // V48 W2 Turno 2: (u32)(mv*19349663), dipende solo da wv (riga)
        bool bordoBoccaRiga; // V48 W2: `(f32)y < bocca && bocca - (f32)y < rim`
    };
    const f32 denominatoreWv = std::max(0.01f, pxY);
    RigaGalleria righe[Framebuffer::HEIGHT];
    for (i32 yy = 0; yy < Framebuffer::HEIGHT; ++yy) {
        RigaGalleria& r = righe[yy];
        r.wv = (p.screenY - (f32)yy) / denominatoreWv;
        r.corso = (i32)std::floor(r.wv / 300.0f);
        r.fv = r.wv - (f32)r.corso * 300.0f;
        r.fvMasso = std::fmod(r.wv, 700.0f) / 700.0f;
        // V48 W2 (28/11, Turno 2): these two depend ONLY on the row (wv/fvMasso/mv),
        // but were recomputed for every column pixel inside the massi branch.
        // Same operands and same order -> same float/u32, same r2/hsh, same pixels,
        // resa e replay IDENTICI. drawPlayerCar/pose intoccate (REGOLA BLOCCATA / D20).
        r.fvMassoR2 = (r.fvMasso - 0.5f) * (r.fvMasso - 0.5f) * 1.8f;
        r.mv = (i32)std::floor(r.wv / 700.0f);
        r.mvHash = (u32)(r.mv * 19349663);
        r.strato = (i32)(r.wv / 520.0f);
        r.sogliaSporco = r.wv / 700.0f * 16.0f;
        // V48 W2 (28/11, Turno 3f): la parte del test `bordoBocca` che riguarda
        // la bocca dipende SOLO da y (`bocca` e `rim` sono costanti della
        // chiamata), ma veniva rifatta a ogni pixel del fronte di cemento.
        // Stessi operandi e stesso ordine -> stesso bool, stessi pixel, resa e
        // replay IDENTICI. La parte `!inBocca` e' hoistata per colonna qui sotto.
        r.bordoBoccaRiga = ((f32)yy < bocca) && (bocca - (f32)yy < rim);
    }
    // V48 W2 (04/12, Pi 400): dentro la bocca le righe con `(f32)y >= bocca`
    // erano gia' dipinte da cielo/skyline/terra (la bocca resta aperta) e il
    // codice le saltava con un `continue` PER PIXEL, dopo aver calcolato
    // bayerRiga, il puntatore alla riga e i valori di riga. La condizione dipende
    // SOLO da y (e da inBocca, costante per colonna): il massimo y permesso si
    // calcola una volta per chiamata, poi per le colonne dentro la bocca il
    // ciclo si ferma li'. Stesso insieme di righe disegnate (y intero in [0,224)
    // e' esatto in f32; per bocca intera il massimo e' bocca-1, per bocca
    // frazionaria ceil(bocca)-1), stessi pixel, resa e replay IDENTICI.
    // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    i32 limiteBocca = Framebuffer::HEIGHT; // bocca oltre lo schermo: nessun taglio
    if (bocca <= 0.0f) limiteBocca = -1;
    else if (bocca < (f32)Framebuffer::HEIGHT) limiteBocca = (i32)std::ceil(bocca) - 1;
    const i32 yMaxL = std::min(terra, Framebuffer::HEIGHT - 1);
    const i32 xa = std::max(0, (i32)(cx - collinaW)), xb = std::min(Framebuffer::WIDTH - 1, (i32)(cx + collinaW));
    for (i32 x = xa; x <= xb; ++x) {
        const f32 d = ((f32)x - cx) / collinaW;
        const f32 gobbe = 0.08f * std::sin(d * 9.0f + 1.3f) + 0.05f * std::sin(d * 23.0f);
        const f32 h = collinaH * std::max(0.0f, 1.0f - d * d) * (0.9f + gobbe);
        const i32 top = std::max(0, (i32)(p.screenY - h));
        const bool inFronte = (f32)x >= cx - fronteW && (f32)x <= cx + fronteW;
        const bool inBocca = (f32)x >= bx0 && (f32)x <= bx1;
        const f32 wu = ((f32)x - cx) / std::max(0.01f, pxUnita);           // unita' mondo
        // V48 W2 (28/11): il giunto verticale del cemento e'
        // `fmod(wu + (corso&1)*300 + 60000, 600)`. `wu` dipende SOLO dalla colonna
        // x e `(corso&1)` ha solo due valori (0 oppure 300): i due fmod si calcolano
        // una volta per colonna qui, invece di una volta per pixel (colonna x riga)
        // dentro il fronte della galleria (decine di righe per colonna). Stessi
        // operandi e lo STESSO ordine di somma del codice originale -> stesso `fu`,
        // stessi pixel, resa e replay IDENTICI, drawPlayerCar intoccata (D20).
        const f32 fuGiunto0 = std::fmod(wu + 0.0f + 60000.0f, 600.0f);
        const f32 fuGiunto1 = std::fmod(wu + 300.0f + 60000.0f, 600.0f);
        // V48 W2 (28/11, Turno 3): la quota orizzontale dei massi e'
        // `fmod(wu + 90000, 900)/900`. Anch'essa dipende SOLO da `wu` (colonna x),
        // ma veniva ricalcolata dentro il loop delle righe per ogni pixel che
        // entrava nel ramo massi (~1 pixel su 7 sopra la soglia di strato). La
        // calcolo una volta per colonna qui, con gli STESSI operandi e lo STESSO
        // ordine di somma: stesso `fu`, stessi r2/c, resa e replay IDENTICI.
        const f32 fuMasso = std::fmod(wu + 90000.0f, 900.0f) / 900.0f;
        // V48 W2 (28/11, Turno 3d): `mu = (i32)floor(wu/900)` dipende SOLO da
        // wu (colonna x) ma veniva ricalcolato per pixel nel ramo massi. Stessi
        // operandi/ordine -> stesso indice, resa e replay IDENTICI.
        const i32 muColonna = (i32)std::floor(wu / 900.0f);
        // V48 W2 (28/11, Turno 2): (u32)(mu*73856093) dipende solo da wu (colonna)
        // ma veniva rifatto per ogni pixel del ramo massi. Stessi operandi/ordine.
        const u32 muHash = (u32)(muColonna * 73856093);
        // V9 ∞ (23/11, lv_02_atomico giro 33): dx0/dx1 (distanza dai bordi
        // della bocca) e pilastro dipendono solo da x, non da y. Prima venivano
        // ricalcolati a ogni riga del fronte di cemento (decine di y per x);
        // hoistati una volta per colonna x. Stessi operandi e stesso ordine ->
        // stessi float/bool, resa e replay IDENTICI.
        const f32 dx0 = std::abs((f32)x - bx0), dx1 = std::abs((f32)x - bx1);
        const bool pilastro = std::abs((f32)x - (cx - fronteW)) < pil || std::abs((f32)x - (cx + fronteW)) < pil;
        // V48 W2 (28/11, Turno 3f): il secondo termine di `bordoBocca`
        // (`!inBocca && (dx0 < rim || dx1 < rim)`) dipende SOLO dalla colonna x,
        // ma veniva rivalutato a ogni pixel del fronte. Hoistato qui con gli
        // STESSI operandi/ordine: stesso bool, resa e replay IDENTICI.
        const bool bordoColonna = !inBocca && (dx0 < rim || dx1 < rim);
        // V48 W2 (04/12): limite di riga per colonna (vedi sopra, limiteBocca):
        // stesse righe disegnate di prima, senza il continue per pixel.
        const i32 yEnd = inBocca ? std::min(yMaxL, limiteBocca) : yMaxL;
        for (i32 y = top; y <= yEnd; ++y) {
            // V9 ∞ (22/11, lv_04_cromo giro 29): BAYER4[y & 3] e' invariante per
            // tutta la riga della collina/fronte galleria; prima indicizzato 4 volte
            // per pixel. Hoistato una volta per riga: stessi indici, resa e replay IDENTICI.
            const u8* bayerRiga = BAYER4[y & 3];
            // V9 ∞ (26/11, lv_05_spray giro39): x in [xa,xb] clampato a schermo e
            // y in [top,terra) gia' in bounds: scrittura diretta nella riga invece di
            // fb_.put (due bounds-check per pixel). Stessi pixel, resa/replay IDENTICI.
            u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
            const RigaGalleria& rg = righe[y];  // V48 W2: valori di riga precalcolati
            const f32 wv = rg.wv;  // quota sopra la strada
            // V48 W2 (29/11, Pi 400, Turno 1): l'indice della trama Bayer della
            // colonna, `bayerRiga[x & 3]`, veniva ricalcolato fino a due volte per
            // pixel nella collina (una volta per lo strato e, se wv < 600, di nuovo
            // per lo sporco). E' invariante dentro il pixel: lo leggo una volta in
            // `bayerX` e lo riuso in tutti i rami. Stesso u8 in ogni punto, stesse
            // scelte di colore, resa e replay IDENTICI. drawPlayerCar/pose/D20
            // intoccate.
            const u8 bayerX = bayerRiga[x & 3];
            if (inFronte && (f32)y >= fronteTop) {
                u32 c = cemento;
                // V48 W2 (28/11, Turno 3f): `bordoBocca` e' l'OR dei due termini
                // qui sotto, ora precalcolati uno per riga (rg.bordoBoccaRiga) e
                // uno per colonna (bordoColonna). I due termini restano mutualmente
                // esclusivi (`inBocca` / `!inBocca`) e l'ordine dell'OR non cambia
                // il risultato: stesso bool per pixel, resa e replay IDENTICI.
                const bool bordoBocca = bordoColonna || (inBocca && rg.bordoBoccaRiga);
                if (bordoBocca) {
                    c = cornice;
                    if (inBocca && bocca - (f32)y < rimNeon) c = neon; // neon sotto l'architrave (soglia hoistata giro38b)
                } else {
                    const i32 corso = rg.corso; // V48 W2: dipende solo da wv (riga)
                    const f32 fv = rg.fv;       // V48 W2: dipende solo da wv (riga)
                    const f32 fu = (corso & 1) ? fuGiunto1 : fuGiunto0; // V48 W2: fmod hoistato per colonna (stesso valore)
                    if (fv < sogliaFV || fu < sogliaFU) c = giunto; // soglie hoistate giro38b
                    else if (pilastro) c = (f32)x < cx ? cornice : cementoScuro;
                    // Sporco: dal basso sale una fascia piu' scura a trama.
                    if (c != giunto && wv < 700.0f && (f32)bayerX > rg.sogliaSporco)
                        c = sporcoCemento(c); // V48 W2: LUT bit-identica a lerpColore(c, nero, 0.25f)
                }
                riga[x] = c;
                continue;
            }
            const f32 prof = (f32)(y - top);
            u32 c;
            if (prof < sogliaErba) c = y == top ? erbaChiara : (bayerX < 10 ? tema_.erba : erbaScura);
            else {
                // Strati: fasce di roccia alternate (trama), piu' scure in basso.
                const i32 strato = rg.strato; // V48 W2: dipende solo da wv (riga)
                c = (strato & 1) ? rocciaA : rocciaB;
                if (bayerX < 4) c = (strato & 1) ? rocciaB : rocciaA;
                // Massi: macchie chiare in posizioni fisse nel mondo.
                // V48 W2 (28/11, Turno 2): hsh e' XOR di un termine solo-colonna e
                // uno solo-riga, gia' precalcolati (muHash qui sopra, rg.mvHash nel
                // precalcolo riga). Stessi operandi e stesso ordine di XOR -> stesso
                // hsh, stesso (hsh%7u), stessi massi. Stesso r2: il termine in fv e'
                // rg.fvMassoR2, calcolato una volta per riga con la stessa espressione.
                // Resa e replay IDENTICI, drawPlayerCar/pose intoccate (D20).
                const u32 hsh = muHash ^ rg.mvHash;
                if ((hsh % 7u) == 0u) {
                    const f32 fu = fuMasso, fv = rg.fvMasso; // V48 W2: fmod di wu hoistato per colonna, fv di wv per riga
                    const f32 r2 = (fu - 0.5f) * (fu - 0.5f) + rg.fvMassoR2;
                    if (r2 < 0.09f) c = fv > 0.55f ? masso : rocciaB;
                }
                if (wv < 600.0f && bayerX < 8) c = sporcoRoccia(c); // V48 W2: LUT bit-identica a lerpColore(c, nero, 0.2f)
            }
            riga[x] = c;
        }
    }
    // Oltre l'imbocco si vede solo cio' che sta dentro la bocca.
    if (!clipGalleria_) {
        clipGalleria_ = true;
        clipGalleriaZ_ = p.worldZ;
        clipGx0_ = (i32)bx0;
        clipGx1_ = (i32)bx1;
        clipGy0_ = (i32)bocca;
    }
}

void Renderer::drawRoadsideMarkers(f32 playerZ) {
    // V48 W2 (02/12, Pi 400): nPaliAbbattuti_ e' invariante per tutto il draw
    // (impostato prima del render, non cambia nel frame). Quando e' 0 (caso
    // comune: nessun paletto abbattuto) si salta la ricerca lineare sui pali
    // abbattuti per ogni lato di ogni paletto visibile. Stesso esito: con 0
    // pali abbattuti il vecchio ciclo non iterava mai e abbattuto restava false.
    // Resa e replay IDENTICI.
    const bool haPaliAbbattuti = nPaliAbbattuti_ > 0;
    bool oltreVuoto = false; // da qui in la' c'e' di mezzo un tratto sospeso
    for (size_t kSeg = 0; kSeg < projs_.size(); ++kSeg) {
        const Road::ProjectedSeg& p = projs_[kSeg];
        oltreVuoto = oltreVuoto || p.sospeso;
        // V9 ∞ (24/11, lv_04_cromo giro 34): i controlli invarianti sul segmento
        // (fuori schermo, bivio, ponte, galleria) non dipendono da `phase` e
        // scartano la maggior parte dei ~1200 segmenti proiettati. Prima il
        // `std::fmod(playerZ + p.worldZ, ROADSIDE_MARKER_SPACING)` veniva calcolato
        // per TUTTI i segmenti, anche per quelli scartati subito dopo: spostare
        // il fmod dopo questi early-out risparmia una divisione float per
        // segmento. Tutti i predicati sono puri e indipendenti (AND di continue),
        // quindi l'ordine non cambia quali segmenti sopravvivono: stessi paletti
        // disegnati, resa e replay IDENTICI.
        if (p.screenY < orizzonte_ ||
            p.screenY >= (f32)Framebuffer::HEIGHT)
            continue;
        // Al bivio i paletti apparirebbero su un solo ramo: niente paletti finche'
        // le carreggiate sono due (feedback Andrea 23/10).
        // Scelto il ramo tornano sul suo, da oltre quello che si vedeva al
        // momento della scelta: entrano dall'orizzonte e al checkpoint ci sono
        // gia' (Andrea 29/12, passaggi fra livelli).
        const f32 zAss = playerZ + p.worldZ;
        const bool soloMio = p.carr.doppia && temaOltreAttivo_ && roadCorr_ && zAss > roadCorr_->bivioPalettiZ();
        if (p.carr.doppia && !soloMio) continue;
        // Ponte e rampe (Andrea 06/11): bordo aperto sul vuoto, niente paletti.
        // V49 uscita_ponte (Andrea 14/12): sulla discesa sopra spiaggia e prato si'.
        if (p.sospeso && !palettiUscita(p.index)) continue;
        // PERC1 D4: dentro la galleria niente paletti.
        if (p.galleria) continue;
        // V9 ∞ (25/11, lv_04_cromo giro38b): `playerZ + p.worldZ` e' invariante
        // per tutto il segmento, ma veniva ricalcolato (fmod, incrocioD e, per
        // ogni lato, una volta per paletto abbattuto) dentro il corpo del loop.
        // Calcolato una volta qui, stessi operandi e stesso ordine in ogni uso:
        // stesso float, stessi paletti disegnati, resa e replay IDENTICI.
        // Oltre il checkpoint contano strada e numeri della tappa scelta.
        const bool diLa = soloMio && zAss >= giro_;
        const Road* const strada = diLa ? stradaOltre_ : roadCorr_;
        if (diLa && !strada) continue;
        const f32 zPalo = diLa ? zAss - giro_ : zAss;
        // V9 ∞ (24/11, lv_06_desktop giro 35): zAss >= 0 e
        // ROADSIDE_MARKER_SPACING > 0 -> std::fmod restituisce >= 0, guard
        // negativo morto (stesso schema lv_04/lv_05 giro 35).
        f32 phase = std::fmod(zPalo, ROADSIDE_MARKER_SPACING);
        if (phase >= 50.0f) continue;
        // Incroci (Andrea 08/11): niente paletti sulla strada perpendicolare.
        if (strada && std::fabs(strada->incrocioD(zPalo)) < Road::INCROCIO_ZONA) continue;
        // V49 pali_variabili (Andrea 13/12): solo i posti con il paletto, la
        // stessa regola di Game::abbattiPali (road/paletti_variabili.h).
        if (paliVariabili_ && strada &&
            !palettoPresente(*strada, (i32)std::floor(zPalo / ROADSIDE_MARKER_SPACING))) continue;

        const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
        const f32 halfRoad = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
        const f32 sinistra = (soloMio ? p.carr.centro[0] : std::min(p.carr.centro[0], p.carr.centro[1])) * pxUnita;
        const f32 destra = (soloMio ? p.carr.centro[0] : std::max(p.carr.centro[0], p.carr.centro[1])) * pxUnita;
        const i32 height = std::clamp((i32)(p.scale * 300.0f * (Framebuffer::HEIGHT / 2.0f)), 2, 28);
        const i32 width = std::clamp((i32)(p.scale * 35.0f * (Framebuffer::WIDTH / 2.0f)), 1, 4);
        // V48 W2: `width / 2` dipende solo da width (costante di segmento) ma
        // veniva ricalcolato a ogni uso (linee fillRect/hline e bordo galleria).
        // Hoistato una volta per segmento; width >= 1 -> width/2 == (width)>>1
        // troncamento verso zero come prima; stesse x, resa e replay IDENTICI.
        const i32 halfWidth = width / 2;
        i32 bottom = (i32)p.screenY;
        // `bottom - height` dipende solo da bottom/height (costanti di segmento)
        // ma veniva ricalcolato a ogni uso (clip, linee, bordo, pixel-per-pixel).
        // Hoistato una volta per segmento; stessa aritmetica intera, resa/replay IDENTICI.
        const i32 top = bottom - height;
        // Andrea 29/12 ("dopo il ponte c'e' una curva, si generava la parte
        // sinistra prima di tutto di questi paletti grigi e poi pian pianino"):
        // dove la strada e' nascosta dietro la cresta di una discesa i suoi
        // paletti restavano sospesi sul prato. Ora seguono la strada: sulla
        // discesa del ponte compaiono con lei, dietro un dosso spunta solo la punta.
        // Vista attraverso un viadotto (vuoto ai lati) la cresta non copre il
        // prato di fianco: li' il paletto c'e' solo se si vede la sua strada.
        // (di taglio, meno di mezza riga in 8 segmenti, la strada non si disegna).
        if (oltreVuoto && (p.screenY >= copertura_[kSeg] ||
                           projs_[kSeg >= 16 ? kSeg - 16 : 0].screenY -
                                   projs_[std::min(kSeg + 16, projs_.size() - 1)].screenY < 0.5f)) continue;
        if (p.screenY > copertura_[kSeg] + 1.0f) {
            bottom = std::min(bottom, (i32)copertura_[kSeg]);
            if (bottom <= top) continue;
        }
        // V9 ∞ (25/11, lv_04_cromo giro38b): `halfRoad + width * 2.0f` non
        // dipende dal lato: prima veniva ricalcolato due volte (una per lato).
        // Calcolato una volta per segmento, stessi operandi e stesso ordine ->
        // stesso float e stessa x, resa e replay IDENTICI.
        const f32 palettoOffset = halfRoad + width * 2.0f;
        // Dentro la galleria, i paletti oltre l'uscita si vedono solo nella
        // bocca (Andrea 11/11: prima facevano una riga bianca sulle pareti).
        const bool oltreBocca = dentroGalleria_ && p.worldZ >= clipGalleriaZ_;
        // V48 W2 (03/12, Pi 400): colori paletto invarianti per tutto il
        // segmento (`pal_` non viene toccata disegnando): pal_[1]/pal_[14]/
        // pal_[5] erano riletti per ogni lato, per riga e per linea. Hoistati
        // una volta; stessi colori u32, stessi pixel, resa e replay IDENTICI;
        // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        const u32 palSxPaletto = pal_[1];
        const u32 palDxPaletto = pal_[14];
        const u32 palPuntaPaletto = pal_[5];
        const i32 latoBarr = uscitaSeg_ ? latoBarriera(p.index) : 0; // V49: li' c'e' la barriera
        for (i32 side : {-1, 1}) {
            if (side == latoBarr) continue;
            if (haPaliAbbattuti) {
                bool abbattuto = false; // Andrea 18/11: il paletto abbattuto vola via, qui non c'e' piu'
                for (i32 k = 0; k < nPaliAbbattuti_ && !abbattuto; ++k)
                    abbattuto = paliAbbattutiLato_[k] == side && std::fabs(zAss - paliAbbattutiZ_[k]) < 100.0f;
                if (abbattuto) continue;
            }
            const i32 x = (i32)(p.screenX + (side < 0 ? sinistra : destra) + side * palettoOffset);
            // V48 W2: `x - halfWidth`/`x + halfWidth` sono invarianti per lato
            // (x e halfWidth costanti) ma ricalcolati nel clip, nel loop
            // pixel-per-pixel e nelle linee fillRect/hline. Hoistati una volta;
            // stessa aritmetica intera, resa e replay IDENTICI.
            const i32 x0 = x - halfWidth;
            const i32 x1 = x + halfWidth;
            if (oltreBocca && (!clipGalleria_ || x0 < clipGx0_ || x1 > clipGx1_ ||
                               top < clipGy0_)) continue;
            const u32 color = side < 0 ? palSxPaletto : palDxPaletto;
            if (oltreBocca) { // pixel per pixel: niente sopra le pareti
                // V9 ∞ (26/11, lv_06_desktop giro39): il colore del paletto dipende
                // solo da py (punta = palPuntaPaletto, corpo = color), non da px; hoistato
                // per riga. Stessi pixel, resa e replay IDENTICI.
                for (i32 py = top; py <= bottom; ++py) {
                    const u32 colPy = (py == top) ? palPuntaPaletto : color;
                    for (i32 px = x0; px <= x1; ++px)
                        if (!inTubo(px, py)) fb_.put(px, py, colPy);
                }
                continue;
            }
            fb_.fillRect(x0, top, x1, bottom, color);
            fb_.hline(x0, x1, top, palPuntaPaletto);
        }
    }
}

void Renderer::drawDetrito(i32 x, i32 y, i32 w, i32 h, f32 angolo, u32 colore) {
    const f32 co = std::cos(angolo), si = std::sin(angolo);
    const i32 r = (w + h) / 2 + 1;
    // V9 ∞ (26/11, lv_01_neon giro38b): w*0.5f, h*0.5f e -h*0.5f+2.0f dipendono
    // solo da w/h del detrito, non dal pixel: prima ricalcolati a ogni pixel
    // della bounding box ((w+h+3)^2 pixel per detrito). Hoistati una volta;
    // stessi operandi e stesso ordine, stesso risultato, resa e replay IDENTICI.
    const f32 hw2 = w * 0.5f, hh2 = h * 0.5f, topLy = -hh2 + 2.0f;
    // V48 W2 (Pi 400): -si (rotazione) dipende solo da angolo, e pal_[5] e' una
    // reference const non toccata dal disegno (il loop scrive solo nel
    // framebuffer): -si ricalcolato e pal_[5] riletto a ogni pixel della
    // bounding box. Hoistati una volta; `(-si)*dx` identico bit a bit, stesso
    // u32, resa e replay IDENTICI. Nessuna costante di gameplay;
    // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const f32 nSi = -si;
    const u32 colPunta = pal_[5];
    // V9 ∞ (26/11, lv_03_foglie giro39): clamp al framebuffer e scrittura
    // diretta riga[px] al posto di fb_.put; stessi pixel, resa/replay IDENTICI.
    const i32 py0 = std::max(0, y - r), py1 = std::min(Framebuffer::HEIGHT - 1, y + r);
    const i32 px0c = std::max(0, x - r), px1c = std::min(Framebuffer::WIDTH - 1, x + r);
    for (i32 py = py0; py <= py1; ++py) {
        u32* riga = fb_.data() + (size_t)py * Framebuffer::WIDTH;
        // V48 W2 (28/11, Turno 1): `dy = (f32)(py - y)` dipende solo dalla riga py
        // (y e' costante di tutta la chiamata), quindi `si*dy` e `co*dy` sono
        // invarianti per tutta la riga. Prima venivano ricalcolati (due
        // moltiplicazioni float) a ogni pixel della bounding box ((w+h+3)^2 pixel
        // per detrito). Li calcolo una volta per riga con gli STESSI operandi e lo
        // STESSO ordine in `lx`/`ly`: stessi float, stessi confronti, stessi pixel,
        // resa e replay IDENTICI. drawPlayerCar/pose intoccate (REGOLA BLOCCATA / D20).
        const f32 dy = (f32)(py - y);
        const f32 siDy = si * dy;
        const f32 coDy = co * dy;
        for (i32 px = px0c; px <= px1c; ++px) {
            const f32 dx = (f32)(px - x);
            const f32 lx = co * dx + siDy, ly = nSi * dx + coDy;
            if (std::abs(lx) > hw2 || std::abs(ly) > hh2) continue;
            riga[px] = ly < topLy ? colPunta : colore;
        }
    }
}

void Renderer::drawDetriti(const DetritoRender* v, i32 n) {
    // MIG1 D1: stessa proiezione di drawSprites/drawRoadsideMarkers: il
    // segmento di strada alla profondita' del paletto dà centro e scala,
    // la laterale e' in unita' mondo dal centro strada (segue le curve).
    if (projs_.empty() || n <= 0) return;
    for (i32 i = 0; i < n; ++i) {
        const DetritoRender& d = v[i];
        if (d.zRel < Road::Z_NEAR) continue; // dietro o sui baffi della telecamera
        auto it = std::lower_bound(projs_.begin(), projs_.end(), d.zRel,
            [](const Road::ProjectedSeg& p, f32 val) { return p.worldZ < val; });
        if (it == projs_.end()) continue; // oltre il raggio disegnato
        if (it->galleria || it->sospeso || it->carr.doppia) continue;
        const f32 pxUnita = it->scale * (f32)Framebuffer::WIDTH / 2.0f;
        const f32 sx = it->screenX + pxUnita * d.worldX;
        const f32 lunghezza = std::clamp(it->scale * 300.0f * (f32)Framebuffer::HEIGHT / 2.0f, 2.0f, 28.0f);
        const i32 spessore = std::clamp((i32)(it->scale * 35.0f * (f32)Framebuffer::WIDTH / 2.0f), 1, 4);
        // Volo: piccolo arco in aria (come prima, dipende dalla velocita'); a
        // k = 1 il paletto e' appoggiato sull'erba. La base non scende mai
        // sotto la riga delle ruote (J2).
        const f32 arco = d.k < 1.0f ? std::sin(3.14159f * d.k) * (10.0f + 12.0f * d.v) : 0.0f;
        f32 baseY = it->screenY - arco;
        constexpr f32 BASE_RIGA_RUOTE = 208.0f;
        if (baseY > BASE_RIGA_RUOTE) baseY = BASE_RIGA_RUOTE;
        const f32 angolo = (f32)d.lato * d.k * 1.35f; // da dritto a quasi sdraiato
        drawDetrito((i32)sx, (i32)(baseY - lunghezza * 0.5f), spessore, (i32)lunghezza,
                    angolo, d.lato < 0 ? pal_[1] : pal_[14]);
    }
}

void Renderer::drawSkyline(const Sprite& s, f32 visibile) {
    // Skyline: largo quanto lo schermo, ancorato all'orizzonte, proporzioni
    // della fonte. Indice 0 = trasparente (resta il colore del cielo).
    if (s.width <= 0 || s.height <= 0 || visibile <= 0.0f) return;
    const f32 scalaX = (f32)Framebuffer::WIDTH / (f32)s.width;
    i32 h = (i32)((f32)s.height * scalaX);
    if (h < 1) h = 1;
    if (h > orizzonte_) h = orizzonte_; // entra interamente nella fascia cielo
    const i32 y0 = orizzonte_ - h;
    const bool palettePropria = !s.palette.empty();
    const i32 nPalette = (i32)s.palette.size();
    // V9 ∞ (21/11, lv_02_atomico giro 26): il colore dipende solo dall'indice
    // di texel `idx` (0..255): `palettePropria`, `nPalette`, `s.paletteBase` e
    // la palette del motore sono costanti in tutto drawSkyline. Prima il ramo,
    // il modulo `% nPalette` (quando la palette e' propria) e la lettura del
    // membro s.paletteBase venivano rifatti a ogni pixel dello skyline (~320*h
    // pixel per frame). Li calcolo una volta in una LUT di 256 voci — esattamente
    // gli stessi colori che restituivano le due espressioni, indicizzata per u8
    // idx — e il loop campiona con una sola lettura in tabella. Stessi colori,
    // stessa immagine, replay IDENTICO.
    // V9 ∞ (25/11, lv_06_desktop giro 38): la LUT non cambia finche' lo skyline
    // e' lo stesso (puntatore palette, paletteBase e nPalette invarianti dentro
    // la tappa). Prima veniva ricostruita a ogni frame, con 256 iterazioni e un
    // modulo per i colori quando la palette e' propria; ora si ricalcola solo al
    // cambio di configurazione, come gia' in drawSprite. Stessi valori di colore
    // (spPal e' esattamente s.palette.data()), stessa immagine, replay IDENTICO.
    const i32 palBase = s.paletteBase;
    const u32* const spPal = palettePropria ? s.palette.data() : nullptr;
    if (skylineLutPal_ != spPal || skylineLutBase_ != palBase || skylineLutNPal_ != nPalette) {
        skylineLutPal_ = spPal;
        skylineLutBase_ = palBase;
        skylineLutNPal_ = nPalette;
        const u32* const palRaw = pal_.dati();
        // V48 W2 (29/11, Pi 400): i colori con canale alpha nullo (e l'indice 0,
        // gia' trasparente per definizione) vengono normalizzati a 0 nella LUT.
        // Nel loop piu' caldo dello skyline (~320*h pixel/frame, presente in
        // tutti e 6 i livelli) il test `(col >> 24) == 0` diventa `col == 0`:
        // stessa decisione per ogni texel, stessi pixel scritti, resa e replay
        // IDENTICI. Nessuna costante di gameplay toccata, auto del giocatore e
        // REGOLA BLOCCATA/D20 intoccate.
        for (i32 idx = 0; idx < 256; ++idx) {
            const u32 c = spPal ? spPal[(size_t)idx % (size_t)nPalette]
                                : palRaw[(palBase + idx) & 255];
            skylineLut_[idx] = (idx == 0 || (c & 0xFF000000u) == 0) ? 0u : c;
        }
    }
    const u32* const colLut = skylineLut_;
    // V9 ∞ (21/11, lv_06_desktop giro 26): la colonna sorgente della
    // parallasse (DECO1 2e) dipende solo da x — skylineScrollX_, WIDTH e
    // s.width sono costanti per tutto drawSkyline — ma il `fmod` veniva
    // rifatto per ogni pixel di ogni riga. Calcolata una volta per colonna
    // (320 invece di 320*h volte), stessi operandi e stesso ordine -> stesso
    // tx, stessi indici di texel, resa e replay IDENTICI.
    // V9 ∞ (24/11, lv_06_desktop giro 34): la colonna sorgente della
    // parallasse era calcolata con `std::fmod(txf, width)` per ognuna delle
    // 320 colonne, ogni frame. Quando txf e' gia' in [0, width) il fmod
    // restituisce txf esattamente (trunc(txf/width)=0 -> txf - 0 = txf):
    // il ramo rapido evita una divisione float per colonna e lascia il
    // cast/il wrap negativo identici per i valori fuori range. Stesso tx,
    // stessi indici di texel, resa e replay IDENTICI.
    const f32 larghezzaSkyline = (f32)s.width;
    // V48 W2 (02/12, Pi 400): la tabella delle colonne dipende solo da
    // (skylineScrollX_, s.width). Sui rettilinei lo scroll resta fermo e la
    // tabella era comunque ricalcolata ogni frame (320 divisioni float, piu'
    // il `fmod` per le colonne fuori range): ora si ricostruisce solo quando
    // uno dei due operandi cambia. Stessa tabella, stessi tx, resa e replay
    // IDENTICI; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    // Andrea 29/12: spostamento a pixel interi. Con le frazioni le colonne
    // raddoppiate (256 -> 320) cambiavano posto e le finestre tremolavano.
    // Riportato in 0..319: la giuntura dello sfondo resta pulita.
    const f32 giro = (f32)Framebuffer::WIDTH;
    const f32 scroll = std::round(skylineScrollX_ - giro * std::floor(skylineScrollX_ / giro));
    if (!skylineTxValida_ || skylineTxScroll_ != scroll || skylineTxLarghezza_ != s.width) {
        skylineTxValida_ = true;
        skylineTxScroll_ = scroll;
        skylineTxLarghezza_ = s.width;
        for (i32 x = 0; x < Framebuffer::WIDTH; ++x) {
            const f32 txf = ((f32)x + scroll) / (f32)Framebuffer::WIDTH * larghezzaSkyline;
            i32 tx = (txf >= 0.0f && txf < larghezzaSkyline) ? (i32)txf : (i32)std::fmod(txf, larghezzaSkyline);
            if (tx < 0) tx += (i32)s.width;
            skylineTx_[x] = tx;
        }
    }
    // V9 ∞ (25/11, lv_03_foglie giro 38): `visibile >= 1.0f` e' costante in
    // tutto drawSkyline (parametro), ma veniva rivalutato a ogni pixel opaco
    // dello skyline (~320*h per frame; lv_03 ha il cielo piu' fitto). Calcolato
    // una volta qui: stesso ramo, stessa lerpColore con gli stessi operandi e
    // lo stesso ordine -> stessi pixel, resa e replay IDENTICI.
    const bool skylinePieno = visibile >= 1.0f;
    // V48 W2 (28/11): `skylinePieno` e' costante in tutto drawSkyline ma il
    // ternario `skylinePieno ? col : lerpColore(...)` veniva rivalutato a ogni
    // pixel opaco (~320*h per frame). Specializzo i due casi fuori dal ciclo piu'
    // caldo: nel caso normale (skyline pieno) si scrive `col` diretto, senza
    // chiamare lerpColore ne' fare il test. Stessi operandi/ordine, stessi pixel,
    // resa e replay IDENTICI; drawPlayerCar intoccata (D20).
    // V48 W2 (29/11, Turno 2): la LUT normalizzata del turno delle 07:10 manda
    // a 0 sia l'indice 0 (trasparente per definizione) sia ogni colore con
    // alpha nullo, quindi `col == 0` copre anche il vecchio test `idx == 0`
    // che veniva rifatto a ogni pixel di entrambi i loop (~320*h pixel/frame,
    // skyline presente in tutti e 6 i livelli). Rimosso il confronto ridondante:
    // stessi texel trascurati, stessi pixel scritti, resa e replay IDENTICI.
    // Cambio tappa (Andrea 29/12): lo sfondo si rivela dal cielo un canale alla
    // volta (render/dissolvenza.h). Si calcolano i colori della palette, non i
    // pixel: costa quanto lo skyline normale.
    u32 lutCanali[256];
    if (!skylinePieno)
        for (i32 idx = 0; idx < 256; ++idx)
            lutCanali[idx] = colLut[idx] ? coloreACanali(tema_.cielo, colLut[idx], visibile) : 0u;
    for (i32 sy = 0; sy < h; ++sy) {
        const i32 ty = (i32)((f32)sy / (f32)h * (f32)s.height);
        const u8* src = s.pixels.data() + (size_t)ty * (size_t)s.width;
        u32* dst = fb_.data() + (size_t)(y0 + sy) * (size_t)Framebuffer::WIDTH;
        if (skylinePieno) {
            // V48 W2 (02/12, Pi 400): il salto `if (col == 0) continue;` era un
            // salto condizionale per ognuno dei ~320*h pixel di skyline (presente
            // in tutti e 6 i livelli) su dati con trasparenze irregolari, quindi
            // con previsione del ramo incerta. `dst[x] = col ? col : dst[x]`
            // seleziona senza salto: per col != 0 scrive esattamente lo stesso
            // colore di prima, per col == 0 riscrive il valore che dst[x] aveva
            // gia' (nessun cambiamento visibile). Stessi pixel, resa e replay
            // IDENTICI; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
            for (i32 x = 0; x < Framebuffer::WIDTH; ++x) {
                // Parallasse in curva (DECO1 2e): skyline scorre orizzontalmente
                // rispetto alla strada, con wrap sulla larghezza della fonte.
                const i32 tx = skylineTx_[x]; // V9 ∞ giro 26: precalcolato per colonna
                const u32 col = colLut[src[tx]]; // V9 ∞ lv_02 giro 26: lookup diretto (LUT)
                dst[x] = col ? col : dst[x]; // trasparente (idx==0 o alpha nullo): resta com'e'
            }
        } else {
            for (i32 x = 0; x < Framebuffer::WIDTH; ++x) {
                const u32 col = lutCanali[src[skylineTx_[x]]];
                dst[x] = col ? col : dst[x];
            }
        }
    }
}

void Renderer::drawSkylineTransizione(const Sprite& da, const Sprite& a, f32 t) {
    // Andrea 11/11: niente incrocio fra i due skyline (si mischiavano "quasi
    // con una opacita'"). Prima meta': il vecchio sfuma nel cielo; seconda
    // meta': il nuovo appare dal cielo. Stessa posizione di drawSkyline
    // (ancorato all'orizzonte che beccheggia, parallasse): niente salti
    // all'inizio e alla fine della transizione.
    if (t < 0.5f) drawSkyline(da, 1.0f - t * 2.0f);
    else drawSkyline(a, (t - 0.5f) * 2.0f);
}

void Renderer::iniziaTransizioneTema(const TemaColori& da, const Sprite& daSkyline, f32 durataSecondi) {
    temaDa_ = da;                       // tema della tappa che finisce
    dimenticaTabelleColori();
    skylineDa_ = daSkyline;             // skyline della tappa che finisce (foto prima del cambio)
    // temaA_ e' il tema di destinazione (impostato da impostaTema) e resta fisso:
    // aggiornaTransizioneTema porta tema_ da temaDa_ a temaA_. Prima si
    // interpolava verso tema_ stesso, sovrascritto a ogni frame, e la tappa
    // nuova restava con i colori della precedente.
    transizioneDurataS_ = durataSecondi;
    transizioneT_ = 0.0f;
    tema_ = temaA_;
    tema_.cielo = da.cielo;
    temaOltreAttivo_ = false; // il confine e' passato: da qui e' tutto tema nuovo
}

void Renderer::anticipaTransizioneTema(u32 cieloNuovo, Sprite skylineNuovo, f32 durataSecondi) {
    dimenticaTabelleColori();
    temaDa_ = tema_;
    temaA_ = tema_; // il terreno non cambia fino al checkpoint
    temaA_.cielo = cieloNuovo;
    skylineDa_ = skylineSprite_;
    skylineA_ = std::move(skylineNuovo);
    transizioneDurataS_ = durataSecondi;
    transizioneT_ = 0.0f;
    if (durataSecondi <= 0.0f) skylineSprite_ = skylineA_;
}

void Renderer::proseguiTransizioneTema(const TemaColori& nuovo) {
    dimenticaTabelleColori();
    const u32 cielo = tema_.cielo;
    temaA_ = nuovo;
    tema_ = nuovo;
    if (transizioneT_ < 1.0f) tema_.cielo = cielo;
    temaOltreAttivo_ = false; // il confine e' passato
}

void Renderer::prendiTappa(Renderer& r) {
    dimenticaTabelleColori();
    oggettoSprites_ = std::move(r.oggettoSprites_);
    insegne_ = std::move(r.insegne_);
    impostaGalleriaSprites(r.galleriaParete_, r.galleriaLuce_);
    sole_ = r.sole_;
    meteColSx_ = r.meteColSx_;
    meteColDx_ = r.meteColDx_;
    lineaArrivo_ = r.lineaArrivo_;
    stradaOltre_ = nullptr;
}

bool Renderer::aggiornaTransizioneTema(f32 dt) {
    if (transizioneT_ >= 1.0f || transizioneDurataS_ <= 0.0f) {
        transizioneT_ = 1.0f;
        tema_ = temaA_;
        skylineSprite_ = skylineA_; // fine transizione: lo skyline della tappa nuova diventa corrente
        return false;
    }
    transizioneT_ += dt / transizioneDurataS_;
    if (transizioneT_ >= 1.0f) { // gia' da questo frame lo skyline nuovo e' quello corrente
        transizioneT_ = 1.0f;
        skylineSprite_ = skylineA_;
        dimenticaTabelleColori(); // stesso indirizzo, colori nuovi
    }
    // Andrea 11/11: solo lo sfondo fa la dissolvenza (cielo e skyline, vedi
    // drawSkylineTransizione). Terreno, cordoli e acqua sono gia' quelli
    // nuovi: oltre il checkpoint si vedevano gia' coi colori della tappa
    // scelta, quindi qui non si mischiano piu' con i vecchi.
    const TemaColori cieloDa = temaDa_;
    tema_ = temaA_;
    tema_.cielo = coloreACanali(cieloDa.cielo, temaA_.cielo, transizioneT_);
    return transizioneT_ < 1.0f;
}

u32 Renderer::lerpColore(u32 da, u32 a, f32 t) {
    const auto canale = [](u32 c, i32 shift) { return (i32)((c >> shift) & 0xFF); };
    const auto mix = [](i32 x, i32 y, f32 t) { return (i32)(x + (y - x) * t); };
    const i32 ra = canale(da, 16), ga = canale(da, 8), ba = canale(da, 0);
    const i32 rb = canale(a, 16), gb = canale(a, 8), bb = canale(a, 0);
    return 0xFF000000u |
           ((u32)(mix(ra, rb, t) & 0xFF) << 16) |
           ((u32)(mix(ga, gb, t) & 0xFF) << 8) |
           ((u32)(mix(ba, bb, t) & 0xFF));
}

// Oltre queste distanze gli oggetti del paesaggio prendono il primo e il
// secondo tono di lontananza (toni.h), come un cambio di palette.
constexpr f32 LONTANO_1 = 6500.0f, LONTANO_2 = 11000.0f;

// Colore dell'orizzonte: media delle ultime righe piene dello sfondo.
u32 Renderer::coloreOrizzonte() {
    const Sprite& s = skylineSprite_;
    if (s.width <= 0 || s.height <= 0) return tema_.cielo;
    u64 r = 0, g = 0, b = 0, n = 0;
    for (i32 y = s.height * 3 / 4; y < s.height; ++y)
        for (i32 x = 0; x < s.width; ++x) {
            const u8 i = s.pixels[(size_t)y * (size_t)s.width + (size_t)x];
            const u32 c = !s.palette.empty() ? s.palette[i % s.palette.size()] : pal_[s.paletteBase + i];
            if (i == 0 || (c >> 24) == 0) continue;
            r += (c >> 16) & 255; g += (c >> 8) & 255; b += c & 255; ++n;
        }
    return n ? 0xFF000000u | (u32)(r / n) << 16 | (u32)(g / n) << 8 | (u32)(b / n) : tema_.cielo;
}

void Renderer::drawSprites(std::vector<SpriteInstance>& sprites, f32 playerZ, f32 totalLen) {
    if (projs_.empty()) return; // drawRoad deve girare prima (stessa proiezione)
    if (sprites.empty()) return;
    // Ordina per distanza dalla telecamera decrescente (dietro prima). zRel
    // calcolato una volta per sprite (sort + draw) invece di rifare std::fmod
    // a ogni confronto e nel ciclo di disegno. spriteOrd_ riusato (zero alloc).
    // palazzi_profondi (Andrea 20/12): ogni palazzo puo' aggiungere la sua
    // parete laterale come voce a se' (indice negativo), quindi fino al doppio.
    const bool pareti = palazziProfondi_ && !clipGalleria_ && !dentroGalleria_;
    const size_t capienza = pareti ? 2 * sprites.size() : sprites.size();
    if (spriteOrd_.size() < capienza) spriteOrd_.resize(capienza);
    const size_t nSprite = sprites.size();
    // V9 ∞ (23/11, lv_06_desktop giro 33): filtra in spriteOrd_ gli sprite
    // dietro la telecamera (zRel < Z_NEAR), che verrebbero scartati subito dopo:
    // escluderli prima riduce gli elementi da ordinare. Stesso insieme disegnato,
    // stessa resa e replay IDENTICI.
    // V9 ∞ (24/11, lv_02_atomico giro 34): il wrap con fmod serve solo quando
    // z e' fuori da [0, totalLen). Nel caso normale (sprite davanti alla
    // telecamera) z e' gia' in range e std::fmod(z, totalLen) restituisce z
    // esattamente (fmod e' esatto); saltando il passo si risparmiano una
    // chiamata a fmod per sprite, su tutti gli sprite del livello (lv_02 ne ha
    // 3586) a ogni frame. Stesso z, stessa resa e replay IDENTICI.
    // V48 W2 (02/12, Pi 400): `totalLen > 0.0f` e' invariante nel ciclo (parametro
    // by-value, mai scritto): hoistato una volta per evitare il confronto a ogni
    // sprite (migliaia/frame). Stessa condizione, stesso z, resa e replay IDENTICI.
    const bool wrapAttivo = totalLen > 0.0f;
    i32 nVis = 0;
    for (i32 i = 0; i < (i32)nSprite; ++i) {
        f32 z = sprites[i].worldZ - playerZ;
        if (wrapAttivo && (z < 0.0f || z >= totalLen)) {
            z = std::fmod(z, totalLen);
            if (z < 0.0f) z += totalLen;
        }
        if (z >= Road::Z_NEAR) {
            spriteOrd_[nVis++] = {z, i};
            // La parete si ordina al suo capo lontano: copre i palazzi piu'
            // lontani ma resta sotto lampioni e oggetti fra facciata e retro.
            if (pareti && sprites[i].palazzo && sprites[i].sprite)
                spriteOrd_[nVis++] = {z + profonditaPalazzo(sprites[i]), -1 - i};
        }
    }
    // V50 (18/12, Andrea: "elementi che sfarfallano e si trapassano" nelle gare
    // lente): a parita' di profondita' l'ordine dipende ora dalla posizione
    // laterale (fissa per ogni oggetto), non dall'indice nel buffer, che cambia
    // di fotogramma in fotogramma quando entrano o escono oggetti dalla vista.
    std::sort(spriteOrd_.begin(), spriteOrd_.begin() + nVis,
              [&sprites](const auto& a, const auto& b) {
                  if (a.first != b.first) return a.first > b.first;
                  const i32 ia = a.second < 0 ? -1 - a.second : a.second;
                  const i32 ib = b.second < 0 ? -1 - b.second : b.second;
                  if (ia == ib) return a.second < b.second;
                  return sprites[ia].worldX < sprites[ib].worldX;
              });
    // projs_ e' ordinato per worldZ crescente (distanza relativa alla telecamera).
    // V48 W2 (02/12, Pi 400): spriteOrd_ e' ordinato per z decrescente, quindi il
    // lower_bound su projs_ (primo segmento con worldZ >= zRel) scorre solo
    // all'indietro mentre si passa da uno sprite al successivo. Prima veniva
    // rifatta una ricerca binaria O(log DRAW_DIST) per ogni sprite disegnato
    // (centinaia per frame); un cursore che arretra finche' projs_[cursore-1]
    // .worldZ >= zRel trova lo stesso primo indice (worldZ crescente, lower_bound
    // al primo >= zRel, uguaglianze comprese) con lavoro ammortizzato O(1).
    // Stessi segmenti, stesse screenY, resa e replay IDENTICI.
    size_t segCursor = projs_.size();
    i32 nSegnalini = 0;
    // V48 W2 (Pi 400): `pal_` e' una reference const (Palette), non viene toccata
    // disegnando; `pal_[10]`/`pal_[14]` sono invarianti nel ciclo. Hoistati una
    // volta per evitare 2 letture per sprite segnaposto. Stessi colori u32,
    // stessi pixel, resa e replay IDENTICI.
    const u32 palSegno = pal_[10];
    const u32 palRuota = pal_[14];
    for (i32 k = 0; k < nVis; ++k) {
        const auto& o = spriteOrd_[k];
        if (luciViste_ < luciNotte_.size()) fotografaLuci(o.first);
        {
            const SpriteInstance& si = sprites[o.second < 0 ? -1 - o.second : o.second];
            const f32 zq = o.second < 0 ? o.first - profonditaPalazzo(si) : o.first;
            lontano_ = !lontananzaTenue_ || !si.scena || dentroGalleria_ ? 0 : zq > LONTANO_2 ? 2 : zq > LONTANO_1 ? 1 : 0;
            if (lontano_ && !foschiaOk_) { foschia_ = coloreOrizzonte(); foschiaOk_ = true; }
        }
        if (o.second < 0) { // parete laterale di un palazzo (palazzi_profondi)
            drawFiancoPalazzo(sprites[-1 - o.second], o.first - profonditaPalazzo(sprites[-1 - o.second]));
            continue;
        }
        const auto& s = sprites[o.second];
        const f32 zRel = o.first;
        // V9 ∞ (24/11, lv_02_atomico giro 34): qui c'era il controllo
        // `zRel < Road::Z_NEAR`; dal filtro in spriteOrd_ (giro 33 lv_06) tutti
        // gli elementi ordinati hanno z >= Z_NEAR, quindi il test non poteva
        // scattare e si toglie un confronto per sprite disegnato. Stessi sprite,
        // resa e replay IDENTICI.
        // Stessa proiezione della strada: s = depth/z, sx = W/2 + s*(worldX - camX)*W/2.
        f32 scl = Road::DEPTH / zRel;
        const f32 proj = scl * (f32)Framebuffer::WIDTH * 0.5f;
        // Base verticale: screenY del primo segmento con worldZ >= zRel
        // (lo sprite appoggia sulla carreggiata al suo punto di profondita').
        while (segCursor > 0 && projs_[segCursor - 1].worldZ >= zRel) --segCursor;
        if (segCursor >= projs_.size() || projs_[segCursor].screenY < 0.0f) continue; // oltre DRAW_DIST: fuori portata
        f32 cx0, sy;
        puntoStrada(segCursor, zRel, cx0, sy);
        // worldX e' laterale rispetto all'asse della strada: si parte dal centro strada
        // proiettato a quella profondita' (puntoStrada, che include curve e
        // camera), cosi' cartelloni e oggetti seguono le curve invece di restare su una
        // retta.
        f32 sx = cx0 + proj * s.worldX;
        if (!s.sprite) {
            const i32 w = std::max(4, (i32)(26.0f * proj));
            const i32 h = std::max(3, (i32)(18.0f * proj));
            const i32 cx = (i32)sx;
            const i32 cy = (i32)sy;
            fb_.fillRect(cx - w / 2, cy - h, cx + w / 2, cy, pal_[s.paletteBase]);
            fb_.fillRect(cx - w / 4, cy - h + 1, cx + w / 4, cy - h / 2, palSegno);
            fb_.fillRect(cx - w / 2, cy - 2, cx - w / 3, cy + 1, palRuota);
            fb_.fillRect(cx + w / 3, cy - 2, cx + w / 2, cy + 1, palRuota);
            if (s.segnalino && nSegnalini < SEGNALINI_MAX)
                segnalini_[nSegnalini++] = {cx, cy - h, h, s.segnalino, clipGalleria_ && zRel >= clipGalleriaZ_,
                                            dentroGalleria_ ? zRel - (f32)Road::SEG_LEN : 1e30f};
            continue;
        }
        // Scala in pixel: stessa proiezione della strada (proj per unita' mondo)
        // per le unita' mondo di un pixel sprite. Prima si passava scl da solo
        // (~0.001 a distanza): w e h valevano 0 e nessuno sprite compariva mai.
        const f32 scala = proj * SPRITE_WORLD_PX * s.scale;
        if (s.alza > 0.0f) sy -= proj * s.alza; // rivale che salta nell'incidente
        // V48 W2 (Pi 400): clipGalleria_ e' costante per frame; fuori galleria
        // clipAttivo_ resta false (header), evitate 2 scritture membro per sprite.
        // Stesso clip, stessi pixel, resa e replay IDENTICI.
        if (clipGalleria_) {
            clipAttivo_ = zRel >= clipGalleriaZ_;
            if (!clipAttivo_ && dentroGalleria_) tuboZSoglia_ = zRel - (f32)Road::SEG_LEN; // Andrea 19/12
            drawSprite(s, sx, sy, scala);
            clipAttivo_ = false;
            tuboZSoglia_ = 1e30f;
        } else if (dentroGalleria_) {
            // Andrea 19/12: dentro la galleria senza uscita in vista, coperto
            // solo dalle pareti piu' vicine di lui (curve del tubo).
            tuboZSoglia_ = zRel - (f32)Road::SEG_LEN;
            drawSprite(s, sx, sy, scala);
            tuboZSoglia_ = 1e30f;
        } else {
            drawSprite(s, sx, sy, scala);
        }
        if (s.segnalino && nSegnalini < SEGNALINI_MAX) {
            const i32 h = (i32)(s.sprite->height * scala);
            // Andrea 19/12: oltre la bocca della galleria la freccia si ritaglia come l'auto.
            segnalini_[nSegnalini++] = {(i32)sx, (i32)sy - h, h, s.segnalino, clipGalleria_ && zRel >= clipGalleriaZ_,
                                        dentroGalleria_ ? zRel - (f32)Road::SEG_LEN : 1e30f};
        }
    }
    lontano_ = 0;
    if (!luciNotte_.empty()) chiudiLuci();
    for (i32 i = 0; i < nSegnalini; ++i) drawSegnalino(segnalini_[i]);
}

// Palazzi con profondita' (Andrea 20/12, dal video "How OutRun Faked 3D
// Graphics": niente poligoni, solo immagini piatte messe a profondita' diverse).
// La facciata resta lo sprite di sempre a zRel; qui si aggiunge la parete del
// lato strada, che va dalla facciata (zRel) a zRel + PROFONDITA_PALAZZO. I due
// spigoli verticali si proiettano con la stessa formula della strada e la
// parete si riempie colonna per colonna: 1/z interpolato in x (prospettiva
// giusta), base e tetto interpolati in linea retta. La trama e' la facciata
// stessa (finestre che rientrano verso l'orizzonte), scurita come in ombra.
// Solo fuori dalle gallerie; chiave spenta = funzione mai chiamata.
void Renderer::drawFiancoPalazzo(const SpriteInstance& s, f32 zRel) {
    const Sprite* sp = s.sprite;
    if (!sp || sp->width <= 0 || sp->height <= 0) return;
    // Stessa base di drawSprites: primo segmento con worldZ >= z.
    auto primo = [this](f32 z) {
        return (size_t)(std::lower_bound(projs_.begin(), projs_.end(), z,
                                         [](const Road::ProjectedSeg& p, f32 v) { return p.worldZ < v; }) -
                        projs_.begin());
    };
    const size_t seg = primo(zRel);
    if (seg >= projs_.size() || projs_[seg].screenY < 0.0f) return;
    const f32 profondita = profonditaPalazzo(s);
    const f32 zF = zRel + profondita;
    const size_t j = primo(zF);
    if (j >= projs_.size()) return; // spigolo lontano oltre la vista
    const f32 proj = Road::DEPTH / zRel * (f32)Framebuffer::WIDTH * 0.5f;
    f32 cxN, sy, cxF, syF; // facciata e retro, stessi punti di drawSprites
    puntoStrada(seg, zRel, cxN, sy);
    puntoStrada(j, zF, cxF, syF);
    const f32 sx = cxN + proj * s.worldX;
    const f32 scala = proj * SPRITE_WORLD_PX * s.scale;
    const f32 lato = s.worldX < 0.0f ? -1.0f : 1.0f;
    // Andrea 20/12 sera ("questa profondita' non e' buona, sembra troppo
    // flat"): lo spigolo e' quello vero del muro a terra (prima colonna piena
    // nell'ultima riga), non il bordo trasparente dello sprite ne' la gronda che
    // sporge: niente fessura tra muro e facciata. Andrea 29/12 ("qua c'e un
    // buco"): vale per tutti i palazzi, anche obj_edificio_* ha una colonna vuota.
    i32 margine = 0;
    const size_t rigaTerra = (size_t)(sp->height - 1) * (size_t)sp->width;
    while (margine < sp->width / 2 &&
           sp->pixels[rigaTerra + (size_t)(lato < 0.0f ? sp->width - 1 - margine : margine)] == 0)
        ++margine;
    const f32 metaMondo = (0.5f * (f32)sp->width - (f32)margine) * SPRITE_WORLD_PX * s.scale;
    const f32 xe = s.worldX - lato * metaMondo; // spigolo verso la strada (unita' mondo)
    const f32 projF = Road::DEPTH / zF * (f32)Framebuffer::WIDTH * 0.5f;
    const f32 xN = sx - lato * (0.5f * (f32)sp->width - (f32)margine) * scala;
    const f32 xF = cxF + projF * xe;
    // La parete si vede solo se lo spigolo lontano sta piu' verso il centro.
    if (lato < 0.0f ? xF <= xN + 0.5f : xF >= xN - 0.5f) return;
    const f32 hN = (f32)sp->height * scala;
    const f32 hF = hN * zRel / zF;
    const f32 baseN = sy, baseF = syF;
    if (baseF < 0.0f) return;
    const f32 invN = 1.0f / zRel, invF = 1.0f / zF;
    // Distanza laterale della parete dalla telecamera (unita' mondo), per la luce.
    const f32 latoMondo = std::max(1.0f, std::abs(projs_[seg].worldX + xe));
    // Colonne di facciata che coprono la profondita' della parete.
    const f32 texProf = std::min((f32)sp->width, profondita / (SPRITE_WORLD_PX * s.scale));
    const bool palettePropria = !sp->palette.empty();
    const i32 nPal = (i32)sp->palette.size();
    const u32* palRaw = pal_.dati();
    const f32 dx = xF - xN;
    i32 xa = (i32)std::floor(std::min(xN, xF));
    i32 xb = (i32)std::ceil(std::max(xN, xF));
    xa = std::max(xa, 0);
    xb = std::min(xb, Framebuffer::WIDTH - 1);
    u32* fb = fb_.data();
    // Gronda: dove finisce il muro nella colonna dello spigolo vero; sopra,
    // se la facciata ha il tetto a falde, la falda laterale vista di fianco:
    // una fascia del colore del tetto alta quanto il colmo, piu' scura.
    i32 tettoGronda = 0, tettoPicco = 0;
    u32 coloreTetto = 0;
    auto colore = [&](i32 cx, i32 r) -> u32 {
        const u8 i0 = sp->pixels[(size_t)r * (size_t)sp->width + (size_t)cx];
        if (i0 == 0) return 0u;
        return !sp->palette.empty() ? sp->palette[i0 % (i32)sp->palette.size()] : pal_.dati()[(s.paletteBase + i0) & 255];
    };
    if (s.fiancoPiatto) {
        const i32 cx = lato < 0.0f ? sp->width - 1 - margine : margine;
        const u32 muro = colore(cx, sp->height - 1); // muro a terra
        auto luma = [](u32 c) { return (i32)((c >> 16) & 255) + (i32)((c >> 8) & 255) + (i32)(c & 255); };
        // Tegola: rossiccia e ben piu' scura del muro.
        auto tegola = [&](u32 c) {
            return c != 0u && (i32)((c >> 16) & 255) > (i32)(c & 255) + 20 && luma(c) * 10 < luma(muro) * 7;
        };
        tettoGronda = 0;
        while (tettoGronda < sp->height && colore(cx, tettoGronda) == 0u) ++tettoGronda;
        while (tettoGronda < sp->height - 1 && tegola(colore(cx, tettoGronda))) ++tettoGronda;
        // Colore del tetto: la tegola piu' frequente sopra la gronda.
        i32 conta[2] = {0, 0};
        u32 cand[2] = {0u, 0u};
        tettoPicco = tettoGronda;
        for (i32 c = 0; c < sp->width; ++c)
            for (i32 r = 0; r < tettoGronda; ++r) {
                const u32 v = colore(c, r);
                if (v == 0u) continue;
                tettoPicco = std::min(tettoPicco, r);
                if (!tegola(v)) continue;
                const i32 q = v == cand[0] || cand[0] == 0u ? 0 : (v == cand[1] || cand[1] == 0u ? 1 : -1);
                if (q < 0) continue;
                cand[q] = v;
                ++conta[q];
            }
        coloreTetto = conta[0] >= conta[1] ? cand[0] : cand[1];
    }
    // V51 U3 (21/12): tx cresce in modo monotono lungo la parete; quando piu'
    // colonne di schermo cadono sullo stesso texel, tyTetto e il primo colore
    // pieno sono identici (dipendono solo da tx, non da y/top/luce). Si
    // riusano senza riscandire la colonna della texture. Stessi pixel.
    i32 txPrecCol = -1;
    i32 tyTettoPrecCol = 0;
    u32 ultimoStartPrec = 0;
    for (i32 x = xa; x <= xb; ++x) {
        const f32 t = std::clamp(((f32)x + 0.5f - xN) / dx, 0.0f, 1.0f);
        const f32 z = 1.0f / (invN + (invF - invN) * t);
        const f32 prof = (z - zRel) / profondita; // 0 facciata .. 1 retro
        i32 tx = margine + (i32)(prof * texProf);
        tx = std::clamp(tx, 0, sp->width - 1);
        if (lato < 0.0f) tx = sp->width - 1 - tx; // palazzo a sinistra: spigolo destro
        const f32 base = baseN + (baseF - baseN) * t;
        const f32 alto = hN + (hF - hN) * t;
        const f32 top = base - alto;
        if (alto < 1.0f) continue;
        i32 ya = std::max(0, (i32)std::ceil(top));
        const i32 yb = std::min(Framebuffer::HEIGHT - 1, (i32)base);
        const f32 passoV = (f32)sp->height / alto;
        // Andrea 20/12 ("la luce dei palazzi sia realistica: quando sono
        // affiancato all'edificio dovrebbe essere normale"): la parete prende
        // luce secondo l'angolo con cui la si guarda (legge del coseno, luce
        // che viene dal punto di vista, come i fari e l'illuminazione della
        // strada). Vista di fronte, quando l'auto le e' accanto, ha il colore
        // pieno; vista di taglio, lontana davanti, e' in ombra (fino a ~2/5).
        // cos = distanza laterale / distanza dal punto della parete.
        const f32 cosV = latoMondo / std::sqrt(latoMondo * latoMondo + z * z);
        u32 luce = (u32)std::clamp(100.0f + 156.0f * cosV, 100.0f, 256.0f);
        // Andrea 29/12: con il sole del livello la parete e' in luce o in ombra
        // secondo il lato; l'angolo di vista conta ancora, ma meno.
        if (sole_.lato != 0 && !s.fiancoPiatto)
            luce = (u32)(lato == (f32)sole_.lato ? 128.0f + 60.0f * cosV : 214.0f + 42.0f * cosV);
        if (std::abs((f32)x + 0.5f - xN) < 1.0f) luce = luce * 3 / 4; // spigolo
        if (luce > 256u) luce = 256u;
        // Viale (fiancoPiatto): il fianco resta sempre un piano diverso dalla
        // facciata, piu' scuro, cosi' il volume si legge anche da vicino.
        if (s.fiancoPiatto) luce = luce * 190u >> 8;
        const i32 gOmbra = gradinoOmbra(luce);
        if (coloreTetto != 0u && tettoPicco < tettoGronda) {
            const f32 yGronda = top + (f32)tettoGronda * alto / (f32)sp->height;
            const f32 hFalda = (f32)(tettoGronda - tettoPicco) * alto / (f32)sp->height;
            const i32 y0 = std::max(0, (i32)std::ceil(yGronda - hFalda));
            const i32 y1 = std::min(Framebuffer::HEIGHT - 1, (i32)std::ceil(yGronda) - 1);
            const u32 lt = luce * 7u / 8u;
            for (i32 y = y0; y <= y1; ++y) {
                // Tegole a righe alterne, colmo scuro in cima.
                const u32 k = y == y0 ? lt * 5u / 8u : (((y - y0) & 1) ? lt : lt * 7u / 8u);
                fb[(size_t)y * Framebuffer::WIDTH + (size_t)x] = tonoOmbra(coloreTetto, gradinoOmbra(k));
            }
        }
        // Andrea 20/12 ("buchi, parti mancanti"): i pixel trasparenti dentro la
        // facciata (finestre vuote, retinature) bucavano la parete. Ora la
        // trasparenza conta solo sopra il tetto: dal primo texel pieno della
        // colonna in giu' un texel vuoto prende il colore pieno appena sopra.
        // Il tetto si cerca dalla cima della colonna, anche se e' fuori schermo.
        i32 tyTetto;
        u32 ultimo;
        if (tx == txPrecCol) {
            tyTetto = tyTettoPrecCol;
            ultimo = ultimoStartPrec;
        } else {
            tyTetto = 0;
            while (tyTetto < sp->height && sp->pixels[(size_t)tyTetto * (size_t)sp->width + (size_t)tx] == 0) ++tyTetto;
            if (tyTetto >= sp->height) { txPrecCol = tx; tyTettoPrecCol = tyTetto; ultimoStartPrec = 0; continue; } // colonna tutta vuota
            if (s.fiancoPiatto) tyTetto = std::max(tyTetto, tettoGronda);
            if (tyTetto >= sp->height) { txPrecCol = tx; tyTettoPrecCol = tyTetto; ultimoStartPrec = 0; continue; }
            ultimo = 0;
            for (i32 r = tyTetto; r < sp->height; ++r) { // colore di partenza: primo texel pieno
                const u8 i0 = sp->pixels[(size_t)r * (size_t)sp->width + (size_t)tx];
                if (i0 == 0) continue;
                const u32 c0 = palettePropria ? sp->palette[i0 % nPal] : palRaw[(s.paletteBase + i0) & 255];
                if ((c0 >> 24) != 0) { ultimo = c0; break; }
            }
            txPrecCol = tx;
            tyTettoPrecCol = tyTetto;
            ultimoStartPrec = ultimo;
        }
        if (tyTetto >= sp->height) continue;
        if (ultimo == 0) continue;
        // V51 U3 (21/12): parete vicina, piu' righe di schermo che texel della
        // colonna. ty cresce con y (passoV > 0), quindi righe consecutive
        // ricadono spesso sullo stesso texel: fra due visite dello stesso ty non
        // viene visitato nessun altro texel, ultimo non cambia e il colore
        // scritto e' identico. Si tiene il colore dell'ultima riga e si riscrive
        // senza rifare lettura di palette, test di alpha e i tre prodotti di
        // luce. Stessi pixel, stesso replay.
        i32 tyPrec = -1;
        u32 cPrec = 0;
        for (i32 y = ya; y <= yb; ++y) {
            i32 ty = (i32)(((f32)y + 0.5f - top) * passoV);
            ty = std::clamp(ty, 0, sp->height - 1);
            if (ty < tyTetto) continue; // cielo sopra il tetto
            if (ty == tyPrec) {
                fb[(size_t)y * Framebuffer::WIDTH + (size_t)x] = cPrec;
                continue;
            }
            tyPrec = ty;
            const u8 idx = sp->pixels[(size_t)ty * (size_t)sp->width + (size_t)tx];
            u32 c = idx == 0 ? 0u : (palettePropria ? sp->palette[idx % nPal] : palRaw[(s.paletteBase + idx) & 255]);
            if ((c >> 24) == 0) c = ultimo; else ultimo = c;
            if (lontano_) c = tonoLontano(c, foschia_, lontano_);
            cPrec = tonoOmbra(c, gOmbra);
            fb[(size_t)y * Framebuffer::WIDTH + (size_t)x] = cPrec;
        }
    }
}

void Renderer::drawSegnalino(const Segnalino& e) {
    // Freccia (7 px, bordo nero) del colore dell'auto sopra il tetto del
    // rivale. Solo pixel pieni.
    // Auto gia' a fianco (base sotto lo schermo): niente freccia sospesa sull'erba.
    if (e.y < 4 || e.y + e.h >= Framebuffer::HEIGHT) return;
    const i32 punta = e.y - 2 - std::min(4, e.h / 6); // stacco dal tetto, cresce un poco da vicino
    if (e.clip || e.sogliaTubo < 1e29f) {
        // Andrea 19/12 ("il triangolo dei rivali si vede da dentro la galleria"):
        // la freccia si ritaglia come l'auto: oltre la bocca solo dentro la
        // bocca, nel tubo non sopra le pareti piu' vicine del rivale.
        auto riga = [this, &e](i32 x0, i32 x1, i32 y, u32 c) {
            for (i32 x = x0; x <= x1; ++x) {
                if (e.clip ? fuoriBocca(x, y)
                           : (inTubo(x, y) && tuboZ_[(size_t)y * Framebuffer::WIDTH + (size_t)x] < e.sogliaTubo)) continue;
                fb_.put(x, y, c);
            }
        };
        for (i32 r = 0; r <= 5; ++r) riga(e.x - std::min(r, 4), e.x + std::min(r, 4), punta + 1 - r, 0xFF000000u);
        for (i32 r = 0; r <= 3; ++r) riga(e.x - r, e.x + r, punta - r, e.colore);
        return;
    }
    for (i32 r = 0; r <= 5; ++r) // bordo nero: la freccia allargata di 1 px
        fb_.hline(e.x - std::min(r, 4), e.x + std::min(r, 4), punta + 1 - r, 0xFF000000u);
    for (i32 r = 0; r <= 3; ++r)
        fb_.hline(e.x - r, e.x + r, punta - r, e.colore);
}

void Renderer::drawSprite(const SpriteInstance& s, f32 screenX, f32 screenY, f32 scale) {
    if (!s.sprite) return;
    i32 w = (i32)(s.sprite->width * scale);
    i32 h = (i32)(s.sprite->height * scale);
    if (w <= 0 || h <= 0) return;
    i32 x0 = (i32)screenX - w / 2;
    i32 y0 = (i32)screenY - h;
    const bool palettePropria = !s.sprite->palette.empty();
    const i32 nPalette = (i32)s.sprite->palette.size();
    // Ritaglio allo schermo: da vicino lo sprite puo' essere molto piu' grande del
    // framebuffer, e senza ritaglio il ciclo scorrerebbe pixel invisibili.
    i32 syIni = y0 < 0 ? -y0 : 0;
    const i32 syFin = (y0 + h > Framebuffer::HEIGHT) ? Framebuffer::HEIGHT - y0 : h;
    i32 sxIni = x0 < 0 ? -x0 : 0;
    i32 sxFin = (x0 + w > Framebuffer::WIDTH) ? Framebuffer::WIDTH - x0 : w;
    if (clipAttivo_) { // oltre l'uscita della galleria: solo dentro la bocca
        syIni = std::max(syIni, clipGy0_ - y0);
        sxIni = std::max(sxIni, clipGx0_ - x0);
        sxFin = std::min(sxFin, clipGx1_ + 1 - x0);
    }
    if (sxFin <= sxIni || syFin <= syIni) return;
    // V9 ∞ (20/11, lv_05_spray giro 24): clipAttivo_ e dentroGalleria_ sono
    // costanti per tutto drawSprite. inTubo() rifarebbe a ogni pixel opaque i
    // controlli di bounds (scrX/screenYRow sono gia' ritagliati al framebuffer
    // qui sopra, dunque sempre in range) e il prodotto y*WIDTH. Precalcolo qui
    // la condizione e, per riga, la base della tabella tubo_: il testo per pixel
    // diventa un solo accesso indicizzato. Stessi pixel ritagliati, stessa resa.
    // Andrea 19/12: anche lo sprite dentro la galleria (tuboZSoglia_ finita)
    // passa dal ramo del tubo, coperto solo da pareti piu' vicine.
    const bool clipTubo = (clipAttivo_ || tuboZSoglia_ < 1e29f) && dentroGalleria_;
    const f32 sogliaTubo = clipAttivo_ ? 1e30f : tuboZSoglia_;
    const i32 sw = s.sprite->width;
    const i32 sh = s.sprite->height;
    const u8* px = s.sprite->pixels.data();
    const u32* spPal = palettePropria ? s.sprite->palette.data() : nullptr;
    // V9 ∞ (19/11, lv_04_cromo giro 23): offset di palette e puntatore ai colori
    // del motore sono costanti in tutto drawSprite. Portarli in locali evita di
    // rileggere il membro s.paletteBase e di passare per operator[] a ogni texel
    // campionato nel loop piu' caldo. La maschera &255 resta identica a quella di
    // Palette::operator[], quindi indici, immagine e replay non cambiano.
    const i32 palBase = s.paletteBase;
    const u32* const palRaw = pal_.dati();
    // V9 ∞ (20/11, lv_06_desktop giro 24): la tabella di lookup 256 voci viene
    // costruita solo quando cambia la configurazione della palette. Ogni voce
    // contiene esattamente il colore che restituiva coloreIdx(idx): palette RGBA
    // di proprieta' dello sprite (cartelloni sponsor, `idx % nPalette`) oppure
    // palette del motore con indice 0 trasparente (`palRaw[(palBase+idx)&255]`).
    // Il loop piu' caldo fa cosi' una sola lettura in tabella per texel, senza
    // ramo `if (spPal)`, modulo e maschera. Stessi colori, stessa immagine,
    // replay identico. La palette del motore e' `const` (contenuti statici).
    if (colLutPal_ != spPal || colLutBase_ != palBase || colLutNPal_ != nPalette || colLutLontano_ != lontano_) {
        colLutLontano_ = lontano_;
        colLutPal_ = spPal;
        colLutBase_ = palBase;
        colLutNPal_ = nPalette;
        for (i32 idx = 0; idx < 256; ++idx)
            colLut_[idx] = spPal ? spPal[idx % nPalette]
                                 : (idx == 0 ? 0u : palRaw[(palBase + idx) & 255]);
        if (lontano_)
            for (i32 idx = 0; idx < (spPal ? std::min(256, nPalette) : 256); ++idx)
                if (colLut_[idx] >> 24) colLut_[idx] = tonoLontano(colLut_[idx], foschia_, lontano_);
    }
    const u32* const colLut = colLut_;
    // V9 ∞ (19/11, lv_04_cromo): ty e' costante dentro una riga schermo, quindi
    // l'indirizzo della riga sorgente (ty * sw) si calcola una volta per riga
    // invece di una moltiplicazione a ogni texel campionato. Stessi indici,
    // stessa immagine. rigaTex punta alla riga della riga schermo corrente.
    const u8* rigaTex = px;
    // V9 ∞ (19/11, lv_02 atomico): tx0/tx1 (e lo specchio) dipendono solo
    // dalla colonna schermo sx, non dalla riga sy. Precalcolarli una volta per
    // colonna invece che per pixel elimina due divisioni a 64 bit per pixel;
    // gli indici restano identici riga per riga, quindi l'immagine non cambia.
    // nCol <= WIDTH (sxIni/sxFin sono ritagliati allo schermo, al piu' WIDTH).
    const i32 nCol = sxFin - sxIni;
    // V9 ∞ (23/11, lv_04_cromo giro 32): `specchia` e' costante per tutto lo
    // sprite, non dipende dalla colonna.
    const bool specchia = s.specchia;
    // V9 ∞ (23/11, lv_04_cromo giro 32): tx1 della colonna c e' esattamente lo
    // stesso valore di tx0 della colonna c+1, ((sxIni+c+1)*sw)/w. Prima la
    // divisione a 64 bit veniva rifatta due volte per colonna (2*nCol divisioni,
    // e qui si disegnano fino a 450 cartelloni); calcolandola una volta per
    // colonna (nCol+1 divisioni) e riutilizzando il valore come tx0 della
    // colonna dopo si dimezzano le divisioni. txNext viene preso prima delle
    // correzioni `tx1<=tx0` e dello specchio, quindi tutti i tx0/tx1 restano gli
    // stessi: stessi texel campionati, resa e replay IDENTICI.
    // W2 ∞ (28/11, Pi 400): il cast a 64 bit forzava una divisione a 64 bit per
    // colonna/riga. sxIni e sw sono entrambi >= 0 e il prodotto e' limitato alle
    // dimensioni schermo (<= 320 colonne) per la larghezza di uno sprite (pochi
    // centinaia di pixel): sta sempre in i32. Stessa divisione intera (troncata
    // verso zero, operandi non negativi) -> stessi indici, resa e replay IDENTICI;
    // su ARM/Pi 400 la divisione a 32 bit e' molto piu' economica di quella a 64.
    // V48 W2 (29/11, Pi 400): `sxIni * sw` non dipende dalla colonna c: prima
    // veniva ricalcolato come parte di `(sxIni + c + 1) * sw` a ogni colonna.
    // Lo calcolo una volta in `sxSwBase` e scrivo il numeratore come
    // `sxSwBase + (c + 1) * sw`: stessa somma intera ( operandi non negativi e
    // limitati a riga*larghezza sprite, senza overflow), stessa divisione intera
    // troncata, stessi tx0/tx1 -> stessi texel, resa e replay IDENTICI.
    const i32 sxSwBase = sxIni * sw;
    // V51 U3 (21/12): tx1 della colonna c e' (sxIni+c+1)*sw/w, divisione intera
    // di un numeratore che cresce di sw a ogni colonna. Ogni sprite paga una
    // divisione per colonna (fino a 320) anche se largo pochi pixel; su ARM e'
    // la voce piu' cara del precalcolo. La divisione con resto di partenza si
    // scompone una volta (sw = qCol*w + rCol, resto < w) e le colonne avanzano
    // di qCol con un solo riporto quando il resto raggiunge w: stessi
    // quozienti della divisione intera troncata (operandi non negativi, stessi
    // limiti i32 di prima), stessi tx0/tx1 -> colCamp_ identico, texel,
    // pixel e replay IDENTICI.
    i32 txNext = sxSwBase / w;
    i32 restoCol = sxSwBase - txNext * w;
    const i32 qCol = sw / w;
    const i32 rCol = sw - qCol * w;
    if (specchia) {
        for (i32 c = 0; c < nCol; ++c) {
            i32 tx0 = txNext;
            txNext += qCol;
            restoCol += rCol;
            if (restoCol >= w) { restoCol -= w; ++txNext; }
            i32 tx1 = txNext;
            if (tx1 <= tx0) tx1 = tx0 + 1;
            const i32 t0 = sw - tx1;
            tx1 = sw - tx0;
            tx0 = t0;
            // V9 ∞ lv_03_foglie (giro 23): tutti i valori per-colonna in un solo
            // record contiguo (tx0/tx1 mirrorati, texel centrale, flag area>1).
            // Stessi valori di prima, solo raggruppati per migliorare la localita'
            // di cache nel loop colonna qui sotto.
            // V48 W2 (29/11): `largh = tx1 - tx0` (dopo l'eventuale specchio, dove
            // la differenza resta identica perche' e' la stessa sottrazione coi due
            // estremi scambiati) veniva ricalcolato a ogni pixel trasparente nel ramo
            // di ricerca del texel pieno. Calcolato una volta per colonna qui: stesso
            // intero, stessi indici di ricerca, resa e replay IDENTICI.
            colCamp_[c] = { tx0, tx1, (tx0 + tx1) / 2, tx1 - tx0, tx1 - tx0 > 1 };
        }
    } else {
        for (i32 c = 0; c < nCol; ++c) {
            i32 tx0 = txNext;
            txNext += qCol;
            restoCol += rCol;
            if (restoCol >= w) { restoCol -= w; ++txNext; }
            i32 tx1 = txNext;
            if (tx1 <= tx0) tx1 = tx0 + 1;
            colCamp_[c] = { tx0, tx1, (tx0 + tx1) / 2, tx1 - tx0, tx1 - tx0 > 1 };
        }
    }
    i32 screenYRow = y0 + syIni;
    u32* riga = fb_.data() + (size_t)screenYRow * Framebuffer::WIDTH;
    // V9 ∞ lv_05_spray (giro 24): base della riga di tubo_ calcolata una volta
    // per riga schermo (screenYRow e' costante nel ciclo colonna sottostante).
    const u8* tuboRiga = clipTubo ? (tubo_.data() + (size_t)screenYRow * Framebuffer::WIDTH) : nullptr;
    const f32* tuboZRiga = clipTubo ? (tuboZ_.data() + (size_t)screenYRow * Framebuffer::WIDTH) : nullptr;
    // V9 ∞ (23/11, lv_03_foglie giro 33): ty1 della riga sy e' esattamente lo stesso
    // valore di ty0 della riga sy+1, ((sy+1)*sh)/h. Prima la divisione a 64 bit
    // veniva rifatta due volte per riga (2*(syFin-syIni) divisioni, e qui si
    // disegnano fino a centinaia di righe per sprite); calcolandola una volta per
    // riga (syFin-syIni+1 divisioni) e riutilizzandola come ty0 della riga dopo si
    // dimezzano le divisioni. tyNext viene preso prima della correzione `ty1<=ty0`,
    // quindi tutti i ty0/ty1 restano identici: stessi texel, resa e replay IDENTICI.
    // W2 ∞ (28/11, Pi 400): come per le colonne, il prodotto sy*sh e' sempre >= 0
    // e limitato alle righe schermo per l'altezza di uno sprite: sta in i32.
    // Divisione a 32 bit invece che a 64 (piu' economica su ARM), stessi indici.
    // V48 W2 (30/11, Pi 400): come per le colonne, il numeratore
    // `(sy+1)*sh` si ottiene sommando `sh` al numeratore `sy*sh` della riga
    // precedente: stessa somma intera, stessa divisione intera troncata,
    // stessi ty0/ty1 -> stessi texel, resa e replay IDENTICI. Evita una
    // many i32 per riga di ogni sprite disegnato.
    i32 sySh = syIni * sh;
    // V51 U3 (21/12): stessa scomposizione della divisione usata per le colonne,
    // qui per ty(sy) = (syIni+sy)*sh/h: sh = qRiga*h + rRiga, il quoziente
    // avanza di qRiga a ogni riga e il resto di rRiga con un solo riporto.
    // Stessa divisione intera troncata (operandi non negativi, stessi limiti
    // i32), stessi ty0/ty1 -> stessi texel, pixel e replay IDENTICI.
    i32 tyNext = sySh / h;
    i32 restoRiga = sySh - tyNext * h;
    const i32 qRiga = sh / h;
    const i32 rRiga = sh - qRiga * h;
    for (i32 sy = syIni; sy < syFin; ++sy, ++screenYRow, riga += Framebuffer::WIDTH,
             tuboRiga = clipTubo ? tuboRiga + Framebuffer::WIDTH : nullptr,
             tuboZRiga = clipTubo ? tuboZRiga + Framebuffer::WIDTH : nullptr) {
        // Righe sorgente coperte da questo pixel schermo: [ty0, ty1).
        const i32 ty0 = tyNext;
        tyNext += qRiga;
        restoRiga += rRiga;
        if (restoRiga >= h) { restoRiga -= h; ++tyNext; }
        i32 ty1 = tyNext;
        if (ty1 <= ty0) ty1 = ty0 + 1;
        const i32 ty = (ty0 + ty1) / 2;
        rigaTex = px + (size_t)ty * sw; // V9 ∞ lv_04_cromo: una riga sorgente per riga schermo
        // V9 ∞ (19/11, lv_02_atomico giro 23): la base della ricerca del texel
        // pieno (px + ty0*sw) dipende solo dalla riga schermo, non dalla colonna.
        // Prima veniva ricalcolata (moltiplicazione 64 bit) dentro il ciclo delle
        // colonne a ogni pixel trasparente; qui si calcola una volta per riga.
        // Stessi indici campionati (rx su [tx0,tx1), ry su [ty0,ty1)), stessa resa.
        const u8* rigaCercaBase = px + (size_t)ty0 * sw;
        // V9 ∞ (19/11, lv_03_foglie): sxIni/sxFin e syIni/syFin sono gia'
        // ritagliati al framebuffer, quindi fb_.put() rifarebbe due controlli
        // di bounds per pixel. Scrivo direttamente nella riga gia' calcolata:
        // stessi pixel, stessa resa, indirizzo many-pixel-per-row una volta sola.
        // V9 ∞ (19/11, lv_04_cromo giro 22): puntatore riga e y schermo avanzano
        // per incremento invece di (y0 + sy) * WIDTH a ogni riga; stessi indici.
        // V9 ∞ (19/11, lv_03_foglie giro 22): ty0/ty1 dipendono solo dalla riga
        // schermo sy, non dalla colonna sx. Il termine "ty1 - ty0 > 1" della
        // condizione di ricerca del texel pieno e' quindi invariante nel ciclo
        // sottostante: lo calcolo una volta qui invece che a ogni pixel.
        // Stessi indici campionati, stessa immagine, replay identico.
        const bool cercaRiga = ty1 - ty0 > 1;
        // V9 ∞ (19/11, lv_06_desktop giro 22): colonna schermo e destinazione
        // avanzano per incremento invece di sommare sxIni ogni pixel e
        // ricalcolare x0 + sx; stessa colonna, stessa scrittura.
        // V9 ∞ (19/11, lv_01_neon giro 23): puntatori alle tabelle per-colonna
        // invece dell'indice c, stessi valori/ordine e stessa resa.
        // V9 ∞ lv_03_foglie (giro 23): un solo puntatore alla tabella di record
        // per-colonna invece di quattro puntatori ad array separati: tutti i
        // campi della colonna restano vicini in cache, stessi valori e ordine.
        // V48 W2 (04/12, Pi 400): clipTubo e' costante per tutta drawSprite. Nel
        // caso comune (fuori galleria, clipTubo==false) il test `clipTubo &&
        // tuboRiga[scrX]` era un branch per pixel opaco mai preso; si sdoppia il
        // loop colonna: ramo clipTubo identico a prima, ramo no-clip senza quel
        // test. Stessi pixel, resa e replay IDENTICI. Nessuna costante gameplay;
        // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        if (clipTubo) {
            const ColCamp* pCol = colCamp_;
            for (i32 scrX = x0 + sxIni, scrEnd = scrX + nCol; scrX < scrEnd; ++scrX, ++pCol) {
                u32 col = colLut[rigaTex[pCol->txMid]]; // V9 ∞ lv_06_desktop: lookup diretto
                // V48 W2 (29/11, Pi 400): `(col >> 24) == 0` dipende solo da `col`
                // e veniva rivalutato fino a quattro volte per pixel (nel test del
                // ramo di ricerca, nelle due condizioni dei cicli di ricerca e nel
                // `continue` finale). Lo calcolo una volta in `trasp` e lo aggiorno
                // solo quando `col` cambia dentro la ricerca: stesso valore in ogni
                // punto, stessi rami, stessi texel, resa e replay IDENTICI.
                bool trasp = (col >> 24) == 0;
                // V9 ∞ (20/11, lv_03_foglie giro 24): tx0/tx1 si leggono solo nel
                // ramo di ricerca del texel pieno (pixel trasparente di sprite
                // rimpicciolito); prima venivano caricati a ogni colonna anche col
                // texel centrale opaco, quando il ramo non serviva. Stessi indici,
                // stessa immagine, replay identico.
                // Sprite rimpicciolito: un pixel schermo copre piu' texel. Se il
                // texel centrale e' trasparente si cerca un texel pieno nel resto
                // dell'area, cosi' i dettagli sottili (il fusto di un palo largo 2 px
                // in uno sprite da 32) non spariscono a intermittenza quando la
                // larghezza a schermo cambia di frame in frame. Da vicino (area di
                // 1 texel) il risultato e' identico al campionamento semplice.
                if (trasp && (pCol->cerca || cercaRiga)) { // V9 ∞ lv_05_spray: area colonna precalcolata
                    // V9 ∞ (19/11, lv_02_atomico giro 22): la riga sorgente parte da
                    // ty0 e avanza di sw a ogni ry, invece di ricalcolare ry*sw con
                    // una moltiplicazione a 64 bit per riga. Stessi indici campionati
                    // (rx su [tx0,tx1), ry su [ty0,ty1)), stessa immagine.
                    // V9 ∞ (giro 23): la base e' gia' pronta da rigaCercaBase (calcolata
                    // una volta per riga schermo fuori dal ciclo colonna).
                    // V9 ∞ (19/11, lv_05_spray giro 23): i texel dell'area di ricerca
                    // si leggono con un puntatore che avanza di 1 per colonna e di sw
                    // per riga, invece di indicizzare rigaCerca[rx] a ogni campione.
                    // Stesso ordine di texel (rx su [tx0,tx1), ry su [ty0,ty1)),
                    // stessi colori, stessa immagine e replay identico.
                    const i32 tx0 = pCol->tx0;
                    const i32 largh = pCol->largh; // V48 W2 (29/11): precalcolato per colonna (identico a tx1-tx0)
                    const u8* pCerca = rigaCercaBase + tx0;
                    const u8* fineRiga = pCerca + largh; // V9 ∞ lv_03_foglie giro 24: avanza con pCerca
                    for (i32 ry = ty0; trasp && ry < ty1; ++ry, pCerca += sw, fineRiga += sw) {
                        for (const u8* q = pCerca; trasp && q < fineRiga; ++q) {
                            col = colLut[*q]; // V9 ∞ lv_06_desktop: lookup diretto
                            trasp = (col >> 24) == 0;
                        }
                    }
                }
                if (trasp) continue; // trasparente (canale alpha nullo)
                if (tuboRiga[scrX] && tuboZRiga[scrX] < sogliaTubo) continue; // dietro la parete (V9 ∞ lv_05_spray; Andrea 19/12 per distanza)
                riga[scrX] = col; // V9 ∞ lv_03_foglie (bounds gia' garantiti dal clip)
            }
        } else {
            const ColCamp* pCol = colCamp_;
            for (i32 scrX = x0 + sxIni, scrEnd = scrX + nCol; scrX < scrEnd; ++scrX, ++pCol) {
                u32 col = colLut[rigaTex[pCol->txMid]]; // V9 ∞ lv_06_desktop: lookup diretto
                bool trasp = (col >> 24) == 0;
                if (trasp && (pCol->cerca || cercaRiga)) { // V9 ∞ lv_05_spray: area colonna precalcolata
                    const i32 tx0 = pCol->tx0;
                    const i32 largh = pCol->largh; // V48 W2 (29/11): precalcolato per colonna (identico a tx1-tx0)
                    const u8* pCerca = rigaCercaBase + tx0;
                    const u8* fineRiga = pCerca + largh; // V9 ∞ lv_03_foglie giro 24: avanza con pCerca
                    for (i32 ry = ty0; trasp && ry < ty1; ++ry, pCerca += sw, fineRiga += sw) {
                        for (const u8* q = pCerca; trasp && q < fineRiga; ++q) {
                            col = colLut[*q]; // V9 ∞ lv_06_desktop: lookup diretto
                            trasp = (col >> 24) == 0;
                        }
                    }
                }
                if (trasp) continue; // trasparente (canale alpha nullo)
                riga[scrX] = col; // V9 ∞ lv_03_foglie (bounds gia' garantiti dal clip)
            }
        }
    }
}

const Sprite* Renderer::risolviPosa(i32 posa, bool& specchia, f32& sterzoResiduo) const {
    specchia = false;
    sterzoResiduo = 0.0f;
    auto c = [this](i32 p) { return giocatoreSprites_[p].width > 0 ? &giocatoreSprites_[p] : nullptr; };
    const bool sx = posa >= POSA_GIOCATORE_SX_1 && posa <= POSA_GIOCATORE_SX_4;
    const bool dx = posa >= POSA_GIOCATORE_DX_1 && posa <= POSA_GIOCATORE_DX_4;
    if (sx || dx) {
        const i32 livello = sx ? posa - POSA_GIOCATORE_SX_1 + 1 : posa - POSA_GIOCATORE_DX_1 + 1; // 1..4
        const i32 base = sx ? POSA_GIOCATORE_SX_1 : POSA_GIOCATORE_DX_1;
        const i32 altro = sx ? POSA_GIOCATORE_DX_1 : POSA_GIOCATORE_SX_1;
        const f32 segno = sx ? -1.0f : 1.0f;
        for (i32 k = livello; k >= 1; --k) {
            const Sprite* p = c(base + k - 1);
            bool sp = false;
            if (!p && (p = c(altro + k - 1))) sp = true;
            if (p) { specchia = sp; sterzoResiduo = segno * (f32)(livello - k) / 4.0f; return p; }
        }
        sterzoResiduo = segno * (f32)livello / 4.0f;
    } else if (const Sprite* p = c(posa)) {
        return p;
    }
    return &giocatoreSprites_[POSA_GIOCATORE_DRITTA];
}

void Renderer::drawPlayerCar(f32 speed, f32 offsetX, bool offroad, f32 rollAngle, f32 sollevamentoPx,
                             bool frena, f32 fumoS, const DanniAuto* danni, i32 posa,
                             f32 distanzaM, const EffettiAuto* fx) {
    // P1 punto 4 + RIV punto 3: sprite vero dell'auto del giocatore dal catalogo
    // auto.giocatore.* (finto 3D alla OutRun). Game sceglie il fotogramma con
    // `posa` (sterzo leggero/forte, salita, discesa); se il fotogramma chiesto
    // non c'e' si ricade su quello dritto, poi sulla sagoma sintetica.
    // Nessun materiale Sega.
    const bool lampo = danni && danni->dallUrtoS >= 0.0f && danni->dallUrtoS < 0.1f;
    i32 cx = 160, cy = 200, w = 34, h = 18;
    bool specchia = false;
    f32 sterzoResiduo = 0.0f;
    const Sprite* s = risolviPosa(posa, specchia, sterzoResiduo);
    // AUTO1 A2: rettangolo del fotogramma e componenti da auto_giocatore.json.
    // Restano a default nel ramo sintetico (li usa solo il fumo, senza punti).
    i32 x0 = 0, y0 = 0;
    bool fotogrammaGriglia = false;
    const PuntiComponenti* pt = nullptr;
    if (s->width > 0) {
        // Sprite vero (AUTO1 A4-A5, Claude 06/11): disegnato a grandezza piena
        // (64x32, scala 1, niente rimpicciolimento a 18 px); l'auto resta
        // centrata (cx=160), e' la strada che si muove sotto di lei. offsetX
        // accenna lo sterzo, sollevamentoPx la solleva alle alte velocita' e
        // rollAngle (ribaltamento, scodata) RUOTA il fotogramma attorno al suo
        // centro, come faceva la sagoma a rettangoli. Nessun lampo sull'urto
        // (Andrea 06/11: non realistico).
        // Scala intera (pixel netti) per arrivare a circa AUTO_GIOCATORE_LARGHEZZA px,
        // calcolata sulla posa dritta cosi' tutte le pose hanno la stessa grandezza
        // (Andrea 06/11: "a bit small"; la scala 1.0 degli agenti la rimpiccioliva a 25 px).
        const Sprite& dritta = giocatoreSprites_[POSA_GIOCATORE_DRITTA];
        // Larghezza della carrozzeria vera (pixel non trasparenti), non del
        // riquadro comune a tutte le pose, che include ruote e fianchi delle curve.
        const Sprite& rif = dritta.width > 0 ? dritta : *s;
        i32 xMin = rif.width, xMax = -1;
        for (i32 y = 0; y < rif.height; ++y)
            for (i32 x = 0; x < rif.width; ++x) {
                const u8 idx = rif.pixels[y * rif.width + x];
                const u32 c = !rif.palette.empty() ? rif.palette[idx % (i32)rif.palette.size()] : (idx ? 0xFF000000u : 0u);
                if ((c >> 24) != 0) { xMin = std::min(xMin, x); xMax = std::max(xMax, x); }
            }
        const i32 baseW = xMax >= xMin ? xMax - xMin + 1 : rif.width;
        const f32 scala = (f32)std::max(1, (i32)std::lround((f32)AUTO_GIOCATORE_LARGHEZZA / (f32)baseW));
        w = std::max(1, (i32)(s->width * scala));
        h = std::max(1, (i32)(s->height * scala));
        cx = 160 + (i32)(offsetX * 0.035f);
        const i32 sollevamento = (i32)(sollevamentoPx + 0.5f);
        cy = AUTO_GIOCATORE_TERRA_Y - sollevamento; // in basso come nelle referenze di Andrea
        {
            // Ombra di contatto (Andrea 07/11: "deve sembrare piu' sulla strada"):
            // sempre presente, scurisce la strada sotto l'auto (niente barra nera
            // piena), sporge sotto le ruote con i bordi arrotondati. Quando l'auto
            // salta resta a terra, si stringe e si schiarisce.
            const f32 alto = std::min(1.0f, (f32)sollevamento / 12.0f);
            const i32 mezza = (i32)((f32)w * (0.52f - 0.05f * alto));
            u32* px = fb_.data();
            for (i32 r = -3; r <= AUTO_OMBRA_RIGHE; ++r) {
                const i32 y = AUTO_GIOCATORE_TERRA_Y + r;
                if (y < 0 || y >= Framebuffer::HEIGHT) continue;
                const i32 m = r <= 0 ? mezza : mezza - (r * r * w) / 36; // righe in basso piu' corte
                u32 luce = r >= AUTO_OMBRA_RIGHE ? 70u : 45u;           // % di luce rimasta
                // Sollevata alla punta (Andrea 08/11 sera): ombra piu' scura e netta.
                if (alto > 0.0f) luce = (u32)((f32)luce * (1.0f - 0.35f * std::min(1.0f, alto * 4.0f)));
                for (i32 x = cx - m; x <= cx + m; ++x) {
                    if (x < 0 || x >= Framebuffer::WIDTH) continue;
                    if ((x <= cx - m + 1 || x >= cx + m - 1) && ((x + y) & 1)) continue; // bordo a scacchiera
                    u32& c = px[y * Framebuffer::WIDTH + x];
                    c = (c & 0xFF000000u) | ((((c >> 16) & 0xFFu) * luce / 100u) << 16) |
                        ((((c >> 8) & 0xFFu) * luce / 100u) << 8) | ((c & 0xFFu) * luce / 100u);
                }
            }
        }
        if (fx) drawEffettiAuto(*fx, cx, cy, w, h, true);
        // Sterzo che la posa non mostra (pose mancanti): leggera inclinazione.
        rollAngle -= STERZO_IMBARDATA * sterzoResiduo;
        // Geometria del disegno (AUTO1 A2): rettangolo del fotogramma e
        // centro di rotazione, usati sia dai componenti sia dai due rami qui
        // sotto (dritto e ruotato).
        x0 = cx - w / 2;
        y0 = cy - h;
        const f32 pcx = (f32)cx, pcy = (f32)cy - h * 0.5f;
        const f32 co = std::cos(rollAngle), si = std::sin(rollAngle);
        // Componenti (ruote, luci stop): valgono per i fotogrammi della
        // griglia di auto_giocatore.json (64x32, disegno separato); le pose
        // di Andrea hanno ruote e fanali gia' nella carrozzeria (nota in
        // auto_giocatore.json) e usano solo il fumo dello scarico.
        const i32 idxPosa = (i32)(s - giocatoreSprites_);
        pt = (idxPosa >= 0 && idxPosa < POSA_GIOCATORE_COUNT) ? &punti_[idxPosa] : nullptr;
        fotogrammaGriglia = pt && pt->validi && s->width == grigliaW_ && s->height == grigliaH_;
        // Componente centrato su un punto della griglia e ruotato con la
        // carrozzeria attorno a (pcx, pcy), con lo stesso campionamento
        // inverso del fotogramma qui sotto; `specchiaC` = lato destro.
        auto disegnaComponente = [&](const Sprite& cp, f32 gx, f32 gy, bool specchiaC) {
            if (cp.width <= 0 || cp.height <= 0 || cp.palette.empty()) return;
            const f32 cw = (f32)cp.width * (f32)scala, ch = (f32)cp.height * (f32)scala;
            const f32 lx = (f32)x0 + gx / (f32)grigliaW_ * (f32)w - pcx;
            const f32 ly = (f32)y0 + gy / (f32)grigliaH_ * (f32)h - pcy;
            const f32 cxs = pcx + co * lx - si * ly;
            const f32 cys = pcy + si * lx + co * ly;
            const i32 r = (i32)(0.5f * std::sqrt(cw * cw + ch * ch)) + 1;
            const f32 cw2 = cw * 0.5f, ch2 = ch * 0.5f;
            // V9 ∞ (26/11, lv_01_neon giro39): loop clampato al framebuffer e
            // scrittura diretta: alpha gia' verificata e bounds gia' noti, fb_.put
            // rifarebbe entrambi i controlli per pixel. Stessi pixel, resa e replay IDENTICI.
            const i32 yA = std::max(0, (i32)cys - r), yB = std::min(Framebuffer::HEIGHT - 1, (i32)cys + r);
            const i32 xA = std::max(0, (i32)cxs - r), xB = std::min(Framebuffer::WIDTH - 1, (i32)cxs + r);
            u32* buf = fb_.data();
            for (i32 y = yA; y <= yB; ++y) {
                u32* riga = buf + (size_t)y * Framebuffer::WIDTH;
                for (i32 x = xA; x <= xB; ++x) {
                    const f32 dx = (f32)x - cxs, dy = (f32)y - cys;
                    const f32 ul = co * dx + si * dy + cw2;
                    const f32 vl = -si * dx + co * dy + ch2;
                    if (ul < 0.0f || vl < 0.0f || ul >= cw || vl >= ch) continue;
                    i32 u = (i32)(ul / (f32)scala), v = (i32)(vl / (f32)scala);
                    if (u < 0 || v < 0 || u >= cp.width || v >= cp.height) continue;
                    if (specchiaC) u = cp.width - 1 - u;
                    const u32 col = cp.palette[(u32)cp.pixels[(i32)v * cp.width + u] % cp.palette.size()];
                    if ((col >> 24) == 0) continue;
                    riga[x] = col;
                }
            }
        };
        // Ruote del componente SOTTO la carrozzeria: il passo 1-2-3 avanza
        // con la distanza percorsa (a ferme non cambia), la destra e' la
        // sinistra specchiata. Sul fotogramma della griglia la carrozzeria
        // le ricopre dove sono gia' disegnate.
        if (fotogrammaGriglia) {
            const i32 passo = distanzaM > 0.0f ? ((i32)(distanzaM * 2.0f) % 3) : 0;
            const Sprite& ruota = ruotaSprites_[passo];
            if (ruota.width > 0) {
                disegnaComponente(ruota, pt->ruotaSx[0], pt->ruotaSx[1], false);
                disegnaComponente(ruota, pt->ruotaDx[0], pt->ruotaDx[1], true);
            }
        }
        // Stop accesi: disegno della posa con i soli fanali accesi (stessa misura).
        const Sprite* stop = nullptr;
        if (frena) {
            const Sprite* st = &stopSprites_[idxPosa];
            if (st->width == s->width && st->height == s->height) stop = st;
        }
        // Capelli mossi (Andrea 18/11): stesso disegno con le ciocche spostate.
        const Sprite* corpo = s;
        if (fx && fx->capelliMossi && idxPosa >= 0 && idxPosa < POSA_GIOCATORE_COUNT) {
            const Sprite* cb = &capelliSprites_[idxPosa];
            if (cb->width == s->width && cb->height == s->height) corpo = cb;
        }
        auto grezzo = [&](const Sprite* sp, i32 tx, i32 ty) -> u32 {
            const u8 idx = sp->pixels[ty * sp->width + tx];
            if (!sp->palette.empty()) return sp->palette[idx % (i32)sp->palette.size()];
            return idx == 0 ? 0u : pal_[idx];
        };
        // Ammaccature (Andrea 29/10 e 06/11): restano per tutta la gara, una per
        // botta fino a DANNI_MAX, in punti fissi della carrozzeria (in texel
        // della posa, quindi grandi come i pixel del disegno e ruotano con lei):
        // texel scurito + graffio chiaro in alto a destra. Solo sulla carrozzeria.
        static constexpr f32 SEGNI[DanniAuto::DANNI_MAX][2] = {
            {0.18f, 0.62f}, {0.80f, 0.55f}, {0.34f, 0.80f}, {0.66f, 0.76f},
            {0.12f, 0.45f}, {0.88f, 0.70f}, {0.50f, 0.66f}, {0.42f, 0.50f}};
        const i32 nSegni = danni ? std::min(danni->segni, DanniAuto::DANNI_MAX) : 0;
        auto texel = [&](i32 tx, i32 ty) -> u32 {
            const i32 sx = tx;
            if (specchia) tx = s->width - 1 - tx;
            u32 col = grezzo(corpo, tx, ty);
            if ((col >> 24) == 0) return col;
            if (stop) {
                const u32 acceso = grezzo(stop, tx, ty);
                if ((acceso >> 24) != 0) col = acceso;
            }
            for (i32 k = 0; k < nSegni; ++k) {
                const i32 dx = (i32)(SEGNI[k][0] * (f32)(s->width - 1) + 0.5f);
                const i32 dy = (i32)(SEGNI[k][1] * (f32)(s->height - 1) + 0.5f);
                if (sx == dx && ty == dy) {
                    const u32 r = ((col >> 16) & 0xFF) * 30 / 100, g = ((col >> 8) & 0xFF) * 30 / 100, b = (col & 0xFF) * 30 / 100;
                    return 0xFF000000u | (r << 16) | (g << 8) | b;
                }
                if (sx == dx + 1 && ty == dy - 1) {
                    const u32 r = (((col >> 16) & 0xFF) + 3 * 0xEC) / 4, g = (((col >> 8) & 0xFF) + 3 * 0xE0) / 4, b = ((col & 0xFF) + 3 * 0xD4) / 4;
                    return 0xFF000000u | (r << 16) | (g << 8) | b;
                }
            }
            return col;
        };
        if (std::abs(rollAngle) < 0.01f) {
            // V9 ∞ (26/11, lv_01_neon giro39): clamp al framebuffer e scrittura
            // diretta, come disegnaComponente; alpha gia' verificata. Stessi pixel.
            const i32 yA = std::max(0, -y0), yB = std::min(h - 1, Framebuffer::HEIGHT - 1 - y0);
            const i32 xA = std::max(0, -x0), xB = std::min(w - 1, Framebuffer::WIDTH - 1 - x0);
            u32* buf = fb_.data();
            for (i32 y = yA; y <= yB; ++y) {
                u32* riga = buf + (size_t)(y0 + y) * Framebuffer::WIDTH;
                for (i32 x = xA; x <= xB; ++x) {
                    u32 col = texel((i32)(x / scala), (i32)(y / scala));
                    if ((col >> 24) == 0) continue;
                    riga[x0 + x] = col;
                }
            }
        } else {
            // Rotazione con campionamento inverso: per ogni pixel dello schermo
            // nel quadrato che contiene l'auto ruotata si cerca il texel.
            // (co, si, pcx, pcy sono calcolati sopra per i componenti.)
            const i32 r = (i32)(0.5f * std::sqrt((f32)(w * w + h * h))) + 1;
            const f32 hw = (f32)w * 0.5f, hh = (f32)h * 0.5f;
            // V9 ∞ (26/11, lv_01_neon giro39): clamp al framebuffer e scrittura
            // diretta; alpha gia' verificata. Stessi pixel, resa e replay IDENTICI.
            const i32 yA = std::max(0, (i32)pcy - r), yB = std::min(Framebuffer::HEIGHT - 1, (i32)pcy + r);
            const i32 xA = std::max(0, (i32)pcx - r), xB = std::min(Framebuffer::WIDTH - 1, (i32)pcx + r);
            u32* buf = fb_.data();
            for (i32 y = yA; y <= yB; ++y) {
                u32* riga = buf + (size_t)y * Framebuffer::WIDTH;
                for (i32 x = xA; x <= xB; ++x) {
                    const f32 dx = (f32)x - pcx, dy = (f32)y - pcy;
                    const f32 lx = co * dx + si * dy + hw;
                    const f32 ly = -si * dx + co * dy + hh;
                    if (lx < 0.0f || ly < 0.0f || lx >= (f32)w || ly >= (f32)h) continue;
                    u32 col = texel((i32)(lx / scala), (i32)(ly / scala));
                    if ((col >> 24) == 0) continue;
                    riga[x] = col;
                }
            }
        }
        // Luci stop del componente (AUTO1 A2): quando la posa non ha la
        // variante con i fanali accesi, il fanale del @grafico sui punti
        // della griglia, destra specchiata. Ordine: ombra, ruote, carrozzeria,
        // stop, fumo.
        if (fotogrammaGriglia && frena && !stop && luciStopSprite_.width > 0) {
            disegnaComponente(luciStopSprite_, pt->fanaleSx[0], pt->fanaleSx[1], false);
            disegnaComponente(luciStopSprite_, pt->fanaleDx[0], pt->fanaleDx[1], true);
        }
    } else {
        // Sagoma sintetica (nessun asset Sega): corpo, abitacolo, ruote, ombra.
        u32 body = offroad ? pal_[12] : pal_[9];
        // Nessun lampo bianco sull'urto (Andrea 06/11).
        u32 cabin = pal_[10];
        // La carrozzeria segue visibilmente la linea scelta, restando nel framebuffer.
        cx = 160 + (i32)(offsetX * 0.035f);
        // Sollevamento alle velocita' piu' alte: l'ombra resta a terra, la
        // carrozzeria sale di sollevamentoPx (moduli_fx.sollevamento_auto_alta_velocita).
        const i32 sollevamento = (i32)(sollevamentoPx + 0.5f);
        if (sollevamento > 0) fb_.fillRect(cx - 15, 199, cx + 15, 201, pal_[0]);
        cy = 200 - sollevamento;
        w = 34; h = 18;
        auto drawRotatedRect = [this, rollAngle](i32 centerX, i32 centerY, i32 rw, i32 rh, u32 color) {
            const f32 c = std::cos(rollAngle);
            const f32 s = std::sin(rollAngle);
            const i32 extent = (rw + rh) / 2 + 1;
            const i32 yMin = std::max(0, centerY - extent);
            const i32 yMax = std::min(Framebuffer::HEIGHT - 1, centerY + extent);
            u32* data = fb_.data();
            for (i32 y = yMin; y <= yMax; ++y) {
                u32* riga = data + y * Framebuffer::WIDTH;
                for (i32 x = centerX - extent; x <= centerX + extent; ++x) {
                    const f32 dx = (f32)(x - centerX);
                    const f32 dy = (f32)(y - centerY);
                    const f32 localX = c * dx + s * dy;
                    const f32 localY = -s * dx + c * dy;
                    if (std::abs(localX) <= rw / 2.0f && std::abs(localY) <= rh / 2.0f) {
                        if ((u32)x < (u32)Framebuffer::WIDTH) riga[x] = color;
                    }
                }
            }
        };
        drawRotatedRect(cx, cy - h / 2, w, h, body);
        drawRotatedRect(cx, cy - h / 2 - 4, w / 2, h / 2, cabin);
        drawRotatedRect(cx - 13, cy - h / 2 + 5, 5, h - 3, pal_[14]);
        drawRotatedRect(cx + 13, cy - h / 2 + 5, 5, h - 3, pal_[14]);
        drawRotatedRect(cx, cy - 2, w - 4, 2, pal_[11]);
        if (danni && danni->segni > 0) {
            // Ammaccature: restano per tutta la gara, una per botta (fino a
            // DANNI_MAX), in punti fissi del retro; ombra scura e graffio chiaro.
            static constexpr i32 SEGNI[DanniAuto::DANNI_MAX][2] = {
                {-12, -4}, {11, -6}, {-6, -1}, {7, -2}, {-15, -8}, {14, -3}, {-2, -5}, {3, -8}};
            for (i32 k = 0; k < std::min(danni->segni, DanniAuto::DANNI_MAX); ++k) {
                const i32 sx = cx + SEGNI[k][0], sy = cy + SEGNI[k][1];
                drawRotatedRect(sx, sy, 3, 2, 0xFF402020u);
                drawRotatedRect(sx + 1, sy - 1, 2, 1, 0xFFE0D0C0u);
            }
        }
        if (frena) {
            // Stop accesi: rossi e piu' grandi.
            drawRotatedRect(cx - 10, cy - h / 2 + 2, 5, 3, 0xFFFF2020u);
            drawRotatedRect(cx + 10, cy - h / 2 + 2, 5, 3, 0xFFFF2020u);
        } else if (speed > 0.0f && !offroad) {
            drawRotatedRect(cx - 10, cy - h / 2 + 2, 3, 2, 0xFFFFF4B0u);
            drawRotatedRect(cx + 10, cy - h / 2 + 2, 3, 2, 0xFFFFF4B0u);
        }
    }
    if (fx) drawEffettiAuto(*fx, cx, cy, w, h, false);
    if (fumoS >= 0.0f) {
        // Fumo delle gomme nel primo secondo di frenata: uno sbuffo ogni 0,1 s
        // per ruota posteriore, sale, si allarga e si dirada (pixel a
        // scacchiera, niente trasparenze). AUTO1 A2: con i componenti di
        // auto_giocatore.json lo sbuffo e' il fotogramma fumo_1..3 sullo
        // scarico; senza componenti vale il disegno sintetico di oggi.
        constexpr f32 OGNI_S = 0.1f, VITA_S = 0.6f, FUMO_S = 1.0f;
        for (i32 n = 0; (f32)n * OGNI_S <= std::min(fumoS, FUMO_S); ++n) {
            const f32 eta = fumoS - (f32)n * OGNI_S;
            if (eta > VITA_S) continue;
            const f32 k = eta / VITA_S;
            const i32 r = 2 + (i32)(k * 6.0f);
            for (i32 lato = -1; lato <= 1; lato += 2) {
                // Punto di partenza: lo scarico della griglia (fotogrammi con
                // componenti) oppure la posizione di sempre (cx +/- 13).
                f32 baseX = (f32)cx + (f32)lato * 13.0f, baseY = (f32)cy - 1.0f;
                if (fotogrammaGriglia && pt) {
                    const f32* sc = lato < 0 ? pt->scaricoSx : pt->scaricoDx;
                    baseX = (f32)x0 + sc[0] / (f32)grigliaW_ * (f32)w;
                    baseY = (f32)y0 + sc[1] / (f32)grigliaH_ * (f32)h;
                }
                const i32 px = (i32)(baseX + (f32)lato * (k * 10.0f)) + ((n & 1) ? 2 : -2);
                const i32 py = (i32)(baseY - k * 12.0f);
                const Sprite& fs = fumoSprites_[(n + (lato > 0 ? 1 : 0)) % 3];
                // Solo sui fotogrammi della griglia degli agenti: le pose di
                // Andrea tengono il fumo di sempre (REGOLE_AUTO_GIOCATORE.md).
                if (fotogrammaGriglia && fs.width > 0 && fs.height > 0 && !fs.palette.empty()) {
                    // Fotogramma del @grafico, centrato sullo sbuffo, che si
                    // dirada come il disegno sintetico mentre l'eta' avanza.
                    const i32 hx = fs.width / 2, hy = fs.height / 2;
                    for (i32 yy = 0; yy < fs.height; ++yy)
                        for (i32 xx = 0; xx < fs.width; ++xx) {
                            if (k >= 0.5f && ((px + xx + py + yy) & 1) != 0) continue;
                            const u32 col = fs.palette[(u32)fs.pixels[yy * fs.width + xx] % fs.palette.size()];
                            if ((col >> 24) == 0) continue;
                            const i32 bx = px - hx + xx;
                            const i32 by = py - hy + yy;
                            if ((u32)bx < (u32)Framebuffer::WIDTH && (u32)by < (u32)Framebuffer::HEIGHT)
                                fb_.data()[by * Framebuffer::WIDTH + bx] = col;
                        }
                } else {
                    const u32 col = k < 0.4f ? 0xFFE8E8E8u : 0xFFB8B8C0u;
                    for (i32 dy = -r; dy <= r; ++dy) {
                        const i32 by = py + dy;
                        if ((u32)by >= (u32)Framebuffer::HEIGHT) continue;
                        u32* riga = fb_.data() + by * Framebuffer::WIDTH;
                        for (i32 dx = -r; dx <= r; ++dx) {
                            if (dx * dx + dy * dy > r * r) continue;
                            const i32 bx = px + dx;
                            if ((u32)bx >= (u32)Framebuffer::WIDTH) continue;
                            if (k >= 0.5f && ((bx + by) & 1) != 0) continue;
                            riga[bx] = col;
                        }
                    }
                }
            }
        }
    }
    if (!danni) return;
    if (danni->dallUrtoS >= 0.0f && danni->dallUrtoS < 0.4f) {
        // Scintille dal lato della botta (dietro/davanti: da entrambi i lati):
        // punti gialli e bianchi che volano via e cadono.
        const f32 t = danni->dallUrtoS;
        for (i32 n = 0; n < 8; ++n) {
            const i32 lato = danni->lato != 0 ? danni->lato : ((n & 1) ? 1 : -1);
            const f32 vx = 60.0f + 25.0f * (f32)(n % 4);
            const f32 vy = -50.0f - 18.0f * (f32)((n * 5) % 4);
            const i32 px = cx + lato * (17 + (i32)(vx * t));
            const i32 py = cy - h / 2 + (n % 3) * 3 + (i32)(vy * t + 220.0f * t * t);
            const u32 col = (n % 3 == 0) ? 0xFFFFFFFFu : 0xFFFFD040u;
            if ((u32)px < (u32)Framebuffer::WIDTH && (u32)py < (u32)Framebuffer::HEIGHT)
                fb_.data()[py * Framebuffer::WIDTH + px] = col;
            if (t < 0.2f) {
                const i32 sx = px - lato;
                if ((u32)sx < (u32)Framebuffer::WIDTH && (u32)py < (u32)Framebuffer::HEIGHT)
                    fb_.data()[py * Framebuffer::WIDTH + sx] = 0xFFFF8020u; // scia
            }
        }
    }
    if (danni->fumo) {
        // Fumo dal cofano dopo tante botte: sbuffi grigi che salgono e si
        // allargano, uno ogni 0,25 s (pixel a scacchiera, niente trasparenze).
        constexpr f32 OGNI_S = 0.25f, VITA_S = 1.0f;
        const f32 fase = std::fmod(danni->tempoS, OGNI_S);
        for (i32 n = 0; n < 4; ++n) {
            const f32 eta = fase + (f32)n * OGNI_S;
            if (eta > VITA_S) continue;
            const f32 k = eta / VITA_S;
            const i32 r = 2 + (i32)(k * 4.0f);
            const i32 px = cx + ((n & 1) ? 3 : -3) + (i32)(k * 4.0f);
            const i32 py = cy - h - 2 - (i32)(k * 20.0f);
            const u32 col = k < 0.4f ? 0xFFE0E0E8u : 0xFF404048u; // chiaro sul nero, scuro sull'asfalto
            const i32 r2d = r * r;
            const i32 yMinD = std::max(0, py - r);
            const i32 yMaxD = std::min(Framebuffer::HEIGHT - 1, py + r);
            const i32 xMinD = std::max(0, px - r);
            const i32 xMaxD = std::min(Framebuffer::WIDTH - 1, px + r);
            u32* dataD = fb_.data();
            for (i32 yy = yMinD; yy <= yMaxD; ++yy) {
                u32* rigaD = dataD + yy * Framebuffer::WIDTH;
                const i32 dy = yy - py;
                for (i32 xx = xMinD; xx <= xMaxD; ++xx) {
                    const i32 dx = xx - px;
                    if (dx * dx + dy * dy <= r2d && (k < 0.6f || ((xx + yy) & 1) == 0))
                        rigaD[xx] = col;
                }
            }
        }
    }
}

namespace {
// Numero pseudo-casuale 0..1 fisso per indice (niente stato, deterministico).
f32 casoFx(u32 n) {
    n = (n ^ 61u) ^ (n >> 16); n *= 9u; n ^= n >> 4; n *= 0x27d4eb2du; n ^= n >> 15;
    return (f32)(n & 0xFFFFu) / 65535.0f;
}
u32 scuroFx(u32 c, u32 luce) {
    return (c & 0xFF000000u) | ((((c >> 16) & 0xFFu) * luce / 100u) << 16) |
           ((((c >> 8) & 0xFFu) * luce / 100u) << 8) | ((c & 0xFFu) * luce / 100u);
}
} // namespace

void Renderer::drawEffettiAuto(const EffettiAuto& fx, i32 cx, i32 cy, i32 w, i32 h, bool sotto) {
    const f32 t = fx.tempoS;
    const i32 frame = (i32)(t * 60.0f);
    auto cerchio = [&](i32 px, i32 py, i32 r, u32 col, bool rado) {
        // V9 ∞ (25/11, lv_06_desktop giro 38b): `r*r` dipende solo da r
        // (parametro della chiamata), non da dx/dy: prima la moltiplicazione
        // veniva rifatta a ogni pixel del cerchio (fino a (2r+1)^2 pixel per
        // sbuffo di fumo/polvere). Hoistata una volta per chiamata: stesso
        // intero, stesso confronto, stessi pixel scritti, resa e replay
        // IDENTICI. V9 ∞ (26/11, lv_06_desktop giro 40): clamp ai bounds del
        // framebuffer e scrittura diretta riga[xx] al posto di fb_.put (due
        // bounds-check per pixel); stessi pixel, resa e replay IDENTICI.
        const i32 r2 = r * r;
        const i32 yMinC = std::max(0, py - r);
        const i32 yMaxC = std::min(Framebuffer::HEIGHT - 1, py + r);
        const i32 xMinC = std::max(0, px - r);
        const i32 xMaxC = std::min(Framebuffer::WIDTH - 1, px + r);
        // V48 W2 (29/11, Pi 400, Turno 2): dopo il turno del 28/11 che aveva
        // hoistato `dy*dy` per riga, anche `dx*dx` dipende solo dalla colonna xx
        // (px e' costante della chiamata) ma veniva rifatto a ogni riga, cioe'
        // (ny*nx) volte per sbuffo. Ora `dx2` si calcola una volta per colonna e
        // `dy2` una volta per riga, in tabelle indicizzate dai due cicli; il test
        // resta `dx2[ix] + dy2[iy] <= r2`, STESSI operandi e STESSO ordine della
        // somma -> stesso intero, stessi pixel scritti, resa e replay IDENTICI.
        // I raggi dei due chiamanti (sbuffi e atterraggio) sono <= 6, quindi
        // nx/ny <= 13: la tabella da 32 voci e' sempre sufficiente; se un futuro
        // chiamante la superasse, il fallback ricalcola come prima (stessi pixel).
        // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        constexpr i32 CERCHIO_MAX = 32;
        const i32 nx = xMaxC - xMinC + 1;
        const i32 ny = yMaxC - yMinC + 1;
        u32* dataC = fb_.data();
        if (nx > CERCHIO_MAX || ny > CERCHIO_MAX) {
            for (i32 yy = yMinC; yy <= yMaxC; ++yy) {
                u32* rigaC = dataC + yy * Framebuffer::WIDTH;
                const i32 dy2 = (yy - py) * (yy - py);
                for (i32 xx = xMinC; xx <= xMaxC; ++xx) {
                    const i32 dx = xx - px;
                    if (dx * dx + dy2 <= r2 && (!rado || ((xx + yy) & 1) == 0))
                        rigaC[xx] = col;
                }
            }
            return;
        }
        i32 dx2[CERCHIO_MAX], dy2[CERCHIO_MAX];
        for (i32 ix = 0; ix < nx; ++ix) { const i32 dx = xMinC + ix - px; dx2[ix] = dx * dx; }
        for (i32 iy = 0; iy < ny; ++iy) { const i32 dy = yMinC + iy - py; dy2[iy] = dy * dy; }
        for (i32 yy = yMinC; yy <= yMaxC; ++yy) {
            u32* rigaC = dataC + yy * Framebuffer::WIDTH;
            const i32 iy = yy - yMinC;
            for (i32 xx = xMinC; xx <= xMaxC; ++xx) {
                const i32 ix = xx - xMinC;
                if (dx2[ix] + dy2[iy] <= r2 && (!rado || ((xx + yy) & 1) == 0))
                    rigaC[xx] = col;
            }
        }
    };
    if (sotto) {
        // Andrea 08/11 sera: niente getti sotto l'auto alla punta (sembrava
        // un'astronave); l'auto si stacca appena e resta solo l'ombra.
        return;
    }

    // Andrea 21/12: niente righe bianche ai lati alla punta (tolte le scie del razzo).
    // Sgommata in curva: sbuffi dalla ruota esterna (piu' grandi) e da quella
    // interna, che vengono verso lo schermo e si allargano; segni scuri a terra.
    if (fx.sgommata > 0.05f && fx.latoSgommata != 0) {
        constexpr f32 OGNI_S = 0.07f, VITA_S = 0.45f;
        const f32 fase = std::fmod(t, OGNI_S);
        for (i32 n = 0; n < 7; ++n) {
            const f32 eta = fase + (f32)n * OGNI_S;
            if (eta > VITA_S) continue;
            const f32 k = eta / VITA_S;
            for (i32 ruota = 0; ruota < 2; ++ruota) {
                const i32 lato = ruota == 0 ? fx.latoSgommata : -fx.latoSgommata;
                const f32 forza = ruota == 0 ? fx.sgommata : fx.sgommata * 0.4f;
                if (forza < 0.15f) continue;
                const i32 r = 1 + (i32)(k * 5.0f * forza);
                const i32 px = cx + lato * (w * 2 / 5) + (i32)((f32)lato * k * 10.0f) + ((n & 1) ? 1 : -1);
                const i32 py = cy - 2 + (i32)(k * 5.0f) - (i32)(k * k * 8.0f);
                cerchio(px, py, r, k < 0.35f ? 0xFFF0F0F0u : 0xFFB8B8C8u, k >= 0.5f);
            }
        }
        // Segni delle gomme: due file di pixel scuri sotto le ruote.
        // V9 ∞ (26/11, lv_01_neon giro40): scrittura diretta con bounds check,
        // al posto di fb_.put; stessi pixel, resa e replay IDENTICI.
        for (i32 lato = -1; lato <= 1; lato += 2) {
            const i32 gx = cx + lato * (w * 2 / 5);
            if ((u32)gx < (u32)Framebuffer::WIDTH) {
                const i32 y0g = std::max(0, cy + 1);
                const i32 y1g = std::min(cy + 4, Framebuffer::HEIGHT - 1);
                for (i32 y = y0g; y <= y1g; ++y)
                    if (((y + frame) & 1) == 0) fb_.data()[(size_t)y * Framebuffer::WIDTH + gx] = 0xFF202028u;
            }
        }
    }
    // Fuori strada: zolle d'erba e terra che schizzano dalle ruote posteriori.
    if (fx.polvere > 0.05f) {
        const u32 erba = scuroFx(tema_.erba, 70u);
        for (u32 n = 0; n < 14; ++n) {
            if (casoFx(n * 13u + 3u) > fx.polvere) continue;
            const f32 k = std::fmod(t * 2.8f + casoFx(n), 1.0f);
            const i32 lato = (n & 1) ? 1 : -1;
            const f32 vx = (f32)lato * (14.0f + 30.0f * casoFx(n * 5u + 1u));
            const f32 vy = -(30.0f + 45.0f * casoFx(n * 9u + 4u));
            const i32 px = cx + lato * (w * 2 / 5) + (i32)(vx * k * 0.6f);
            const i32 py = cy - 1 + (i32)((vy * k + 110.0f * k * k) * 0.6f);
            const u32 col = (n % 3 == 0) ? 0xFF6B4A2Au : erba;
            if ((u32)px < (u32)Framebuffer::WIDTH && (u32)py < (u32)Framebuffer::HEIGHT)
                fb_.data()[(size_t)py * Framebuffer::WIDTH + px] = col;
            if (n % 4 == 0) {
                if ((u32)(px + 1) < (u32)Framebuffer::WIDTH && (u32)py < (u32)Framebuffer::HEIGHT)
                    fb_.data()[(size_t)py * Framebuffer::WIDTH + px + 1] = col;
                if ((u32)px < (u32)Framebuffer::WIDTH && (u32)(py + 1) < (u32)Framebuffer::HEIGHT)
                    fb_.data()[(size_t)(py + 1) * Framebuffer::WIDTH + px] = col;
            }
        }
    }
    // Atterraggio di un salto: polvere che scappa ai lati lungo la strada,
    // scintille sotto la pancia se il salto era alto.
    if (fx.atterraggioS >= 0.0f && fx.atterraggioS < 0.4f) {
        const f32 k = fx.atterraggioS / 0.4f;
        for (i32 lato = -1; lato <= 1; lato += 2)
            for (i32 j = 0; j < 3; ++j) {
                const i32 px = cx + lato * (w / 2 - 2 + (i32)(k * (14.0f + 6.0f * fx.forzaAtterraggio)) + j * 4);
                const i32 py = AUTO_GIOCATORE_TERRA_Y - j - (i32)(k * 4.0f);
                cerchio(px, py, 1 + (i32)(k * 3.0f), k < 0.4f ? 0xFFE0E0E0u : 0xFFA8A8B0u, k >= 0.45f);
            }
        if (fx.forzaAtterraggio > 0.5f && k < 0.5f)
            for (u32 n = 0; n < 8; ++n) {
                const i32 lato = (n & 1) ? 1 : -1;
                const i32 px = cx + lato * (2 + (i32)(casoFx(n) * (f32)(w / 2)) + (i32)(k * 30.0f * casoFx(n + 9u)));
                const i32 py = AUTO_GIOCATORE_TERRA_Y - (i32)(k * 10.0f * casoFx(n + 20u));
                if ((u32)px < (u32)Framebuffer::WIDTH && (u32)py < (u32)Framebuffer::HEIGHT)
                    fb_.data()[(size_t)py * Framebuffer::WIDTH + px] = (n % 3 == 0) ? 0xFFFFFFFFu : 0xFFFFD040u;
            }
    }
}

void Renderer::drawHud(f32 speedPct, i32 gear, bool offroad) {
    // Pannello info in basso a sinistra: barra velocita, marcia, avviso offroad.
    const i32 x0 = 8, y0 = 204, wBarMax = 120, hBar = 6;
    f32 pct = speedPct < 0.0f ? 0.0f : (speedPct > 1.0f ? 1.0f : speedPct);
    // Sfondo e bordo del pannello.
    fb_.fillRect(x0 - 2, y0 - 2, x0 + wBarMax + 36, y0 + hBar + 16, pal_[4]);
    fb_.fillRect(x0 - 1, y0 - 1, x0 + wBarMax + 35, y0 + hBar + 15, pal_[7]);
    // Barra velocita: piena a 100%, gialla oltre l'85%.
    if (pct > 0.0f)
        fb_.fillRect(x0, y0, x0 + (i32)(pct * (f32)wBarMax) - 1, y0 + hBar - 1,
                     pct > 0.85f ? pal_[11] : pal_[9]);
    // Tacche 33% e 66%.
    fb_.fillRect(x0 + wBarMax / 3, y0 - 2, x0 + wBarMax / 3, y0 + hBar + 1, pal_[15]);
    fb_.fillRect(x0 + 2 * wBarMax / 3, y0 - 2, x0 + 2 * wBarMax / 3, y0 + hBar + 1, pal_[15]);
    // Marcia: due quadratini, quelli raggiunti verdi.
    const i32 gx = x0 + wBarMax + 8;
    for (i32 g = 1; g <= 2; ++g) {
        const u32 col = (gear >= g) ? pal_[13] : pal_[15];
        fb_.fillRect(gx + (g - 1) * 10, y0, gx + (g - 1) * 10 + 7, y0 + 7, col);
    }
    // Avviso fuoristrada: rosso fisso quando offroad.
    if (offroad)
        fb_.fillRect(gx + 20, y0, gx + 27, y0 + 7, pal_[12]);
}

void Renderer::drawGara(i32 posizione, i32 concorrenti, i32 tappa, bool arrivo, u64 frame) {
    // In alto a sinistra: concorrenti in fila, il primo a sinistra; il
    // giocatore e' il quadratino giallo. Sotto: una tacca per tappa raggiunta.
    const i32 x0 = 8, y0 = 8, lato = 6, passo = 9;
    fb_.fillRect(x0 - 2, y0 - 2, x0 + concorrenti * passo, y0 + lato + 8, pal_[4]);
    for (i32 i = 0; i < concorrenti; ++i) {
        const u32 col = (i + 1 == posizione) ? pal_[11] : pal_[15];
        fb_.fillRect(x0 + i * passo, y0, x0 + i * passo + lato - 1, y0 + lato - 1, col);
    }
    for (i32 t = 0; t < tappa; ++t)
        fb_.fillRect(x0 + t * passo, y0 + lato + 3, x0 + t * passo + lato - 1, y0 + lato + 5, pal_[10]);
    if (arrivo && (frame / 25) % 2 == 0) {
        // Bandiera a scacchi in alto al centro.
        // W2 output-identico: pal_ e' una reference const e non cambia durante
        // la chiamata; `pal_[0]`/`pal_[1]` erano riletti per ogni cella della
        // bandiera. Letti una volta, stesso u32, stessi pixel, replay IDENTICO.
        const u32 colScacchi0 = pal_[0], colScacchi1 = pal_[1];
        for (i32 r = 0; r < 4; ++r)
            for (i32 c = 0; c < 16; ++c)
                fb_.fillRect(96 + c * 8, 24 + r * 8, 103 + c * 8, 31 + r * 8, ((r + c) & 1) ? colScacchi0 : colScacchi1);
    }
}

i32 Renderer::larghezzaTesto(const char* testo, i32 scala) {
    i32 n = 0;
    while (testo[n]) ++n;
    return scala <= 0 ? n * FONT_MINI_W - 1 : n * FONT_HUD_W * scala;
}

// Ombra del testo (Andrea 11/11 sera: meno effetti, bianco e nero con
// trasparenza): non piu' nero pieno, il fondo sotto si scurisce a meta'.
// Solo interi, uguale su ogni sistema.
static void ombraTesto(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1) {
    u32* d = fb.data();
    // V48 W2 (28/11): i clamp di x e l'indirizzo della riga `y*WIDTH` (prima
    // ricalcolati due volte per ogni pixel dell'ombra) sono invarianti dentro
    // una riga/chiamata. Calcolati una volta: stessi indici di pixel, stessi
    // operandi/ordine nello scurimento a meta', resa e replay IDENTICI.
    const i32 xa = std::max(0, x0), xb = std::min(Framebuffer::WIDTH - 1, x1);
    const i32 ya = std::max(0, y0), yb = std::min(Framebuffer::HEIGHT - 1, y1);
    for (i32 y = ya; y <= yb; ++y) {
        u32* riga = d + (size_t)y * Framebuffer::WIDTH;
        for (i32 x = xa; x <= xb; ++x) {
            const u32 c = riga[x];
            riga[x] = 0xFF000000u | ((c >> 1) & 0x007F7F7Fu);
        }
    }
}

// V48 W2 (04/12, Pi 400): ombra di UNA cella 1x1 (caso `scala == 1`, cioe' tutto
// il testo HUD e il font mini, ridisegnati ogni frame). ombraTesto rifa' per ogni
// pixel acceso i 4 clamp e il ciclo di una riga/colonna; qui il rettangolo e'
// gia' un solo pixel, quindi restano il solo bounds-check e la stessa identica
// trasformazione `0xFF000000 | ((c>>1) & 0x007F7F7F)`. Stesso pixel scritto,
// stessa resa e replay IDENTICI; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
static inline void ombraPx(Framebuffer& fb, i32 x, i32 y) {
    if ((u32)x >= (u32)Framebuffer::WIDTH || (u32)y >= (u32)Framebuffer::HEIGHT) return;
    u32* riga = fb.data() + (size_t)y * Framebuffer::WIDTH;
    const u32 c = riga[x];
    riga[x] = 0xFF000000u | ((c >> 1) & 0x007F7F7Fu);
}

void Renderer::drawTesto(i32 x, i32 y, const char* testo, u32 colore, i32 scala, bool ombra) {
    if (scala <= 0) {
        // Font mini 3x5 per le etichette, stessa ombra di 1 px.
        for (i32 passo = ombra ? 0 : 1; passo < 2; ++passo) {
            const i32 d = passo == 0 ? 1 : 0;
            const u32 col = passo == 0 ? 0xFF000000u : colore;
            i32 cx = x;
            for (const char* c = testo; *c; ++c, cx += FONT_MINI_W) {
                const u8* righe = fontMini(*c);
                for (i32 r = 0; r < FONT_MINI_H; ++r) {
                    // V48 W2 (29/11 08:27): la riga `y + r + d` dipende solo da r
                    // (e da y/d, costanti della chiamata), non dalla colonna k.
                    // Prima veniva ricalcolata (due volte nel ramo ombra) a ogni
                    // pixel della riga del carattere; ora calcolata una volta per
                    // riga. Stessi operandi e stesso ordine -> stessi argomenti di
                    // ombraTesto/fb_.put, stessi pixel, resa e replay IDENTICI.
                    const i32 pyRiga = y + r + d;
                    for (i32 k = 0; k < 3; ++k)
                        if (righe[r] & (4u >> k)) {
                            if (passo == 0) ombraPx(fb_, cx + k + d, pyRiga); // V48 W2: cella 1x1
                            else fb_.put(cx + k, y + r, col); // d == 0 qui (passo == 1)
                        }
                }
            }
        }
        return;
    }
    // Font pixel 5x7 della variante B (approvato): una cella 6x8 per carattere.
    // V48 W2 (04/12, Pi 400): a scala 1 l'ombra di ogni pixel acceso e' una
    // cella 1x1: si usa ombraPx invece di ombraTesto (4 clamp + ciclo per pixel).
    // Per scala > 1 resta ombraTesto (rettangolo scala x scala). Stessi pixel.
    const bool ombraUnPixel = scala <= 1;
    for (i32 passo = ombra ? 0 : 1; passo < 2; ++passo) {
        const i32 d = passo == 0 ? 1 : 0; // prima l'ombra, spostata di 1 px
        const u32 col = passo == 0 ? 0xFF000000u : colore;
        i32 cx = x;
        for (const char* c = testo; *c; ++c, cx += FONT_HUD_W * scala) {
            const i32 codice = (u8)*c;
            if (codice < 32 || codice > 126) continue;
            const u8* righe = FONT_HUD[codice - 32];
            for (i32 r = 0; r < FONT_HUD_H; ++r) {
                // V48 W2 (29/11 08:27): `y + r*scala + d` dipende solo da r (y,
                // scala e d sono costanti della chiamata), non dalla colonna k.
                // Prima veniva ricalcolato a ogni pixel acceso della riga del
                // carattere (FONT_HUD_W colonne x 2 passi); ora una volta per riga.
                // Stessi operandi e stesso ordine -> stesso py0, stessi argomenti
                // di ombraTesto/fillRect, stessi pixel, resa e replay IDENTICI.
                const i32 pyRiga = y + r * scala + d;
                for (i32 k = 0; k < FONT_HUD_W; ++k)
                    if (righe[r] & (1u << (FONT_HUD_W - 1 - k))) {
                        const i32 px0 = cx + k * scala + d, py0 = pyRiga;
                        if (passo == 0) {
                            if (ombraUnPixel) ombraPx(fb_, px0, py0);
                            else ombraTesto(fb_, px0, py0, px0 + scala - 1, py0 + scala - 1);
                        }
                        else fb_.fillRect(px0, py0, px0 + scala - 1, py0 + scala - 1, col);
                    }
            }
        }
    }
}

// C cerchiata 9x9 (bit alto = colonna sinistra), una riga sopra e una sotto le lettere.
static constexpr u16 COPYRIGHT[9] = {0x07C, 0x082, 0x139, 0x145, 0x141, 0x145, 0x139, 0x082, 0x07C};

// Colonne usate da un carattere del font 5x7 (prima e numero); lo spazio vale 3.
static i32 colonneStrette(char c, i32& prima) {
    prima = 0;
    if ((u8)c == 0xA9) return 9;
    if ((u8)c < 32 || (u8)c > 126) return 0;
    u32 usate = 0;
    for (i32 r = 0; r < FONT_HUD_H; ++r) usate |= FONT_HUD[(u8)c - 32][r];
    if (!usate) return 3;
    i32 ultima = 0;
    for (i32 k = FONT_HUD_W - 1; k >= 0; --k) if (usate & (1u << (FONT_HUD_W - 1 - k))) prima = k;
    for (i32 k = 0; k < FONT_HUD_W; ++k) if (usate & (1u << (FONT_HUD_W - 1 - k))) ultima = k;
    return ultima - prima + 1;
}

i32 Renderer::larghezzaTestoStretto(const char* testo) {
    i32 w = 0, prima = 0;
    for (const char* c = testo; *c; ++c) {
        const i32 n = colonneStrette(*c, prima);
        if (n > 0) w += n + 1;
    }
    return w > 0 ? w - 1 : 0;
}

void Renderer::drawTestoStretto(i32 x, i32 y, const char* testo, u32 colore, u32 ombra) {
    for (i32 d = ombra ? 1 : 0; d >= 0; --d) { // prima l'ombra, spostata di 1 px
        const u32 col = d ? ombra : colore;
        i32 cx = x + d;
        for (const char* c = testo; *c; ++c) {
            i32 prima = 0;
            const i32 n = colonneStrette(*c, prima);
            if (n == 0) continue;
            if ((u8)*c == 0xA9) {
                for (i32 r = 0; r < 9; ++r)
                    for (i32 k = 0; k < 9; ++k)
                        if (COPYRIGHT[r] & (0x100u >> k)) fb_.put(cx + k, y + d + r, col);
            } else {
                const char l[2] = {*c, 0};
                drawTesto(cx - prima, y + d, l, col, 1, false);
            }
            cx += n + 1;
        }
    }
}

// Passo di un carattere del font titolo; con cifreFisse cifre e spazio hanno
// tutti lo stesso passo e la cifra sta al centro della sua casella.
static i32 passoTitolo(char c, bool cifreFisse, i32* rientro) {
    const i32 codice = (u8)c;
    if (codice < 32 || codice > 126) { if (rientro) *rientro = 0; return 0; }
    const i32 avanz = FONT_TITOLO[codice - 32].avanzamento;
    const bool fisso = cifreFisse && ((c >= '0' && c <= '9') || c == ' ');
    if (rientro) *rientro = fisso ? (FONT_TITOLO_CIFRA - avanz) / 2 : 0;
    return fisso ? FONT_TITOLO_CIFRA : avanz;
}

i32 Renderer::larghezzaTitolo(const char* testo, i32 scala, bool cifreFisse) {
    i32 w = 0;
    for (const char* c = testo; *c; ++c) w += passoTitolo(*c, cifreFisse, nullptr);
    return w > 0 ? (w - 1) * scala : 0; // senza l'aria dopo l'ultimo carattere
}

void Renderer::drawTitolo(i32 x, i32 y, const char* testo, u32 colore, i32 scala, bool ombra, bool cifreFisse) {
    // V48 W2 (04/12, Pi 400): come in drawTesto, a scala 1 l'ombra di ogni pixel
    // acceso e' una cella 1x1: ombraPx al posto di ombraTesto. Stessi pixel.
    const bool ombraUnPixel = scala <= 1;
    for (i32 passo = ombra ? 0 : 1; passo < 2; ++passo) {
        const i32 d = passo == 0 ? 1 : 0; // prima l'ombra, spostata di 1 px
        const u32 col = passo == 0 ? 0xFF000000u : colore;
        i32 cx = x;
        for (const char* c = testo; *c; ++c) {
            i32 rientro = 0;
            const i32 avanti = passoTitolo(*c, cifreFisse, &rientro);
            if (avanti == 0) continue;
            const u16* righe = FONT_TITOLO[(u8)*c - 32].righe;
            const i32 x0 = cx + (rientro + FONT_TITOLO_X0) * scala;
            for (i32 r = 0; r < FONT_TITOLO_H; ++r) {
                if (!righe[r]) continue;
                // V48 W2 (29/11 08:39): `y + r*scala + d` dipende solo da r (y,
                // scala e d sono costanti della chiamata/passo), non dalla colonna
                // k. Prima veniva ricalcolata a ogni pixel acceso della riga del
                // carattere (16 colonne x 2 passi); ora calcolata una volta per
                // riga. Stessi operandi e stesso ordine -> stesso py0, stessi
                // argomenti di ombraTesto/fillRect, stessi pixel, resa e replay
                // IDENTICI. drawPlayerCar/pose/D20 intoccate.
                const i32 pyRiga = y + r * scala + d;
                for (i32 k = 0; k < 16; ++k)
                    if (righe[r] & (0x8000u >> k)) {
                        const i32 px0 = x0 + k * scala + d, py0 = pyRiga;
                        if (passo == 0) {
                            if (ombraUnPixel) ombraPx(fb_, px0, py0);
                            else ombraTesto(fb_, px0, py0, px0 + scala - 1, py0 + scala - 1);
                        }
                        else fb_.fillRect(px0, py0, px0 + scala - 1, py0 + scala - 1, col);
                    }
            }
            cx += avanti * scala;
        }
    }
}

void Renderer::drawHudDati(const HudDati& d) {
    // Striscia compatta in alto da hud.json (Andrea 07/11): velocita' a
    // sinistra, radio al centro (Game::drawMusica), tempo e gara a destra.
    // Niente box ne' cornici: solo testo con ombra di 1 px, la scena resta libera.
    char buf[32];
    for (const HudElemento& e : hud_) {
        if (e.tipo == "barra" && e.id == "giri") {
            // Contagiri (Andrea 07/11): tacche da 2 px con 1 px d'aria che
            // crescono verso destra (da barra_h a barra_h + 2 px, allineate in
            // basso), colori neon dello spettro (ciano, viola, magenta, passaggi
            // a trama Bayer), punta bianca, zona limite gialla che lampeggia al
            // massimo. Tacche spente: solo un filo scuro sulla riga di fondo.
            static constexpr u32 SCALA[3] = {0xFF00E6FFu, 0xFF963CFFu, 0xFFFF28B4u};
            static constexpr u8 BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};
            const f32 pieno = d.giri < 0.0f ? 0.0f : (d.giri > 1.0f ? 1.0f : d.giri);
            const i32 n = std::max(2, (e.w + 1) / 3);
            const i32 limite = n - std::max(1, n / 6);
            const i32 accese = (i32)(pieno * (f32)n + 0.5f);
            const bool alMassimo = pieno > 0.92f;
            const i32 fondo = e.y + e.h - 1;
            // V48 W2 (28/11, Turno 4): dentro la tacca i valori che dipendono
            // solo dall'indice `i` della tacca (punta, zona limite, posizione
            // sulla scala `t`, indice colore `c`, lampeggio del massimo) venivano
            // ricalcolati per ogni pixel della tacca: `t` e' una divisione float
            // per pixel e `(d.frame/3)%2` un modulo per pixel. Hoistati qui una
            // volta per tacca, con le STESSE espressioni/operandi/ordine ->
            // stessi float/u32, stessi pixel, resa e replay IDENTICI.
            const f32 denomScala = (f32)std::max(1, limite - 1);
            const bool lampeggioMassimo = (d.frame / 3) % 2 != 0;
            if (contagiriPulito_) {
                // Andrea 19/12: stesso contagiri, pixel piu' puliti. Ogni tacca
                // e' di un colore pieno (sfumatura per tacca ciano -> viola ->
                // magenta, niente trama Bayer dentro i 2 px), riga alta un filo
                // piu' chiara come un LED, ombra di 1 px come prima.
                const auto mescola = [](u32 a, u32 b, f32 f) {
                    const auto ch = [&](i32 s) {
                        const f32 x = (f32)((a >> s) & 0xFF), y = (f32)((b >> s) & 0xFF);
                        return (u32)(x + (y - x) * f + 0.5f) << s;
                    };
                    return 0xFF000000u | ch(16) | ch(8) | ch(0);
                };
                for (i32 i = 0; i < n; ++i) {
                    const i32 x = e.x + i * 3;
                    const i32 alto = e.h + (i * 3) / n; // 2, 3, 4 px
                    if (i >= accese) {
                        fb_.fillRect(x, fondo, x + 1, fondo, i >= limite ? 0xFF5A2048u : 0xFF3C3C54u);
                        continue;
                    }
                    fb_.fillRect(x + 1, fondo - alto + 2, x + 2, fondo + 1, 0xFF000000u); // ombra
                    u32 col;
                    if (i == accese - 1 && !alMassimo) col = 0xFFFFFFFFu; // punta
                    else if (i >= limite) col = alMassimo && lampeggioMassimo ? 0xFFFFFFFFu : 0xFFE6FF32u;
                    else {
                        const f32 t = (f32)i / denomScala * 2.0f; // 0..2 lungo la scala
                        const i32 c = std::min(1, (i32)t);
                        col = mescola(SCALA[c], SCALA[c + 1], t - (f32)c);
                    }
                    const u32 luce = col == 0xFFFFFFFFu ? col : mescola(col, 0xFFFFFFFFu, 0.45f);
                    fb_.fillRect(x, fondo - alto + 1, x + 1, fondo, col);
                    fb_.fillRect(x, fondo - alto + 1, x + 1, fondo - alto + 1, luce);
                }
                continue;
            }
            for (i32 i = 0; i < n; ++i) {
                const i32 x = e.x + i * 3;
                const i32 alto = e.h + (i * 3) / n; // 2, 3, 4 px
                if (i >= accese) {
                    fb_.fillRect(x, fondo, x + 1, fondo, i >= limite ? 0xFF5A2048u : 0xFF3C3C54u);
                    continue;
                }
                fb_.fillRect(x + 1, fondo - alto + 2, x + 2, fondo + 1, 0xFF000000u); // ombra
                // Valori della tacca (costanti per i suoi pixel): vedi sopra.
                const bool punta = i == accese - 1 && !alMassimo;
                const bool oltreLimite = i >= limite;
                const f32 t = (f32)i / denomScala * 2.0f; // 0..2 lungo la scala
                const i32 c = std::min(1, (i32)t);
                const f32 frazione = t - (f32)c;
                // V48 W2 (29/11, Turno 1): `frazione` dipende solo dalla tacca
                // `i`, non dal pixel (y,k). Prima `/16.0f` veniva diviso a ogni
                // pixel del contagiri; la soglia `frazione*16` e' calcolata una
                // volta per tacca. Sia `*16` che `/16` sono scaling esatti per
                // potenza di 2, quindi `frazione > (BAYER+0.5)/16` equivale a
                // `(BAYER+0.5) < frazione*16` (confronto stretto identico):
                // stessi colori, stessi pixel, resa e replay IDENTICI.
                const f32 sogliaScala = frazione * 16.0f;
                for (i32 y = fondo - alto + 1; y <= fondo; ++y)
                    for (i32 k = 0; k < 2; ++k) {
                        u32 col;
                        if (punta) col = 0xFFFFFFFFu; // punta
                        else if (oltreLimite) col = alMassimo && lampeggioMassimo ? 0xFFFFFFFFu : 0xFFE6FF32u;
                        else col = ((f32)BAYER[y & 3][(x + k) & 3] + 0.5f) < sogliaScala ? SCALA[c + 1] : SCALA[c];
                        fb_.put(x + k, y, col);
                    }
            }
            continue;
        }
        if (e.tipo == "barra") {
            // Tappe: un segmento per tappa sulla riga di fondo, senza cornice.
            // Fatte piene, in corso lampeggia piano, da fare un filo scuro.
            if (!d.gara) continue;
            const i32 n = std::max(1, d.tappe);
            const i32 passo = (e.w + 1) / n, largo = passo - 1;
            const i32 fondo = e.y + e.h - 1;
            for (i32 i = 0; i < n; ++i) {
                const i32 x = e.x + i * passo;
                const bool spenta = i >= d.tappa || (i == d.tappa - 1 && (d.frame / 30) % 2);
                if (spenta) { fb_.fillRect(x, fondo, x + largo - 1, fondo, 0xFF3C3C54u); continue; }
                fb_.fillRect(x + 1, e.y + 1, x + largo, e.y + e.h, 0xFF000000u); // ombra
                fb_.fillRect(x, e.y, x + largo - 1, fondo, e.coloreRiempimento);
            }
            continue;
        }
        // testo: valore vivo per id; gli elementi di gara spariscono fuori gara.
        const bool soloGara = e.id == "tempo" || e.id == "totale" || e.id == "tappa" || e.id == "posizione";
        if (soloGara && !d.gara) continue;
        const char* valore = nullptr;
        u32 coloreValore = e.colore;
        if (e.id == "distanza") { std::snprintf(buf, sizeof(buf), "%dM", (i32)(d.km * 1000.0f)); valore = buf; }
        else if (e.id == "velocita") { std::snprintf(buf, sizeof(buf), "%3d", d.kmh); valore = buf; }
        else if (e.id == "tempo") {
            std::snprintf(buf, sizeof(buf), "%2d", d.tempoS);
            valore = buf;
            if (d.tempoS <= 10 && (d.frame / 12) % 2) coloreValore = e.coloreLabel; // lampeggia negli ultimi 10 s
        }
        else if (e.id == "totale") {
            const i32 cs = (i32)(d.totaleS * 100.0f);
            std::snprintf(buf, sizeof(buf), "%d'%02d\"%02d", cs / 6000, (cs / 100) % 60, cs % 100);
            valore = buf;
        }
        else if (e.id == "tappa") { std::snprintf(buf, sizeof(buf), "%d/%d", d.tappa, d.tappe); valore = buf; }
        else if (e.id == "posizione") { std::snprintf(buf, sizeof(buf), "%d/%d", d.posizione, d.concorrenti); valore = buf; }
        // allinea "destra": label_pos e valore_pos sono il bordo destro del testo.
        const auto xa = [&e](i32 x, const char* t, i32 scala) { return e.destra ? x - larghezzaTesto(t, scala) : x; };
        // Numero col font grassetto (Andrea 09/11, solo i numeri grandi): stessa
        // x, cifre a passo fisso, linea di base sul fondo delle cifre di prima.
        const auto disegnaValore = [&](i32 x, i32 y, const char* t, u32 col) {
            if (!e.valoreTitolo) { drawTesto(xa(x, t, e.scalaValore), y, t, col, e.scalaValore); return; }
            const i32 w = larghezzaTitolo(t, 1, true);
            const i32 base = y + (FONT_HUD_H - 1) * e.scalaValore + e.scalaValore - 1; // fondo delle cifre 5x7
            drawTitolo(e.destra ? x - w : x, base - FONT_TITOLO_BASE, t, col, 1, true, true);
        };
        if (e.lx >= 0) drawTesto(xa(e.lx, e.label.c_str(), e.scalaLabel), e.ly, e.label.c_str(), e.coloreLabel, e.scalaLabel);
        if (e.id == "posizione" && d.sorpasso > 0.0f && valore && e.vx >= 0) {
            // Sorpasso (Andrea 29/10): la posizione fa un saltello, lampeggia
            // giallo/bianco con una freccia in su accanto, poi torna normale.
            const f32 t = 1.0f - d.sorpasso; // 0 all'inizio del sorpasso
            const i32 su = t < 0.2f ? (i32)(3.0f * std::sin(t / 0.2f * 3.14159f) + 0.5f) : 0;
            const u32 col = (d.frame / 4) % 2 ? 0xFFFFE040u : 0xFFFFFFFFu;
            const i32 largo = e.valoreTitolo ? larghezzaTitolo(valore, 1, true) + 1 : larghezzaTesto(valore, e.scalaValore);
            const i32 vx = e.destra ? e.vx - largo : e.vx;
            disegnaValore(e.vx, e.vy - su, valore, col);
            // Freccia verde accanto, verso l'interno dello schermo.
            const i32 fx = e.destra ? vx - 8 : vx + largo + 3;
            const i32 fy = e.vy - su + 1;
            for (i32 r = 0; r <= 2; ++r) fb_.hline(fx + 2 - r, fx + 2 + r, fy + r, 0xFF40E060u);
            fb_.fillRect(fx + 1, fy + 3, fx + 3, fy + 5, 0xFF40E060u);
            continue;
        }
        if (valore && e.vx >= 0) disegnaValore(e.vx, e.vy, valore, coloreValore);
        if (e.tx >= 0) {
            const char* t = e.testo.c_str();
            drawTesto(xa(e.tx, t, e.scala), e.ty, t, e.colore, e.scala);
        }
    }

    // Messaggi al centro dello schermo.
    auto centro = [this](i32 y, const char* t, i32 scala) {
        drawTesto((Framebuffer::WIDTH - larghezzaTesto(t, scala)) / 2, y, t, 0xFFFFFFFFu, scala);
    };
    if (d.tempoScaduto) centro(96, "TIME UP", 2);
    else if (d.arrivo) {
        centro(70, "GOAL", 3);
        std::snprintf(buf, sizeof(buf), "POS %d/%d", d.posizione, d.concorrenti);
        centro(100, buf, 1);
    } else if (d.tempoExtra > 0) {
        if ((d.frame / 8) % 2 == 0) centro(70, "TIME EXTRA", 2);
        std::snprintf(buf, sizeof(buf), "+%d", d.tempoExtra);
        centro(92, buf, 2);
    } else if (d.bivio && (d.frame / 15) % 2 == 0) {
        // Solo le frecce ai lati, senza LEFT e RIGHT (Andrea 30/12).
        drawTesto(16, 112, "<<", 0xFFFFFFFFu, 1);
        drawTesto(Framebuffer::WIDTH - 16 - larghezzaTesto(">>"), 112, ">>", 0xFFFFFFFFu, 1);
    }
    // Fuori strada: nessuna scritta (Andrea 29/10, ridondante): lo dicono gia'
    // l'erba, il sobbalzo e le scintille.
}

void Renderer::drawLogo(i32 cx, i32 y, bool grande) {
    const Sprite& logo = grande && logoGrande_.width > 0 ? logoGrande_ : logo_;
    if (logo.width <= 0 || logo.palette.empty()) return;
    // V48 W2 (Pi 400, output-identico): logo pixel-per-pixel. `idx % palN` su u8
    // e' invariante: LUT di 256 voci bit-identica; `fb_.put` rifaceva 4 controlli
    // di bounds per pixel su no-op fuori schermo: clamp dei limiti una volta +
    // scrittura diretta nella riga; ordine di scansione e pixel trasparente 0
    // invariati. Stessi pixel, resa e replay IDENTICI. Nessuna costante di
    // gameplay; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const size_t palN = logo.palette.size();
    u32 colLut[256];
    for (i32 i = 0; i < 256; ++i) colLut[i] = logo.palette[(size_t)i % palN];
    const i32 x0 = cx - logo.width / 2;
    const i32 w = logo.width, h = logo.height;
    const i32 xA = std::max(0, x0), xB = std::min(Framebuffer::WIDTH - 1, x0 + w - 1);
    const i32 yA = std::max(0, y), yB = std::min(Framebuffer::HEIGHT - 1, y + h - 1);
    if (xB < xA || yB < yA) return;
    const i32 sx0 = xA - x0; // colonna sorgente al primo pixel visibile
    for (i32 py = yA; py <= yB; ++py) {
        const u8* src = logo.pixels.data() + (size_t)(py - y) * (size_t)w + (size_t)sx0;
        u32* riga = fb_.data() + (size_t)py * (size_t)Framebuffer::WIDTH;
        for (i32 px = xA; px <= xB; ++px) {
            const u8 idx = *src++;
            if (idx != 0) riga[px] = colLut[idx]; // idx==0 trasparente: invariato
        }
    }
}

} // namespace sgl
