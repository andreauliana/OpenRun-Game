// SPDX-License-Identifier: MIT
#pragma once
#include "core/types.h"

namespace sgl {

// V49 V4 curva_pulita (Andrea 17/12): un suono breve quando una curva forte
// e' tenuta al limite senza ciglio, fuori strada o testacoda.
// Modulo nuovo, separato dal core: legge lo stato gia' calcolato dal gioco
// (pareggio, derapata, ciglio) e non muove l'auto. Con la chiave config
// "curva_pulita" spenta Game non lo chiama: gioco identico.
struct CurvaPulitaIngresso {
    bool guida = true;      // in corsa, non in partenza/arrivo/ribaltamento
    bool pulita = true;     // niente ciglio toccato, fuori strada o bordo
    f32 curva = 0.0f;       // curva del tratto (segno, -1..1)
    f32 limite = 0.0f;      // 0..1 vicinanza al limite (avviso del pareggio)
    f32 velocitaRel = 0.0f; // 0..1 velocita' sulla punta
    f32 scivolata = 0.0f;   // 0..1 derapata visiva
};

struct CurvaPulitaStato {
    f32 tenutaS = 0.0f;  // secondi di curva forte tenuta al limite
    f32 attesaS = 0.0f;  // pausa fra due suoni
    bool armata = true; // pronta a suonare (si riarma uscendo dal limite)
};

// Aggiorna lo stato e ritorna true nel frame in cui parte il suono (uno per curva).
bool aggiornaCurvaPulita(CurvaPulitaStato& stato, const CurvaPulitaIngresso& in, f32 dt);

} // namespace sgl
