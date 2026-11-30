// SPDX-License-Identifier: MIT
#include "render/crt.h"

namespace sgl {
namespace {
// Luce in piu' dopo la sbavatura (x1.25): la maschera toglie circa un quarto.
constexpr u32 LUCE_NUM = 5;
constexpr u32 LUCE_DEN_SHIFT = 4; // (somma 1-2-1 = 4x) * 5 / 16 = x1.25

// Fosforo "spento" nella sua striscia: 200/255 (sotto si vede la griglia,
// sopra l'immagine diventa troppo scura).
constexpr u32 FOSFORO_ALTRI = 200;
// Riga scura tra due linee del fascio, per scala (indice = scala, max 4+).
constexpr u32 RIGA_SCURA[5] = { 255, 255, 150, 140, 130 };

// V48 W2 (28/11): nel loop piu' caldo (w*h pixel/frame) i tre canali venivano
// calcolati da tre chiamate a `canale(l,c,r,shift)`, una per shift. Ogni chiamata
// rifaceva gli stessi tre accessi a l/c/r e la stessa maschera, cambiando solo lo
// shift. Li calcoliamo insieme, in un solo passaggio, con gli STESSI operandi,
// lo STESSO ordine di somma, lo stesso (somma*5)>>4 e lo stesso clamp: il colore
// 0xAARRGGBB risultante e' bit per bit identico. Su ARM/Pi 400 tiene l/c/r in
// tre registri e tre accumulatore indipendenti (piu' ILP, meno dipendenze) invece
// di tre catene isolate; su Mac entro il rumore. Ultima colonna invariata.
inline u32 canali3(u32 l, u32 c, u32 r) {
    const u32 sr = ((l >> 16) & 0xFF) + 2u * ((c >> 16) & 0xFF) + ((r >> 16) & 0xFF);
    const u32 sg = ((l >> 8)  & 0xFF) + 2u * ((c >> 8)  & 0xFF) + ((r >> 8)  & 0xFF);
    const u32 sb =  (l        & 0xFF) + 2u *  (c        & 0xFF) +  (r        & 0xFF);
    const u32 vr = (sr * LUCE_NUM) >> LUCE_DEN_SHIFT;
    const u32 vg = (sg * LUCE_NUM) >> LUCE_DEN_SHIFT;
    const u32 vb = (sb * LUCE_NUM) >> LUCE_DEN_SHIFT;
    return 0xFF000000u
         | ((vr > 255 ? 255u : vr) << 16)
         | ((vg > 255 ? 255u : vg) << 8)
         |  (vb > 255 ? 255u : vb);
}
} // namespace

void crtSbava(const u32* src, u32* dst, i32 w, i32 h) {
    // V48-W2: il controllo `x + 1 < w` era dentro il ciclo piu' caldo
    // (w*h pixel per frame). Si specializza l'ultima colonna: output identico.
    if (w <= 0 || h <= 0) return;
    for (i32 y = 0; y < h; ++y) {
        const u32* s = src + (size_t)y * w;
        u32* d = dst + (size_t)y * w;
        u32 l = s[0];
        // V48 W2 (28/11): il pixel centrale `c` di un x e' esattamente il vicino
        // destro `r` dell'x precedente (s[x+1]). Rileggerlo a ogni pixel costava
        // due letture di s per pixel nel loop piu' caldo (w*h pixel/frame). Ora
        // `c` si porta avanti come `r` della iterazione precedente: una sola
        // lettura di s per pixel. Stessi l/c/r per ogni x, stessi canali, output
        // byte-identico; ultima colonna invariata.
        u32 c = s[0];
        // Per x in [0, w-2] il vicino destro esiste sempre: nessun branch.
        for (i32 x = 0; x + 1 < w; ++x) {
            const u32 r = s[x + 1];
            d[x] = canali3(l, c, r);
            l = c;
            c = r;
        }
        // Ultima colonna: come nel codice originale il vicino destro e' il pixel
        // stesso (x + 1 < w e' falso), quindi r = c. Qui `c` e' il `r` dell'ultima
        // iterazione, cioe' s[w-1] (per w==1 e' s[0] iniciale): lo stesso pixel
        // che il codice originale rileggeva con s[x].
        const i32 x = w - 1;
        d[x] = canali3(l, c, c);
    }
}

std::vector<u32> crtMaschera(i32 w, i32 h, i32 scala) {
    if (scala < 1) scala = 1;
    const i32 mw = w * scala;
    const i32 mh = h * scala;
    const u32 scura = RIGA_SCURA[scala < 4 ? scala : 4];
    std::vector<u32> m((size_t)mw * mh);
    for (i32 y = 0; y < mh; ++y) {
        // Ultima riga di ogni pixel del gioco = spazio tra due linee del fascio.
        const u32 riga = (scala >= 2 && y % scala == scala - 1) ? scura : 255;
        for (i32 x = 0; x < mw; ++x) {
            const i32 fosforo = x % 3; // 0 rosso, 1 verde, 2 blu
            const u32 rr = (fosforo == 0 ? 255 : FOSFORO_ALTRI) * riga / 255;
            const u32 gg = (fosforo == 1 ? 255 : FOSFORO_ALTRI) * riga / 255;
            const u32 bb = (fosforo == 2 ? 255 : FOSFORO_ALTRI) * riga / 255;
            m[(size_t)y * mw + x] = 0xFF000000u | (rr << 16) | (gg << 8) | bb;
        }
    }
    return m;
}

} // namespace sgl
