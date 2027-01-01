// SPDX-License-Identifier: MIT
#include "render/sprite_raw.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>

namespace sgl {

namespace {

u32 leggiU32LE(const u8* p) {
    return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

// Distanza quadrata tra due colori RGB.
i32 dist2(u32 a, u32 b) {
    i32 dr = (i32)((a >> 16) & 0xFF) - (i32)((b >> 16) & 0xFF);
    i32 dg = (i32)((a >> 8) & 0xFF) - (i32)((b >> 8) & 0xFF);
    i32 db = (i32)(a & 0xFF) - (i32)(b & 0xFF);
    return dr * dr + dg * dg + db * db;
}

} // namespace

// Formato "SGL4": tutto il file letto in una volta, poi palette e mezzi byte.
static bool leggiCorpoSGL4(std::FILE* f, size_t npix, std::vector<u32>& pal, std::vector<u8>& indici) {
    u8 n = 0;
    if (std::fread(&n, 1, 1, f) != 1 || n > 15) return false;
    u8 rgb[45];
    if (std::fread(rgb, 1, (size_t)n * 3, f) != (size_t)n * 3) return false;
    std::vector<u8> corpo((npix + 1) / 2);
    if (std::fread(corpo.data(), 1, corpo.size(), f) != corpo.size()) return false;
    pal.assign(1, 0x00000000u); // indice 0: trasparente
    for (i32 c = 0; c < n; ++c)
        pal.push_back(0xFF000000u | (u32)rgb[c * 3] << 16 | (u32)rgb[c * 3 + 1] << 8 | (u32)rgb[c * 3 + 2]);
    indici.resize(npix);
    for (size_t i = 0; i < npix; ++i) {
        const u8 v = (i & 1) ? (u8)(corpo[i / 2] & 15) : (u8)(corpo[i / 2] >> 4);
        if (v > n) return false;
        indici[i] = v;
    }
    return true;
}

// Apre il file e legge testata e misure. formato: 0 = SGLR, 1 = SGL4.
static std::FILE* apriRaw(const std::string& path, i32& formato, u32& w, u32& h) {
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return nullptr;
    u8 testa[12];
    if (std::fread(testa, 1, 12, f) == 12) {
        formato = std::memcmp(testa, "SGLR", 4) == 0 ? 0 : (std::memcmp(testa, "SGL4", 4) == 0 ? 1 : -1);
        w = leggiU32LE(testa + 4); h = leggiU32LE(testa + 8);
        if (formato >= 0 && w > 0 && h > 0 && w < 4096 && h < 4096) return f;
    }
    std::fclose(f);
    return nullptr;
}

// Indice di palette per un colore: il piu' vicino, o uno nuovo oltre la soglia.
static u8 indiceColore(std::vector<u32>& palette, u32 col) {
    i32 migliore = 0, migliorDistanza = 0x7FFFFFFF;
    for (i32 c = 1; c < (i32)palette.size(); ++c) {
        const i32 d = dist2(palette[c], col);
        if (d < migliorDistanza) { migliorDistanza = d; migliore = c; }
    }
    if (migliorDistanza > SOGLIA_NUOVO_COLORE * SOGLIA_NUOVO_COLORE && (i32)palette.size() < 256) {
        palette.push_back(col);
        migliore = (i32)palette.size() - 1;
    }
    return (u8)migliore;
}

bool leggiRawRGBA(const std::string& path, u32& w, u32& h, std::vector<u8>& rgba) {
    i32 formato = -1;
    std::FILE* f = apriRaw(path, formato, w, h);
    if (!f) return false;
    const size_t npix = (size_t)w * (size_t)h;
    rgba.assign(npix * 4, (u8)0);
    bool ok;
    if (formato == 0) {
        ok = std::fread(rgba.data(), 1, npix * 4, f) == npix * 4;
    } else {
        std::vector<u32> pal;
        std::vector<u8> ind;
        ok = leggiCorpoSGL4(f, npix, pal, ind);
        for (size_t i = 0; ok && i < npix; ++i) {
            if (!ind[i]) continue;
            const u32 c = pal[ind[i]];
            rgba[4 * i] = (u8)(c >> 16); rgba[4 * i + 1] = (u8)(c >> 8);
            rgba[4 * i + 2] = (u8)c; rgba[4 * i + 3] = 255;
        }
    }
    std::fclose(f);
    return ok;
}

Sprite caricaSpriteRaw(const std::string& path) {
    Sprite s;
    i32 formato = -1;
    u32 w = 0, h = 0;
    std::FILE* f = apriRaw(path, formato, w, h);
    if (!f) return s;
    const size_t npix = (size_t)w * (size_t)h;
    bool ok = false;
    s.palette.push_back(0x00000000u); // indice 0: trasparente
    if (formato == 1) {
        // Gli indici ci sono gia': la ricerca del colore si fa una volta per voce
        // della palette (massimo 15), non una volta per pixel.
        std::vector<u32> pal;
        ok = leggiCorpoSGL4(f, npix, pal, s.pixels);
        if (ok) {
            u8 mappa[16] = {0};
            for (size_t c = 1; c < pal.size(); ++c) mappa[c] = indiceColore(s.palette, pal[c]);
            for (u8& p : s.pixels) p = mappa[p];
        }
    } else {
        std::vector<u8> rgba(npix * 4);
        ok = std::fread(rgba.data(), 1, npix * 4, f) == npix * 4;
        if (ok) {
            s.pixels.assign(npix, (u8)0);
            for (size_t i = 0; i < npix; ++i) {
                const u8* q = &rgba[4 * i];
                if (q[3] >= 128)
                    s.pixels[i] = indiceColore(s.palette, 0xFF000000u | (u32)q[0] << 16 | (u32)q[1] << 8 | (u32)q[2]);
            }
        }
    }
    std::fclose(f);
    if (!ok) return Sprite(); // vuoto in caso di errore
    s.width = (i32)w;
    s.height = (i32)h;
    return s;
}

} // namespace sgl
