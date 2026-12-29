// SPDX-License-Identifier: MIT
// V49 uscita_ponte, disegno (Andrea 14/12: "aggiungere piu' elementi come
// cespugli o una barra di curva protettiva, o paletti ai lati"). Sulla
// discesa dopo il ponte, dove sotto c'e' la spiaggia o il prato
// (road/uscita_ponte.h, USCITA_TERRA):
// - i paletti bianchi di sempre ai due lati (drawRoadsideMarkers; sul ponte e
//   sopra il mare il bordo resta aperto sul vuoto, Andrea 06/11);
// - in curva, all'esterno, una barriera di metallo bassa sul bordo della
//   strada al posto dei paletti di quel lato: fascia chiara, filo scuro sotto
//   e un montante a ogni segmento. Disegnata a codice come torri e portali,
//   pochi colori, nessuno sprite nuovo.
// Chiave assente o false: uscitaSeg_ e' nullptr e qui non si entra.
#include "render/renderer.h"
#include "road/uscita_ponte.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 BARRIERA_ALTA = 340.0f;     // filo alto della fascia sopra la strada (unita' mondo)
constexpr f32 BARRIERA_BASSA = 200.0f;    // filo basso della fascia
constexpr i32 BARRIERA_RAMPA = 8;         // segmenti per salire da terra ai due capi
constexpr f32 BARRIERA_BORDO = 0.985f;    // sul bordo esterno del cordolo (frazione della mezza strada)
constexpr u32 BARRIERA_FASCIA = 0xFFB8B8C6u;
constexpr u32 BARRIERA_OMBRA = 0xFF5A5A68u;
constexpr u32 BARRIERA_MONTANTE = 0xFF4A4A58u;

} // namespace

bool Renderer::palettiUscita(i32 idx) const {
    return uscitaSeg_ && uscitaPonteA(*uscitaSeg_, idx) == USCITA_TERRA;
}

i32 Renderer::latoBarriera(i32 idx) const {
    return (uscitaSeg_ && roadCorr_) ? latoBarrieraUscita(*roadCorr_, *uscitaSeg_, idx) : 0;
}

void Renderer::drawBarrieraUscita(const Road::ProjectedSeg& vicino, const Road::ProjectedSeg& lontano, bool confine,
                                  f32 playerZ) {
    const i32 lato = latoBarriera(vicino.index);
    if (lato == 0 || latoBarriera(lontano.index) != lato) return;
    if (vicino.screenY < (f32)orizzonte_ || lontano.worldZ <= 0.0f) return;
    // Andrea 29/12: la barriera cominciava di colpo, una lastra grigia sospesa.
    // Ora ai due capi sale da terra in BARRIERA_RAMPA segmenti, come quelle vere.
    i32 prima = 0, dopo = 0;
    while (prima < BARRIERA_RAMPA && latoBarriera(vicino.index - prima - 1) == lato) ++prima;
    while (dopo < BARRIERA_RAMPA && latoBarriera(vicino.index + dopo + 1) == lato) ++dopo;
    const f32 zDa = (f32)((vicino.index - prima) * Road::SEG_LEN), zA = (f32)((vicino.index + dopo + 1) * Road::SEG_LEN);
    auto alzata = [&](f32 z) {
        f32 h = 1.0f;
        if (prima < BARRIERA_RAMPA) h = std::min(h, (z - zDa) / (f32)(BARRIERA_RAMPA * Road::SEG_LEN));
        if (dopo < BARRIERA_RAMPA) h = std::min(h, (zA - z) / (f32)(BARRIERA_RAMPA * Road::SEG_LEN));
        return std::clamp(h, 0.0f, 1.0f);
    };
    struct Punto { f32 x, alto, basso, terra; };
    auto punto = [&](const Road::ProjectedSeg& p) {
        const f32 pxUnita = p.scale * (Framebuffer::WIDTH / 2.0f);
        const f32 hw = pxUnita * Road::ROAD_HALF_WORLD * p.carr.fattore;
        const f32 pxY = p.scale * 112.0f * alzata(playerZ + p.worldZ);
        return Punto{p.screenX + (f32)lato * hw * BARRIERA_BORDO, p.screenY - BARRIERA_ALTA * pxY,
                     p.screenY - BARRIERA_BASSA * pxY, p.screenY};
    };
    const Punto n = punto(vicino), f = punto(lontano);
    // Fascia: una colonna di pixel per x fra il punto lontano e quello vicino.
    const i32 x0 = (i32)std::floor(std::min(n.x, f.x)), x1 = (i32)std::floor(std::max(n.x, f.x));
    if (x1 < 0 || x0 >= Framebuffer::WIDTH) return;
    const f32 dx = n.x - f.x;
    for (i32 x = std::max(0, x0); x <= std::min(Framebuffer::WIDTH - 1, x1); ++x) {
        const f32 t = std::fabs(dx) < 0.5f ? 1.0f : std::clamp(((f32)x + 0.5f - f.x) / dx, 0.0f, 1.0f);
        const i32 ya = (i32)(f.alto + (n.alto - f.alto) * t);
        const i32 yb = std::max(ya, (i32)(f.basso + (n.basso - f.basso) * t));
        fb_.fillRect(x, ya, x, yb, BARRIERA_FASCIA);
        fb_.put(x, yb + 1, BARRIERA_OMBRA);
    }
    // Montante al confine del segmento, dalla strada al filo alto.
    if (confine && vicino.worldZ > 60.0f) {
        const i32 xm = (i32)n.x;
        const i32 wm = std::clamp((i32)(vicino.scale * (Framebuffer::WIDTH / 2.0f) * 60.0f), 1, 6);
        fb_.fillRect(xm - wm / 2, (i32)n.alto, xm + (wm - 1) / 2, (i32)n.terra, BARRIERA_MONTANTE);
        fb_.fillRect(xm - wm / 2, (i32)n.alto, xm + (wm - 1) / 2, (i32)n.alto, BARRIERA_FASCIA);
    }
}

} // namespace sgl
