#include "game/game.h"

#include <cmath>

namespace sgl {

f32 Game::dxUrtoSchermo(const SpriteInstance& s) const {
    const f32 giro = (f32)road_.totalLength();
    if (giro <= 0.0f) return s.worldX - player_.x;
    f32 zRel = std::fmod(s.worldZ - road_.playerZ, giro);
    if (zRel < 0.0f) zRel += giro;
    if (zRel < Road::Z_NEAR) return s.worldX - player_.x;

    const f32 proj = (Road::DEPTH / zRel) * (f32)Framebuffer::WIDTH * 0.5f;
    if (proj <= 0.0001f) return s.worldX - player_.x;

    // Centro strada a zRel: stessa integrazione curve di Road::project (update, no renderer).
    const f32 lenT = (f32)road_.totalLength();
    f32 z0 = road_.playerZ;
    if (z0 < 0.0f || z0 >= lenT) {
        z0 = std::fmod(z0, lenT);
        if (z0 < 0.0f) z0 += lenT;
    }
    const auto& segs = road_.segments();
    const i32 nSeg = (i32)segs.size();
    if (nSeg <= 0) return s.worldX - player_.x;

    const i32 startIdx = std::min(nSeg - 1, (i32)(z0 / (f32)Road::SEG_LEN));
    const f32 acc = (f32)startIdx * (f32)Road::SEG_LEN;
    const RoadSegment& startSeg = segs[(size_t)startIdx];
    const f32 segT = (z0 - acc) / (f32)startSeg.length;

    f32 x = 0.0f;
    f32 dx = 0.0f;
    f32 curZ = 0.0f;
    const f32 spostRif = road_.spostamentoAt(z0 + 1000.0f);
    constexpr i32 SAMPLES_PER_SEGMENT = 4;

    i32 idx = startIdx;
    for (i32 i = 0; i < Road::DRAW_DIST; ++i, idx = (idx + 1 >= nSeg) ? 0 : idx + 1) {
        const RoadSegment& seg = segs[(size_t)idx];
        const RoadSegment& prev = segs[(size_t)(idx == 0 ? nSeg - 1 : idx - 1)];
        const f32 tStart = (i == 0) ? segT : 0.0f;
        const f32 unoMenoTStart = 1.0f - tStart;
        const f32 passo = (f32)seg.length * unoMenoTStart / (f32)SAMPLES_PER_SEGMENT;
        const f32 mezzoPasso = 0.5f * unoMenoTStart / (f32)SAMPLES_PER_SEGMENT;
        const f32 curveDelta = seg.curve - prev.curve;
        for (i32 sample = 1; sample <= SAMPLES_PER_SEGMENT; ++sample) {
            const f32 t = tStart + unoMenoTStart * ((f32)sample / (f32)SAMPLES_PER_SEGMENT);
            const f32 tMezzo = t - mezzoPasso;
            const f32 k = (prev.curve + curveDelta * tMezzo) * Road::CURVE_SCALE;
            x += dx * passo + 0.5f * k * passo * passo;
            dx += k * passo;
            curZ += passo;
            const f32 z = curZ;
            if (z < Road::Z_NEAR) continue;
            if (z + 0.001f >= zRel) {
                // Primo campione >= zRel: stessa base di Renderer::drawSprites.
                const f32 xs = x + road_.spostamentoAt(z0 + z) - spostRif;
                const f32 centro = 160.0f + (Road::DEPTH / z) * (xs - road_.playerX) * 160.0f;
                const f32 projZ = (Road::DEPTH / z) * (f32)Framebuffer::WIDTH * 0.5f;
                if (projZ <= 0.0001f) return s.worldX - player_.x;
                const f32 sxSprite = centro + projZ * s.worldX;
                return (sxSprite - (f32)autoSchermoX_) / projZ;
            }
        }
    }
    return s.worldX - player_.x;
}

} // namespace sgl
