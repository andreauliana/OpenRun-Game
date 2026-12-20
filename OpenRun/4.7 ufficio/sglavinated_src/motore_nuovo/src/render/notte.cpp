// SPDX-License-Identifier: MIT
// Notte (Andrea 20/12, livello.json "notte"): il viale di notte come per le
// strade di Udine (viale Monsignor Nogara). Una sola passata sul framebuffer
// dopo strada e sprite, prima dell'auto del giocatore e dell'HUD:
//  - prato, strada e oggetti scendono verso un blu notte;
//  - i colori accesi e saturi (neon, insegne, fanali, lampade) restano accesi;
//  - sotto ogni lampione una pozza di luce arancione (sodio) sulla strada;
//  - i fari dell'auto del giocatore illuminano l'asfalto davanti.
// Livelli senza "notte": forza 0, la funzione esce subito (resa identica).
#include "render/renderer.h"

#include <algorithm>
#include <cmath>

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
    return rgb(8 + rd * 30 / 100, 10 + gd * 33 / 100, 24 + bd * 46 / 100);
}

u32 Renderer::coloreSagoma(u32 c) {
    // Skyline di notte: alberi e colline diventano sagome blu notte contro il
    // cielo, con appena un ricordo del disegno (resta sotto 40: la passata di
    // ogni frame non le tocca piu'). Luci, stelle e viola del cielo restano.
    const i32 r = canR(c), g = canG(c), b = canB(c);
    const i32 mx = std::max(r, std::max(g, b));
    if (mx < 40 || coloreAcceso(c) || b >= std::max(r, g)) return c | 0xFF000000u;
    const i32 l = (r * 77 + g * 150 + b * 29) >> 8;
    return rgb(std::min(36, 12 + l / 9), std::min(38, 14 + l / 8), 39);
}

void Renderer::applicaNotte(const NotteFrame& n) {
    if (n.forza <= 0.0f || projs_.empty()) return;
    u32* const px = fb_.data();
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    const i32 forza = std::clamp((i32)(n.forza * 256.0f), 0, 256);
    const f32 giro = giro_ > 0.0f ? giro_ : 1.0f;

    // Lampione piu' vicino a una z assoluta (lista ordinata, giro chiuso).
    auto distanzaLampione = [&](f32 z) {
        if (n.nLampioni <= 0) return 1e9f;
        z = std::fmod(z, giro);
        if (z < 0.0f) z += giro;
        const f32* fine = n.lampioniZ + n.nLampioni;
        const f32* it = std::lower_bound(n.lampioniZ, fine, z);
        const f32 dopo = it != fine ? *it - z : n.lampioniZ[0] + giro - z;
        const f32 prima = it != n.lampioniZ ? z - *(it - 1) : z + giro - fine[-1];
        return std::min(dopo, prima);
    };

    // Riga dello schermo -> segmento di strada (il piu' vicino che la copre):
    // distanza, scala e centro strada per le pozze dei lampioni.
    f32 rigaZ[H], rigaScala[H], rigaCentro[H];
    for (i32 y = 0; y < H; ++y) rigaZ[y] = -1.0f;
    {
        f32 minY = (f32)H;
        for (const Road::ProjectedSeg& p : projs_) {
            if (p.screenY >= minY) continue;
            const i32 y0 = std::max(0, (i32)std::ceil(p.screenY));
            const i32 y1 = std::min(H - 1, (i32)minY);
            for (i32 y = y0; y <= y1; ++y) {
                if (rigaZ[y] >= 0.0f) continue;
                rigaZ[y] = p.worldZ;
                rigaScala[y] = p.scale;
                rigaCentro[y] = p.screenX;
            }
            minY = p.screenY;
            if (minY <= (f32)orizzonte_) break;
        }
    }

    // Piccola cache colore -> colore di notte (la pixel art ha pochi colori).
    // Il cordolo del tema non e' una luce: si spegne come il resto.
    const u32 cordolo = tema_.rumbleAlt | 0xFF000000u;
    constexpr u32 CACHE = 512;
    u32 chiave[CACHE], valore[CACHE];
    for (u32 i = 0; i < CACHE; ++i) chiave[i] = 0;
    auto notte = [&](u32 c) {
        const u32 h = ((c * 2654435761u) >> 23) & (CACHE - 1);
        if (chiave[h] == (c | 1u) && c != 0) return valore[h];
        u32 v;
        if ((c | 0xFF000000u) == cordolo) {
            const i32 r = canR(c), g = canG(c), b = canB(c);
            v = rgb(8 + r * 34 / 100, 10 + g * 30 / 100, 24 + b * 30 / 100);
        } else {
            v = coloreNotte(c);
        }
        if (forza < 256) v = mescola(c, v, forza);
        chiave[h] = c | 1u; // c|1 mai 0, cosi' la cache vuota non combacia
        valore[h] = v;
        return v;
    };

    const u32 sodio = n.coloreLampioni;
    const f32 raggioZ = 900.0f;      // lunghezza della pozza lungo la strada (unita' mondo)
    const f32 meta = Road::ROAD_HALF_WORLD;
    for (i32 y = 0; y < H; ++y) {
        u32* riga = px + (size_t)y * W;
        // Pozze dei lampioni su questa riga: una per lato, sotto la lampada.
        i32 luceZ = 0;
        f32 xSx = 0.0f, xDx = 0.0f, invLargo = 0.0f;
        if (n.nLampioni > 0 && rigaZ[y] >= 0.0f) {
            const f32 zAss = n.playerZ + rigaZ[y];
            const f32 d = distanzaLampione(zAss);
            if (d < raggioZ) {
                const f32 k = 1.0f - d / raggioZ;
                luceZ = (i32)(k * k * 210.0f);
                const f32 pxUnita = rigaScala[y] * (W / 2.0f);
                const f32 extra = roadCorr_ ? (roadCorr_->larghezzaAt(std::fmod(zAss, giro)) - 1.0f) * meta : 0.0f;
                const f32 xt = (n.testaX + extra) * pxUnita;
                xSx = rigaCentro[y] - xt;
                xDx = rigaCentro[y] + xt;
                invLargo = 1.0f / std::max(1.0f, pxUnita * meta * 0.75f);
            }
        }
        // Fari dell'auto: due coni sull'asfalto davanti, piu' forti vicino.
        i32 fariT = 0, fariX = 0, fariMeta = 0;
        if (n.fari > 0.0f && y > n.fariCimaY && y < n.fariBaseY) {
            const f32 t = (f32)(n.fariBaseY - y) / (f32)(n.fariBaseY - n.fariCimaY); // 0 vicino, 1 lontano
            fariT = (i32)((1.0f - t) * (0.35f + 0.65f * (1.0f - t)) * n.fari * 190.0f);
            fariX = (i32)((f32)n.fariX + ((f32)n.fariFugaX - (f32)n.fariX) * t * 0.85f);
            fariMeta = std::max(3, (i32)(34.0f * (1.0f - t) + 6.0f));
        }
        if (luceZ == 0 && fariT == 0) {
            for (i32 x = 0; x < W; ++x) riga[x] = notte(riga[x]);
            continue;
        }
        for (i32 x = 0; x < W; ++x) {
            const u32 c = riga[x];
            u32 v = notte(c);
            if (luceZ > 0) {
                const f32 a = std::fabs((f32)x - xSx) * invLargo, b = std::fabs((f32)x - xDx) * invLargo;
                const f32 m = std::min(a, b);
                if (m < 1.0f) {
                    const i32 l = (i32)((f32)luceZ * (1.0f - m * m)) * forza >> 8;
                    // Sotto il lampione: il colore vero, scaldato dal sodio.
                    v = mescola(v, mescola(c, sodio, 90), l);
                }
            }
            if (fariT > 0) {
                const i32 dx = std::abs(x - fariX);
                if (dx < fariMeta) {
                    const i32 q = 256 - dx * dx * 256 / (fariMeta * fariMeta);
                    const i32 l = (fariT * q >> 8) * forza >> 8;
                    v = mescola(v, mescola(c, 0xFFFFF4D8u, 40), l);
                }
            }
            riga[x] = v;
        }
    }

    // Aloni delle lampade: una fila di luci arancioni che si perde in fondo
    // al viale. Luce, quindi sopra a tutto (come un bagliore), dal fondo.
    if (n.nLampioni > 0) {
        const i32 rs = canR(sodio), gs = canG(sodio), bs = canB(sodio);
        for (size_t i = projs_.size(); i-- > 0;) {
            const Road::ProjectedSeg& p = projs_[i];
            if (p.galleria || p.carr.doppia) continue;
            const f32 zAss = n.playerZ + p.worldZ;
            if (distanzaLampione(zAss) >= (f32)Road::SEG_LEN * 0.5f) continue;
            const f32 pxUnita = p.scale * (W / 2.0f);
            const f32 extra = roadCorr_ ? (roadCorr_->larghezzaAt(std::fmod(zAss, giro)) - 1.0f) * meta : 0.0f;
            const i32 cy = (i32)(p.screenY - pxUnita * n.testaY);
            const i32 r = std::clamp((i32)(pxUnita * 240.0f), 1, 9);
            for (i32 lato : {-1, 1}) {
                const i32 cx = (i32)(p.screenX + (f32)lato * pxUnita * (n.testaX + extra));
                if (cx < -r || cx > W + r || cy < -r || cy >= H + r) continue;
                for (i32 yy = std::max(0, cy - r); yy <= std::min(H - 1, cy + r); ++yy)
                    for (i32 xx = std::max(0, cx - r); xx <= std::min(W - 1, cx + r); ++xx) {
                        const i32 dx = xx - cx, dy = yy - cy;
                        const i32 d2 = dx * dx + dy * dy;
                        if (d2 > r * r) continue;
                        // Nucleo pieno, poi bagliore a scacchi che si spegne.
                        const i32 k = 256 - d2 * 256 / (r * r + 1);
                        if (d2 * 4 > r * r && ((xx + yy) & 1)) continue;
                        const i32 l = (k * forza >> 8) * 3 / 4;
                        u32& q = px[(size_t)yy * W + xx];
                        q = rgb(canR(q) + (rs * l >> 8), canG(q) + (gs * l >> 8), canB(q) + (bs * l >> 8));
                    }
            }
        }
    }
}

} // namespace sgl
