// SPDX-License-Identifier: MIT
// V49 camera_mobile (Andrea 13/12): "la linea dell'orizzonte deve anche
// muoversi durante il gioco se ci sono salite o cose del genere", "in modo che
// abbiamo un maggiore movimento di camera".
//
// Il beccheggio di sempre (Road::beccheggioPx) muove l'orizzonte di 7 px al
// massimo e solo sulle pendenze sopra 0.012: si nota su meno di un decimo del
// percorso. Qui lo stesso principio, piu' ampio:
// - pendenza media su una finestra che guarda avanti (da 1600 dietro a 4000
//   davanti): la telecamera "sente" la salita prima di arrivarci e la lascia
//   piano dopo la cima; la finestra larga tiene il movimento morbido anche alla
//   punta (niente scatti fra un fotogramma e l'altro);
// - soglia piu' bassa (0.004) e piu' pixel per pendenza (110): anche dune e
//   rampe dei ponti muovono l'orizzonte;
// - grandi curve: fino a 4 px (erano 2.5), da curvatura 0.25 (era 0.35);
// - massimo 16 px (erano 7).
// Il valore entra nella proiezione della strada e nel cielo (stessa funzione),
// quindi strada, oggetti e skyline si muovono insieme come una vera telecamera.
// Dipende solo dalla posizione: replay identici.
#include "road/road.h"
#include <algorithm>
#include <cmath>

namespace sgl {

f32 Road::beccheggioMobilePx(f32 z) const {
    if (segs_.empty() || totalLen_ <= 0) return 0.0f;
    constexpr f32 DIETRO = 1600.0f, AVANTI = 4000.0f, SOGLIA = 0.004f, PX_PER_PENDENZA = 110.0f;
    const f32 p = (quotaAt(z + AVANTI) - quotaAt(z - DIETRO)) / (DIETRO + AVANTI);
    const f32 a = std::fabs(p) - SOGLIA;
    const f32 pendenza = a > 0.0f ? std::copysign(a * PX_PER_PENDENZA, p) : 0.0f;
    constexpr f32 CURVA_DA = 0.25f, CURVA_PIENA = 0.75f, CURVA_PX = 4.0f;
    constexpr i32 CAMPIONI = 8;
    f32 somma = 0.0f;
    for (i32 k = 0; k < CAMPIONI; ++k) somma += curvaAt(z + (f32)k * 400.0f);
    const f32 c = somma / (f32)CAMPIONI;
    const f32 t = std::clamp((std::fabs(c) - CURVA_DA) / (CURVA_PIENA - CURVA_DA), 0.0f, 1.0f);
    const f32 curva = std::copysign(CURVA_PX * t * t * (3.0f - 2.0f * t), c);
    return std::clamp(pendenza + curva, -BECCHEGGIO_MOBILE_PX_MAX, BECCHEGGIO_MOBILE_PX_MAX);
}

} // namespace sgl
