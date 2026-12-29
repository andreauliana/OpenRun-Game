// SPDX-License-Identifier: MIT
// Sole del livello (Andrea 29/12: "la ombra dei edifici realistica, un unico
// punto di sole da un lato principale, piu' cinematografico, ma non
// esagerata"). Il blocco "sole" di livello.json dice da che lato arriva la
// luce: tutti i palazzi fanno ombra a terra dalla parte opposta, e la parete
// verso la strada e' chiara o scura secondo il lato (drawFiancoPalazzo).
// Senza il blocco (livelli di notte) resta tutto com'era.
//
// L'ombra e' la pianta del palazzo trascinata di lato e un po' in avanti (sole
// basso, di lato e appena dietro di noi: le facciate restano in luce). Si
// segna in una maschera, cosi' due ombre che si toccano non si scuriscono due
// volte; bordo a scacchiera, niente sfumature. Il tono e' il primo gradino
// di toni.h; "ombra" in livello.json dice solo se c'e' (0 = niente ombra).
#include "render/renderer.h"
#include "render/toni.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace sgl {

void Renderer::disegnaOmbreSole(const std::vector<SpriteInstance>& fissi, f32 playerZ) {
    if (sole_.lato == 0 || sole_.ombra <= 0.0f || !palazziProfondi_ || projs_.empty()) return;
    if (clipGalleria_ || dentroGalleria_) return;
    constexpr i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    constexpr f32 AVANTI = 0.35f;     // quanto l'ombra scappa in avanti rispetto al lato
    constexpr f32 LUNGA_MAX = 1500.0f; // unita' mondo: mai oltre la prima corsia
    constexpr f32 VISTA = 24000.0f;   // piu' lontano e' sotto il pixel
    if (!righeStradaOk_) mappaRigheStrada();
    const RigheStrada& rs = righeStrada_;
    const f32 verso = sole_.lato < 0 ? 1.0f : -1.0f; // sole a sinistra: ombra verso destra
    static_assert(W % 32 == 0, "maschera a parole da 32 pixel");
    u32 maschera[H][W / 32];
    bool usata = false;
    i32 yMin = H, yMax = -1;
    const i32 y0 = std::max(orizzonte_, 0);
    // fissi e' ordinato per worldZ. Si parte da un po' dietro la telecamera:
    // l'ombra di un palazzo appena passato e' ancora accanto all'auto.
    auto it = std::lower_bound(fissi.begin(), fissi.end(), playerZ - 2.0f * LUNGA_MAX,
                               [](const SpriteInstance& s, f32 v) { return s.worldZ < v; });
    for (; it != fissi.end() && it->worldZ < playerZ + VISTA; ++it) {
        const SpriteInstance& s = *it;
        if (!s.palazzo || !s.sprite) continue;
        const f32 z = s.worldZ - playerZ;
        const f32 mondo = SPRITE_WORLD_PX * s.scale;
        const f32 lunga = std::min(LUNGA_MAX, 0.55f * (f32)s.sprite->height * mondo) * sole_.lunghezza;
        const f32 avanti = lunga * AVANTI, prof = profonditaPalazzo(s);
        const f32 z1 = z + prof + avanti;
        if (z1 < Road::Z_NEAR) continue;
        const f32 mezzo = 0.5f * (f32)s.sprite->width * mondo;
        // In coordinate "u" (positive dalla parte dell'ombra) la pianta va da ua a ub.
        const f32 ua = verso * s.worldX - mezzo, ub = verso * s.worldX + mezzo;
        if (!usata) { std::memset(maschera, 0, sizeof(maschera)); usata = true; }
        for (i32 y = H - 1; y >= y0; --y) {
            if (rs.z[y] < 0.0f || rs.salta[y]) continue;
            const f32 dz = rs.z[y] - z;
            if (dz < 0.0f) continue;
            if (rs.z[y] > z1) break;
            const f32 u0 = dz <= prof ? ua : ua + lunga * (dz - prof) / avanti;
            const f32 u1 = dz >= avanti ? ub + lunga : ub + lunga * dz / avanti;
            const f32 pu = rs.scala[y] * (W / 2.0f);
            f32 xa = rs.centro[y] + verso * u0 * pu, xb = rs.centro[y] + verso * u1 * pu;
            if (xa > xb) std::swap(xa, xb);
            const i32 a = std::max(0, (i32)std::ceil(xa)), b = std::min(W - 1, (i32)std::floor(xb));
            if (a > b) continue;
            for (i32 x = a; x <= b;) { // a parole intere dove si puo'
                const i32 p = x >> 5, da = x & 31, fino = std::min(31, da + b - x);
                maschera[y][p] |= (0xFFFFFFFFu >> (31 - fino)) & (0xFFFFFFFFu << da);
                x += fino - da + 1;
            }
            yMin = std::min(yMin, y);
            yMax = std::max(yMax, y);
        }
    }
    if (yMax < 0) return;
    u32 ultimo = 0u, inOmbra = tonoOmbra(0u, 1);
    for (i32 y = yMin; y <= yMax; ++y) {
        u32* riga = fb_.data() + (size_t)y * W;
        for (i32 p = 0; p < W / 32; ++p) {
            const u32 m = maschera[y][p];
            if (m == 0u) continue;
            // Orlo: il primo e l'ultimo pixel di ogni tratto, a righe alterne.
            const u32 prima = (m << 1) | (p > 0 ? maschera[y][p - 1] >> 31 : m & 1u);
            const u32 dopo = (m >> 1) | (p < W / 32 - 1 ? maschera[y][p + 1] << 31 : m & 0x80000000u);
            const u32 vivi = (y & 1) ? m & prima & dopo : m;
            for (i32 i = 0; i < 32; ++i) {
                if (!((vivi >> i) & 1u)) continue;
                u32& c = riga[p * 32 + i];
                if (c != ultimo) { ultimo = c; inOmbra = tonoOmbra(c, 1); } // il terreno e' a tinte unite
                c = inOmbra;
            }
        }
    }
}

} // namespace sgl
