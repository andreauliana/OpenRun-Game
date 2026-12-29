// SPDX-License-Identifier: MIT
// Notte (Andrea 20/12, livello.json "notte"): il viale di notte come per le
// strade di Udine (viale Monsignor Nogara). Una sola passata sul framebuffer
// dopo strada e sprite, prima dell'auto del giocatore e dell'HUD:
//  - prato, strada e oggetti scendono verso un blu notte;
//  - i colori accesi e saturi (neon, insegne, fanali, lampade) restano accesi;
//  - sotto ogni lampione una pozza di luce arancione (sodio) sulla strada;
//  - i fari dell'auto del giocatore: due coni morbidi sull'asfalto davanti;
//  - viale: cordoli, carreggiata opposta con le auto che arrivano coi fari.
// Livelli senza "notte": forza 0, la funzione esce subito (resa identica).
#include "render/renderer.h"

#include <algorithm>
#include <cmath>
#include <cstring> // V51 U3: copia u64 di due pixel adiacenti (memcpy)

namespace sgl {

namespace {

inline i32 canR(u32 c) { return (i32)((c >> 16) & 0xFF); }
inline i32 canG(u32 c) { return (i32)((c >> 8) & 0xFF); }
inline i32 canB(u32 c) { return (i32)(c & 0xFF); }
inline u32 rgb(i32 r, i32 g, i32 b) {
    return 0xFF000000u | ((u32)std::clamp(r, 0, 255) << 16) | ((u32)std::clamp(g, 0, 255) << 8) |
           (u32)std::clamp(b, 0, 255);
}

// Mescola a con b: t in 0..256.
inline u32 mescola(u32 a, u32 b, i32 t) {
    const i32 u = 256 - t;
    return 0xFF000000u | ((u32)((canR(a) * u + canR(b) * t) >> 8) << 16) |
           ((u32)((canG(a) * u + canG(b) * t) >> 8) << 8) | (u32)((canB(a) * u + canB(b) * t) >> 8);
}

} // namespace

bool Renderer::coloreAcceso(u32 c) {
    // Neon, insegne, fanali e lampade: colori pieni e saturi. Restano accesi.
    const i32 r = canR(c), g = canG(c), b = canB(c);
    const i32 mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b));
    return mx >= 190 && mx - mn >= 120;
}

u32 Renderer::coloreNotte(u32 c) {
    // Colore di notte: luce fredda e bassa, un poco di blu che resta anche nel
    // nero (cosi' le sagome si leggono sul cielo). I colori gia' scuri restano.
    const i32 r = canR(c), g = canG(c), b = canB(c);
    const i32 mx = std::max(r, std::max(g, b));
    if (mx < 40) return c | 0xFF000000u;
    if (coloreAcceso(c)) return c | 0xFF000000u;
    const i32 l = (r * 77 + g * 150 + b * 29) >> 8; // luminanza
    // Un terzo di desaturazione (di notte i colori si spengono), poi giu'.
    const i32 rd = (r * 2 + l) / 3, gd = (g * 2 + l) / 3, bd = (b * 2 + l) / 3;
    // Andrea 20/12: "non un contrasto fortissimo": notte morbida, si legge tutto.
    return rgb(14 + rd * 42 / 100, 16 + gd * 45 / 100, 32 + bd * 56 / 100);
}

// Mappa riga schermo -> segmento di strada piu' vicino che la copre.
// Calcolata una volta per frame (drawRoad) e riusata da viale e notte: stessi
// projs_ e orizzonte_ -> stesso risultato, niente scansione ripetuta.
void Renderer::mappaRigheStrada() {
    RigheStrada& r = righeStrada_;
    for (i32 y = 0; y < RigheStrada::H; ++y) r.z[y] = -1.0f;
    f32 minY = (f32)RigheStrada::H;
    const Road::ProjectedSeg* prima = nullptr; // segmento piu' vicino gia' visto (in basso)
    for (const Road::ProjectedSeg& p : projs_) {
        if (p.screenY >= minY) continue;
        const i32 y0 = std::max(0, (i32)std::ceil(p.screenY));
        const i32 y1 = std::min(RigheStrada::H - 1, (i32)minY);
        const f32 alto = prima ? prima->screenY - p.screenY : 0.0f;
        for (i32 y = y0; y <= y1; ++y) {
            if (r.z[y] >= 0.0f) continue;
            if (prima && alto > 0.5f) {
                const f32 t = std::clamp((prima->screenY - (f32)y) / alto, 0.0f, 1.0f); // 0 = vicino, 1 = p
                r.z[y] = prima->worldZ + (p.worldZ - prima->worldZ) * t;
                r.scala[y] = prima->scale + (p.scale - prima->scale) * t;
                r.centro[y] = prima->screenX + (p.screenX - prima->screenX) * t;
            } else {
                r.z[y] = p.worldZ;
                r.scala[y] = p.scale;
                r.centro[y] = p.screenX;
            }
            r.salta[y] = p.galleria || p.carr.doppia;
        }
        minY = p.screenY;
        prima = &p;
        if (minY <= (f32)orizzonte_) break;
    }
    righeStradaOk_ = true;
}

void Renderer::disegnaFondoViale(const VialeFrame& v) {
    if (projs_.empty()) return;
    if (!righeStradaOk_) mappaRigheStrada();
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    u32* const px = fb_.data();
    const RigheStrada& rs = righeStrada_;
    const f32 giro = giro_ > 0.0f ? giro_ : 1.0f;
    const f32 meta = Road::ROAD_HALF_WORLD;
    constexpr u32 CORDOLO = 0xFFB4B4ACu, CORDOLO_S = 0xFF7C7C76u, RIGA = 0xFFDCDCD4u, PRATO = 0xFF3E6E34u,
                  BORDO = 0xFFC8C8C4u; // bianco-grigio dei bordi
    constexpr f32 TRAVERSA = VialeFrame::TRAVERSA_META; // mezza larghezza della strada di traverso
    constexpr f32 RACCORDO = 1300.0f;                   // raggio degli angoli della traversa
    // V51 U3 (21/12): costanti del frame, invarianti per riga (stessi valori).
    const f32 ro = v.isolaR + v.anello;
    const bool haIsole = v.nIsole > 0;
    const Road* const strada = v.stradaOltre ? v.stradaOltre : roadCorr_;
    for (i32 y = orizzonte_; y < H; ++y) {
        if (rs.z[y] < 0.0f || (rs.salta[y] && !v.stradaOltre)) continue;
        // V51 U3 (21/12): playerZ + z relativa e' gia' in [0, giro) quasi sempre
        // (giro chiuso): fmod restituisce l'argomento esattamente, quindi il ramo
        // rapido da' lo stesso zAss senza la chiamata a fmod. Fuori range si usa
        // fmod come prima. Stesso float, stessi pixel, frameHash invariato.
        const f32 zAssRaw = v.playerZ + rs.z[y];
        if (v.stradaOltre && zAssRaw < 0.0f) continue; // di qua dal checkpoint: tappa di prima
        f32 zAss = (zAssRaw >= 0.0f && zAssRaw < giro) ? zAssRaw : std::fmod(zAssRaw, giro);
        if (zAss < 0.0f) zAss += giro;
        if (zAss >= v.zFine) continue;
        if (strada && std::fabs(strada->incrocioD(zAss)) < Road::INCROCIO_ZONA) continue;
        const f32 pu = rs.scala[y] * (W / 2.0f);
        const f32 puMax = std::max(pu, 1e-4f); // V51 U3 (21/12): una volta per riga (stessa espressione)
        const f32 c = rs.centro[y];
        const f32 extra = strada ? (strada->larghezzaAt(zAss) - 1.0f) * meta : 0.0f;
        const f32 bordo = -(meta + extra);
        u32* riga = px + (size_t)y * W;
        auto fascia = [&](f32 xa, f32 xb, u32 col) { // xa < xb, unita' mondo dal centro
            const i32 a = std::max(0, (i32)std::floor(c + xa * pu));
            const i32 b = std::min(W - 1, (i32)std::floor(c + xb * pu));
            for (i32 x = a; x <= b; ++x) riga[x] = col;
        };
        // Asfalto: lo stesso della nostra corsia su questa riga (stesse bande).
        // Serve su ogni riga: anche fuori dal viale i bordi della strada qui
        // sotto si ripassano con l'asfalto (Claude 21/12: calcolato solo nel
        // viale, i bordi diventavano neri a inizio e fine tappa).
        const i32 xc = std::clamp((i32)(c + 320.0f * pu), 0, W - 1);
        const u32 asfalto = riga[xc];
        // Cordolo e carreggiata opposta solo dove ci sono (V51 U3, 21/12). La
        // rotatoria sta sempre nel tratto pieno, quindi trova kerb gia' pronto.
        const f32 fuori = v.fuoriPieno(zAss); // 0 = viale pieno
        f32 kerb = 0.0f, vicino = 0.0f, lontano = 0.0f;
        if (v.bordiOpposta(zAss, vicino, lontano)) {
            kerb = std::max(70.0f, 1.2f / puMax); // almeno ~1 px
            // Dove la strada corre quasi di traverso una riga di schermo copre
            // un pezzo lungo del bordo: linee larghe quanto il passo del bordo.
            const f32 dzRiga = y > orizzonte_ && rs.z[y - 1] >= 0.0f ? std::fabs(rs.z[y] - rs.z[y - 1]) : 80.0f;
            const f32 linea = std::max(45.0f, 0.9f / puMax);
            auto passo = [&](f32 r, f32 a) {
                const f32 prima = std::max(0.0f, fuori - dzRiga);
                return fuori > 0.0f ? VialeFrame::curvaVia(fuori, r, a) - VialeFrame::curvaVia(prima, r, a) : 0.0f;
            };
            const f32 lineaV = std::max(linea, passo(VialeFrame::RAMPA, VialeFrame::SVASO));
            const bool traverso = lontano >= VialeFrame::LONTANO;
            // LONTANO finisce comunque fuori schermo: non oltre il necessario.
            const f32 xv = bordo - vicino;
            const f32 xl = traverso ? -((f32)W + std::fabs(c)) / puMax : bordo - lontano;
            fascia(xl, xv - 1.0f, asfalto);
            fascia(xv - 160.0f - lineaV, xv - 160.0f, RIGA); // linea continua verso di noi
            if (!traverso) {                                 // linea continua esterna
                const f32 lineaL = std::max(linea, passo(VialeFrame::RAMPA - v.opposta, VialeFrame::SVASO - v.opposta));
                fascia(xl + 160.0f, xl + 160.0f + lineaL, RIGA);
                if (std::fmod(zAss, 2400.0f) < 1100.0f) { // tratteggio tra le corsie
                    const f32 xm = 0.5f * (xl + xv);
                    fascia(xm - linea * 0.5f, xm + linea * 0.5f, RIGA);
                }
            }
        }
        // Cordoli bassi dello spartitraffico, dove le due strade sono affiancate.
        if (fuori <= 0.0f || (kerb > 0.0f && vicino < v.spartitraffico * 1.35f)) {
            if (kerb <= 0.0f) { kerb = std::max(70.0f, 1.2f / puMax); vicino = v.spartitraffico; }
            const f32 xSpart = bordo - vicino;
            fascia(bordo - kerb * 1.4f, bordo - kerb * 0.4f, CORDOLO);
            fascia(xSpart, xSpart + kerb, CORDOLO);
            fascia(xSpart + kerb, xSpart + kerb * 1.6f, CORDOLO_S);
        }
        // Rotatoria (Andrea 20/12: "una vera rotatoria a piu' corsie", non un
        // ostacolo in mezzo alla strada tutto d'un tratto): la piu' vicina.
        f32 dz = 1e9f;
        if (haIsole) {
            for (i32 k = 0; k < v.nIsole; ++k) {
                f32 d = zAss - v.isoleZ[k];
                if (d > giro * 0.5f) d -= giro;
                if (d < -giro * 0.5f) d += giro;
                if (std::fabs(d) < std::fabs(dz)) dz = d;
            }
        }
        if (fuori <= 0.0f && dz > -ro - 1400.0f && dz < ro) {
            const f32 xi = bordo - v.isolaDalBordo; // centro dell'isola
            // Strisce pedonali e triangoli di dare precedenza prima dell'anello.
            const f32 dp = dz + ro + 1300.0f;
            if (dp >= 0.0f && dp < 520.0f)
                for (f32 xt = bordo + 170.0f; xt < -bordo - 170.0f; xt += 420.0f) fascia(xt, xt + 210.0f, RIGA);
            const f32 dt = dz + ro + 330.0f;
            if (dt >= 0.0f && dt < 170.0f) {
                const f32 mezzo = 60.0f * dt / 170.0f;
                for (f32 xt = bordo + 220.0f; xt < -bordo - 150.0f; xt += 260.0f) fascia(xt - mezzo, xt + mezzo, RIGA);
            }
            // Strada che attraversa la rotonda (Andrea 20/12 sera: "una strada
            // che entra da destra ed esce a sinistra, il concorrente puo'
            // andare solo dritto"): due corsie di traverso, dal bordo destro
            // dello schermo all'anello e dall'anello al bordo sinistro.
            // Solo disegno: chi guida resta sul viale.
            {
                // Angoli raccordati (Andrea 20/12 sera: "can this be more
                // rounded as a roundabout?"): fra il nostro bordo destro e la
                // traversa, e fra l'anello e la traversa a sinistra, un quarto
                // di cerchio di raggio RACCORDO invece dello spigolo vivo.
                const f32 adz = std::fabs(dz);
                const f32 lontano = 4.0f * (meta + (f32)W / puMax);
                const f32 dzRiga = y > orizzonte_ && rs.z[y - 1] >= 0.0f ? std::fabs(rs.z[y] - rs.z[y - 1]) : 80.0f;
                const f32 spess = std::max(45.0f, dzRiga * 0.6f);
                const f32 linea = std::max(45.0f, 0.9f / puMax);
                const f32 xr = adz < ro ? xi - std::sqrt(ro * ro - dz * dz) : xi; // anello, lato sinistro
                if (adz < TRAVERSA) {
                    fascia(-bordo - 1.0f, lontano, asfalto);
                    fascia(-lontano, xr + 1.0f, asfalto);
                    if (adz > TRAVERSA - spess) { // bordi bianchi oltre i raccordi
                        fascia(-bordo + RACCORDO, lontano, RIGA);
                        fascia(-lontano, xr - RACCORDO, RIGA);
                    } else if (adz < spess) {     // mezzeria tratteggiata
                        for (f32 xt = -bordo + RACCORDO; xt < lontano; xt += 1100.0f) fascia(xt, xt + 550.0f, RIGA);
                        for (f32 xt = xr - RACCORDO; xt > -lontano; xt -= 1100.0f) fascia(xt - 550.0f, xt, RIGA);
                    }
                } else if (adz < TRAVERSA + RACCORDO) {
                    const f32 u = adz - TRAVERSA - RACCORDO; // -R .. 0
                    const f32 rad = std::sqrt(std::max(0.0f, RACCORDO * RACCORDO - u * u));
                    const f32 sporge = RACCORDO - rad;     // R allo sbocco, 0 dove torna dritto
                    // Riga che segue l'arco: dove l'arco corre di traverso serve piu' lunga.
                    const f32 arco = std::max(linea, std::fabs(u) / std::max(rad, 1.0f) * dzRiga);
                    fascia(-bordo - 1.0f, -bordo + sporge, asfalto);
                    fascia(-bordo + sporge - arco, -bordo + sporge, RIGA);
                    if (adz < ro) {
                        fascia(xr - sporge, xr + 1.0f, asfalto);
                        fascia(xr - sporge, xr - sporge + arco, RIGA);
                    }
                }
            }
            if (std::fabs(dz) < ro) {
                const f32 hEst = std::sqrt(ro * ro - dz * dz);
                // Anello: asfalto sopra spartitraffico e cordoli, fin dentro al nostro bordo.
                fascia(xi - hEst, std::min(xi + hEst, bordo + 140.0f), asfalto);
                const f32 linea = std::max(45.0f, 0.9f / puMax);
                // Bordo esterno dell'anello (solo fuori dalla nostra carreggiata).
                if (xi + hEst - linea < bordo) fascia(xi + hEst - linea, std::min(xi + hEst, bordo), RIGA);
                if (std::fabs(dz) >= TRAVERSA) fascia(xi - hEst, xi - hEst + linea, RIGA); // aperto sulla traversa
                // Tratteggio fra le due corsie dell'anello.
                const f32 rm = v.isolaR + v.anello * 0.5f;
                if (std::fabs(dz) < rm) {
                    const f32 hm = std::sqrt(rm * rm - dz * dz);
                    for (i32 lato = -1; lato <= 1; lato += 2) {
                        const f32 arco = std::atan2(dz, (f32)lato * hm) * rm + 20000.0f;
                        if (std::fmod(arco, 760.0f) > 420.0f) continue;
                        // Vicino ai poli il cerchio corre di traverso: riga lunga quanto serve.
                        const f32 passo = std::max(linea, std::fabs(dz) / std::max(hm, 1.0f) * 70.0f);
                        const f32 xm = xi + (f32)lato * hm;
                        fascia(xm - passo * 0.5f, xm + passo * 0.5f, RIGA);
                    }
                }
                if (std::fabs(dz) < v.isolaR) {
                    // Isola: prato con il cordolo bianco tutto attorno.
                    const f32 hi = std::sqrt(v.isolaR * v.isolaR - dz * dz);
                    const f32 bordoIsola = std::max(kerb * 1.3f, std::fabs(dz) / std::max(hi, 1.0f) * 60.0f);
                    fascia(xi - hi, xi + hi, CORDOLO);
                    fascia(xi - hi + bordoIsola, xi + hi - bordoIsola, CORDOLO_S);
                    fascia(xi - hi + bordoIsola * 1.6f, xi + hi - bordoIsola * 1.6f, PRATO);
                }
            }
        }
        // Bordi della nostra carreggiata (Andrea 20/12, foto di via Nogara):
        // niente cordolo giallo del tema, asfalto fino al bordo e linea bianca
        // continua; a sinistra tratteggiata dove si entra nella rotatoria.
        {
            const f32 cordoloW = meta * 0.14f + 2.0f / puMax * 0.5f; // come il rumble del motore
            const f32 lineaB = std::max(55.0f, 0.9f / puMax);
            fascia(bordo - 1.0f, bordo + cordoloW, asfalto);
            fascia(-bordo - cordoloW, -bordo + 1.0f, asfalto);
            if (std::fabs(dz) >= TRAVERSA + RACCORDO) fascia(-bordo - 70.0f - lineaB, -bordo - 70.0f, BORDO);
            const bool rotatoria = dz > -(v.isolaR + v.anello) - 400.0f && dz < v.isolaR + v.anello;
            if (!rotatoria || std::fmod(zAss, 900.0f) < 450.0f) fascia(bordo + 70.0f, bordo + 70.0f + lineaB, BORDO);
        }
    }
}

void Renderer::applicaNotte(const NotteFrame& n) {
    if (n.forza <= 0.0f || projs_.empty()) return;
    u32* const px = fb_.data();
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    const i32 forza = std::clamp((i32)(n.forza * 256.0f), 0, 256);
    const f32 giro = giro_ > 0.0f ? giro_ : 1.0f;

    // Normalizza z in [0, giro) (giro chiuso). V51 U3 (21/12): calcolata una
    // volta per punto e riusata per distanza lampione e larghezza strada.
    auto normalizzaZ = [&](f32 z) {
        z = std::fmod(z, giro);
        if (z < 0.0f) z += giro;
        return z;
    };
    // Lampione piu' vicino a una z normalizzata [0,giro) (lista ordinata).
    // V51 U3 (21/12): riceve z gia' normalizzata (evita fmod duplicato al call
    // site); n.nLampioni>0 garantito dai chiamanti. Stesso risultato.
    auto distanzaLampione = [&](f32 zNorm) {
        const f32* fine = n.lampioniZ + n.nLampioni;
        const f32* it = std::lower_bound(n.lampioniZ, fine, zNorm);
        const f32 dopo = it != fine ? *it - zNorm : n.lampioniZ[0] + giro - zNorm;
        const f32 prima = it != n.lampioniZ ? zNorm - *(it - 1) : zNorm + giro - fine[-1];
        return std::min(dopo, prima);
    };

    if (!righeStradaOk_) mappaRigheStrada();
    const RigheStrada& rs = righeStrada_;

    // Piccola cache colore -> colore di notte (la pixel art ha pochi colori).
    // Il cordolo del tema non e' una luce: si spegne come il resto.
    // Lo stesso per quello della tappa scelta, gia' in vista oltre il checkpoint.
    const u32 cordolo = tema_.rumbleAlt | 0xFF000000u;
    const u32 cordoloOltre = temaOltreAttivo_ ? temaOltre_.rumbleAlt | 0xFF000000u : cordolo;
    constexpr u32 CACHE = 512;
    u32 chiave[CACHE], valore[CACHE];
    for (u32 i = 0; i < CACHE; ++i) chiave[i] = 0;
    auto notte = [&](u32 c) {
        const u32 h = ((c * 2654435761u) >> 23) & (CACHE - 1);
        if (chiave[h] == (c | 1u) && c != 0) return valore[h];
        u32 v;
        if ((c | 0xFF000000u) == cordolo || (c | 0xFF000000u) == cordoloOltre) {
            const i32 r = canR(c), g = canG(c), b = canB(c);
            v = rgb(14 + r * 40 / 100, 16 + g * 36 / 100, 32 + b * 36 / 100);
        } else {
            v = coloreNotte(c);
        }
        if (forza < 256) v = mescola(c, v, forza);
        chiave[h] = c | 1u; // c|1 mai 0, cosi' la cache vuota non combacia
        valore[h] = v;
        return v;
    };
    // Cache per colore delle 4 varianti coi fari (colore di notte + luce 0..3).
    struct VoceFari {
        u32 chiave = 0;
        u32 v[4] = {0, 0, 0, 0};
    };
    VoceFari fariCache[CACHE];

    const u32 sodio = n.coloreLampioni;
    const f32 raggioZ = 900.0f;      // lunghezza della pozza lungo la strada (unita' mondo)
    const f32 meta = Road::ROAD_HALF_WORLD;
    // V51 U3 (21/12): colore corrente della passata per pixel (righe con la
    // pozza del lampione): l'asfalto e' un colore solo per centinaia di pixel
    // di fila, quindi `notte(c)` (hash + cache) si rifa' solo quando il colore
    // cambia rispetto al pixel precedente. notte() e' pura: stesso colore ->
    // stesso valore, stessi pixel, frameHash invariato.
    u32 cUltimoNotte = 0;
    u32 vUltimoNotte = 0;
    bool notteNota = false;
    // Fari: due coni morbidi che partono dai due fanali e si aprono davanti.
    const f32 fariAlto = (f32)(n.fariBaseY - n.fariCimaY);
    // Luce dei fari per fascia piena (0..3): solo numeri del frame, non della riga.
    i32 lFari[4];
    for (i32 k = 0; k < 4; ++k) lFari[k] = (i32)(n.fari * 95.0f * (f32)k / 3.0f) * forza >> 8;
    for (i32 y = 0; y < H; ++y) {
        u32* riga = px + (size_t)y * W;
        // Pozze dei lampioni su questa riga, una sotto ogni lampada.
        i32 luceZ = 0;
        f32 xL[2] = {0.0f, 0.0f}, invLargo = 0.0f;
        if (n.nLampioni > 0 && rs.z[y] >= 0.0f) {
            const f32 zNorm = normalizzaZ(n.playerZ + rs.z[y]);
            const f32 d = distanzaLampione(zNorm);
            if (d < raggioZ) {
                const f32 k = 1.0f - d / raggioZ;
                luceZ = (i32)(k * k * 160.0f);
                const f32 pu = rs.scala[y] * (W / 2.0f);
                const f32 extra = roadCorr_ ? (roadCorr_->larghezzaAt(zNorm) - 1.0f) * meta : 0.0f;
                for (i32 q = 0; q < 2; ++q) {
                    const f32 tx = n.teste[q] + (n.teste[q] > 0.0f ? extra : -extra);
                    xL[q] = rs.centro[y] + tx * pu;
                }
                // Pozza tonda: piu' stretta ai capi (niente fascia a tutta strada).
                invLargo = 1.0f / std::max(1.0f, pu * meta * 0.6f * (0.3f + 0.7f * k));
            }
        }
        // Fari dell'auto su questa riga.
        i32 fariT = 0;
        f32 fariVal = 0.0f;
        f32 cono[2] = {0.0f, 0.0f}, conoMeta = 1.0f;
        if (n.fari > 0.0f && y > n.fariCimaY && y < n.fariBaseY) {
            // Andrea 20/12 sera ("stretta vicino al veicolo e larga verso la
            // strada, tipo cono inverso"): il cono nasce stretto al muso
            // dell'auto (sotto l'auto niente luce) e si apre andando avanti.
            const f32 t = (f32)(n.fariBaseY - y) / fariAlto; // 0 vicino, 1 lontano
            constexpr f32 MUSO = 0.04f;                      // la luce esce da sotto il muso (Andrea: piu' indietro)
            if (t > MUSO) {
                const f32 tt = (t - MUSO) / (1.0f - MUSO);   // 0 al muso, 1 in fondo
                fariVal = std::pow(1.0f - tt, 0.9f);
                fariT = fariVal > 0.0f ? 1 : 0;
                for (i32 q = 0; q < 2; ++q) {
                    const f32 fanale = (f32)n.fariX + (q == 0 ? -10.0f : 10.0f);
                    cono[q] = fanale + ((f32)n.fariFugaX - fanale) * tt * 0.3f + (q == 0 ? -1.0f : 1.0f) * tt * 12.0f +
                              n.fariSterzo * 60.0f * std::pow(tt, 1.3f); // il fascio gira con l'auto
                }
                conoMeta = 7.0f + 26.0f * std::pow(tt, 0.8f); // non uno spruzzo stretto: gia' largo al muso
            }
        }
        if (luceZ == 0 && fariT == 0) {
            // Stesso colore ripetuto (asfalto, cielo, prato): la cache si legge
            // solo quando il colore cambia, una passata sola sulla riga.
            // V51 U3 (21/12): la riga si percorre due pixel alla volta leggendo
            // e scrivendo un u64 (due u32 adiacenti) finche' entrambi hanno il
            // colore corrente; il confronto e' la coppia ripetuta due volte,
            // quindi vale su qualunque ordine dei byte (little o big endian).
            // Quando la coppia non combacia i due pixel si fanno uno a uno come
            // prima: cPrima/vPrima cambiano esattamente negli stessi punti e
            // ogni pixel scritto e' lo stesso di prima. Stessi pixel, stessa
            // immagine, frameHash invariato.
            u32 cPrima = riga[0];
            u32 vPrima = notte(cPrima);
            u64 cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
            u64 vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
            riga[0] = vPrima;
            i32 x = 1;
            for (; x + 3 < W; x += 4) {
                // Quattro pixel: due u64 adiacenti. Se tutte e quattro le celle
                // hanno il colore corrente si scrivono le due coppie del colore
                // di notte senza nessun ramo per pixel; altrimenti si ricade
                // sulla coppia (e poi sul singolo pixel) come prima.
                u64 c01, c23;
                std::memcpy(&c01, riga + x, sizeof c01);
                std::memcpy(&c23, riga + x + 2, sizeof c23);
                if (c01 == cDoppia && c23 == cDoppia) {
                    std::memcpy(riga + x, &vDoppia, sizeof vDoppia);
                    std::memcpy(riga + x + 2, &vDoppia, sizeof vDoppia);
                    continue;
                }
                for (i32 k = 0; k < 4; ++k) {
                    const u32 c = riga[x + k];
                    if (c != cPrima) {
                        cPrima = c;
                        vPrima = notte(c);
                        cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
                        vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
                    }
                    riga[x + k] = vPrima;
                }
            }
            for (; x + 1 < W; x += 2) {
                u64 cc;
                std::memcpy(&cc, riga + x, sizeof cc);
                if (cc == cDoppia) {
                    std::memcpy(riga + x, &vDoppia, sizeof vDoppia);
                    continue;
                }
                for (i32 k = 0; k < 2; ++k) {
                    const u32 c = riga[x + k];
                    if (c != cPrima) {
                        cPrima = c;
                        vPrima = notte(c);
                        cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
                        vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
                    }
                    riga[x + k] = vPrima;
                }
            }
            for (; x < W; ++x) {
                const u32 c = riga[x];
                if (c != cPrima) {
                    cPrima = c;
                    vPrima = notte(c);
                }
                riga[x] = vPrima;
            }
            continue;
        }
        // V51 U3 (21/12): tratte buie (fuori pozza lampione / fuori coni fari)
        // uguali alla riga tutta buia: si usano 4-pixel-u64 quando il colore non
        // cambia, stesso risultato pixel-per-pixel (notte() pura, stesso ordine).
        // Unica definizione, riusata dai tre rami con luci parziali.
        auto trattaNotte = [&](i32 da, i32 a) {
            if (da >= a) return;
            u32 cPrima = riga[da];
            u32 vPrima = notte(cPrima);
            u64 cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
            u64 vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
            riga[da] = vPrima;
            i32 x = da + 1;
            for (; x + 3 < a; x += 4) {
                u64 c01, c23;
                std::memcpy(&c01, riga + x, sizeof c01);
                std::memcpy(&c23, riga + x + 2, sizeof c23);
                if (c01 == cDoppia && c23 == cDoppia) {
                    std::memcpy(riga + x, &vDoppia, sizeof vDoppia);
                    std::memcpy(riga + x + 2, &vDoppia, sizeof vDoppia);
                    continue;
                }
                for (i32 k = 0; k < 4; ++k) {
                    const u32 c = riga[x + k];
                    if (c != cPrima) {
                        cPrima = c;
                        vPrima = notte(c);
                        cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
                        vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
                    }
                    riga[x + k] = vPrima;
                }
            }
            for (; x + 1 < a; x += 2) {
                u64 cc;
                std::memcpy(&cc, riga + x, sizeof cc);
                if (cc == cDoppia) {
                    std::memcpy(riga + x, &vDoppia, sizeof vDoppia);
                    continue;
                }
                for (i32 k = 0; k < 2; ++k) {
                    const u32 c = riga[x + k];
                    if (c != cPrima) {
                        cPrima = c;
                        vPrima = notte(c);
                        cDoppia = ((u64)cPrima << 32) | (u64)cPrima;
                        vDoppia = ((u64)vPrima << 32) | (u64)vPrima;
                    }
                    riga[x + k] = vPrima;
                }
            }
            for (; x < a; ++x) {
                const u32 c = riga[x];
                if (c != cPrima) { cPrima = c; vPrima = notte(c); }
                riga[x] = vPrima;
            }
        };
        if (luceZ == 0) {
            // Solo fari, senza pozze: la luce arriva solo dentro i coni. Fuori
            // dai coni la riga si scurisce a tratte; dentro, la fascia (0..3)
            // si calcola con gli stessi numeri di prima e il colore esce da una
            // cache per colore con le 4 varianti gia' pronte (dipendono solo dal
            // colore, non dalla riga).
            const f32 invCono = 1.0f / conoMeta;
            auto fasciaA = [&](i32 x) {
                const f32 a = std::fabs((f32)x - cono[0]) * invCono;
                const f32 b = std::fabs((f32)x - cono[1]) * invCono;
                const f32 m = std::min(a, b);
                if (m >= 1.0f) return 0;
                static constexpr f32 RETINO[4] = {0.125f, 0.625f, 0.875f, 0.375f};
                const f32 val = fariVal * (1.0f - m * m) * 3.0f + RETINO[(x & 1) | ((y & 1) << 1)];
                return std::min(3, (i32)val);
            };
            auto conFari = [&](u32 c) -> const u32* {
                const u32 h = ((c * 2654435761u) >> 23) & (CACHE - 1);
                VoceFari& vo = fariCache[h];
                if (vo.chiave != (c | 1u) || c == 0) {
                    const u32 v = notte(c);
                    const u32 caldo = mescola(c, 0xFFFFF4D8u, 50);
                    for (i32 k = 0; k < 4; ++k) vo.v[k] = lFari[k] > 0 ? mescola(v, caldo, lFari[k]) : v;
                    vo.chiave = c | 1u;
                }
                return vo.v;
            };
            auto trattaFari = [&](i32 x0, i32 x1) {
                // V51 U3 (21/12): tratti dello stesso colore (asfalto sotto il
                // cono): la voce di cache si riusa finche' il colore non cambia,
                // senza rifare l'hash a ogni pixel. conFari e' pura: stesso
                // colore -> stesso puntatore, stessi valori, stessi pixel.
                u32 cUltima = 0;
                const u32* vUltima = nullptr;
                for (i32 x = x0; x < x1; ++x) {
                    const u32 c = riga[x];
                    if (c != cUltima || !vUltima) {
                        cUltima = c;
                        vUltima = conFari(c);
                    }
                    riga[x] = vUltima[fasciaA(x)];
                }
            };
            // Intervalli dei due coni (dove |x - cono| < conoMeta), in ordine e fusi.
            i32 a0 = std::clamp((i32)std::floor(cono[0] - conoMeta), 0, W);
            i32 a1 = std::clamp((i32)std::ceil(cono[0] + conoMeta) + 1, 0, W);
            i32 b0 = std::clamp((i32)std::floor(cono[1] - conoMeta), 0, W);
            i32 b1 = std::clamp((i32)std::ceil(cono[1] + conoMeta) + 1, 0, W);
            if (a0 > b0) { std::swap(a0, b0); std::swap(a1, b1); }
            if (b0 < a1) { a1 = std::max(a1, b1); b0 = b1 = a1; } // coni che si toccano
            trattaNotte(0, a0);
            trattaFari(a0, a1);
            trattaNotte(a1, b0);
            trattaFari(b0, b1);
            trattaNotte(b1, W);
            continue;
        }
        const f32 invCono = 1.0f / conoMeta;
        if (fariT == 0) {
            // V51 U3 (21/12): solo pozze dei lampioni, senza fari. La pozza tocca un
            // intervallo attorno alle due lampade; fuori intervallo il pixel e' solo
            // notte(c). Si scuriscono i lati a tratte (come il ramo senza luci) e si
            // calcola la pozza solo dentro l'intervallo. Stessi pixel, frameHash invariato.
            const f32 raggioPx = 1.0f / invLargo;
            const f32 cMin = std::min(xL[0], xL[1]);
            const f32 cMax = std::max(xL[0], xL[1]);
            const i32 x0 = std::clamp((i32)std::floor(cMin - raggioPx), 0, W);
            const i32 x1 = std::clamp((i32)std::ceil(cMax + raggioPx) + 1, 0, W);
            trattaNotte(0, x0);
            u32 cUltima = 0;
            u32 vUltima = 0;
            u32 caldoSodioUltimo = 0;
            bool nota = false;
            bool sodioPronto = false;
            for (i32 x = x0; x < x1; ++x) {
                const u32 c = riga[x];
                // V51 U3 (21/12): stesso colore -> stessa notte(); il mix sodio
                // (mescola c,sodio,90, costanti per frame) si calcola solo se la
                // pozza lo usa davvero, e solo al cambio colore. Stesso valore,
                // stessi pixel, frameHash invariato.
                if (!nota || c != cUltima) {
                    cUltima = c;
                    vUltima = notte(c);
                    sodioPronto = false;
                    nota = true;
                }
                u32 v = vUltima;
                const f32 a = std::fabs((f32)x - xL[0]) * invLargo, b = std::fabs((f32)x - xL[1]) * invLargo;
                const f32 m = std::min(a, b);
                if (m < 1.0f) {
                    // Andrea 20/12 sera ("la luce sotto semplifica, piu' pixel
                    // art"): pozza a tre fasce piene con retino 2x2, come i fari.
                    static constexpr f32 RET[4] = {0.125f, 0.625f, 0.875f, 0.375f};
                    const f32 val = (f32)luceZ / 160.0f * (1.0f - m * m) * 3.0f + RET[(x & 1) | ((y & 1) << 1)];
                    const i32 fascia = std::min(3, (i32)val);
                    const i32 l = (160 * fascia / 3) * forza >> 8;
                    // Sotto il lampione: il colore vero, scaldato dal sodio.
                    if (l > 0) {
                        if (!sodioPronto) { caldoSodioUltimo = mescola(c, sodio, 90); sodioPronto = true; }
                        v = mescola(v, caldoSodioUltimo, l);
                    }
                }
                riga[x] = v;
            }
            trattaNotte(x1, W);
            // sincronizza carry-over con l'ultimo pixel della riga
            if (x1 > x0) {
                cUltimoNotte = cUltima;
                vUltimoNotte = vUltima;
                notteNota = nota;
            } else {
                // nessun pixel nel range lamp: prendi l'ultimo pixel scurito
                cUltimoNotte = riga[W - 1];
                // vUltimoNotte non serve ricomputare esatto qui; invalida carry-over
                notteNota = false;
            }
        } else {
            // V51 U3 (21/12): lampioni e fari insieme. La luce (pozze + coni) tocca
            // un intervallo limitato; fuori intervallo il pixel e' solo notte(c).
            // Si scuriscono i lati a tratte e si calcola il mix solo dentro l'unione
            // dei bounds. Stessi calcoli di prima, stessi pixel, frameHash invariato.
            const f32 raggioPx = 1.0f / invLargo;
            const f32 cMin = std::min(xL[0], xL[1]);
            const f32 cMax = std::max(xL[0], xL[1]);
            i32 x0 = std::clamp((i32)std::floor(cMin - raggioPx), 0, W);
            i32 x1 = std::clamp((i32)std::ceil(cMax + raggioPx) + 1, 0, W);
            i32 a0 = std::clamp((i32)std::floor(cono[0] - conoMeta), 0, W);
            i32 a1 = std::clamp((i32)std::ceil(cono[0] + conoMeta) + 1, 0, W);
            i32 b0 = std::clamp((i32)std::floor(cono[1] - conoMeta), 0, W);
            i32 b1 = std::clamp((i32)std::ceil(cono[1] + conoMeta) + 1, 0, W);
            x0 = std::min(x0, std::min(a0, b0));
            x1 = std::max(x1, std::max(a1, b1));
            trattaNotte(0, x0);
            u32 cUltima = 0;
            u32 vUltima = 0;
            u32 caldoUltimo = 0;
            u32 caldoSodioUltimo = 0;
            bool nota = false;
            bool caldoPronto = false;
            bool sodioPronto = false;
            for (i32 x = x0; x < x1; ++x) {
                const u32 c = riga[x];
                // V51 U3 (21/12): stesso colore del pixel precedente -> stessa luce
                // di notte (notte() e' pura), niente hash/cache per pixel. Stesso
                // valore, stessi pixel, frameHash invariato.
                if (!nota || c != cUltima) {
                    cUltima = c;
                    vUltima = notte(c);
                    caldoPronto = false;
                    sodioPronto = false;
                    nota = true;
                }
                u32 v = vUltima;
                const f32 al = std::fabs((f32)x - xL[0]) * invLargo, bl = std::fabs((f32)x - xL[1]) * invLargo;
                const f32 ml = std::min(al, bl);
                if (ml < 1.0f) {
                    // Andrea 20/12 sera ("la luce sotto semplifica, piu' pixel
                    // art"): pozza a tre fasce piene con retino 2x2, come i fari.
                    static constexpr f32 RET[4] = {0.125f, 0.625f, 0.875f, 0.375f};
                    const f32 val = (f32)luceZ / 160.0f * (1.0f - ml * ml) * 3.0f + RET[(x & 1) | ((y & 1) << 1)];
                    const i32 fascia = std::min(3, (i32)val);
                    const i32 l = (160 * fascia / 3) * forza >> 8;
                    // Sotto il lampione: il colore vero, scaldato dal sodio.
                    if (l > 0) {
                        if (!sodioPronto) { caldoSodioUltimo = mescola(c, sodio, 90); sodioPronto = true; }
                        v = mescola(v, caldoSodioUltimo, l);
                    }
                }
                const f32 af = std::fabs((f32)x - cono[0]) * invCono, bf = std::fabs((f32)x - cono[1]) * invCono;
                const f32 mf = std::min(af, bf);
                if (mf < 1.0f) {
                    // Andrea 20/12 sera ("la luce dei fari la vedo un po'
                    // moderna, effetto retro"): niente sfumatura continua, tre
                    // fasce di luce piene raccordate da un retino 2x2 ordinato,
                    // come i giochi a 16 bit.
                    static constexpr f32 RETINO[4] = {0.125f, 0.625f, 0.875f, 0.375f};
                    const f32 val = fariVal * (1.0f - mf * mf) * 3.0f + RETINO[(x & 1) | ((y & 1) << 1)];
                    const i32 fascia = std::min(3, (i32)val);
                    // V51 U3 (21/12): usa lFari[fascia] precalcolato (stessa formula, stesso frame).
                    const i32 l = lFari[fascia];
                    if (l > 0) {
                        if (!caldoPronto) { caldoUltimo = mescola(c, 0xFFFFF4D8u, 50); caldoPronto = true; }
                        v = mescola(v, caldoUltimo, l);
                    }
                }
                riga[x] = v;
            }
            trattaNotte(x1, W);
            if (x1 > x0) {
                cUltimoNotte = cUltima;
                vUltimoNotte = vUltima;
                notteNota = nota;
            } else {
                cUltimoNotte = riga[W - 1];
                notteNota = false;
            }
        }
    }

    auto alone = [&](i32 cx, i32 cy, i32 r, u32 col, i32 forte, bool soloSotto = false) {
        const i32 rr = canR(col), gg = canG(col), bb = canB(col);
        for (i32 yy = std::max(0, soloSotto ? cy : cy - r); yy <= std::min(H - 1, cy + r); ++yy)
            for (i32 xx = std::max(0, cx - r); xx <= std::min(W - 1, cx + r); ++xx) {
                const i32 dx = xx - cx, dy = yy - cy;
                const i32 d2 = dx * dx + dy * dy;
                if (d2 > r * r) continue;
                // Andrea 20/12 sera ("sembra un po' volare, troppo moderna"):
                // niente sfumatura, tre anelli pieni: nucleo, corona, scacchi.
                const i32 k = d2 * 9 <= r * r ? 256 : (d2 * 9 <= r * r * 4 ? 150 : 70);
                if (d2 * 9 > r * r * 4 && ((xx + yy) & 1)) continue;
                const i32 l = (k * forza >> 8) * forte >> 8;
                u32& q = px[(size_t)yy * W + xx];
                q = rgb(canR(q) + (rr * l >> 8), canG(q) + (gg * l >> 8), canB(q) + (bb * l >> 8));
            }
    };

    // Aloni delle lampade (una fila di luci arancioni che si perde in fondo al
    // viale) e fari delle auto opposte: punti raccolti da raccogliLuciNotte
    // prima degli sprite. Quelli coperti da qualcosa di piu' vicino non si
    // disegnano (Andrea 29/12, citta' percorsa piano: le luci si vedevano
    // attraverso alberi e palazzi).
    for (const LuceNotte& l : luciNotte_) {
        if (l.coperta) continue;
        const i32 cx = l.x, cy = l.y, r = l.r;
        if (l.riflesso == 0) {
            // Andrea 20/12 sera ("ci dovrebbe essere una cupola superiore
            // grigia, e la luce neon da sotto, non sopra"): calotta grigia
            // piena sopra la lampada, la luce scende solo verso il basso.
            alone(cx, cy, r, sodio, 190, true);
            const i32 hc = std::max(1, (r + 1) / 2);
            for (i32 d = 0; d < hc; ++d) {
                const i32 yy = cy - 1 - d;
                if (yy < 0 || yy >= H) continue;
                const i32 mezza = std::max(0, r - d * r / hc - 1);
                for (i32 xx = std::max(0, cx - mezza); xx <= std::min(W - 1, cx + mezza); ++xx)
                    px[(size_t)yy * W + xx] = (xx == cx - mezza || xx == cx + mezza || d == hc - 1) ? 0xFF3A3C44u : 0xFF7A7E88u;
            }
            continue;
        }
        alone(cx, cy, r, 0xFFFFF6E0u, 230);
        // Riflesso: una scia corta e sbiadita sotto il faro.
        for (i32 d = 1; d <= l.riflesso && cy + r + d < H; ++d) {
            if (cx < 0 || cx >= W || (d & 1)) continue;
            u32& q = px[(size_t)(cy + r + d) * W + cx];
            const i32 k = (120 - 100 * d / l.riflesso) * forza >> 8;
            q = rgb(canR(q) + k, canG(q) + k, canB(q) + k * 9 / 10);
        }
    }
    luciNotte_.clear();
}

void Renderer::raccogliLuciNotte(const NotteFrame& n) {
    luciNotte_.clear();
    luciViste_ = 0;
    if (n.forza <= 0.0f || projs_.empty()) return;
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    const f32 giro = giro_ > 0.0f ? giro_ : 1.0f;
    if (n.nLampioni > 0) {
        const f32* fine = n.lampioniZ + n.nLampioni;
        for (size_t i = projs_.size(); i-- > 0;) {
            const Road::ProjectedSeg& p = projs_[i];
            if (p.galleria || p.carr.doppia) continue;
            f32 z = std::fmod(n.playerZ + p.worldZ, giro);
            if (z < 0.0f) z += giro;
            const f32* it = std::lower_bound(n.lampioniZ, fine, z);
            const f32 dopo = it != fine ? *it - z : n.lampioniZ[0] + giro - z;
            const f32 prima = it != n.lampioniZ ? z - *(it - 1) : z + giro - fine[-1];
            if (std::min(dopo, prima) >= (f32)Road::SEG_LEN * 0.5f) continue;
            const f32 pu = p.scale * (W / 2.0f);
            const f32 extra = roadCorr_ ? (roadCorr_->larghezzaAt(z) - 1.0f) * Road::ROAD_HALF_WORLD : 0.0f;
            const i32 cy = (i32)(p.screenY - pu * n.testaY);
            // Alone piccolo e attaccato alla lampada (Andrea 20/12 sera).
            const i32 r = std::clamp((i32)(pu * 150.0f), 1, 5);
            for (i32 q = 0; q < 2; ++q) {
                const f32 tx = n.teste[q] + (n.teste[q] > 0.0f ? extra : -extra);
                const i32 cx = (i32)(p.screenX + tx * pu);
                if (cx < -r || cx > W + r || cy < -r || cy >= H + r) continue;
                luciNotte_.push_back({cx, cy, r, 0, p.worldZ, {0u, 0u, 0u}, false});
            }
        }
    }
    // Viale: auto in senso opposto, due fari bianchi e il riflesso
    // sull'asfalto bagnato (Andrea 20/12: luci delle auto).
    if (n.controMano) {
        if (!righeStradaOk_) mappaRigheStrada();
        const RigheStrada& rs = righeStrada_;
        constexpr i32 AUTO = 3;
        constexpr f32 CICLO = 62000.0f, V_OPPOSTA = 9000.0f;
        for (i32 k = 0; k < AUTO; ++k) {
            f32 rel = std::fmod((f32)k * 21500.0f - n.tempo * V_OPPOSTA - n.playerZ, CICLO);
            if (rel < 0.0f) rel += CICLO;
            if (rel < 700.0f || rel > 58000.0f) continue;
            const f32 za = std::fmod(n.playerZ + rel, giro);
            if (za < n.controManoDa || za > n.controManoFino) continue; // strada singola: niente opposte
            i32 yb = -1;
            for (i32 y = H - 1; y >= orizzonte_; --y)
                if (rs.z[y] >= 0.0f && rs.z[y] >= rel) { yb = y; break; }
            if (yb < 0 || rs.salta[yb]) continue;
            const f32 pu = rs.scala[yb] * (W / 2.0f);
            const i32 cx = (i32)(rs.centro[yb] + n.xControMano * pu);
            const i32 sep = std::max(1, (i32)(170.0f * pu));
            const i32 cy = yb - std::max(1, (i32)(260.0f * pu));
            const i32 r = std::clamp((i32)(pu * 110.0f), 1, 6);
            const i32 lung = std::min(14, std::max(2, (i32)(900.0f * pu)));
            for (i32 lato : {-1, 1}) {
                const i32 x = cx + lato * sep;
                if (x < -r || x > W + r) continue;
                luciNotte_.push_back({x, cy, r, lung, rel, {0u, 0u, 0u}, false});
            }
        }
    }
    std::stable_sort(luciNotte_.begin(), luciNotte_.end(),
                     [](const LuceNotte& a, const LuceNotte& b) { return a.z > b.z; });
}

// Gli sprite si disegnano dal piu' lontano: quando si arriva davanti a una
// luce (oltre il suo lampione) si marcano tre pixel dove sta, abbassando di uno
// il canale alfa (i colori non cambiano, e gli sprite scrivono sempre alfa
// pieno). Alla fine una marca sparita = li' c'e' qualcosa di piu' vicino.
void Renderer::fotografaLuci(f32 zSprite) {
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    for (; luciViste_ < luciNotte_.size() && luciNotte_[luciViste_].z - LUCE_MARGINE_Z > zSprite; ++luciViste_) {
        LuceNotte& l = luciNotte_[luciViste_];
        if (l.y < 0 || l.y >= H) continue;
        for (i32 q = 0; q < 3; ++q) {
            const i32 x = l.x + (q - 1) * l.r;
            if (x < 0 || x >= W) continue;
            u32& p = fb_.data()[(size_t)l.y * W + x];
            l.sotto[q] = p;
            p -= MARCA_LUCE;
        }
    }
}

void Renderer::chiudiLuci() {
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    // Dalla piu' vicina: due luci sullo stesso pixel si smontano in ordine inverso.
    for (size_t i = luciViste_; i-- > 0;) {
        LuceNotte& l = luciNotte_[i];
        if (l.y < 0 || l.y >= H) continue;
        // Coperta solo se lo e' tutta: un ramo sottile non spegne la lampada.
        bool libera = false;
        for (i32 q = 3; q-- > 0;) {
            const i32 x = l.x + (q - 1) * l.r;
            if (x < 0 || x >= W) continue;
            u32& p = fb_.data()[(size_t)l.y * W + x];
            if (p != l.sotto[q] - MARCA_LUCE) continue;
            p = l.sotto[q];
            libera = true;
        }
        l.coperta = !libera;
    }
}

} // namespace sgl
