// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"
#include "road/road.h"
#include <cmath>

namespace sgl {

// Paletti a intensita' variabile (V49, chiave "pali_variabili" di
// dati/config.json, Andrea 13/12: "possono cambiare intensita' in alcuni
// tratti, non e' che debbano essere sempre presenti").
//
// Il reticolo dei paletti resta quello di sempre: un posto ogni 600 unita'
// (Renderer ROADSIDE_MARKER_SPACING, Game PALO_PASSO), posto n = floor(z / 600).
// Con la chiave accesa questa funzione dice quali posti hanno davvero il
// paletto. La usano sia il disegno (Renderer::drawRoadsideMarkers) sia
// l'urto (Game::abbattiPali): un paletto che non si vede non si abbatte.
//
// Regole, tutte pure (solo n e la curva della strada: replay identici):
// - mai due posti di fila: passo minimo 1200. A 290 km/h l'auto fa fino a
//   ~500 unita' a fotogramma; con 600 il paletto successivo arrivava quasi
//   dove stava il precedente e sembrava tornare indietro (misura 13/12).
// - in curva (|curva| >= PALETTI_CURVA_GUIDA) sempre ogni 1200: guidano la curva.
// - in rettilineo l'intensita' cambia a tratti di PALETTI_TRATTO posti
//   (76800 unita', 384 segmenti, ~2.6 s a 290 km/h) secondo una sequenza
//   fissa di 8 tratti: per lo piu' regolari (ogni 1200), a volte radi (ogni
//   2400), ogni tanto niente. Il primo tratto (partenza) e' regolare.
constexpr i32 PALETTI_TRATTO = 128;
constexpr f32 PALETTI_POSTO = 600.0f;
constexpr f32 PALETTI_CURVA_GUIDA = 0.15f; // anche le curve dolci (0.2 di lv_04)
// 2 regolari, 1 radi, 0 niente: 5 tratti su 8 regolari, 2 radi, 1 senza.
constexpr u8 PALETTI_SEQUENZA[8] = {2, 2, 1, 2, 0, 2, 1, 2};

// Intensita' del tratto in rettilineo: 0 niente, 1 radi, 2 regolari.
inline i32 palettiIntensitaTratto(i32 n) {
    const i32 tratto = n >= 0 ? n / PALETTI_TRATTO : -((-n - 1) / PALETTI_TRATTO) - 1;
    return (i32)PALETTI_SEQUENZA[(u32)tratto & 7U];
}

inline bool palettoPresente(const Road& road, i32 n) {
    if ((n & 1) != 0) return false;
    if (std::fabs(road.curvaAt((f32)n * PALETTI_POSTO)) >= PALETTI_CURVA_GUIDA) return true;
    switch (palettiIntensitaTratto(n)) {
    case 0: return false;
    case 1: return (n & 3) == 0;
    default: return true;
    }
}

} // namespace sgl
