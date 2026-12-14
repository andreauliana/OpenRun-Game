// SPDX-License-Identifier: MIT
// V49 ponti_cinema (Andrea 13/12 sera: "ponti fatti un poco meglio, piu'
// cinematografici, con elementi ben distribuiti"): sul ponte alto le torri
// (drawPilone, ogni PILONE_OGNI_SEG segmenti) diventano un ponte sospeso. Da
// una torre all'altra, ai due lati, un cavo portante che scende verso il
// centro della campata e risale, acceso col colore del tema; da vicino i
// tiranti verticali fino all'impalcato e una luce in cima a ognuno. Tutto
// a passo fisso (un tirante ogni TIRANTE_OGNI_SEG segmenti = 1200 unita',
// oltre il doppio dello spostamento per frame alla punta): niente effetto
// "ruota di carro".
// Inizio e fine (Andrea 14/12: "i cavi non partono e finiscono
// correttamente"): il cavo e' una funzione sola della posizione lungo il
// tratto d'acqua (quotaCavo). Dalla testa del ponte sale alla prima torre,
// fra le torri fa le campate, dopo l'ultima torre ridiscende alla coda; alle
// due teste il cavo si appoggia su un blocco d'ancoraggio (drawAncoraggio).
// Prima la prima e l'ultima campata andavano verso torri che non esistono
// (a meta' aria o da dietro la telecamera).
// Dentro la strada (Andrea 14/12: "i piloni devono stare DENTRO la strada, non
// esterni", "colonne di fine e inizio dentro l'area della strada"): torri,
// blocchi d'ancoraggio e cavi stanno sul cordolo, col lato esterno sul bordo
// della carreggiata (SUPPORTO_DISTANZA); prima le torri (drawPilone) erano a
// 1.25 la mezza strada, sull'acqua. Con la chiave spenta drawPilone resta.
// Ordine di disegno: ogni struttura (ancoraggio o torre) disegna il cavo fino
// alla struttura dopo, insieme a se' (dal lontano al vicino, come il resto
// della strada); il tratto fra la telecamera e la prima struttura davanti si
// disegna dopo l'ultima fetta.
// Chiave assente o false: drawRoad non chiama nulla di qui.
#include "render/renderer.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr i32 TIRANTE_OGNI_SEG = 6;          // un tirante ogni 6 segmenti (1200 unita')
constexpr f32 TIRANTI_VISTA_Z = 10000.0f;    // oltre, solo il cavo (tiranti e luci sarebbero un pettine)
constexpr f32 CAVO_ALTO = 0.92f;             // attacco del cavo: frazione dell'altezza della torre
constexpr f32 CAVO_BASSO = 0.10f;            // a meta' campata il cavo scende fin qui
constexpr f32 CAVO_ANCORA = 0.12f;           // all'ancoraggio: sul blocco, poco sopra la strada
constexpr f32 ANCORA_SOPRA = 440.0f;         // blocco d'ancoraggio: sopra la strada (unita' mondo)
constexpr f32 ANCORA_SOTTO = 100.0f;         // e sotto: solo lo spessore dell'impalcato (Andrea 14/12: "meno profondi")
constexpr f32 INIZIO_SU_SEG = 0.25f;         // ancoraggio d'inizio: primo campione del tratto d'acqua

// Segmento di retta (Bresenham), pixel fuori schermo scartati.
void linea(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1, u32 c) {
    const i32 dx = std::abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    const i32 dy = -std::abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    // Tutto fuori dallo stesso lato: niente da fare.
    if ((x0 < 0 && x1 < 0) || (x0 >= Framebuffer::WIDTH && x1 >= Framebuffer::WIDTH) ||
        (y0 < 0 && y1 < 0) || (y0 >= Framebuffer::HEIGHT && y1 >= Framebuffer::HEIGHT)) return;
    i32 err = dx + dy;
    u32* px = fb.data();
    for (i32 passi = 0; passi < 2048; ++passi) {
        if (x0 >= 0 && x0 < Framebuffer::WIDTH && y0 >= 0 && y0 < Framebuffer::HEIGHT)
            px[(size_t)y0 * Framebuffer::WIDTH + (size_t)x0] = c;
        if (x0 == x1 && y0 == y1) break;
        const i32 e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

} // namespace

// Punto del cavo sul lato `lato` (-1/+1) alla fetta p, a quota h (frazione della torre).
static void puntoCavo(const Road::ProjectedSeg& p, f32 h, i32 lato, f32 sopra, f32 distanza, i32& x, i32& y) {
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    x = (i32)(p.screenX + (f32)lato * hw * distanza);
    y = (i32)(p.screenY - sopra * h * p.scale * 112.0f);
}

bool Renderer::trovaPonte(i32 idx) {
    if (ponteRun_.a >= 0 && idx >= ponteRun_.a && idx < ponteRun_.e) return ponteRun_.t0 <= ponteRun_.tn;
    if (!roadCorr_) return false;
    const auto& segs = roadCorr_->segments();
    const i32 n = (i32)segs.size();
    if (idx < 0 || idx >= n || !segs[(size_t)idx].acqua) return false;
    i32 a = idx, e = idx + 1;
    while (a > 0 && segs[(size_t)(a - 1)].acqua) --a;
    while (e < n && segs[(size_t)e].acqua) ++e;
    // Torre T (drawRoad): confine con acqua dai due lati, T multiplo di
    // PILONE_OGNI_SEG, quindi T in [a + 1, e - 1].
    ponteRun_.a = a;
    ponteRun_.e = e;
    ponteRun_.t0 = (a + PILONE_OGNI_SEG) / PILONE_OGNI_SEG * PILONE_OGNI_SEG;
    ponteRun_.tn = (e - 1) / PILONE_OGNI_SEG * PILONE_OGNI_SEG;
    return ponteRun_.t0 <= ponteRun_.tn;
}

f32 Renderer::posPonte(const Road::ProjectedSeg& p) const {
    // Posizione assoluta del campione in segmenti; l'indice del campione
    // decide il segmento (anche al quarto campione, che sta sul confine).
    const f32 giro = roadCorr_ ? (f32)roadCorr_->segments().size() : 0.0f;
    f32 f = (zPonte_ + p.worldZ) / (f32)Road::SEG_LEN - (f32)p.index;
    if (giro > 0.0f) {
        if (f > 0.5f * giro) f -= giro * std::floor(f / giro + 0.5f);
        else if (f < -0.5f * giro) f += giro * std::floor(-f / giro + 0.5f);
    }
    return (f32)p.index + std::clamp(f, 0.0f, 1.0f);
}

f32 Renderer::quotaCavo(f32 s) const {
    const TrattoPonte& r = ponteRun_;
    const f32 t0 = (f32)r.t0, tn = (f32)r.tn;
    if (s <= t0 || s >= tn) {
        // Campata laterale: dall'ancoraggio alla torre, con un po' di pancia.
        const f32 sA = (f32)r.a + INIZIO_SU_SEG;
        f32 t = s <= t0 ? (s - sA) / std::max(1.0f, t0 - sA) : ((f32)r.e - s) / std::max(1.0f, (f32)r.e - tn);
        t = std::clamp(t, 0.0f, 1.0f);
        return CAVO_ANCORA + (CAVO_ALTO - CAVO_ANCORA) * t * (0.55f + 0.45f * t);
    }
    const f32 u = std::fmod(s - t0, (f32)PILONE_OGNI_SEG) / (f32)PILONE_OGNI_SEG;
    const f32 m = 2.0f * u - 1.0f;
    return CAVO_BASSO + (CAVO_ALTO - CAVO_BASSO) * m * m;
}

f32 Renderer::prossimaStruttura(f32 s) const {
    const TrattoPonte& r = ponteRun_;
    constexpr f32 EPS = 0.01f;
    if (s < (f32)r.t0 - EPS) return (f32)r.t0;
    if (s < (f32)r.tn - EPS)
        return (f32)r.t0 + (std::floor((s - (f32)r.t0) / (f32)PILONE_OGNI_SEG + EPS) + 1.0f) * (f32)PILONE_OGNI_SEG;
    return (f32)r.e;
}

void Renderer::strutturaPonte(size_t i, bool torre, bool visibile) {
    // Confine fra projs_[i-1] (vicino) e projs_[i] (lontano). Torre: sul
    // vicino (come drawPilone). Ancoraggio: sul campione del lato dell'acqua.
    const bool inizio = !torre && projs_[i].acqua;
    const size_t j = inizio ? i : i - 1;
    if (!trovaPonte(projs_[j].index)) return;
    strutturaVicina_ = i; // il ciclo va dal lontano al vicino: l'ultima e' la piu' vicina
    strutturaCavo_ = torre || inizio;
    strutturaVista_ = visibile;
    if (!visibile) return;
    if (!torre) drawAncoraggio(projs_[j]);
    if (torre || inizio) drawCampataPonte(j); // alla coda non parte nessun cavo
}

void Renderer::drawAncoraggio(const Road::ProjectedSeg& p) {
    // Blocco d'ancoraggio ai due lati, dove arriva il cavo: sul cordolo, poco
    // sopra e poco sotto la strada (non scende fino all'acqua), largo come le
    // torri, colori e filo di luce delle torri.
    const i32 deck = (i32)p.screenY;
    if ((i32)p.acquaY <= deck + 2) return; // ponte a filo d'acqua: niente torri, niente cavi
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const f32 pxY = p.scale * 112.0f;
    const i32 cima = deck - std::max(1, (i32)(ANCORA_SOPRA * pxY));
    const i32 base = std::min({(i32)p.acquaY, deck + std::max(1, (i32)(ANCORA_SOTTO * pxY)), Framebuffer::HEIGHT - 1});
    const i32 w = std::clamp((i32)(pxUnita * SUPPORTO_LARGHEZZA), 2, 40);
    const i32 w2 = w / 2;
    for (i32 lato = -1; lato <= 1; lato += 2) {
        const i32 cx = (i32)(p.screenX + (f32)lato * hw * SUPPORTO_DISTANZA);
        if (cx + w < 0 || cx - w >= Framebuffer::WIDTH) continue;
        fb_.fillRect(cx - w2, cima, cx + w2, base, 0xFF3C3C4Au);
        fb_.fillRect(cx - w2, cima, cx - w2 + std::max(0, w / 4), base, 0xFF707084u); // lato in luce
        fb_.hline(cx - w2, cx + w2, cima, tema_.rumbleAlt);                          // filo di luce in cima
    }
}

void Renderer::drawPiloneDentro(const Road::ProjectedSeg& p) {
    // Come drawPilone (due torri unite in alto da una trave, si passa sotto un
    // portale), ma le torri stanno sul cordolo: il lato esterno sul bordo della
    // strada. Sotto l'impalcato scendono in acqua come prima; dove la strada
    // passa davanti le fette piu' vicine le coprono.
    const i32 deck = (i32)p.screenY;
    const i32 base = std::min((i32)p.acquaY, Framebuffer::HEIGHT - 1);
    if (base <= deck + 2) return; // ponte a filo d'acqua: niente torri
    const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
    const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
    const f32 pxY = p.scale * 112.0f;
    const i32 cima = deck - (i32)(TORRE_SOPRA * pxY);
    const i32 w = std::clamp((i32)(pxUnita * SUPPORTO_LARGHEZZA), 1, 40);
    const i32 xs[2] = {(i32)(p.screenX - hw * SUPPORTO_DISTANZA), (i32)(p.screenX + hw * SUPPORTO_DISTANZA)};
    const i32 w2 = w / 2;
    const i32 luceW = std::max(0, w / 4);
    for (i32 cx : xs) {
        if (cx + w < 0 || cx - w >= Framebuffer::WIDTH) continue;
        fb_.fillRect(cx - w2, cima, cx + w2, base, 0xFF3C3C4Au);
        fb_.fillRect(cx - w2, cima, cx - w2 + luceW, base, 0xFF707084u); // lato in luce
        if (w >= 4) fb_.fillRect(cx, cima, cx, base, tema_.rumbleAlt);  // filo di luce del tema
    }
    const i32 trave = std::max(1, (i32)(TORRE_TRAVE * pxY));
    fb_.fillRect(xs[0] - w2, cima, xs[1] + w2, cima + trave, 0xFF2E2E3Cu);
    fb_.hline(xs[0] + w2, xs[1] - w2, cima + trave, tema_.rumbleAlt);
}

void Renderer::drawCampataPonte(size_t j0) {
    // Dal campione j0 (torre o ancoraggio d'inizio) alla struttura dopo: un
    // punto per segmento (sul confine), l'ultimo esattamente sulla struttura.
    if (j0 >= projs_.size()) return;
    const Road::ProjectedSeg& p0 = projs_[j0];
    if (!trovaPonte(p0.index)) return;
    if ((i32)p0.acquaY <= (i32)p0.screenY + 2) return; // ponte a filo d'acqua: niente torri, niente cavi
    const f32 s0 = posPonte(p0);
    const f32 sFine = prossimaStruttura(s0);
    const u32 cavo = tema_.rumbleAlt;
    i32 px[2], py[2];
    const f32 h0 = quotaCavo(s0);
    for (i32 l = 0; l < 2; ++l) puntoCavo(p0, h0, l ? 1 : -1, TORRE_SOPRA, SUPPORTO_DISTANZA, px[l], py[l]);
    for (size_t j = j0 + 1; j < projs_.size(); ++j) {
        const Road::ProjectedSeg& p = projs_[j];
        if (!p.acqua) break;
        const bool confine = j + 1 >= projs_.size() || projs_[j + 1].index != p.index;
        f32 s = posPonte(p);
        const bool fine = s >= sFine - 0.01f;
        if (!confine && !fine) continue;
        if (fine) s = sFine;
        const f32 h = quotaCavo(s);
        const i32 si = (i32)std::lround(s);
        const bool tirante = !fine && confine && si % TIRANTE_OGNI_SEG == 0 && p.worldZ < TIRANTI_VISTA_Z;
        for (i32 l = 0; l < 2; ++l) {
            i32 x, y;
            puntoCavo(p, h, l ? 1 : -1, TORRE_SOPRA, SUPPORTO_DISTANZA, x, y);
            linea(fb_, px[l], py[l], x, y, cavo);
            if (tirante) drawTirante(p, l ? 1 : -1, x, y);
            px[l] = x; py[l] = y;
        }
        if (fine) break;
    }
}

void Renderer::drawCampataVicina() {
    if (projs_.empty()) return;
    // La prima struttura davanti ha la base sotto il bordo dello schermo:
    // drawRoad non ne ha disegnato il cavo. Si disegna qui, prima del tratto
    // vicino (e' piu' lontano).
    if (strutturaVicina_ > 0 && !strutturaVista_ && strutturaCavo_) {
        const bool inizio = projs_[strutturaVicina_].acqua && !projs_[strutturaVicina_ - 1].acqua;
        drawCampataPonte(inizio ? strutturaVicina_ : strutturaVicina_ - 1);
    }
    // Telecamera sul tratto d'acqua: dal bordo dello schermo alla prima struttura.
    const Road::ProjectedSeg& t = projs_.front();
    if (!t.acqua || !trovaPonte(t.index)) return;
    if ((i32)t.acquaY <= (i32)t.screenY + 2) return;
    const size_t fine = strutturaVicina_ > 0 ? strutturaVicina_ - 1 : projs_.size() - 1;
    const u32 cavo = tema_.rumbleAlt;
    i32 px[2] = {0, 0}, py[2] = {0, 0};
    bool primo = true;
    for (size_t j = 0; j <= fine && j < projs_.size(); ++j) {
        const Road::ProjectedSeg& p = projs_[j];
        if (p.worldZ < 40.0f) continue; // troppo vicino alla telecamera: proiezione che esplode
        if (!p.acqua) break;
        const bool confine = j + 1 >= projs_.size() || projs_[j + 1].index != p.index;
        if (!primo && !confine && j != fine) continue;
        const f32 s = posPonte(p);
        const f32 h = quotaCavo(s);
        const i32 si = (i32)std::lround(s);
        const bool tirante = confine && j != fine && si % TIRANTE_OGNI_SEG == 0 &&
                             p.worldZ > 300.0f && p.worldZ < TIRANTI_VISTA_Z;
        for (i32 l = 0; l < 2; ++l) {
            i32 x, y;
            puntoCavo(p, h, l ? 1 : -1, TORRE_SOPRA, SUPPORTO_DISTANZA, x, y);
            if (!primo) linea(fb_, px[l], py[l], x, y, cavo);
            if (tirante) drawTirante(p, l ? 1 : -1, x, y);
            px[l] = x; py[l] = y;
        }
        primo = false;
    }
}

void Renderer::drawTirante(const Road::ProjectedSeg& p, i32 lato, i32 x, i32 y) {
    // Tirante dal cavo giu' al cordolo, sotto il cavo, e luce del tema in cima.
    const i32 deck = (i32)p.screenY;
    const i32 xd = (i32)(p.screenX + (f32)lato * p.scale * (Framebuffer::WIDTH / 2.0f) *
                                         Road::ROAD_HALF_WORLD * p.carr.fattore * SUPPORTO_DISTANZA);
    linea(fb_, x, y, xd, deck, 0xFF4A4A5Au);
    drawLampada(x, y, p.worldZ < 6000.0f ? 2 : 1, tema_.rumbleAlt, true);
}

} // namespace sgl
