// SPDX-License-Identifier: MIT
#include "render/menu_decorato.h"
#include "render/framebuffer.h"
#include "render/renderer.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace sgl {

namespace {

u32 leggiU32(const u8* p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

u32 scala(u32 c, f32 k) {
    const u32 r = (u32)std::min(255.0f, (f32)((c >> 16) & 0xFF) * k);
    const u32 g = (u32)std::min(255.0f, (f32)((c >> 8) & 0xFF) * k);
    const u32 b = (u32)std::min(255.0f, (f32)(c & 0xFF) * k);
    return 0xFF000000u | r << 16 | g << 8 | b;
}

// Scurimenti interi (niente float per pixel): x0.3125 e x0.25.
inline u32 scuroPannello(u32 c) { return 0xFF000000u | (((c >> 2) & 0x3F3F3Fu) + ((c >> 4) & 0x0F0F0Fu)); }
inline u32 scuroTicker(u32 c) { return 0xFF000000u | ((c >> 2) & 0x3F3F3Fu); }

// Bayer 4x4 (soglie 0..15): lo stesso dithering ordinato dei cieli di Andrea.
constexpr u8 BAYER[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}};

} // namespace

void SfondoMenu::carica(const std::vector<std::string>& percorsi) {
    voci_.clear();
    for (const std::string& p : percorsi) {
        Skyline s;
        std::FILE* f = std::fopen(p.c_str(), "rb");
        if (f) {
            u8 testa[12];
            if (std::fread(testa, 1, 12, f) == 12 && std::memcmp(testa, "SGLR", 4) == 0) {
                const u32 w = leggiU32(testa + 4), h = leggiU32(testa + 8);
                if (w > 0 && h > 0 && w <= 1024 && h <= 256) {
                    std::vector<u8> rgba((size_t)w * h * 4);
                    if (std::fread(rgba.data(), 1, rgba.size(), f) == rgba.size()) {
                        s.w = (i32)w; s.h = (i32)h;
                        s.px.resize((size_t)w * h);
                        for (size_t i = 0; i < s.px.size(); ++i) {
                            const u8* q = &rgba[i * 4];
                            s.px[i] = q[3] >= 128 ? (0xFF000000u | (u32)q[0] << 16 | (u32)q[1] << 8 | q[2]) : 0u;
                        }
                    }
                }
            }
            std::fclose(f);
        }
        if (s.w > 0) {
            // Cielo: media della prima riga opaca; accento: il colore piu'
            // acceso e saturo che il disegno usa davvero (almeno 24 pixel).
            u32 sr = 0, sg = 0, sb = 0, n = 0;
            for (i32 y = 0; y < s.h && n == 0; ++y)
                for (i32 x = 0; x < s.w; ++x) {
                    const u32 c = s.px[(size_t)y * s.w + x];
                    if (!c) continue;
                    sr += (c >> 16) & 0xFF; sg += (c >> 8) & 0xFF; sb += c & 0xFF; ++n;
                }
            s.cieloAlto = n ? (0xFF000000u | (sr / n) << 16 | (sg / n) << 8 | (sb / n)) : 0xFF202040u;
            s.cieloScuro = scala(s.cieloAlto, 0.45f);
            std::vector<std::pair<u32, u32>> conta; // colore, pixel
            for (u32 c : s.px) {
                if (!c) continue;
                auto it = std::find_if(conta.begin(), conta.end(), [c](const auto& e) { return e.first == c; });
                if (it != conta.end()) ++it->second;
                else if (conta.size() < 512) conta.push_back({c, 1u});
            }
            f32 meglio = -1.0f;
            s.accento = 0xFFB4F02Cu; // l'accento del menu di sempre, se il disegno e' spento
            for (const auto& e : conta) {
                if (e.second < 24) continue;
                const f32 r = (f32)((e.first >> 16) & 0xFF), g = (f32)((e.first >> 8) & 0xFF), b = (f32)(e.first & 0xFF);
                const f32 mx = std::max({r, g, b}), mn = std::min({r, g, b});
                const f32 sat = mx > 0.0f ? (mx - mn) / mx : 0.0f;
                const f32 voto = sat * mx;
                if (voto > meglio) { meglio = voto; s.accento = e.first; }
            }
        }
        voci_.push_back(std::move(s));
    }
}

void SfondoMenu::disegna(Renderer& ren, Framebuffer& fb, i32 route, f32 t,
                         const Pannello& pan, const char* ticker) const {
    if (voci_.empty()) return;
    const i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    const i32 r = std::clamp(route, 0, (i32)voci_.size() - 1);
    const Skyline& s = voci_[(size_t)r];
    if (s.w <= 0) return;
    u32* d = fb.data();
    // 1) Cielo a dithering: dal colore scuro in cima al colore dello skyline.
    const i32 y0Sky = std::max(0, H - s.h); // skyline appoggiato in basso, a scala 1
    if (cieloRoute_ != r) {
        cieloRoute_ = r;
        cieloCache_.assign((size_t)W * y0Sky, 0u);
        const i32 cieloH = std::max(1, y0Sky);
        for (i32 y = 0; y < y0Sky; ++y) {
            const i32 soglia = (i32)((f32)(y + 1) / (f32)cieloH * 16.0f);
            for (i32 x = 0; x < W; ++x)
                cieloCache_[(size_t)y * W + x] = BAYER[y & 3][x & 3] < soglia ? s.cieloAlto : s.cieloScuro;
        }
    }
    std::memcpy(d, cieloCache_.data(), cieloCache_.size() * sizeof(u32));
    // 2) Skyline di Andrea, scorre piano e si ripete (largo 256, schermo 320).
    const i32 off = (i32)std::fmod(t * SCORRE_PX_S, (f32)s.w);
    for (i32 y = y0Sky; y < H; ++y) {
        const u32* src = s.px.data() + (size_t)(y - y0Sky) * s.w;
        u32* riga = d + (size_t)y * W;
        i32 sx = off;
        for (i32 x = 0; x < W; ++x) {
            const u32 c = src[sx];
            riga[x] = c ? c : s.cieloAlto;
            if (++sx == s.w) sx = 0;
        }
    }
    // 3) Fascia scurita dietro le voci, bordi a dithering (si leggono sopra i palazzi).
    if (pan.x1 >= pan.x0 && pan.y1 >= pan.y0) {
        for (i32 y = std::max(0, pan.y0 - 2); y <= std::min(H - 1, pan.y1 + 2); ++y) {
            u32* riga = d + (size_t)y * W;
            for (i32 x = std::max(0, pan.x0 - 2); x <= std::min(W - 1, pan.x1 + 2); ++x) {
                const bool bordo = y < pan.y0 || y > pan.y1 || x < pan.x0 || x > pan.x1;
                if (bordo && ((x + y) & 1)) continue;
                riga[x] = scuroPannello(riga[x]);
            }
        }
    }
    // 4) Striscia della radio: linea d'accento e testo che scorre.
    if (ticker && *ticker) {
        for (i32 x = 0; x < W; ++x) d[(size_t)TICKER_Y * W + x] = s.accento;
        for (i32 y = TICKER_Y + 1; y < H; ++y) {
            u32* riga = d + (size_t)y * W;
            for (i32 x = 0; x < W; ++x) riga[x] = scuroTicker(riga[x]);
        }
        const i32 lw = Renderer::larghezzaTesto(ticker, 1);
        if (lw > 0) {
            const i32 giro = lw + 24;
            i32 x = -(i32)std::fmod(t * TICKER_PX_S, (f32)giro);
            for (; x < W; x += giro) ren.drawTesto(x, TICKER_Y + 4, ticker, 0xFFE8E8E8u, 1, true);
        }
    }
}

} // namespace sgl
