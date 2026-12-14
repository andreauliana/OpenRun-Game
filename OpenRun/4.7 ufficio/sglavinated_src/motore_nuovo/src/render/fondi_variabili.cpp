// SPDX-License-Identifier: MIT
// V49 fondi_variabili (Andrea 13/12 sera): fondi stradali diversi in zone
// ricavate da incroci e ponti dei livelli (regole in road/fondi_variabili.h).
// Una riga di strada alla volta, chiamata da drawSegmentTrapezoid al posto
// della riga d'asfalto a bande; strisce e cordoli si disegnano sopra come
// sempre. Ogni lastra e' una hline (niente lavoro per pixel): una decina di
// hline per riga, solo nelle righe delle zone.
// Chiave assente o false: drawSegmentTrapezoid non chiama nulla di qui.
#include "render/renderer.h"
#include "road/fondi_variabili.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 LASTRA_X = 300.0f;        // lastricato: lastre larghe 300 ...
constexpr f32 LASTRA_Z = 1600.0f;       // ... e lunghe 1600, file sfalsate di mezza lastra
constexpr f32 CEMENTO_Z = 2000.0f;      // ponte: una lastra per corsia, giunto ogni 2000
constexpr f32 GUADO_RIGA_Z = 700.0f;    // guado: riflessi a righe ogni 700 ...
constexpr f32 GUADO_CELLA_X = 420.0f;   // ... a celle larghe 420
constexpr f32 RIFLESSO_CELLA_X = 520.0f; // guado: riflessi delle luci a celle larghe 520 ...
constexpr f32 RIFLESSO_LARGO = 50.0f;    // ... strisce larghe 50 lungo la strada
constexpr f32 GIUNTO_X = 16.0f;         // spessore dei giunti lungo la strada
constexpr f32 GIUNTO_DZ_MAX = 420.0f;   // riga che copre piu' strada di cosi': giunti trasversali tolti
constexpr f32 RIFLESSO_DZ_MAX = 350.0f; // idem per i riflessi dell'acqua
constexpr f32 LASTRA_PX_MIN = 4.0f;     // lastre piu' strette di cosi' sullo schermo: tinta unita

u32 mescola(u32 h) {
    h ^= h >> 16; h *= 0x7FEB352Du;
    h ^= h >> 15; h *= 0x846CA68Bu;
    h ^= h >> 16;
    return h;
}
u32 hash2(i32 a, i32 b) { return mescola((u32)a * 0x9E3779B1u ^ mescola((u32)b + 0x632BE5ABu)); }

// true se nella fetta di strada [z, z + dz) cade un multiplo di passo (+ fase):
// ogni giunto finisce in una riga sola, sempre la stessa per la stessa z.
bool contiene(f32 z, f32 dz, f32 passo, f32 fase = 0.0f) {
    return std::floor((z + dz - fase) / passo) != std::floor((z - fase) / passo);
}

} // namespace

const Renderer::ColoriFondo& Renderer::coloriFondo(u8 tipo) {
    // Dalla media dei due colori d'asfalto delle bande: il fondo non alterna
    // chiaro/scuro (e' proprio quello che deve togliere).
    ColoriFondo& c = coloriFondo_[tipo & 3u];
    if (c.pronto && c.asfalto[0] == pal_[2] && c.asfalto[1] == pal_[3] &&
        c.acquaTema == tema_.acqua && c.neonTema == tema_.rumbleAlt) return c;
    c.asfalto[0] = pal_[2]; c.asfalto[1] = pal_[3];
    c.acquaTema = tema_.acqua; c.neonTema = tema_.rumbleAlt; c.pronto = true;
    const u32 road = lerpColore(pal_[2], pal_[3], 0.5f);
    f32 variazione = 0.0f;
    if (tipo == fondi::LASTRICATO) {        // pietra calda (porfido) sull'asfalto del tema
        c.base = lerpColore(road, 0xFF86706Au, 0.6f);
        c.giunto = lerpColore(c.base, 0xFF000000u, 0.45f);
        variazione = 0.07f;
    } else if (tipo == fondi::CEMENTO) {    // cemento chiaro, giunti di dilatazione scuri
        c.base = lerpColore(road, 0xFFA8A69Eu, 0.4f);
        c.giunto = lerpColore(c.base, 0xFF202024u, 0.55f);
        variazione = 0.04f;
    } else {                                // acqua bassa sull'asfalto
        c.base = lerpColore(tema_.acqua, road, 0.3f);
        c.chiaro = lerpColore(c.base, 0xFFFFFFFFu, 0.55f);
        c.schiuma = lerpColore(c.chiaro, 0xFFFFFFFFu, 0.5f);
        c.neon = lerpColore(c.base, tema_.rumbleAlt, 0.35f);
    }
    // 16 toni di lastra attorno alla base (luminosita' da 1-variazione a 1+variazione).
    for (i32 t = 0; t < 16; ++t) {
        const f32 k = 1.0f - variazione + 2.0f * variazione * (f32)t / 15.0f;
        auto ch = [k](u32 v) { return (u32)std::clamp((i32)std::lround((f32)v * k), 0, 255); };
        c.toni[t] = (c.base & 0xFF000000u) | (ch((c.base >> 16) & 255u) << 16) | (ch((c.base >> 8) & 255u) << 8) | ch(c.base & 255u);
    }
    return c;
}

bool Renderer::disegnaFondoRiga(u8 tipo, i32 lx, i32 rx, i32 y, f32 cx, f32 pxW,
                                f32 z, f32 dzRiga) {
    if (rx < lx) return false;          // (non capita: hw >= 0) riga di sempre
    if (y < 0 || y >= Framebuffer::HEIGHT) return true;
    f32 dIncrocio = 1e9f;
    if (tipo == FONDO_CITTA) {
        if (!roadCorr_) return false;
        bool isolato = false;
        dIncrocio = fondi::incrocioVicinoD(roadCorr_->incroci(), z, (f32)roadCorr_->totalLength(), &isolato);
        tipo = fondi::tipoCitta(dIncrocio, isolato);
        // Chiavi "fondi_guado" / "fondi_lastricato" (Andrea 14/12): spento il
        // guado resta il lastricato che lo circonda, spento quello l'asfalto.
        if (tipo == fondi::GUADO && !fondiGuado_) tipo = fondi::LASTRICATO;
        if (tipo == fondi::LASTRICATO && !fondiLastricato_) tipo = fondi::NESSUNO;
    }
    if (tipo == fondi::NESSUNO) return false;
    const i32 x0 = std::max(0, lx);
    const i32 x1 = std::min(Framebuffer::WIDTH - 1, rx);
    if (x1 < x0) return true;
    pxW = std::max(pxW, 1e-4f);
    const f32 dz = std::max(dzRiga, 0.0f);

    // Lastre in colonne: la colonna k va da k*larga - sfalso a (k+1)*larga - sfalso
    // (unita' mondo dal centro strada). Una hline per lastra, il giunto sopra.
    const ColoriFondo& col = coloriFondo(tipo);
    auto colonne = [&](f32 larga, f32 sfalso, i32 fila) {
        const f32 xw0 = ((f32)x0 - cx) / pxW + sfalso;
        i32 k = (i32)std::floor(xw0 / larga);
        const i32 spessore = std::max(1, (i32)(GIUNTO_X * pxW));
        for (;; ++k) {
            const f32 inizio = (f32)k * larga - sfalso;
            const i32 sx0 = std::max(x0, (i32)std::floor(cx + inizio * pxW));
            const i32 sx1 = std::min(x1, (i32)std::floor(cx + (inizio + larga) * pxW) - 1);
            if (sx0 > x1) break;
            if (sx1 >= sx0) {
                fb_.hline(sx0, sx1, y, col.toni[hash2(k, fila) & 15u]);
            }
            const i32 gx = (i32)std::floor(cx + inizio * pxW);
            if (gx >= x0 && gx <= x1) fb_.hline(gx, std::min(x1, gx + spessore - 1), y, col.giunto);
        }
    };

    if (tipo == fondi::LASTRICATO) {
        // File di lastre sfalsate di mezza lastra.
        if (dz < GIUNTO_DZ_MAX && contiene(z, dz, LASTRA_Z)) { fb_.hline(x0, x1, y, col.giunto); return true; }
        if (LASTRA_X * pxW < LASTRA_PX_MIN) { fb_.hline(x0, x1, y, col.base); return true; }
        const i32 fila = (i32)std::floor(z / LASTRA_Z);
        colonne(LASTRA_X, (fila & 1) ? LASTRA_X * 0.5f : 0.0f, fila);
        return true;
    }
    if (tipo == fondi::CEMENTO) {
        // Impalcato del ponte: una lastra per corsia, giunti di dilatazione.
        // Niente bande chiare/scure.
        if (dz < GIUNTO_DZ_MAX && contiene(z, dz, CEMENTO_Z)) { fb_.hline(x0, x1, y, col.giunto); return true; }
        const i32 fila = (i32)std::floor(z / CEMENTO_Z);
        colonne(Road::ROAD_HALF_WORLD, 0.0f, fila);
        return true;
    }
    // GUADO: acqua bassa sull'asfalto, colore dell'acqua del tema; schiuma
    // ai due bordi del tratto allagato, riflessi chiari che tremolano.
    const u32 acqua = col.base, chiaro = col.chiaro;
    const f32 bordo1 = fondi::GUADO_CENTRO - fondi::GUADO_MEZZO;
    const f32 bordo2 = fondi::GUADO_CENTRO + fondi::GUADO_MEZZO;
    if ((dIncrocio <= bordo1 + dz && dIncrocio > bordo1 - 1.0f) || (dIncrocio <= bordo2 && dIncrocio + dz > bordo2)) {
        fb_.hline(x0, x1, y, col.schiuma); // schiuma
        return true;
    }
    fb_.hline(x0, x1, y, acqua);
    // Riflessi delle luci del tema: strisce lungo la strada (parallele al
    // moto, quindi ferme a ogni velocita'), che tremolano un poco di lato.
    {
        const u32 neon = col.neon;
        u32* riga = fb_.data() + (size_t)y * Framebuffer::WIDTH;
        const f32 xs0 = ((f32)x0 - cx) / pxW;
        for (i32 k = (i32)std::floor(xs0 / RIFLESSO_CELLA_X);; ++k) {
            const f32 inizio = (f32)k * RIFLESSO_CELLA_X;
            if (cx + inizio * pxW > (f32)x1) break;
            const u32 h = hash2(k, 0x5A17);
            if ((h & 3u) != 0u) continue;
            const f32 trema = 25.0f * std::sin(tempoS_ * 4.0f + (f32)(h & 63u) * 0.5f);
            const f32 a = inizio + (f32)((h >> 8) & 255u) + trema;
            const i32 sx0 = std::max(x0, (i32)(cx + a * pxW));
            const i32 sx1 = std::min(x1, std::max(sx0, (i32)(cx + (a + RIFLESSO_LARGO) * pxW)));
            // A trama (un pixel si', uno no, sfalsato per riga): riflesso, non vernice.
            for (i32 x = sx0 + ((sx0 + y) & 1); x <= sx1; x += 2) riga[x] = neon;
        }
    }
    if (dz >= RIFLESSO_DZ_MAX || !contiene(z, dz, GUADO_RIGA_Z)) return true;
    const i32 riga = (i32)std::floor((z + dz) / GUADO_RIGA_Z);
    const f32 xw0 = ((f32)x0 - cx) / pxW;
    for (i32 k = (i32)std::floor(xw0 / GUADO_CELLA_X);; ++k) {
        const f32 inizio = (f32)k * GUADO_CELLA_X;
        if (cx + inizio * pxW > (f32)x1) break;
        const u32 h = hash2(k, riga);
        if (h & 1u) continue;
        const f32 trema = 45.0f * std::sin(tempoS_ * 3.0f + (f32)(h & 63u) * 0.37f);
        const f32 a = inizio + 60.0f + trema, b = a + 120.0f + (f32)((h >> 8) & 127u);
        const i32 sx0 = std::max(x0, (i32)(cx + a * pxW));
        const i32 sx1 = std::min(x1, (i32)(cx + b * pxW));
        if (sx1 >= sx0) fb_.hline(sx0, sx1, y, chiaro);
    }
    return true;
}

} // namespace sgl
