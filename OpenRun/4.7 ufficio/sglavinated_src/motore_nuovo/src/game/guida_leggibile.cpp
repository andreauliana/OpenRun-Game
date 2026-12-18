// SPDX-License-Identifier: MIT
// V49 V5 guida_leggibile (Andrea 17/12). Logica nuova, separata dal core:
// nessuna dipendenza da SDL, nessuna allocazione, nessun orologio.
#include "game/guida_leggibile.h"

#include <algorithm>
#include <cmath>

namespace sgl {
namespace {
// Insistenza: sterzo dentro la curva almeno come la soglia del sovrasterzo
// (0.4) col gas premuto e il carico oltre il limite.
constexpr f32 SOGLIA_INSISTENZA = 0.4f;
// Il tetto all'angolo sale piano mentre si insiste:
// - parte basso: la coda si muove appena, l'auto si allarga;
// - resta sotto 1 finche' non si e' insistito abbastanza: il testacoda
//   (angolo 1) non arriva per un attimo solo;
// - dopo TESTACODA_INSISTENZA_S il tetto sparisce: il testacoda torna quello
//   di sempre (insistendo).
constexpr f32 TESTACODA_INSISTENZA_S = 1.2f;
constexpr f32 LIMITE_BASE = 0.30f;
constexpr f32 LIMITE_MAX_PRIMA = 0.85f; // mai 1: il testacoda solo a insistenza finita
// Non insistendo l'insistenza cala (e si dimentica in circa un secondo).
constexpr f32 INSISTENZA_CALO_PER_S = 2.0f;
} // namespace

GuidaLeggibileUscita aggiornaGuidaLeggibile(GuidaLeggibileStato& s,
                                           const GuidaLeggibileIngresso& in, f32 dt) {
    const f32 dentro = in.sterzo * in.curva > 0.0f ? std::abs(in.sterzo) : 0.0f;
    // Si insiste come fa partire la coda nel gioco: sterzo dentro, gas, carico
    // oltre il limite. Fuori strada o fuori gara non si insiste.
    const bool insiste = in.guida && !in.offroad && in.oltreLimite && in.gas &&
                         dentro >= SOGLIA_INSISTENZA;
    if (insiste) s.insistenzaS += dt;
    else s.insistenzaS = std::max(0.0f, s.insistenzaS - INSISTENZA_CALO_PER_S * dt);

    GuidaLeggibileUscita out;
    if (s.insistenzaS <= 0.0f) return out; // nessun tetto: guida di sempre
    const f32 t = std::clamp(s.insistenzaS / TESTACODA_INSISTENZA_S, 0.0f, 1.0f);
    out.limiteAngolo = t >= 1.0f ? 1.0f : LIMITE_BASE + (LIMITE_MAX_PRIMA - LIMITE_BASE) * t;
    return out;
}

f32 stridioGuidaLeggibile(f32 curva, f32 avviso, f32 derapata, f32 pattinamento,
                          bool flipping) {
    if (flipping) return 0.0f;
    // Lo stridio della curva solo quando l'avviso del limite c'e' (sterzo a
    // fondo vicino al pareggio); derapata e pattinamento sono scivolate vere.
    const f32 curvaLimite = avviso > 0.0f ? curva : 0.0f;
    return std::max({derapata, pattinamento, curvaLimite, avviso});
}

} // namespace sgl
