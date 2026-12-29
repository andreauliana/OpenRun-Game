// SPDX-License-Identifier: MIT
#include "render/toni.h"
#include <cmath>

namespace sgl {
namespace {
struct Lab { f32 l, a, b; };

// CIE L*a*b* dalla luce lineare (Poynton: L* con pendenza 903.3 nei neri).
Lab lab(u32 c) {
    const auto lin = [](u32 v) {
        const f32 x = (f32)(v & 255u) / 255.0f;
        return x <= 0.04045f ? x / 12.92f : std::pow((x + 0.055f) / 1.055f, 2.4f);
    };
    const f32 r = lin(c >> 16), g = lin(c >> 8), b = lin(c);
    const auto f = [](f32 t) { return t > 0.008856f ? std::cbrt(t) : (903.3f * t + 16.0f) / 116.0f; };
    const f32 x = f((0.4124f * r + 0.3576f * g + 0.1805f * b) / 0.9505f);
    const f32 y = f(0.2126f * r + 0.7152f * g + 0.0722f * b);
    const f32 z = f((0.0193f * r + 0.1192f * g + 0.9505f * b) / 1.089f);
    return {116.0f * y - 16.0f, 500.0f * (x - y), 200.0f * (y - z)};
}

struct Console { u32 c[512]; Lab v[512]; };
const Console& console() {
    static const Console k = [] {
        constexpr u32 P[8] = {0, 52, 87, 116, 144, 172, 206, 255};
        Console t;
        for (u32 i = 0; i < 512; ++i) {
            t.c[i] = 0xFF000000u | (P[i >> 6] << 16) | (P[(i >> 3) & 7] << 8) | P[i & 7];
            t.v[i] = lab(t.c[i]);
        }
        return t;
    }();
    return k;
}

// Sotto questa chiarezza un colore e' gia' un contorno: non diventa nero.
constexpr f32 SCURO = 22.0f, FONDO = 13.0f;

// Da Lab a colore, per i toni che la console non ha abbastanza vicini.
u32 colore(const Lab& m) {
    const f32 fy = (m.l + 16.0f) / 116.0f, fx = fy + m.a / 500.0f, fz = fy - m.b / 200.0f;
    const auto inv = [](f32 t) { return t > 0.206893f ? t * t * t : (116.0f * t - 16.0f) / 903.3f; };
    const f32 x = 0.9505f * inv(fx), y = inv(fy), z = 1.089f * inv(fz);
    const auto can = [](f32 v) {
        v = v <= 0.0031308f ? 12.92f * v : 1.055f * std::pow(v, 1.0f / 2.4f) - 0.055f;
        return (u32)(v <= 0.0f ? 0.0f : v >= 1.0f ? 255.0f : v * 255.0f + 0.5f);
    };
    return 0xFF000000u | can(3.2406f * x - 1.5372f * y - 0.4986f * z) << 16 |
           can(-0.9689f * x + 1.8758f * y + 0.0415f * z) << 8 | can(0.0557f * x - 0.2040f * y + 1.0570f * z);
}

// Tono della console piu' vicino; se cambierebbe tinta (piu' di 8 in Lab) resta il tono esatto.
u32 vicino(const Lab& m, f32 lMin, f32 lMax) {
    const Console& k = console();
    f32 meglio = 64.0f;
    u32 c = 0u;
    for (i32 i = 0; i < 512; ++i) {
        if (k.v[i].l > lMax || k.v[i].l < lMin) continue;
        const f32 dl = k.v[i].l - m.l, da = k.v[i].a - m.a, db = k.v[i].b - m.b;
        const f32 d = dl * dl + da * da + db * db;
        if (d < meglio) { meglio = d; c = k.c[i]; }
    }
    return c ? c : colore({m.l < lMin ? lMin : m.l, m.a, m.b});
}

struct Memoria {
    static constexpr u32 N = 2048;
    u64 chiave[N] = {};
    u32 valore[N] = {};
    template <class F> u32 leggi(u64 k, F calcola) {
        const u32 h = (u32)((k * 0x9E3779B97F4A7C15ull) >> 53);
        if (chiave[h] != k) { valore[h] = calcola(); chiave[h] = k; }
        return valore[h];
    }
};
} // namespace

u32 tonoOmbra(u32 c, i32 g) {
    if (g <= 0) return c | 0xFF000000u;
    static Memoria m;
    c &= 0xFFFFFFu;
    return m.leggi(((u64)g << 32) | c, [&] {
        const Lab p = lab(c);
        if (p.l < SCURO) return c | 0xFF000000u;
        const f32 k = 1.0f - 0.2f * (f32)g;
        return vicino({p.l * k, p.a * k, p.b * k}, FONDO, p.l * (k + 0.1f));
    });
}

u32 tonoLontano(u32 c, u32 o, i32 g) {
    if (g <= 0) return c | 0xFF000000u;
    static Memoria m;
    c &= 0xFFFFFFu;
    o &= 0xFFFFFFu;
    return m.leggi(((u64)o << 32) | ((u64)g << 24) | c, [&] {
        const Lab p = lab(c), q = lab(o);
        const f32 k = 0.22f * (f32)g;
        return vicino({p.l + (q.l - p.l) * k, p.a + (q.a - p.a) * k, p.b + (q.b - p.b) * k}, 0.0f, 200.0f);
    });
}

} // namespace sgl
