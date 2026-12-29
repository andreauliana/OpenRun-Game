// SPDX-License-Identifier: MIT
// Viale (Andrea 20/12, foto e video di via Monsignor Nogara a Udine):
// lv_03 diventa un viale a doppia carreggiata. A sinistra lo spartitraffico
// erboso col cordolo, con alberi spogli e misti, sempreverdi, cespugli rossi
// e i lampioni a Y; oltre, la carreggiata opposta. A destra siepi fitte,
// campi, casa colonica, condomini, capannoni, pannelli e cartelli; una o
// piu' rotatorie con l'isola e gli alberi al centro.
// Si accende col blocco "viale" di livello.json; toglierlo = livello di prima.
//
//   "viale": {
//     "spartitraffico_largo": 1400,   larghezza dello spartitraffico (unita' mondo)
//     "carreggiata_opposta": 2400,
//     "alberi_ogni": 2400,            passo medio degli alberi dello spartitraffico
//     "lampioni_ogni": 8000,          lampioni a Y sullo spartitraffico
//     "rotatorie": [0.36, 0.72]       posizione delle rotatorie (frazione della tappa)
//   }
// Sprite: GRAFICA/scenari/lv_03_foglie/oggetti/obj_viale_*.png (disegna_viale_nogara.py).
#include "game/game.h"
#include "game/paesaggio.h"
#include "core/json_mini.h"
#include "render/sprite_raw.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sgl {
namespace {

// Altezze a schermo (unita' mondo, come paesaggio.cpp: la strada e' larga 2400).
constexpr f32 H_ALBERO = 2700.0f;
constexpr f32 H_SEMPREVERDE = 1700.0f;
constexpr f32 H_CESPUGLIO = 520.0f;
constexpr f32 H_LAMPIONE = 3300.0f;
constexpr f32 H_SIEPE = 800.0f; // Andrea 20/12: arbusti tondi oltre una fascia d'erba
constexpr f32 H_DISTRIBUTORE = 2300.0f;
constexpr f32 H_CASA = 2600.0f;
constexpr f32 H_CONDOMINIO = 2900.0f;
constexpr f32 H_CAPANNONE = 2200.0f;
constexpr f32 H_CARTELLO = 1100.0f;
constexpr f32 H_PANNELLO = 1900.0f;
constexpr f32 H_FRECCIA_BLU = 500.0f;
// Rotatoria vera (Andrea 20/12: la prima, stretta in mezzo alla strada,
// "sembra un ostacolo tutto d'un tratto"): isola tonda grande sullo
// spartitraffico, centro ISOLA_DAL_BORDO a sinistra del nostro bordo, anello a
// due corsie attorno. Le nostre corsie la sfiorano a destra; il traffico a -600
// passa libero (bordo dell'isola a -850).
constexpr f32 ISOLA_DAL_BORDO = 1450.0f; // Andrea 20/12 sera: "maybe bigger", stessa sporgenza nelle corsie
constexpr f32 ISOLA_R = 1800.0f;
constexpr f32 ANELLO = 1300.0f;
constexpr f32 META_AUTO = 120.0f;
constexpr f32 SPOSTA_ROTATORIA = 2200.0f; // isola sulla linea dritta della strada
// Andrea 29/12 ("la rotatoria, i possibili incidenti, la guida che sia piu'
// realistica"): prima l'auto girava attorno all'isola da sola. Ora il giro si
// guida: entrando l'auto tende ad andare dritta, cioe' verso l'isola, di
// DRITTO della curva della strada; uscendo tende verso destra. Dal centro,
// senza sterzare, si finisce a sfiorare l'isola; piu' piano si va, piu' tempo
// c'e' per sterzare.
constexpr f32 RAMPA_ROTATORIA = 12000.0f; // entrata e uscita della curva (10000 fino al 29/12)
constexpr f32 DRITTO = 0.25f;
// Botta sull'isola: forza = velocita' (0..1) x quanto la si prende di fronte
// (0 = la si striscia di fianco, 1 = in pieno). Forte e di fronte e' un
// incidente, a velocita' media si striscia e si rimbalza, piano ci si ferma quasi.
constexpr f32 ISOLA_INCIDENTE = 0.30f;
constexpr f32 ISOLA_STRISCIA_PERDE = 0.15f; // sempre
constexpr f32 ISOLA_FRONTE_PERDE = 0.9f;    // in piu', per quanto e' di fronte
constexpr f32 ISOLA_RIMBALZO = 520.0f;      // unita'/s verso la corsia
constexpr f32 ISOLA_FUORI_PER_S = 2400.0f;  // l'auto esce dal cordolo a questa velocita', senza salti
constexpr f32 INIZIO_LIBERO_Z = 3000.0f; // griglia di partenza
// Andrea 21/12: "nella parte iniziale e finale di quel percorso non ci deve
// essere la doppia corsia". Alla punta si fanno ~29000 unita' al secondo e se
// ne vedono 60000 davanti: strada singola per i primi ~2,5 s (all'inizio il
// viale non si vede ancora) e per gli ultimi ~2 s prima del bivio.
constexpr f32 VIALE_PIENO_DA = 90000.0f;    // viale tutto aperto da qui (la rampa finisce qui)
constexpr f32 VIALE_FINE_LIBERA = 80000.0f; // e comincia a richiudersi qui, prima del bivio

const char* const NOMI[] = {
    "albero_spoglio_a", "albero_spoglio_b", "albero_foglie", "sempreverde", "cespuglio_rosso",
    "lampione_y", "siepe", "casa_colonica", "condominio", "capannone", "cartello_rotatoria",
    "triangolo_rotatoria", "cartello_udine", "isola_rotatoria", "freccia_blu", "pannello", "distributore"};

f32 numero(const JsonObject& o, const char* k, f32 def) {
    JsonValue v;
    return jsonGet(o, k, v) && jsonIsNumber(v) ? (f32)jsonAsNumber(v) : def;
}

f32 scalaPer(const Sprite& s, f32 altezza) {
    return s.height > 0 ? altezza / ((f32)s.height * Renderer::SPRITE_WORLD_PX) : 1.0f;
}

} // namespace

void Game::leggiViale(const JsonValue* radice) {
    viale_ = Viale{};
    if (!radice || !jsonIsObject(*radice)) return;
    JsonValue blocco;
    if (!jsonGet(jsonAsObject(*radice), "viale", blocco) || !jsonIsObject(blocco)) return;
    const JsonObject& o = jsonAsObject(blocco);
    viale_.attivo = true;
    viale_.spartitraffico = std::clamp(numero(o, "spartitraffico_largo", 1400.0f), 400.0f, 4000.0f);
    viale_.opposta = std::clamp(numero(o, "carreggiata_opposta", 2400.0f), 0.0f, 4800.0f);
    viale_.alberiOgni = std::max(800.0f, numero(o, "alberi_ogni", 2400.0f));
    viale_.lampioniOgni = std::max(0.0f, numero(o, "lampioni_ogni", 8000.0f));
    if (viale_.lampioniOgni > 0.0f) viale_.lampioniOgni = std::max(viale_.lampioniOgni, 2000.0f);
    JsonValue r;
    if (jsonGet(o, "rotatorie", r) && jsonIsArray(r))
        for (const JsonValue& v : jsonAsArray(r))
            if (jsonIsNumber(v) && jsonAsNumber(v) > 0.05 && jsonAsNumber(v) < 0.9)
                viale_.rotatorie.push_back((f32)jsonAsNumber(v));
}

const Sprite* Game::spriteViale(const std::string& nome) const {
    static_assert(sizeof(NOMI) / sizeof(NOMI[0]) == VIALE_SPRITE);
    for (i32 i = 0; i < VIALE_SPRITE; ++i)
        if (nome == NOMI[i]) return &spriteViale_[i];
    return nullptr;
}

bool Game::vialeCasa(const std::string& nome) {
    return nome == "casa_colonica" || nome == "condominio" || nome == "capannone";
}

void Game::preparaViale(const std::string& livelloId) {
    isoleZ_.clear();
    verdeBivio_.clear();
    verdeBivioRamo_.clear();
    road_.impostaSpostamenti({}, 0.0f, 0.0f, 0.0f);
    if (!viale_.attivo) return;
    for (i32 i = 0; i < VIALE_SPRITE; ++i)
        spriteViale_[i] = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + livelloId +
                                                       "/viale_" + NOMI[i] + ".sglraw"));
    enum { A_SPOGLIO, A_SPOGLIO_B, A_FOGLIE, SEMPREVERDE, CESPUGLIO, LAMPIONE, SIEPE, CASA, CONDOMINIO,
           CAPANNONE, CART_ROT, TRIANGOLO, UDINE, ISOLA, FRECCIA, PANNELLO, DISTRIBUTORE };

    const f32 meta = Road::ROAD_HALF_WORLD;
    const f32 xSpart = -(meta + viale_.spartitraffico * 0.5f);              // centro dello spartitraffico
    const f32 oltre = viale_.spartitraffico + viale_.opposta;               // quanto si sposta la sinistra
    const f32 giro = (f32)road_.totalLength();
    const f32 fine = road_.bivioAttivo() ? road_.bivioInizioZ() : giro; // il bivio resta com'e'
    auto vicinoIsola = [&](f32 z, f32 d) {
        for (f32 zi : isoleZ_) if (std::fabs(z - zi) < d) return true;
        return false;
    };
    auto libero = [&](f32 z) {
        if (z < INIZIO_LIBERO_Z || z >= fine || road_.galleriaAt(z)) return false;
        return std::fabs(road_.incrocioD(z)) > Road::INCROCIO_ZONA + 600.0f;
    };
    auto extra = [&](f32 z) { return (road_.larghezzaAt(z) - 1.0f) * meta; };
    // Andrea 20/12 sera: inizio e fine graduali come negli altri livelli,
    // strada semplice prima del bivio. Spartitraffico, alberi e lampioni in
    // mezzo solo dove il viale e' pieno.
    vialePienoDa_ = VIALE_PIENO_DA;
    vialePienoFino_ = fine - VIALE_FINE_LIBERA;
    auto pieno = [&](f32 z) { return z >= vialePienoDa_ && z <= vialePienoFino_; };
    auto citta = [&](f32 z) { return zonaPaesaggioAt(z) == Zona::Citta; };
    // Rotatorie fuori dal tratto in citta' e da incroci e gallerie (Andrea
    // 20/12: due di seguito dopo un tratto lungo): se cade li', si sposta
    // avanti; fra due rotatorie almeno MIN_FRA_ISOLE.
    {
        constexpr f32 MIN_FRA_ISOLE = 30000.0f, MARGINE = 4000.0f, MARGINE_CITTA = 14000.0f;
        auto adatta = [&](f32 z) {
            for (f32 d = -MARGINE_CITTA; d <= MARGINE_CITTA; d += 1000.0f) // arredi della citta' (funghi, portali)
                if (citta(z + d)) return false;
            for (f32 d = -MARGINE; d <= MARGINE; d += 1000.0f)
                if ( road_.galleriaAt(z + d) || std::fabs(road_.incrocioD(z + d)) < Road::INCROCIO_ZONA + 9000.0f) // lontano dagli arredi degli incroci
                    return false;
            return true;
        };
        f32 ultima = -1e9f;
        for (f32 f : viale_.rotatorie) {
            f32 z = std::max(std::round(f * giro / Road::SEG_LEN) * Road::SEG_LEN, ultima + MIN_FRA_ISOLE);
            z = std::max(z, VIALE_PIENO_DA + 6000.0f); // non nella rampa d'ingresso
            while (z < fine - VIALE_FINE_LIBERA - 6000.0f && !adatta(z)) z += (f32)Road::SEG_LEN * 5.0f;
            if (z >= fine - VIALE_FINE_LIBERA - 6000.0f) continue;
            if (z < fine - 20000.0f) { isoleZ_.push_back(z); ultima = z; }
        }
    }
    // Rotatoria vera (Andrea 20/12): l'isola sta sulla linea dritta della
    // strada e la carreggiata gira attorno, spostandosi a destra di
    // SPOSTA_ROTATORIA e tornando dopo; chi guida lo sente in guidaRotatoria().
    road_.impostaSpostamenti(isoleZ_, SPOSTA_ROTATORIA, ISOLA_R + ANELLO + 600.0f, RAMPA_ROTATORIA);

    // Il paesaggio psichedelico lascia il posto al viale: fuori citta' via
    // tutto tranne i cartelli di curva; in citta' (e i cartelloni) la
    // sinistra si sposta oltre la carreggiata opposta.
    oggettiStrada_.erase(std::remove_if(oggettiStrada_.begin(), oggettiStrada_.end(),
                                        [&](const SpriteInstance& o) {
                                            const bool freccia = o.sprite && o.sprite->width == 32 && o.sprite->height == 40;
                                            // Andrea 20/12 sera ("questi cartelli gialli non sono tanto corretti"):
                                            // alla rotatoria bastano i suoi cartelli, via anche le frecce di curva.
                                            if (vicinoIsola(o.worldZ, 7000.0f)) return true; // attorno alle rotatorie solo il viale
                                            return !freccia && !citta(o.worldZ);
                                        }),
                         oggettiStrada_.end());
    {
        Renderer::VialeFrame vf;
        vf.pienoDa = vialePienoDa_;
        vf.pienoFino = vialePienoFino_;
        vf.spartitraffico = viale_.spartitraffico;
        vf.opposta = viale_.opposta;
        // A sinistra ognuno resta al suo posto se la carreggiata opposta e'
        // ancora lontana, altrimenti va subito oltre; dove la strada corre di
        // traverso non c'e' un "oltre" e l'oggetto si toglie.
        for (std::vector<SpriteInstance>* v : {&oggettiStrada_, &cartelloni_})
            v->erase(std::remove_if(v->begin(), v->end(), [&](SpriteInstance& o) {
                if (o.worldX >= -meta * 0.5f) return false;
                if (vf.fuoriPieno(o.worldZ) <= 0.0f) { o.worldX -= oltre; return false; }
                f32 vicino = 0.0f, lontano = 0.0f;
                if (!vf.bordiOpposta(o.worldZ, vicino, lontano)) return false;
                const f32 mezza = o.sprite ? 0.5f * (f32)o.sprite->width * Renderer::SPRITE_WORLD_PX * o.scale : 0.0f;
                const f32 dalBordo = -o.worldX - (meta + extra(o.worldZ));
                if (dalBordo + mezza + 200.0f < vicino) return false;
                if (lontano >= Renderer::VialeFrame::LONTANO) return true;
                o.worldX -= lontano;
                return false;
            }), v->end());
    }

    u32 h = seed_ ^ 0x56494C45u;
    auto caso = [&h]() { h = h * 1664525u + 1013904223u; return (f32)((h >> 8) & 0xFFFF) / 65536.0f; };
    auto metti = [&](i32 tipo, f32 x, f32 z, f32 altezza) {
        const Sprite& s = spriteViale_[tipo];
        if (s.width <= 0) return;
        SpriteInstance o;
        o.worldZ = z;
        o.worldX = x;
        // Andrea 20/12: anche le case del viale con la parete laterale
        // (chiave palazzi_profondi, come i palazzi del paesaggio).
        o.palazzo = tipo == CASA || tipo == CONDOMINIO || tipo == CAPANNONE;
        o.scale = scalaPer(s, altezza);
        // Andrea 20/12 sera: 0.55 della larghezza faceva un fianco piu' grande
        // della facciata (prospettiva strana); ora un terzo, tetto piatto.
        if (o.palazzo) o.profondita = 0.33f * (f32)s.width * Renderer::SPRITE_WORLD_PX * o.scale;
        o.fiancoPiatto = o.palazzo;
        o.sprite = &s;
        lampioni_.push_back(o);
    };
    auto metaLarga = [&](i32 tipo, f32 altezza) {
        const Sprite& s = spriteViale_[tipo];
        return 0.5f * (f32)s.width * Renderer::SPRITE_WORLD_PX * scalaPer(s, altezza);
    };
    // Andrea 20/12 sera ("maybe add some cespugli around these buildings"):
    // ogni casa ha qualche cespuglio basso davanti e sullo spigolo verso la
    // strada, misto a un pezzo di siepe; mai piu' alti del piano terra.
    auto casa = [&](i32 tipo, f32 x, f32 z, f32 alt) {
        metti(tipo, x, z, alt);
        const f32 m = metaLarga(tipo, alt);
        const f32 verso = x > 0.0f ? -1.0f : 1.0f; // verso la strada
        const f32 spigolo = x + verso * m;
        metti(CESPUGLIO, spigolo + verso * (250.0f + 200.0f * caso()), z - 150.0f, H_CESPUGLIO * (0.8f + 0.3f * caso()));
        metti(CESPUGLIO, spigolo - verso * (300.0f + 0.3f * m * caso()), z - 380.0f, H_CESPUGLIO * (0.7f + 0.3f * caso()));
        if (caso() < 0.6f) metti(SIEPE, x + verso * (0.2f * m * caso()), z - 420.0f, H_SIEPE * (0.55f + 0.2f * caso()));
        if (caso() < 0.5f) metti(CESPUGLIO, spigolo + verso * 150.0f, z + 0.6f * m, H_CESPUGLIO * (0.8f + 0.3f * caso()));
    };

    // Lampioni a Y al centro dello spartitraffico.
    lampioniZ_.clear();
    if (viale_.lampioniOgni > 0.0f)
        for (f32 z = viale_.lampioniOgni * 0.5f; z < giro; z += viale_.lampioniOgni) {
            if (!libero(z) || !pieno(z) || vicinoIsola(z, ISOLA_R + ANELLO + 600.0f)) continue;
            metti(LAMPIONE, xSpart - extra(z), z, H_LAMPIONE);
            lampioniZ_.push_back(z);
        }
    // Alberi misti dello spartitraffico (non a metronomo), qualche cespuglio.
    // Fin dove arriverebbe un bivio lungo BIVIO_SEG: i numeri a caso consumati qui
    // (e quindi siepi e case piu' sotto) non cambiano se si accorcia il bivio.
    const f32 fineAlberi = road_.bivioAttivo() ? fine + (f32)(Road::BIVIO_SEG * Road::SEG_LEN) : giro;
    for (f32 z = INIZIO_LIBERO_Z; z < fineAlberi; z += viale_.alberiOgni * (0.7f + 0.6f * caso())) {
        if (!libero(z) || !pieno(z) || vicinoIsola(z, ISOLA_R + ANELLO + 600.0f)) continue;
        bool vicinoLampione = false;
        for (f32 zl : lampioniZ_) if (std::fabs(zl - z) < 700.0f) vicinoLampione = true;
        if (vicinoLampione) continue;
        const f32 x = xSpart - extra(z) + (caso() - 0.5f) * viale_.spartitraffico * 0.3f;
        const f32 k = caso();
        if (k < 0.12f) continue; // un buco ogni tanto
        if (k < 0.34f) metti(SEMPREVERDE, x, z, H_SEMPREVERDE * (0.8f + 0.4f * caso()));
        else if (k < 0.56f) metti(A_SPOGLIO_B, x, z, H_ALBERO * (0.85f + 0.3f * caso()));
        else if (k < 0.74f) metti(A_FOGLIE, x, z, H_ALBERO * (0.85f + 0.3f * caso()));
        else metti(A_SPOGLIO, x, z, H_ALBERO * (0.85f + 0.3f * caso()));
        if (caso() < 0.3f) metti(CESPUGLIO, x + (caso() - 0.5f) * 300.0f, z + 300.0f, H_CESPUGLIO);
    }

    // Destra: tratti di siepe alta e tratti aperti sui campi con le case.
    const f32 mSiepe = metaLarga(SIEPE, H_SIEPE);
    f32 z = INIZIO_LIBERO_Z;
    bool siepe = true;
    i32 distributori = 0;
    while (z < fine) {
        const f32 lungo = siepe ? 14000.0f + 22000.0f * caso() : 10000.0f + 16000.0f * caso();
        const f32 zFine = std::min(fine, z + lungo);
        if (siepe) {
            // Andrea 20/12: arbusti bassi e misti (non blocchi alti che coprono
            // le case), su due file: una vicina alla strada e una piu' in fondo.
            for (f32 zz = z; zz < zFine; zz += 650.0f) {
                if (!libero(zz) || citta(zz) || vicinoIsola(zz, 1500.0f)) continue;
                const f32 k = caso();
                const f32 x0 = meta + extra(zz) + 900.0f;
                if (k < 0.62f) metti(SIEPE, x0 + mSiepe + 120.0f * caso(), zz, H_SIEPE * (0.7f + 0.5f * caso()));
                else if (k < 0.82f) metti(CESPUGLIO, x0 + 300.0f + 400.0f * caso(), zz, H_CESPUGLIO * (1.0f + 0.6f * caso()));
                else if (k < 0.92f) metti(SEMPREVERDE, x0 + 500.0f + 600.0f * caso(), zz, H_SEMPREVERDE * (0.55f + 0.3f * caso()));
                if (caso() < 0.22f) metti(SIEPE, x0 + 2600.0f + mSiepe + 1500.0f * caso(), zz + 300.0f, H_SIEPE * (0.6f + 0.4f * caso()));
            }
        } else {
            // Campo aperto: una casa o un capannone lontani, un pannello o un cartello.
            const f32 zc = z + lungo * (0.3f + 0.4f * caso());
            if (libero(zc) && !citta(zc)) {
                const f32 k = caso();
                const i32 tipo = k < 0.35f ? CASA : (k < 0.7f ? CONDOMINIO : CAPANNONE);
                const f32 alt = tipo == CASA ? H_CASA : (tipo == CONDOMINIO ? H_CONDOMINIO : H_CAPANNONE);
                // Andrea 20/12 sera ("troppo sconnessi tra di loro"): le case stanno su
                // una sola linea di facciata, come lungo una via vera.
                casa(tipo, meta + extra(zc) + 2600.0f + metaLarga(tipo, alt) + 300.0f * caso(), zc, alt);
                if (caso() < 0.6f) {
                    const f32 z2 = zc + 4000.0f + 3000.0f * caso();
                    const i32 t2 = tipo == CONDOMINIO ? CASA : CONDOMINIO;
                    const f32 a2 = t2 == CASA ? H_CASA : H_CONDOMINIO;
                    if (libero(z2)) casa(t2, meta + extra(z2) + 2600.0f + metaLarga(t2, a2) + 300.0f * caso(), z2, a2);
                }
            }
            // Distributore di benzina vicino alla strada (al massimo due per tappa).
            const f32 zd = z + lungo * 0.12f;
            bool distributoreQui = false;
            if (distributori < 2 && libero(zd) && !citta(zd) && caso() < 0.55f) {
                metti(DISTRIBUTORE, meta + extra(zd) + 900.0f + metaLarga(DISTRIBUTORE, H_DISTRIBUTORE), zd, H_DISTRIBUTORE);
                ++distributori;
                distributoreQui = true;
            }
            const f32 zp = z + 1500.0f;
            if (libero(zp) && !citta(zp) && caso() < 0.6f)
                metti(PANNELLO, meta + extra(zp) + 520.0f, zp, H_PANNELLO);
            for (f32 zz = z; zz < zFine; zz += 900.0f)
                if (libero(zz) && caso() < 0.18f && !(distributoreQui && std::fabs(zz - zd) < 3000.0f))
                    metti(CESPUGLIO, meta + extra(zz) + 600.0f + 1200.0f * caso(), zz, H_CESPUGLIO);
        }
        z = zFine;
        siepe = !siepe;
    }

    // Cartello UDINE all'inizio della citta' (primo segmento in zona citta').
    bool eraCitta = false;
    for (f32 zz = INIZIO_LIBERO_Z; zz < fine; zz += (f32)Road::SEG_LEN) {
        const bool c = citta(zz);
        if (c && !eraCitta && libero(zz - 1200.0f)) metti(UDINE, meta + extra(zz) + 520.0f, zz - 1200.0f, H_CARTELLO);
        eraCitta = c;
    }

    // Rotatorie: isola tonda con alberi misti (come lo spartitraffico), il
    // cartello blu "passa a destra" sul davanti, preavvisi a destra.
    // Andrea 20/12 sera: la rotonda ha una strada di traverso che entra da
    // destra ed esce a sinistra: niente siepi, case o pannelli sopra.
    constexpr f32 TRAVERSA = Renderer::VialeFrame::TRAVERSA_META;
    for (f32 zi : isoleZ_) {
        const f32 xi = -(meta + extra(zi)) - ISOLA_DAL_BORDO;
        lampioni_.erase(std::remove_if(lampioni_.begin(), lampioni_.end(),
                                       [&](const SpriteInstance& o) {
                                           return std::fabs(o.worldZ - zi) < TRAVERSA + 400.0f &&
                                                  (o.worldX > meta || o.worldX < xi - ISOLA_R - ANELLO);
                                       }),
                        lampioni_.end());
    }
    for (f32 zi : isoleZ_) {
        const f32 xi = -(meta + extra(zi)) - ISOLA_DAL_BORDO;
        const f32 r = ISOLA_R;
        metti(A_SPOGLIO, xi + r * 0.05f, zi + r * 0.15f, H_ALBERO * 1.15f);
        metti(SEMPREVERDE, xi - r * 0.45f, zi - r * 0.10f, H_SEMPREVERDE);
        metti(A_FOGLIE, xi + r * 0.40f, zi + r * 0.45f, H_ALBERO * 0.95f);
        metti(A_SPOGLIO_B, xi - r * 0.30f, zi + r * 0.55f, H_ALBERO * 0.9f);
        metti(CESPUGLIO, xi + r * 0.30f, zi - r * 0.62f, H_CESPUGLIO);
        metti(CESPUGLIO, xi - r * 0.15f, zi - r * 0.70f, H_CESPUGLIO * 0.9f);
        metti(FRECCIA, xi + r * 0.62f, zi - r * 0.68f, H_FRECCIA_BLU * 1.8f);
        metti(LAMPIONE, xi - r * 0.05f, zi - r * 0.35f, H_LAMPIONE * 1.1f);
        metti(TRIANGOLO, meta + 520.0f, zi - 9000.0f, H_CARTELLO * 1.1f);
        metti(CART_ROT, meta + 560.0f, zi - 5200.0f, H_CARTELLO * 1.3f);
        metti(CART_ROT, -meta - 420.0f, zi - 5200.0f, H_CARTELLO * 1.3f);
        metti(LAMPIONE, meta + 700.0f, zi - TRAVERSA - 500.0f, H_LAMPIONE * 1.15f); // all'angolo della traversa
        // Andrea 20/12: edifici attorno alla rotatoria (a destra e oltre l'opposta).
        casa(CONDOMINIO, meta + 2300.0f + metaLarga(CONDOMINIO, H_CONDOMINIO), zi + TRAVERSA + 1100.0f, H_CONDOMINIO);
        casa(CASA, meta + 2300.0f + metaLarga(CASA, H_CASA), zi - 3200.0f, H_CASA);
        metti(CAPANNONE, -meta - oltre - 1800.0f - metaLarga(CAPANNONE, H_CAPANNONE), zi + TRAVERSA + 900.0f, H_CAPANNONE);
    }

    std::stable_sort(lampioni_.begin(), lampioni_.end(),
                     [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
    std::printf("viale %s: %zu oggetti, %zu lampioni a Y, %zu rotatorie, pieno %.0f..%.0f di %.0f\n", livelloId.c_str(),
                lampioni_.size(), lampioniZ_.size(), isoleZ_.size(), vialePienoDa_, vialePienoFino_, giro);
}

void Game::preparaVerdeBivio() {
    // Andrea 28/12: "la parte finale del tracciato del liv. 3 e' un po' troppo
    // lunga, e senza elementi". Stesso verde e stesse case del viale, piu'
    // radi, ai due lati della strada che si apre e fra i due rami. Solo i
    // disegni gia' caricati; niente lampioni (le pozze di luce sono del viale).
    verdeBivio_.clear();
    verdeBivioRamo_.clear();
    enum { SEMPREVERDE = 3, CESPUGLIO = 4, SIEPE = 6, CASA = 7, CONDOMINIO = 8, A_FOGLIE = 2, A_SPOGLIO = 0 };
    constexpr f32 PASSO = 2000.0f, PRIMA_DEL_CHECK = 5000.0f; // il checkpoint resta libero
    const f32 meta = Road::ROAD_HALF_WORLD;
    const f32 inizio = road_.bivioInizioZ(), giro = (f32)road_.totalLength();
    u32 h = seed_ ^ 0x42495649u;
    auto caso = [&h]() { h = h * 1664525u + 1013904223u; return (f32)((h >> 8) & 0xFFFF) / 65536.0f; };
    // dal: distanza del bordo del disegno dal bordo della strada (rami) o x dal centro (fra i rami).
    auto metti = [&](i32 tipo, i32 ramo, f32 z, f32 dal, f32 altezza) {
        const Sprite& s = spriteViale_[tipo];
        if (s.width <= 0) return;
        const Road::Carreggiate c = road_.carreggiate(z, 0);
        SpriteInstance o;
        o.worldZ = z;
        o.scale = scalaPer(s, altezza);
        const f32 larga = (f32)s.width * Renderer::SPRITE_WORLD_PX * o.scale;
        // Dopo la scelta il ramo torna largo intero: si parte dal bordo intero.
        o.worldX = ramo == 0 ? dal : (f32)ramo * (c.centro[1] + meta + dal + 0.5f * larga);
        o.palazzo = tipo == CASA || tipo == CONDOMINIO;
        if (o.palazzo) o.profondita = 0.33f * larga;
        o.fiancoPiatto = o.palazzo;
        o.sprite = &s;
        verdeBivio_.push_back(o);
        verdeBivioRamo_.push_back((i8)ramo);
    };
    i32 k = 0;
    for (f32 z = inizio; z < giro - PRIMA_DEL_CHECK; z += PASSO, ++k) { // z crescente: gia' ordinati
        // Case a gruppi, una ogni ~14 file, un lato alla volta.
        const i32 latoCasa = k % 14 == 6 ? 1 : (k % 14 == 13 ? -1 : 0);
        for (i32 ramo : {-1, 1}) {
            const f32 q = caso();
            if (ramo == latoCasa) {
                const bool condominio = caso() < 0.5f;
                metti(CESPUGLIO, ramo, z - 80.0f, 1900.0f, H_CESPUGLIO); // davanti alla casa, non dentro (29/12)
                metti(condominio ? CONDOMINIO : CASA, ramo, z, 2300.0f, condominio ? H_CONDOMINIO : H_CASA);
            } else if (q < 0.34f) metti(SIEPE, ramo, z, 700.0f + 500.0f * caso(), H_SIEPE * (0.7f + 0.4f * caso()));
            else if (q < 0.54f) metti(CESPUGLIO, ramo, z, 500.0f + 900.0f * caso(), H_CESPUGLIO * (0.9f + 0.5f * caso()));
            else if (q < 0.70f) metti(SEMPREVERDE, ramo, z, 800.0f + 1500.0f * caso(), H_SEMPREVERDE * (0.7f + 0.4f * caso()));
            else if (q < 0.88f) metti(caso() < 0.5f ? A_FOGLIE : A_SPOGLIO, ramo, z, 600.0f + 1500.0f * caso(), H_ALBERO * (0.8f + 0.3f * caso()));
        }
        // Fra i due rami, dopo la cuspide e dove c'e' posto anche a ramo intero.
        const Road::Carreggiate c = road_.carreggiate(z, 0);
        if (z > road_.bivioBloccoZ() + 2000.0f && c.doppia && k % 2 == 0)
            metti(k % 6 == 0 ? A_FOGLIE : (k % 6 == 2 ? SEMPREVERDE : CESPUGLIO), 0, z, 200.0f * (caso() - 0.5f),
                  k % 6 == 0 ? H_ALBERO * 0.85f : (k % 6 == 2 ? H_SEMPREVERDE * 0.7f : H_CESPUGLIO));
    }
}

void Game::aggiungiVerdeBivio() {
    // A scelta aperta il ramo r ha il centro a r*BIVIO_DIST; a scelta fatta
    // l'auto e' ricentrata sul suo ramo e l'altro curva via: ogni oggetto tiene
    // la distanza dal suo ramo, cosi' niente scatti e niente alberi sull'asfalto.
    if (verdeBivio_.empty() || !road_.bivioAttivo()) return;
    const f32 z0 = road_.playerZ, z1 = z0 + (f32)((Road::DRAW_DIST + 2) * Road::SEG_LEN);
    if (z1 < verdeBivio_.front().worldZ) return;
    for (size_t i = 0; i < verdeBivio_.size(); ++i) {
        const SpriteInstance& o = verdeBivio_[i];
        if (o.worldZ < z0) continue;
        if (o.worldZ >= z1) break;
        SpriteInstance s = o;
        if (latoBivio_ != 0) {
            const i32 ramo = verdeBivioRamo_[i];
            if (ramo == 0 || ramo == latoBivio_) s.worldX -= (f32)latoBivio_ * Road::BIVIO_DIST;
            else {
                const f32 apertoX = (f32)ramo * road_.carreggiate(o.worldZ, 0).centro[1];
                s.worldX += road_.carreggiate(o.worldZ, latoBivio_).centro[1] - apertoX;
            }
        }
        scenaSprites_.push_back(s);
    }
}

void Game::guidaRotatoria(f32 zPrima) {
    if (isoleZ_.empty() || arrivo_ || playerFlipping_ || road_.playerZ <= zPrima) return;
    const f32 qui = 0.5f * (URTO_Z_MIN + URTO_Z_MAX); // all'altezza dell'auto
    player_.x -= DRITTO * (road_.spostamentoAt(road_.playerZ + qui) - road_.spostamentoAt(zPrima + qui));
}

f32 Game::isolaBordoDestro(f32& fronte) const {
    // Isola della rotatoria: ostacolo vero (Andrea 19/12: niente urti
    // invisibili ne' oggetti attraversati). L'auto copre a schermo da
    // URTO_Z_MIN a URTO_Z_MAX davanti alla telecamera: si prende il punto
    // dell'isola piu' largo in quel tratto, e l'auto dove si vede.
    const f32 giro = (f32)road_.totalLength();
    if (isoleZ_.empty() || giro <= 0.0f) return -1e9f;
    for (f32 z : isoleZ_) {
        f32 dz = std::fmod(z - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        const f32 d = std::max(0.0f, std::max(URTO_Z_MIN - dz, dz - URTO_Z_MAX));
        if (d >= ISOLA_R) continue;
        const f32 meta = Road::ROAD_HALF_WORLD;
        const f32 xi = -(meta + (road_.larghezzaAt(z) - 1.0f) * meta) - ISOLA_DAL_BORDO;
        const f32 h = std::sqrt(ISOLA_R * ISOLA_R - d * d);
        const f32 x = urtiASchermo_ ? xAutoVista(0.5f * (URTO_Z_MIN + URTO_Z_MAX)) : player_.x;
        if (x - META_AUTO < xi + h && x + META_AUTO > xi - h) {
            // Dove il fianco sinistro incontra il cerchio: di quanto e' di fronte.
            const f32 k = std::clamp((x - META_AUTO - xi) / ISOLA_R, 0.0f, 1.0f);
            fronte = std::sqrt(1.0f - k * k);
            return xi + h + player_.x - x; // in player_.x
        }
    }
    return -1e9f;
}

void Game::aggiornaViale() {
    f32 fronte = 0.0f;
    const f32 bordoIsola = isolaBordoDestro(fronte);
    const bool tocca = bordoIsola > -1e8f && !playerFlipping_ && !arrivo_;
    if (tocca && !isolaToccata_) {
        ++urtiGara_;
        segnaBotta(-1);
        mixer_.suonaUrto(false);
        if (player_.speed / player_.maxSpeed() * fronte >= ISOLA_INCIDENTE) {
            isolaToccata_ = true;
            ribalta(); // si riparte al centro della corsia
            return;
        }
        player_.speed *= std::max(0.1f, 1.0f - ISOLA_STRISCIA_PERDE - ISOLA_FRONTE_PERDE * fronte);
        urtoTraffico_ = true;
        urtoEffettoDurataS_ = 0.55f;
        urtoEffettoS_ = urtoEffettoDurataS_;
    }
    if (tocca) {
        // Si rimbalza sempre a destra, nella nostra corsia (l'isola sta a sinistra).
        player_.vSterzo = std::max(player_.vSterzo, 0.0f);
        player_.vSpinta = std::max(player_.vSpinta, ISOLA_RIMBALZO);
        player_.vLat = player_.vSterzo + player_.vSpinta;
        player_.x = std::min(bordoIsola + META_AUTO, player_.x + ISOLA_FUORI_PER_S / (f32)frequenzaHz_);
    }
    isolaToccata_ = tocca;
}

void Game::disegnaFondoViale() {
    if (viale_.attivo) ren_.disegnaFondoViale(fotogrammaViale(road_.playerZ));
}

void Game::disegnaFondoVialeOltre(Renderer& ren, const Road& ora) const {
    // Questa e' la tappa seguente: la telecamera e' ancora su `ora`, prima del
    // checkpoint. Stessi bordi che si vedranno un attimo dopo (Andrea 29/12).
    if (!viale_.attivo) return;
    Renderer::VialeFrame v = fotogrammaViale(ora.playerZ - (f32)ora.totalLength());
    v.stradaOltre = &road_;
    ren.disegnaFondoViale(v);
}

Renderer::VialeFrame Game::fotogrammaViale(f32 playerZ) const {
    Renderer::VialeFrame v;
    v.playerZ = playerZ;
    v.spartitraffico = viale_.spartitraffico;
    v.opposta = viale_.opposta;
    v.isoleZ = isoleZ_.data();
    v.nIsole = (i32)isoleZ_.size();
    v.zFine = road_.bivioAttivo() ? road_.bivioInizioZ() : (f32)road_.totalLength();
    v.isolaDalBordo = ISOLA_DAL_BORDO;
    v.isolaR = ISOLA_R;
    v.anello = ANELLO;
    v.pienoDa = vialePienoDa_;
    v.pienoFino = vialePienoFino_;
    return v;
}

} // namespace sgl
