// SPDX-License-Identifier: MIT
// V49 V4 curva_pulita (Andrea 17/12). Logica nuova, separata dal core:
// nessuna dipendenza da SDL, nessuna allocazione, nessun orologio.
#include "game/curva_pulita.h"

#include <algorithm>
#include <cmath>

namespace sgl {
namespace {
// Curva "forte": almeno un terzo della curva massima del tracciato.
constexpr f32 CURVA_MIN = 0.30f;
// Al limite: oltre meta' dell'avviso del pareggio (gomme che stridono piano).
constexpr f32 LIMITE_MIN = 0.55f;
// Velocita' minima (sulla punta) e scivolata massima: e' una curva tenuta,
// non una derapata o uno scivolone verso l'esterno.
constexpr f32 VELOCITA_MIN = 0.55f;
constexpr f32 SCIVOLATA_MAX = 0.35f;
// Tenuta per un terzo di secondo: un attimo, non un tocco.
constexpr f32 TENUTA_S = 0.35f;
// Pausa minima fra due suoni.
constexpr f32 PAUSA_S = 1.5f;
} // namespace

bool aggiornaCurvaPulita(CurvaPulitaStato& s, const CurvaPulitaIngresso& in, f32 dt) {
    if (s.attesaS > 0.0f) s.attesaS = std::max(0.0f, s.attesaS - dt);
    const bool curvaForte = std::abs(in.curva) >= CURVA_MIN;
    const bool alLimite = in.limite >= LIMITE_MIN;
    const bool tenuta = in.guida && in.pulita && curvaForte && alLimite &&
                        in.velocitaRel >= VELOCITA_MIN && in.scivolata <= SCIVOLATA_MAX;
    if (!tenuta) {
        s.tenutaS = 0.0f;
        // Si riarma solo uscendo dal limite (o dalla curva), non restando appoggiati.
        if (!alLimite || !curvaForte) s.armata = true;
        return false;
    }
    s.tenutaS += dt;
    if (s.armata && s.attesaS <= 0.0f && s.tenutaS >= TENUTA_S) {
        s.armata = false;
        s.attesaS = PAUSA_S;
        s.tenutaS = 0.0f;
        return true;
    }
    return false;
}

} // namespace sgl
