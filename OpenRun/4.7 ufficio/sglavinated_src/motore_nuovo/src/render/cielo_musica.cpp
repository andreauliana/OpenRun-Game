// SPDX-License-Identifier: MIT
// V49 V6 cielo_musica (Andrea 17/12). Disegno nuovo, separato dal core:
// nessuna dipendenza da SDL, nessuna allocazione, nessun orologio.
#include "render/cielo_musica.h"
#include "render/framebuffer.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace sgl {
namespace {
// Come lo spettro dell'HUD: da F#-2 a C-7 ci stanno quasi tutte le note.
constexpr i32 NOTA_BASSA = 30, NOTE = 54;
// Passo della griglia delle finestre (px): 4x4, un pixel acceso per cella.
constexpr i32 FINESTRA_PASSO = 4;

// Interpolazione di due colori 0xAARRGGBB, canale per canale (l'alfa resta di a).
u32 mescola(u32 a, u32 b, f32 t) {
    const f32 k = std::clamp(t, 0.0f, 1.0f);
    u32 c = a & 0xFF000000u;
    for (i32 shift = 16; shift >= 0; shift -= 8) {
        const f32 ca = (f32)((a >> shift) & 0xFFu), cb = (f32)((b >> shift) & 0xFFu);
        c |= (u32)(ca + (cb - ca) * k) << shift;
    }
    return c;
}
} // namespace

void CieloMusica::aggiorna(const InfoMusica& m, f32 dt) {
    m_ = m;
    // Smorzatura breve (5-6 frame a 60 Hz): la luce segue il battito senza scatti.
    const f32 k = std::min(1.0f, dt * 12.0f);
    const f32 battito = m.attiva ? m.battito : 0.0f;
    const f32 energia = m.attiva ? m.energia : 0.0f;
    battito_ += (battito - battito_) * k;
    energia_ += (energia - energia_) * k;
}

void CieloMusica::disegnaFascia(Framebuffer& fb, i32 orizzonte, u32 cielo, u32 accento) {
    if (!m_.attiva || orizzonte <= 0) return;
    // Solo righe intere: ogni riga ha un livello (piu' acceso vicino
    // all'orizzonte); righe di fila con lo stesso colore = un solo fillRect
    // ("solo dove cambia", al massimo 5 rettangoli per frame).
    i32 r0 = 0;
    u32 col0 = 0;
    for (i32 r = 0; r <= FASCIA_RIGHE; ++r) {
        u32 col = 0;
        if (r < FASCIA_RIGHE && orizzonte - 1 - r >= 0) col = coloreFasciaRiga(r, cielo, accento);
        if (r == 0) {
            r0 = 0;
            col0 = col;
            continue;
        }
        if (col == col0) continue;
        if (col0 != 0u) fb.fillRect(0, orizzonte - r, Framebuffer::WIDTH - 1, orizzonte - 1 - r0, col0);
        r0 = r;
        col0 = col;
    }
}

u32 CieloMusica::coloreFasciaRiga(i32 r, u32 cielo, u32 accento) const {
    if (r < 0 || r >= FASCIA_RIGHE) return 0u;
    // Pulsazione 0..1: il battito (1 sul primo tempo, poi cala) con l'energia.
    const f32 pulsazione = std::clamp(0.65f * battito_ + 0.35f * energia_, 0.0f, 1.0f);
    const f32 k = pulsazione * (1.0f - (f32)r / (f32)FASCIA_RIGHE);
    const i32 livello = (i32)(k * 4.0f + 0.5f); // 0..4
    return livello > 0 ? mescola(cielo, accento, 0.10f + 0.18f * (f32)livello) : 0u;
}

void CieloMusica::disegnaFinestre(Framebuffer& fb, i32 orizzonte, u32 cielo, u32 accento) {
    if (!m_.attiva || orizzonte <= 4) return;
    // Attivita' per colonna: ogni canale che suona accende le colonne intorno
    // alla posizione della sua nota (bassi a sinistra, acuti a destra), come lo
    // spettro dell'HUD. Array sullo stack: zero allocazioni.
    f32 attivita[Framebuffer::WIDTH] = {};
    for (i32 c = 0; c < m_.canali && c < InfoMusica::MAX_CANALI; ++c) {
        if (m_.nota[c] < 0 || m_.livello[c] <= 0.02f) continue;
        const f32 pos = std::clamp((f32)(m_.nota[c] - NOTA_BASSA) / (f32)NOTE, 0.0f, 1.0f) *
                        (f32)(Framebuffer::WIDTH - 1);
        const i32 p = (i32)pos;
        for (i32 d = -3; d <= 3; ++d) {
            const i32 x = p + d;
            if (x < 0 || x >= Framebuffer::WIDTH) continue;
            attivita[x] += m_.livello[c] * (1.0f - (f32)std::abs(d) / 4.0f);
        }
    }
    const u32 luce = mescola(accento, 0xFFFFFFFFu, 0.55f);
    const u32 fioca = mescola(accento, 0xFFFFFFFFu, 0.15f);
    const f32 spinta = 0.20f + 0.80f * battito_;
    for (i32 y = 1; y < orizzonte - 1; y += FINESTRA_PASSO) {
        // Sotto la fascia il cielo e' gia' ritinto: quella riga ha il suo colore.
        const u32 fascia = coloreFasciaRiga(orizzonte - 1 - y, cielo, accento);
        for (i32 x = 1; x < Framebuffer::WIDTH - 1; x += FINESTRA_PASSO) {
            const u32 sotto = fb.get(x, y);
            if (sotto == cielo) continue;                 // cielo aperto: niente finestra
            if (fascia != 0u && sotto == fascia) continue; // fascia, non un edificio
            const f32 q = attivita[x] * spinta + 0.10f * energia_;
            if (q <= 0.02f) continue;
            // Ogni finestra ha la sua soglia fissa: si accende solo quando la
            // musica arriva abbastanza forte (deterministico, nessun caso).
            const i32 soglia = (i32)(((u32)(x * 37 + y * 101)) % 13u);
            if (q * 13.0f <= (f32)soglia) continue;
            fb.put(x, y, q > 0.55f ? luce : fioca);
        }
    }
}

} // namespace sgl
