// SPDX-License-Identifier: MIT
// V49 personaggi_fumetti: personaggio e fumetto degli show. Vedi scena_personaggi.h.
#include "render/scena_personaggi.h"
#include "render/font_hud.h"
#include "render/font_mini.h"
#include "render/framebuffer.h"
#include "render/renderer.h"
#include "render/segnale_personaggi.h"
#include "render/sprite.h"
#include <algorithm>
#include <cstring>

namespace sgl {

namespace {

// Stessi colori del fumetto piccolo del segnale (segnale_personaggi.cpp).
constexpr u32 SCURO = 0xFF101018u;
constexpr u32 BIANCO = 0xFFF4F0FFu;

void punto(Framebuffer& fb, i32 x, i32 y, u32 c) {
    if (x < 0 || y < 0 || x >= Framebuffer::WIDTH || y >= Framebuffer::HEIGHT) return;
    fb.put(x, y, c);
}

// Posa di Andrea: in basso al centro del riquadro, indice 0 trasparente.
void disegnaPosa(Framebuffer& fb, const Sprite& s, i32 cx, i32 piedi) {
    if (s.width <= 0 || s.height <= 0 || s.palette.empty()) return;
    const size_t palN = s.palette.size();
    const i32 x0 = cx - s.width / 2, y0 = piedi - s.height;
    for (i32 y = 0; y < s.height; ++y) {
        const i32 py = y0 + y;
        if (py < 0 || py >= Framebuffer::HEIGHT) continue;
        const u8* src = s.pixels.data() + (size_t)y * (size_t)s.width;
        for (i32 x = 0; x < s.width; ++x) {
            const u8 idx = src[x];
            if (idx != 0) punto(fb, x0 + x, py, s.palette[(size_t)idx % palN]);
        }
    }
}

// Scatola con gli angoli smussati di un pixel e la coda verso (codaX, codaY).
void disegnaBolla(Framebuffer& fb, const gameplay::ScenaShow& sc) {
    const i32 x0 = sc.bollaX, y0 = sc.bollaY, w = sc.bollaW, h = sc.bollaH;
    if (w < 3 || h < 3) return;
    for (i32 y = 0; y < h; ++y)
        for (i32 x = 0; x < w; ++x) {
            const bool angolo = (x == 0 || x == w - 1) && (y == 0 || y == h - 1);
            if (angolo) continue;
            const bool bordo = x == 0 || y == 0 || x == w - 1 || y == h - 1;
            punto(fb, x0 + x, y0 + y, bordo ? SCURO : BIANCO);
        }
    // Coda: triangolo dal fondo della scatola alla testa, largo 5 px in alto.
    const i32 base = y0 + h - 1;
    const i32 cx = std::clamp(sc.codaX, x0 + 3, x0 + w - 4);
    const i32 lunga = std::max(2, sc.codaY - base);
    for (i32 r = 0; r <= lunga; ++r) {
        const i32 mezza = 2 - (r * 2) / lunga; // 2 -> 0 scendendo
        const i32 xc = cx + ((sc.codaX - cx) * r) / lunga;
        for (i32 dx = -mezza - 1; dx <= mezza + 1; ++dx) {
            const bool bordo = dx == -mezza - 1 || dx == mezza + 1 || r == lunga;
            punto(fb, xc + dx, base + r, bordo ? SCURO : BIANCO);
        }
    }
}

// Fumetto piccolo (Andrea 19/12: "i fumetti devono essere piu' piccoli",
// misura della bolla originale 96x24): font mini 3x5 dell'HUD, piu' i segni
// che le frasi usano e il font mini non ha (qui soltanto, l'HUD non cambia).
const u8* glifoFumetto(char c) {
    static constexpr u8 VIRGOLA[5] = {0, 0, 0, 2, 4}, ESCLAMATIVO[5] = {2, 2, 2, 0, 2},
                        DOMANDA[5] = {6, 1, 2, 0, 2};
    switch (c) {
        case ',': return VIRGOLA;
        case '!': return ESCLAMATIVO;
        case '?': return DOMANDA;
        default: return fontMini(c);
    }
}

void testoFumetto(Framebuffer& fb, i32 x, i32 y, const char* t, u32 colore) {
    for (i32 cx = x; *t; ++t, cx += FONT_MINI_W) {
        const u8* g = glifoFumetto(*t);
        for (i32 r = 0; r < FONT_MINI_H; ++r)
            for (i32 k = 0; k < 3; ++k)
                if (g[r] & (4u >> k)) punto(fb, cx + k, y + r, colore);
    }
}

// Luce di Gesu' (Andrea 19/12: "scende dall'alto, illuminato"): un fascio
// dal cielo fino a lui e un alone attorno, a retino (come il resto del
// gioco), che pulsa piano. Schiarisce verso un bianco caldo.
void schiarisci(Framebuffer& fb, i32 x, i32 y, u32 quanto) { // quanto 0..256
    if (x < 0 || y < 0 || x >= Framebuffer::WIDTH || y >= Framebuffer::HEIGHT) return;
    u32* p = fb.data() + (size_t)y * Framebuffer::WIDTH + (size_t)x;
    const u32 c = *p;
    const u32 lr = 255, lg = 240, lb = 190;
    const u32 r = (c >> 16) & 0xFF, g = (c >> 8) & 0xFF, b = c & 0xFF;
    const u32 nr = r + (((lr > r ? lr - r : 0) * quanto) >> 8);
    const u32 ng = g + (((lg > g ? lg - g : 0) * quanto) >> 8);
    const u32 nb = b + (((lb > b ? lb - b : 0) * quanto) >> 8);
    *p = 0xFF000000u | (nr << 16) | (ng << 8) | nb;
}

void luceGesu(Framebuffer& fb, i32 cx, i32 testa, i32 piedi, f32 t) {
    // Fascio: dal bordo alto alla testa, largo 10 px in cima e 22 sulla testa.
    for (i32 y = 0; y < testa; ++y) {
        const i32 mezza = 5 + (6 * y) / std::max(1, testa);
        for (i32 x = cx - mezza; x <= cx + mezza; ++x)
            if (((x + y) & 1) == 0) schiarisci(fb, x, y, 70);
    }
    // Alone: ellisse attorno al corpo, piena al centro e a retino sul bordo.
    const i32 cy = (testa + piedi) / 2;
    const f32 rx = 17.0f + (((i32)(t / 0.25f)) & 1 ? 1.0f : 0.0f);
    const f32 ry = (f32)(piedi - testa) * 0.5f + 7.0f;
    for (i32 y = cy - (i32)ry - 1; y <= cy + (i32)ry + 1; ++y)
        for (i32 x = cx - (i32)rx - 1; x <= cx + (i32)rx + 1; ++x) {
            const f32 dx = (f32)(x - cx) / rx, dy = (f32)(y - cy) / ry;
            const f32 d = dx * dx + dy * dy;
            if (d > 1.0f) continue;
            if (d < 0.45f) schiarisci(fb, x, y, 110);
            else if (((x + y) & 1) == 0) schiarisci(fb, x, y, 80);
        }
}

} // namespace

void disegnaScenaPersonaggi(Renderer& ren, Framebuffer& fb, const gameplay::ScenaShow& sc,
                            const Sprite* posa) {
    if (!sc.personaggioVisibile) return;
    const bool gesu = sc.personaggio == gameplay::Personaggio::Gesu;
    const i32 cx = sc.persX + sc.persW / 2;
    const bool conPosa = posa && posa->width > 0;
    i32 testa; // riga piu' alta del personaggio disegnato
    if (conPosa && gesu) luceGesu(fb, cx, sc.persY + sc.persH - posa->height, sc.persY + sc.persH, sc.tempoShowS);
    if (conPosa) {
        disegnaPosa(fb, *posa, cx, sc.persY + sc.persH);
        testa = sc.persY + sc.persH - posa->height;
    } else {
        disegnaCubettoPersonaggio(fb, cx, sc.persY + 14, sc.tempoShowS, gesu, 1.0f);
        testa = sc.persY + 3;
    }

    if (!sc.bollaVisibile || sc.righe == 0) return;
    // DisegnoShow mette la scatola sopra (persY - persH), un riquadro piu' su
    // della testa: qui la si appoggia sulla testa vera (6 px sopra), dentro
    // lo schermo. Larghezza, x e righe restano quelle calcolate.
    constexpr i32 SOPRA = 4, MARGINE = 4;
    gameplay::ScenaShow b = sc;
    const i32 y = std::clamp(testa - SOPRA - sc.bollaH, MARGINE, Framebuffer::HEIGHT - MARGINE - sc.bollaH);
    const i32 dy = y - sc.bollaY;
    b.bollaY = y;
    b.rigaY[0] += dy;
    b.rigaY[1] += dy;
    b.codaY = std::max(y + sc.bollaH + 1, testa - 1);
    disegnaBolla(fb, b);
    const char* righe[2] = {b.linea1, b.linea2};
    for (i32 i = 0; i < 2; ++i) {
        if (!righe[i] || !righe[i][0]) continue;
        const i32 larga = (i32)std::strlen(righe[i]) * FONT_MINI_W - 1;
        const i32 x = b.bollaX + (b.bollaW - larga) / 2;
        testoFumetto(fb, x, b.rigaY[i], righe[i], SCURO);
    }
}

} // namespace sgl
