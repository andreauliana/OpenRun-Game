// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "road/road.h"
#include <vector>

namespace sgl {

// Uscita dal ponte (V49, chiave "uscita_ponte" di dati/config.json).
// Andrea 14/12: "aggiungere piu' elementi come cespugli o una barra di curva
// protettiva, o paletti ai lati". La discesa dopo ogni ponte (segmenti
// sospesi, non d'acqua, dopo l'ultimo segmento d'acqua) si segna una volta a
// ogni costruzione della strada; la leggono il paesaggio
// (game/paesaggio.cpp disponiUscitaPonte), il disegno (paletti e barriera,
// render/uscita_ponte.cpp) e l'urto dei paletti (Game::abbattiPali).
//
// Valori per segmento:
//   0 = non e' la discesa di un ponte (o chiave spenta)
//   1 = discesa sopra il mare o la battigia (bordo aperto sul vuoto, come prima)
//   2 = discesa sopra la spiaggia o il prato: paletti e, in curva, barriera
constexpr u8 USCITA_NO = 0;
constexpr u8 USCITA_MARE = 1;
constexpr u8 USCITA_TERRA = 2;
// Barriera solo dove la curva si sente (la discesa di lv_01 e' a -0.45).
constexpr f32 USCITA_BARRIERA_CURVA = 0.15f;

inline void segnaUscitaPonte(const Road& road, std::vector<u8>& out) {
    const auto& segs = road.segments();
    const i32 n = (i32)segs.size();
    out.assign((size_t)n, USCITA_NO);
    for (i32 e = 1; e < n; ++e) {
        if (!(segs[(size_t)(e - 1)].acqua && !segs[(size_t)e].acqua && segs[(size_t)e].sospeso)) continue;
        for (i32 i = e; i < n && segs[(size_t)i].sospeso && !segs[(size_t)i].acqua; ++i) {
            const i32 riva = segs[(size_t)i].riva;
            out[(size_t)i] = (riva < 0 || riva >= Road::RIVA_ACQUA) ? USCITA_TERRA : USCITA_MARE;
        }
    }
}

inline u8 uscitaPonteA(const std::vector<u8>& segni, i32 idx) {
    return idx >= 0 && idx < (i32)segni.size() ? segni[(size_t)idx] : USCITA_NO;
}

// Lato della barriera sul segmento: l'esterno della curva (curva > 0 = a
// destra, barriera a sinistra). 0 = nessuna barriera.
inline i32 latoBarrieraUscita(const Road& road, const std::vector<u8>& segni, i32 idx) {
    if (uscitaPonteA(segni, idx) != USCITA_TERRA) return 0;
    const f32 c = road.segments()[(size_t)idx].curve;
    if (c >= USCITA_BARRIERA_CURVA) return -1;
    if (c <= -USCITA_BARRIERA_CURVA) return 1;
    return 0;
}

} // namespace sgl
