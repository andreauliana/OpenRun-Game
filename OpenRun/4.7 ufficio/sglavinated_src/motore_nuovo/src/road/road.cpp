// SPDX-License-Identifier: MIT
#include "road/road.h"
#include "render/framebuffer.h" // Framebuffer::WIDTH/HEIGHT per la proiezione
#include <algorithm> // std::clamp, std::min, std::max
#include <cmath> // std::fmod per il wrap di z in curvaAt

namespace sgl {

Road::Road() = default;

Road::Road(u32 seed) : seed_(seed) {}

void Road::build(std::vector<f32> curves, std::vector<f32> hills, u32 seed) {
    // Un descrittore per segmento (lunghezza 1): stesso percorso di costruzione
    // dei livelli da file, quindi stesse curve raccordate e stesse colline.
    if (curves.empty()) curves.push_back(0.0f);
    if (hills.size() < curves.size()) hills.resize(curves.size(), 0.0f);
    std::vector<SegmentDesc> descs(curves.size());
    for (size_t i = 0; i < curves.size(); ++i) {
        descs[i].curva = curves[i];
        descs[i].collina = hills[i];
        descs[i].lunghezza = 1;
    }
    build(descs, seed);
}

namespace {
// Raccordo morbido 0..1 (smoothstep): niente spigoli all'ingresso delle curve.
f32 raccordo(f32 t) { return t * t * (3.0f - 2.0f * t); }
} // namespace

void Road::build(const std::vector<SegmentDesc>& descs, u32 seed) {
    seed_ = seed;
    segs_.clear();
    incrociZ_.clear();
    curX = 0.0f; curY = 0.0f; curZ = 0.0f;
    totalLen_ = 0;
    if (descs.empty()) return;

    u32 colors[2] = {0xFF7A7A7A, 0xFF5A5A5A};
    u32 rumbles[2] = {0xFFFFFFFF, 0xFFFF00FF};

    // "lunghezza" di un descrittore = numero di segmenti da SEG_LEN unita'
    // (i cartelloni di livello.json usano lo stesso indice di segmento).
    // La curva entra con un raccordo in `entrata`, resta costante, poi esce
    // con un raccordo in `uscita` verso la curva del tratto successivo
    // (anello: l'ultimo tratto torna al primo). Default raccordo:
    // min(lunghezza/3, 60) segmenti per lato, mai sovrapposti. La collina e'
    // una quota assoluta (collina * HILL_HEIGHT) raggiunta in modo morbido
    // lungo tutto il tratto. Il tracciato e' un anello: il giunto di fine
    // giro e' continuo come gli altri.
    // Passata 1: curve raccordate con rampe di entrata/uscita a lunghezza
    // propria e curva costante in mezzo.
    auto raccordoAuto = [](const SegmentDesc& d) -> i32 {
        i32 def = d.lunghezza > 0 ? d.lunghezza / 3 : 0;
        if (def > 60) def = 60;
        if (def < 0) def = 0;
        return def;
    };
    // Raccordo con la tappa precedente: se impostato, la prima curva parte dal
    // valore finale della tappa precedente invece che dall'ultimo tratto del
    // tracciato corrente (cambio tappa senza scatto di prospettiva).
    // Senza tappa precedente si parte dalla curva del primo tratto: l'ultimo
    // tratto esce gia' verso quella curva, quindi il giunto di fine giro e'
    // continuo (prima si partiva dalla curva dell'ultimo tratto e, se era una
    // curva, al giro dopo la curva saltava di colpo, fino a 0.85).
    f32 curvaPrima = curvaInizioTappaSet_ ? curvaInizioTappa_ : descs.front().curva;
    f32 larghezzaPrima = 1.0f; // ogni tappa parte (e finisce) a larghezza normale
    i32 indice = 0;
    for (i32 d = 0; d < (i32)descs.size(); ++d) {
        const SegmentDesc& desc = descs[d];
        const i32 n = desc.lunghezza > 0 ? desc.lunghezza : 1;
        i32 ee = desc.entrata >= 0 ? desc.entrata : raccordoAuto(desc);
        i32 uu = desc.uscita >= 0 ? desc.uscita : raccordoAuto(desc);
        if (ee < 0) ee = 0;
        if (uu < 0) uu = 0;
        if (ee + uu > n) { // i raccordi non si sovrappongono
            const f32 scala = (f32)n / (f32)(ee + uu);
            ee = (i32)((f32)ee * scala);
            uu = (i32)((f32)uu * scala);
        }
        const f32 larghezzaDentro = desc.larghezza > 0.5f ? desc.larghezza : 1.0f;
        const i32 rl = std::min(LARGHEZZA_RACCORDO, std::max(1, n / 2));
        const f32 curvaDentro = desc.curva;
        const f32 curvaFuori = descs[(d + 1) % (i32)descs.size()].curva; // anello
        for (i32 k = 1; k <= n; ++k) {
            RoadSegment seg;
            seg.index = indice;
            seg.length = SEG_LEN;
            f32 c;
            if (ee > 0 && k <= ee) {
                c = curvaPrima + (curvaDentro - curvaPrima) * raccordo((f32)k / (f32)ee);
            } else if (uu > 0 && k > n - uu) {
                c = curvaDentro + (curvaFuori - curvaDentro) * raccordo((f32)(k - (n - uu)) / (f32)uu);
            } else {
                c = curvaDentro;
            }
            seg.curve = c;
            seg.hill = desc.collina;
            seg.larghezza = k <= rl ? larghezzaPrima + (larghezzaDentro - larghezzaPrima) * raccordo((f32)k / (f32)rl)
                                    : larghezzaDentro;
            // Densita' di traffico del tratto (PERC1 D2): non raccordata, e' un
            // moltiplicatore di distanza usato a veicolo in piazza.
            seg.traffico = desc.traffico > 0.1f ? desc.traffico : 1.0f;
            seg.acqua = desc.acqua > 0.5f;
            seg.sospeso = seg.acqua || desc.sospeso > 0.5f;
            seg.galleria = desc.galleria > 0.5f;
            // Incroci (Andrea 08/11): centri a distanza uguale dentro il tratto.
            for (i32 q = 0; q < desc.incroci; ++q)
                if (k == (n * (q + 1)) / (desc.incroci + 1))
                    incrociZ_.push_back(((f32)indice + 0.5f) * (f32)SEG_LEN);
            seg.colorRoad = colors[indice % 2];
            seg.colorRumble = rumbles[indice % 2];
            totalLen_ += SEG_LEN;
            segs_.push_back(seg);
            ++indice;
        }
        curvaPrima = curvaFuori; // a fine uscita si e' gia' alla curva del tratto seguente
        larghezzaPrima = larghezzaDentro;
    }
    // Bivio e cambio tappa a larghezza normale: gli ultimi BIVIO_SEG segmenti
    // sono larghi 1 e i LARGHEZZA_RACCORDO prima tornano a 1 con dolcezza.
    {
        const i32 n = (i32)segs_.size();
        const i32 fine = std::max(0, n - BIVIO_SEG);
        const i32 inizio = std::max(0, fine - LARGHEZZA_RACCORDO);
        const f32 da = inizio < n ? segs_[inizio].larghezza : 1.0f;
        for (i32 i = inizio; i < n; ++i) {
            const f32 t = i >= fine ? 1.0f : raccordo((f32)(i - inizio + 1) / (f32)(fine - inizio));
            segs_[i].larghezza = da + (1.0f - da) * t;
        }
    }
    // Galleria a larghezza costante (Andrea 10/11, "area nera" in lv_05): se
    // il cambio di corsie cade dentro la galleria, le pareti si stringono
    // verso il centro e si vede un cuneo scuro che taglia la strada. Il
    // raccordo si sposta allora prima dell'imbocco: dentro la galleria la
    // carreggiata ha gia' la larghezza dell'uscita.
    {
        const i32 n = (i32)segs_.size();
        for (i32 a = 0; a < n;) {
            if (!segs_[a].galleria) { ++a; continue; }
            i32 b = a;
            while (b + 1 < n && segs_[b + 1].galleria) ++b;
            const f32 dentro = segs_[b].larghezza;
            bool varia = false;
            for (i32 i = a; i <= b; ++i) varia = varia || std::fabs(segs_[i].larghezza - dentro) > 0.001f;
            if (varia) {
                for (i32 i = a; i <= b; ++i) segs_[i].larghezza = dentro;
                const i32 inizio = std::max(0, a - LARGHEZZA_RACCORDO);
                const f32 da = segs_[inizio].larghezza;
                for (i32 i = inizio; i < a; ++i)
                    segs_[i].larghezza = da + (dentro - da) * raccordo((f32)(i - inizio + 1) / (f32)(a - inizio));
            }
            a = b + 1;
        }
    }

    // Rettilineo del bivio (Andrea 29/10): "prima del bivio un piccolo
    // rettilineo, e il bivio; le curve, i ponti, i salti vanno dentro alla
    // corsa". Da BIVIO_RETTILINEO_PRIMA segmenti prima che la strada si apra
    // fino a poco dopo il blocco della scelta la strada e' dritta e in piano
    // (curve, colline e dune spente con un raccordo). Il resto della tappa e
    // la fine (cambio tappa, giro in tondo) restano come da livello.json.
    const i32 nSeg = (i32)segs_.size();
    const i32 aDritto = nSeg - BIVIO_SEG - BIVIO_RETTILINEO_PRIMA;
    const i32 bDritto = nSeg - BIVIO_SEG + (i32)(0.6f * (f32)BIVIO_SEG) + BIVIO_RETTILINEO_DOPO;
    const bool conRettilineo = aDritto - BIVIO_RACCORDO > 0 && bDritto + BIVIO_RACCORDO < nSeg;
    auto pesoDritto = [&](i32 i) -> f32 {
        if (!conRettilineo || i < aDritto - BIVIO_RACCORDO || i > bDritto + BIVIO_RACCORDO) return 0.0f;
        if (i < aDritto) return raccordo((f32)(i - (aDritto - BIVIO_RACCORDO) + 1) / (f32)BIVIO_RACCORDO);
        if (i <= bDritto) return 1.0f;
        return 1.0f - raccordo((f32)(i - bDritto) / (f32)BIVIO_RACCORDO);
    };

    // Chiusura di direzione: la somma ponderata delle curve non si bilancia
    // mai esattamente. La residua si distribuisce SOLO sui segmenti con curva
    // diversa da zero (mai sui rettilinei), cosi' i dritti restano perfettamente
    // dritti e a fine giro la direzione torna a zero.
    f32 residuo = 0.0f;
    i32 lunghezzaCurva = 0;
    for (const RoadSegment& s : segs_) {
        if (s.curve != 0.0f) {
            residuo += s.curve * CURVE_SCALE * (f32)s.length;
            lunghezzaCurva += s.length;
        }
    }
    const f32 correzione =
        lunghezzaCurva > 0 ? residuo / ((f32)lunghezzaCurva * CURVE_SCALE) : 0.0f;

    // Passata 2: posizioni assolute del tracciato.
    f32 quotaPrima = collinaInizioTappaSet_ ? collinaInizioTappa_ * HILL_HEIGHT : descs.back().collina * HILL_HEIGHT;
    f32 direzione = 0.0f; // pendenza laterale del mondo (solo per p1x/p2x)
    curY = quotaPrima;
    size_t at = 0;
    for (const SegmentDesc& d : descs) {
        const i32 n = d.lunghezza > 0 ? d.lunghezza : 1;
        const f32 quota = d.collina * HILL_HEIGHT;
        for (i32 k = 1; k <= n; ++k) {
            RoadSegment& seg = segs_[at];
            if (seg.curve != 0.0f) seg.curve -= correzione;
            // Rettilineo del bivio dopo la chiusura di direzione: le altre
            // curve restano quelle di sempre (la chiusura serve solo a p1x/p2x).
            const f32 dritto = pesoDritto(at++);
            seg.curve = dritto >= 1.0f ? 0.0f : seg.curve * (1.0f - dritto);
            seg.quotaAcqua = d.acquaQuota * HILL_HEIGHT;
            seg.p1x = curX; seg.p1y = curY; seg.p1z = curZ;
            direzione += seg.curve * CURVE_SCALE * (f32)SEG_LEN;
            seg.p2x = curX + direzione * (f32)SEG_LEN;
            seg.p2y = quotaPrima + (quota - quotaPrima) * raccordo((f32)k / (f32)n);
            seg.dune = (d.dune != 0.0f && d.onde > 0); // PERC1 D3: marca curva cieca/dosso
            if (seg.dune) {
                // sin^2: dossi morbidi, pendenza zero ai capi del tratto.
                const f32 onda = std::sin(PI * (f32)d.onde * (f32)k / (f32)n);
                seg.p2y += d.dune * HILL_HEIGHT * onda * onda;
            }
            seg.p2z = curZ + (f32)SEG_LEN;

            curX = seg.p2x;
            curY = seg.p2y;
            curZ = seg.p2z;
        }
        quotaPrima = quota;
    }
    // Rettilineo del bivio: anche in piano, alla quota che la strada ha dove
    // il rettilineo comincia (colline e dune raccordate, niente salti).
    if (conRettilineo) {
        const f32 quotaDritto = segs_[aDritto].p1y;
        f32 prima = segs_[aDritto - BIVIO_RACCORDO].p1y;
        for (i32 i = aDritto - BIVIO_RACCORDO; i <= bDritto + BIVIO_RACCORDO; ++i) {
            RoadSegment& seg = segs_[i];
            seg.p1y = prima;
            seg.p2y += (quotaDritto - seg.p2y) * pesoDritto(i);
            prima = seg.p2y;
        }
    }
    // Incroci: niente vicino al bivio e al cambio tappa (strada che si apre).
    {
        const f32 limite = (f32)(nSeg - BIVIO_SEG - BIVIO_RETTILINEO_PRIMA) * (f32)SEG_LEN;
        std::vector<f32> tenuti;
        for (f32 z : incrociZ_) if (z + INCROCIO_ZONA < limite && z > INCROCIO_ZONA) tenuti.push_back(z);
        incrociZ_.swap(tenuti);
        for (size_t q = 0; q < incrociZ_.size(); ++q) {
            const i32 a = (i32)std::floor((incrociZ_[q] - INCROCIO_ZONA) / (f32)SEG_LEN);
            const i32 b = (i32)std::floor((incrociZ_[q] + INCROCIO_ZONA) / (f32)SEG_LEN);
            for (i32 i = std::max(0, a); i <= std::min(nSeg - 1, b); ++i) segs_[(size_t)i].incrocio = (i16)q;
        }
    }
    calcolaDintorni();
    // I valori di inizio tappa vengono consumati una sola volta.
    curvaInizioTappaSet_ = false;
    collinaInizioTappaSet_ = false;
}

void Road::advance(f32 dt) {
    playerZ += dt;
    if (playerZ >= (f32)totalLen_) playerZ -= (f32)totalLen_;
    // Wrap di playerX a +/-ROAD_HALF_WORLD: playerX arriva già clampato a ±900
    // da player.cpp (X_LIMIT), quindi resta sempre dentro la carreggiata visibile.
    while (playerX >  ROAD_HALF_WORLD) playerX -= 2.0f * ROAD_HALF_WORLD;
    while (playerX < -ROAD_HALF_WORLD) playerX += 2.0f * ROAD_HALF_WORLD;
}

i32 Road::indiceSegmento(f32 z) const {
    if (segs_.empty() || totalLen_ <= 0) return -1;
    // V9 ∞ (23/11, lv_01_neon giro 33): il wrap con fmod serve solo quando z
    // e' fuori da [0, totalLen). Nell'uso di ogni frame (project ->
    // carreggiate -> larghezzaAt, ~1200 chiamate, piu' beccheggioPx) z e' gia'
    // in range e fmod(z, totalLen) restituisce z esattamente: si salta il
    // passo. Stesso z, stesso indice -> resa e replay IDENTICI.
    const f32 len = (f32)totalLen_;
    if (z < 0.0f || z >= len) {
        z = std::fmod(z, len);
        if (z < 0.0f) z += len;
    }
    const i32 i = (i32)(z / (f32)SEG_LEN);
    return std::clamp(i, 0, (i32)segs_.size() - 1);
}

f32 Road::curvaAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 ? segs_[i].curve : 0.0f;
}

f32 Road::quotaAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    if (i < 0) return 0.0f;
    const RoadSegment& s = segs_[i];
    // V9 ∞ (24/11, lv_01_neon giro 36): fast-path come indiceSegmento (giro 33):
    // z e' gia' in [0,totalLen) nelle chiamate di frame (beccheggio/quota), evita
    // fmod+guard; stesso t, resa e replay IDENTICI.
    const f32 len = (f32)totalLen_;
    f32 t = z;
    if (t < 0.0f || t >= len) {
        t = std::fmod(t, len);
        if (t < 0.0f) t += len;
    }
    t = std::clamp(t / (f32)SEG_LEN - (f32)i, 0.0f, 1.0f);
    return s.p1y + (s.p2y - s.p1y) * t;
}

void Road::calcolaDintorni() {
    // Andrea 07/11: entrata e uscita dal ponte piu' interessanti. Tutto qui al
    // build (zero lavoro per frame): distanza dall'acqua sotto le rampe, luci a
    // terra prima della rampa e dopo la discesa, porte del ponte ai due capi.
    const i32 n = (i32)segs_.size();
    if (n == 0) return;
    nasoZ_ = 0.0f;
    for (RoadSegment& s : segs_) {
        s.riva = -1;
        s.luci = -1;
        s.versoLuci = 0;
        if (s.portale == 1) s.portale = 0; // le porte del ponte si ricalcolano
        if (s.portale == 4) s.portale = 0; // i portali della galleria si ricalcolano
        if (s.portale >= 5 && s.portale <= 7) s.portale = 0; // cartelli del bivio e checkpoint
    }
    auto at = [&](i32 i) -> RoadSegment& { return segs_[(size_t)(((i % n) + n) % n)]; };
    for (i32 i = 0; i < n; ++i) {
        RoadSegment& s = segs_[(size_t)i];
        if (!s.sospeso || s.acqua) continue;
        for (i32 d = 0; d <= RIVA_SEG; ++d)
            if (at(i + d).acqua || at(i - d).acqua) { s.riva = (i16)d; break; }
    }
    for (i32 i = 0; i < n; ++i) {
        const bool qui = segs_[(size_t)i].sospeso;
        if (qui && !at(i - 1).sospeso) {
            // Inizio della rampa: porta del ponte e luci che ci corrono incontro.
            at(i - 1).portale = 1;
            for (i32 d = 1; d <= LUCI_PONTE_SEG; ++d) {
                RoadSegment& s = at(i - d);
                if (s.sospeso) break;
                s.luci = (i16)d;
                s.versoLuci = 1;
            }
        }
        if (!qui && at(i - 1).sospeso) {
            // Fine della discesa: porta d'uscita e luci che si allontanano.
            segs_[(size_t)i].portale = 1;
            for (i32 d = 0; d < LUCI_PONTE_SEG; ++d) {
                RoadSegment& s = at(i + d);
                if (s.sospeso || s.versoLuci > 0) break;
                s.luci = (i16)(d + 1);
                s.versoLuci = -1;
            }
        }
    }
    // Galleria (PERC1 D4): portale all'entrata e all'uscita.
    for (i32 i = 0; i < n; ++i) {
        const bool qui = segs_[(size_t)i].galleria;
        if (qui && !at(i - 1).galleria) at(i - 1).portale = 4;
        else if (!qui && at(i - 1).galleria) segs_[(size_t)i].portale = 4;
    }
    // Prima del bivio (solo in gara): le luci annunciano la scelta.
    if (bivio_) {        const i32 inizio = n - BIVIO_SEG;
        for (i32 d = 1; d <= LUCI_BIVIO_SEG && inizio - d >= 0; ++d) {
            RoadSegment& s = segs_[(size_t)(inizio - d)];
            if (s.sospeso) break;
            s.luci = (i16)d;
            s.versoLuci = 1;
        }
        // Cartelli a portale con le mete (preavviso e conferma) sul
        // rettilineo prima dell'apertura; mai su un ponte o in galleria.
        for (const i32 d : {PRESEGNALE_BIVIO_SEG, CARTELLO_BIVIO_SEG}) {
            const i32 i = inizio - d;
            if (i <= 0) continue;
            RoadSegment& s = segs_[(size_t)i];
            if (!s.sospeso && !s.galleria && s.portale == 0) s.portale = 5;
        }
        // Cuspide: primo segmento in cui fra i due rami c'e' un varco.
        for (i32 i = inizio; i < n; ++i) {
            const Carreggiate c = carreggiate((f32)(i * SEG_LEN), 0);
            const f32 varco = (c.centro[1] - c.centro[0]) - 2.0f * ROAD_HALF_WORLD * c.fattore;
            if (varco > 250.0f) { segs_[(size_t)i].portale = 6; nasoZ_ = (f32)(i * SEG_LEN); break; }
        }
        // Checkpoint: al confine con la tappa seguente (inizio del segmento 0,
        // visto oltre la fine del tracciato).
        segs_[0].portale = 7;
    }
}

f32 Road::beccheggioPx(f32 z) const {
    if (segs_.empty() || totalLen_ <= 0) return 0.0f;
    if (cameraMobile_) return beccheggioMobilePx(z); // V49 camera_mobile
    // Pendenza media attorno all'auto (finestra larga: i dossi brevi non fanno
    // ondeggiare l'orizzonte). Andrea 16/11: "la linea dell'orizzonte varii
    // leggermente, per ponti o dossi, o certe grandi curve": soglia piu' bassa
    // (0.012, era 0.03) e piu' pixel per pendenza (48, erano 36), cosi' anche
    // dune e rampe dei ponti muovono l'orizzonte di qualche pixel. La soglia
    // si toglie (non taglia): il movimento parte da zero, senza scatti.
    constexpr f32 MEZZA = 1600.0f, SOGLIA = 0.012f, PX_PER_PENDENZA = 48.0f;
    const f32 p = (quotaAt(z + MEZZA) - quotaAt(z - MEZZA)) / (2.0f * MEZZA);
    const f32 a = std::fabs(p) - SOGLIA;
    const f32 pendenza = a > 0.0f ? std::copysign(a * PX_PER_PENDENZA, p) : 0.0f;
    // Grandi curve: curvatura media sui prossimi ~3000 unita' (si sente
    // arrivare e se ne va piano). Oltre CURVA_DA l'orizzonte si sposta fino a
    // CURVA_PX: giu' in curva a destra (leggera salita), su in curva a
    // sinistra (leggera discesa). Le curve normali non lo muovono.
    constexpr f32 CURVA_DA = 0.35f, CURVA_PIENA = 0.85f, CURVA_PX = 2.5f;
    constexpr i32 CAMPIONI = 8;
    f32 somma = 0.0f;
    for (i32 k = 0; k < CAMPIONI; ++k) somma += curvaAt(z + (f32)k * 400.0f);
    const f32 c = somma / (f32)CAMPIONI;
    const f32 t = std::clamp((std::fabs(c) - CURVA_DA) / (CURVA_PIENA - CURVA_DA), 0.0f, 1.0f);
    const f32 curva = std::copysign(CURVA_PX * t * t * (3.0f - 2.0f * t), c);
    return std::clamp(pendenza + curva, -BECCHEGGIO_PX_MAX, BECCHEGGIO_PX_MAX);
}

bool Road::acquaAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 && segs_[i].acqua;
}

bool Road::sospesoAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 && segs_[i].sospeso;
}

bool Road::galleriaAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 && segs_[i].galleria;
}

f32 Road::larghezzaAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 ? segs_[i].larghezza : 1.0f;
}

f32 Road::larghezzaAtIdx(i32 i) const {
    // V48 W2: stessa lettura di larghezzaAt, ma con l'indice gia' noto: niente
    // indiceSegmento (divisione intera + eventuale fmod). Stesso segmento ->
    // stesso float. Usato solo quando il chiamante garantisce che zAbs e'
    // dentro il segmento idx.
    return i >= 0 && i < (i32)segs_.size() ? segs_[(size_t)i].larghezza : 1.0f;
}

f32 Road::trafficoAt(f32 z) const {
    const i32 i = indiceSegmento(z);
    return i >= 0 ? segs_[i].traffico : 1.0f;
}

Road::Carreggiate Road::carreggiate(f32 zAbs, i32 lato) const {
    // V48 W2: percorso standard, senza indice noto -> idxHint = -1.
    return carreggiate(zAbs, lato, -1);
}

Road::Carreggiate Road::carreggiate(f32 zAbs, i32 lato, i32 idxHint) const {
    // V48 W2 (30/11): percorso standard, senza larghezza gia' nota. Con
    // idxHint >= 0 passo la larghezza del segmento (letta qui una volta);
    // con idxHint < 0 l'overload dedicato rilegge gia' `larghezzaAt(zAbs)`
    // dentro `larghezzaQui()`, quindi passo un placeholder che viene IGNORATO:
    // prima la lettura veniva fatta due volte (divisione+fmod doppia,
    // ~1200 volte/frame per il campione 4 di Road::project). Stessi operandi
    // e stesso ordine nel ramo usato -> stessa carreggiata, resa e replay
    // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    return carreggiate(zAbs, lato, idxHint,
                       idxHint >= 0 ? larghezzaAtIdx(idxHint) : 0.0f);
}

Road::Carreggiate Road::carreggiate(f32 zAbs, i32 lato, i32 idxHint, f32 larghezzaIdx) const {
    Carreggiate c;
    if (totalLen_ <= 0) return c;
    // V48 W2 (30/11): quando idxHint >= 0 il chiamante (Road::project) garantisce
    // che zAbs e' dentro il segmento idxHint e passa la larghezza di quel
    // segmento, letta una volta per segmento invece di una volta per campione
    // (3 campioni su 4, ~1200 segmenti/frame in tutti e 6 i livelli). Con
    // idxHint < 0 si usa come sempre larghezzaAt(zAbs). Stesso float, stesse
    // carreggiate, resa e replay IDENTICI.
    const auto larghezzaQui = [&]() {
        return idxHint >= 0 ? larghezzaIdx : larghezzaAt(zAbs);
    };
    // V9 ∞ (23/11, lv_04_cromo giro 33): inizio/blocco del bivio servono solo
    // quando il bivio e' attivo. Prima venivano calcolati (bivioBloccoZ()
    // richiama a sua volta bivioInizioZ()) a ogni chiamata, ma carreggiate e'
    // richiamata ~1200 volte/frame da project e nella maggior parte del
    // tracciato `bivio_` e' falso: li' quei valori non venivano usati. Li
    // calcolo dopo l'early-out `!bivio_`, quindi in caso di bivio inattivo si
    // risparmiano due operazioni in virgola mobile. Negli altri casi stessi
    // operandi e stesso ordine -> stessi float, resa e replay IDENTICI.
    // Fuori dal bivio: una carreggiata, larga quanto il segmento (piu' corsie).
    // Oltre la fine della tappa (zAbs >= giro) il ramo scelto resta largo 1.
    if (!bivio_) {
        c.fattore = zAbs < (f32)totalLen_ ? larghezzaQui() : 1.0f;
        return c;
    }
    return carreggiate(zAbs, lato, idxHint, larghezzaIdx, bivioInizioZ(), bivioBloccoZ());
}

Road::Carreggiate Road::carreggiate(f32 zAbs, i32 lato, i32 idxHint, f32 larghezzaIdx,
                                    f32 inizioBivio, f32 bloccoBivio) const {
    // V48 W2 (30/11, Turno 2, Pi 400): bivioInizioZ() e bivioBloccoZ() sono
    // funzioni pure di totalLen_ (che non cambia durante il frame), ma venivano
    // ricalcolate a ogni chiamata di carreggiate da Road::project (~4800
    // campioni/frame in tutti e 6 i livelli, anche fuori dal bivio). Il
    // chiamante le calcola una sola volta solo se bivio_ e' attivo e me le passa:
    // stessi operandi e stesso ordine nei rami che le usano -> stessi float di
    // apertura/centro/fattore, resa e replay IDENTICI. drawPlayerCar/pose/
    // REGOLA BLOCCATA/D20 intoccate.
    Carreggiate c;
    if (totalLen_ <= 0) return c;
    const auto larghezzaQui = [&]() {
        return idxHint >= 0 ? larghezzaIdx : larghezzaAt(zAbs);
    };
    if (!bivio_) {
        c.fattore = zAbs < (f32)totalLen_ ? larghezzaQui() : 1.0f;
        return c;
    }
    const f32 inizio = inizioBivio;
    const f32 blocco = bloccoBivio;
    if (zAbs <= inizio) {
        c.fattore = zAbs < (f32)totalLen_ ? larghezzaQui() : 1.0f;
        return c;
    }
    const f32 apertura = zAbs >= blocco ? 1.0f : raccordo((zAbs - inizio) / (blocco - inizio));
    const f32 d = apertura * BIVIO_DIST;
    c.doppia = true;
    if (lato == 0) {
        c.centro[0] = -d;
        c.centro[1] = d;
        c.fattore = 1.0f - 0.4f * apertura; // strada intera in scelta aperta
    } else {
        // Il giocatore e' stato ricentrato sul ramo scelto al blocco della scelta.
        const f32 oltre = zAbs > blocco ? zAbs - blocco : 0.0f;
        const f32 l = (f32)lato;
        c.centro[0] = l * (d - BIVIO_DIST);
        // Il ramo non scelto curva via piano dopo la scelta (Andrea 18/11: i
        // rivali su quel ramo sparivano di colpo, la curva via entrava tutta
        // in un frame): la svolta cresce in SVOLTA_RAMPA_S secondi.
        const f32 rampaSvolta = std::min(1.0f, secondiDaSceltaBivio_ / SVOLTA_RAMPA_S);
        c.centro[1] = -l * (d + BIVIO_DIST) - l * BIVIO_SVOLTA * rampaSvolta * rampaSvolta * oltre * oltre;
        // Subito dopo la scelta il ramo e' stretto (fattore 0.6); torna a 1.0 in
        // circa 1 secondo cosi' il cambio tappa non scatta in larghezza.
        const f32 ramp = secondiDaSceltaBivio_ >= 1.0f ? 1.0f : secondiDaSceltaBivio_;
        c.fattore = 1.0f - 0.4f * apertura * (1.0f - ramp);
    }
    return c;
}

void Road::project(f32 playerX, f32 playerZ, std::vector<ProjectedSeg>& out, i32 latoBivio) const {
    // V9 ∞ (23/11, lv_06_desktop giro 32): il reserve qui era inutile perche'
    // poco sotto si riserva DRAW_DIST*SAMPLES_PER_SEGMENT (4 volte piu' grande).
    // Con projs_ riutilizzato frame su frame il primo reserve non faceva che un
    // controllo di capacita' aggiuntivo a ogni frame (e un'allocazione sprecata
    // al primo frame). Rimosso: il reserve definitivo e' quello sotto, prima del
    // push_back. Capacita' diversa -> stessi elementi, resa e replay IDENTICI.
    out.clear();
    if (segs_.empty() || totalLen_ <= 0) return; // strada vuota: niente da proiettare

    // Proiezione pseudo-3D classica. Riferimento: "JavaScript Racer" di Jake Gordon
    // (licenza MIT, tutorial pubblico) e "Lou's Pseudo 3d Page" — solo idee tecniche,
    // nessun codice copiato (vedi core/types.h).
    // DEPTH = 1/tan(FOV/2) = 1/tan(50°) ~ 0.84, costante (determinismo, niente orologio).
    // Curve e colline sono già integrate in build() (p1x/p2x, p1y/p2y sono quote e
    // ascisse assolute del tracciato): qui NON si ri-integrano, così le colline
    // restano limitate e la strada non sale nel cielo (bug: prima dy += hill veniva
    // integrato due volte).
    // Wrap di playerZ sul tracciato circolare.
    // V9 ∞ (24/11, lv_01_neon giro 36): fast-path come indiceSegmento; playerZ
    // e' gia' in [0,totalLen) nella maggior parte dei frame. Stesso z0.
    const f32 lenT = (f32)totalLen_;
    f32 z0 = playerZ;
    if (z0 < 0.0f || z0 >= lenT) {
        z0 = std::fmod(z0, lenT);
        if (z0 < 0.0f) z0 += lenT;
    }

    // Segmento sotto la telecamera e posizione dentro il segmento.
    const i32 startIdx = indiceSegmento(z0);
    const f32 acc = (f32)startIdx * (f32)SEG_LEN;
    const RoadSegment& startSeg = segs_[startIdx];
    const f32 segT = (z0 - acc) / (f32)startSeg.length; // 0..1 dentro il segmento
    const f32 camY = startSeg.p1y + (startSeg.p2y - startSeg.p1y) * segT + CAM_HEIGHT;
    // Orizzonte del frame: 112 in piano, qualche pixel sotto in salita e sopra
    // in discesa (stesso arrotondamento del Renderer, che ci appoggia il cielo).
    const f32 orizzonte = 112.0f + std::round(beccheggioPx(z0));
    // Rotatorie del viale: lo spostamento si misura rispetto all'auto (~1000 avanti).
    const f32 spostRif = spostCentri_.empty() ? 0.0f : spostamentoAt(z0 + 1000.0f);

    // Curve: la telecamera guarda sempre lungo la strada (come in OutRun), quindi
    // il tratto sotto l'auto punta al centro dello schermo e solo la strada piu'
    // avanti si piega. x e dx sono spostamento e pendenza laterali rispetto alla
    // tangente sotto la telecamera; la curvatura (seg.curve * CURVE_SCALE) li fa
    // crescere con la distanza. Prima seg.curve era usata come pendenza e la
    // strada in curva usciva di sbieco come una retta storta.
    f32 x = 0.0f, dx = 0.0f;
    f32 curZ = 0.0f; // distanza relativa dalla telecamera

    constexpr i32 SAMPLES_PER_SEGMENT = 4;
    out.reserve((size_t)DRAW_DIST * SAMPLES_PER_SEGMENT);
    // V9 ∞ (23/11, lv_05_spray giro 32): l'indice del segmento avanza di uno per
    // iterazione invece di rifare `(startIdx + i) % segs_.size()` (divisione
    // intera) a ogni segmento, centinaia al frame. startIdx e' gia' in [0,nSeg)
    // (clampato in indiceSegmento) e l'incremento sta nell'incremento del for,
    // quindi scatta anche quando un sample fa `continue`. Stesso idx e stesso
    // prev di prima -> stessi float di x/dx/curve e screenX/screenY, resa e
    // replay IDENTICI. Anche l'indice del segmento precedente (l'anello) si
    // calcola senza modulo: per idx in [0,nSeg) e' identico a (idx+nSeg-1)%nSeg.
    // V48 W2 (30/11, Turno 2, Pi 400): inizio e blocco del bivio dipendono
    // solo da totalLen_, costante del frame, mentre carreggiate viene chiamata
    // 4 volte per segmento (~4800 volte/frame in tutti e 6 i livelli). Li
    // calcolo qui una volta, solo se il bivio e' attivo, e li passo
    // all'overload dedicato: stessi float, stesse carreggiate, resa e replay
    // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
    const bool bivioFrame = bivio_;
    const f32 inizioBivioFrame = bivioFrame ? bivioInizioZ() : 0.0f;
    const f32 bloccoBivioFrame = bivioFrame ? bivioBloccoZ() : 0.0f;
    const i32 nSeg = (i32)segs_.size();
    i32 idx = startIdx;
    for (i32 i = 0; i < DRAW_DIST; ++i, idx = (idx + 1 >= nSeg) ? 0 : idx + 1) {
        const RoadSegment& seg = segs_[idx];
        const RoadSegment& prev = segs_[idx == 0 ? nSeg - 1 : idx - 1];

        const f32 tStart = (i == 0) ? segT : 0.0f;
        // V9 ∞ (23/11, lv_01_neon giro 32): (1-tStart) dipende solo dal
        // segmento, non dal sample; prima veniva ricalcolato in `passo`, in `t`
        // e in `tMezzo` a ogni campione (4 volte per segmento, centinaia di
        // segmenti al frame). Stessi operandi e stesso ordine -> stessi float:
        // x/dx/curve, screenX e l'intera resa restano bit-identici, replay
        // IDENTICO. Stessa cosa per il mezzo-passo di tMezzo, costante nel
        // segmento.
        const f32 unoMenoTStart = 1.0f - tStart;
        const f32 passo = (f32)seg.length * unoMenoTStart / (f32)SAMPLES_PER_SEGMENT;
        const f32 mezzoPasso = 0.5f * unoMenoTStart / (f32)SAMPLES_PER_SEGMENT;
        // V9 ∞ (23/11, lv_03_foglie giro 32): (seg.curve - prev.curve) e
        // (seg.p2y - seg.p1y) dipendono solo dal segmento (prev/seg costanti nel
        // ciclo di campioni), non dal sample; prima venivano ricalcolati in `k`
        // e in `curY` a ogni campione (4 volte per segmento, centinaia di
        // segmenti al frame). Stessi operandi e stesso ordine -> stessi float
        // di k/x/dx/curY, screenX/screenY e l'intera resa restano bit-identici,
        // replay IDENTICO.
        const f32 curveDelta = seg.curve - prev.curve;
        const f32 quotaDelta = seg.p2y - seg.p1y;
        // V9 ∞ (23/11, lv_01_neon giro 34): acqua/sospeso/galleria/riva/luci/
        // versoLuci/portale/quotaAcqua sono costanti del segmento, non del sample;
        // prima venivano rilette da `seg` 4 volte per segmento (centinaia di
        // segmenti al frame). Stessi valori -> stessi campi di ProjectedSeg, resa e
        // replay IDENTICI.
        const bool acquaSeg = seg.acqua;
        const bool sospesoSeg = seg.sospeso;
        const u8 galleriaSeg = seg.galleria ? 1 : 0;
        const f32 quotaAcquaSeg = seg.quotaAcqua;
        const i16 rivaSeg = seg.riva;
        const i16 luciSeg = seg.luci;
        const i8 versoLuciSeg = seg.versoLuci;
        const u8 portaleSeg = seg.portale;
        // V48 W2 (29/11, Turno 1, Pi 400): `quotaAcquaSeg - camY` dipende solo
        // dal segmento (quotaAcquaSeg) e dalla telecamera del frame (camY),
        // entrambi costanti nei 4 campioni del segmento. Prima veniva
        // ricalcolato a ogni campione in `ps.acquaY` (~4x1200 sottrazioni
        // float/frame in Road::project, che gira in tutti e 6 i livelli).
        // Stessi operandi e stesso ordine -> stesso float, stessi acquaY
        // proiettati, resa e replay IDENTICI. Nessuna costante di gameplay
        // toccata; drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate.
        const f32 quotaAcquaMenoCam = quotaAcquaSeg - camY;
        // V48 W2 (30/11, Pi 400): `larghezzaAtIdx(idx)` dipende solo dal
        // segmento, ma `carreggiate` la rileggeva a ogni campione (3 su 4:
        // ~3600 letture/frame in Road::project, presente in tutti e 6 i livelli).
        // La leggo una volta qui e la passo all'overload dedicato con gli STESSI
        // operandi -> stesso float di fattore/centro, resa e replay IDENTICI.
        // Il campione 4 resta sul percorso originale (confine di segmento).
        const f32 larghezzaSeg = larghezzaAtIdx(idx);
        for (i32 sample = 1; sample <= SAMPLES_PER_SEGMENT; ++sample) {
            const f32 t = tStart + unoMenoTStart *
                ((f32)sample / (f32)SAMPLES_PER_SEGMENT);
            const f32 tMezzo = t - mezzoPasso;
            const f32 k = (prev.curve + curveDelta * tMezzo) * CURVE_SCALE;
            x += dx * passo + 0.5f * k * passo * passo;
            dx += k * passo;
            curZ += passo;
            const f32 curY = seg.p1y + quotaDelta * t;

            const f32 z = curZ; // distanza relativa alla telecamera
            if (z < Z_NEAR) continue;

            const f32 s = DEPTH / z;
            ProjectedSeg ps;
            ps.index = idx;
            // Rotatorie del viale: strada spostata di lato (0 senza viale).
            const f32 xs = spostCentri_.empty() ? x : x + spostamentoAt(z0 + z) - spostRif;
            ps.worldX = xs;
            ps.worldY = curY;
            ps.worldZ = z;
            ps.scale = s;
            ps.screenX = 160.0f + s * (xs - playerX) * 160.0f;
            ps.screenY = orizzonte - s * (curY - camY) * 112.0f;
            // V48 W2 (28/11, Pi 400): `idx` e' il segmento del campione. Ai
            // campioni 1..3, zAbs = z0 + z e' strettamente dentro il segmento
            // idx (SEG_LEN = 200, passo = 50 esatto), quindi indiceSegmento
            // darebbe idx: passiamo l'indice per evitare la divisione intera
            // (~3 di 4 campioni x ~1200 segmenti/frame). Al campione 4, zAbs
            // cade esattamente sul confine col segmento idx+1 (ambiguo per
            // arrotondamento): li' si lascia il percorso originale con fmod,
            // identico a prima. Stessi valori, stessi pixel, replay IDENTICO.
            ps.carr = (sample < SAMPLES_PER_SEGMENT)
                          ? carreggiate(z0 + z, latoBivio, idx, larghezzaSeg,
                                        inizioBivioFrame, bloccoBivioFrame)
                          : carreggiate(z0 + z, latoBivio, -1, 0.0f,
                                        inizioBivioFrame, bloccoBivioFrame);
            ps.acqua = acquaSeg;
            ps.sospeso = sospesoSeg;
            ps.galleria = galleriaSeg;
            ps.acquaY = orizzonte - s * quotaAcquaMenoCam * 112.0f;
            ps.riva = rivaSeg;
            ps.luci = luciSeg;
            ps.versoLuci = versoLuciSeg;
            ps.portale = portaleSeg;
            out.push_back(ps);
        }
    }
}

f32 Road::incrocioD(f32 z) const {
    if (incrociZ_.empty() || segs_.empty() || totalLen_ <= 0) return 1e9f;
    // V9 ∞ (24/11, lv_01_neon giro 36): fast-path wrap come indiceSegmento; stesso zz.
    const f32 len = (f32)totalLen_;
    f32 zz = z;
    if (zz < 0.0f || zz >= len) {
        zz = std::fmod(zz, len);
        if (zz < 0.0f) zz += len;
    }
    const i32 i = std::min((i32)segs_.size() - 1, (i32)(zz / (f32)SEG_LEN));
    const i16 q = segs_[(size_t)i].incrocio;
    return q >= 0 ? zz - incrociZ_[(size_t)q] : 1e9f;
}

} // namespace sgl
