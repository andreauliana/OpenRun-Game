// SPDX-License-Identifier: MIT
// urti_a_schermo: ci si urta dove le auto si vedono.
//
// Sullo schermo l'auto del giocatore sta a 160 + 0,035 * x (piu' la deriva in
// curva), le altre auto dove le porta la strada, che in curva si piega. Il
// confronto worldX - player_.x sbagliava fino a ~35 pixel in curva: botte con
// auto che non si toccavano e auto attraversate senza botta. Qui si calcola a
// che x di strada si vede l'auto del giocatore, alla profondita' del contatto.
// Dipende solo dallo stato della corsa, non dall'ultimo fotogramma disegnato.
#include "game/game.h"

#include <algorithm>
#include <cmath>

namespace sgl {
namespace {
constexpr f32 AUTO_PX_PER_X = 0.035f;     // = Renderer::drawPlayerCar
constexpr f32 CONTATTO_Z_MAX = Game::URTO_Z_MAX - 100.0f; // dove ci si ferma dietro a chi e' davanti
constexpr f32 PASSO_Z = 50.0f;            // come i campioni di Road::project

f32 pxPerUnita(f32 z) { return (Road::DEPTH / z) * (f32)Framebuffer::WIDTH * 0.5f; }
} // namespace

f32 Game::forzaCurvaSchermo() const {
    // Forza della curva sotto l'auto (+ = spinta verso destra), media su tre
    // punti per non scattare tra un segmento e l'altro; pesa col quadrato della
    // velocita' come la spinta vera (CURVA_SPINTA_V2).
    if (playerFlipping_ || arrivo_) return 0.0f;
    const f32 v = player_.maxSpeed() > 0.0f ? player_.speed / player_.maxSpeed() : 0.0f;
    return -std::clamp(curvaMediaAuto() / 0.8f, -1.0f, 1.0f) * v * v; // verso l'esterno
}

f32 Game::curvaMediaAuto() const {
    const f32 z = player_.z, l = (f32)Road::SEG_LEN;
    return (road_.curvaAt(z - l) + road_.curvaAt(z) + road_.curvaAt(z + l)) / 3.0f;
}

f32 Game::xAutoVista(f32 zRel) const {
    // Chi arriva da lontano segue la strada fino al contatto: si guarda la
    // strada li' (zRel limitato alla carrozzeria del giocatore), non dov'e' ora.
    const f32 z = std::clamp(zRel, URTO_Z_MIN, CONTATTO_Z_MAX);
    f32 x = 0.0f, dx = 0.0f; // piega della strada, stessa integrazione di Road::project
    for (f32 fatto = 0.0f; fatto < z; fatto += PASSO_Z) {
        const f32 k = road_.curvaAt(player_.z + fatto + 0.5f * PASSO_Z) * Road::CURVE_SCALE;
        x += dx * PASSO_Z + 0.5f * k * PASSO_Z * PASSO_Z;
        dx += k * PASSO_Z;
    }
    x += road_.spostamentoAt(player_.z + z) - road_.spostamentoAt(player_.z + 1000.0f); // rotatorie
    const f32 px = (player_.x - player_.centroCorsia + forzaCurvaSchermo() * CURVA_DERIVA_SCHERMO) * AUTO_PX_PER_X;
    return player_.x + px / pxPerUnita(z) - x;
}

f32 Game::dxUrto(f32 worldX, f32 zRel) const {
    // Oltre qualche lunghezza d'auto non c'e' contatto: basta la x di strada.
    if (!urtiASchermo_ || zRel > 3000.0f) return worldX - player_.x;
    return worldX - xAutoVista(zRel);
}

f32 Game::dxUrto(const SpriteInstance& s) const {
    const f32 giro = (f32)road_.totalLength();
    f32 z = s.worldZ - road_.playerZ;
    if (giro > 0.0f && (z < 0.0f || z >= giro)) {
        z = std::fmod(z, giro);
        if (z < 0.0f) z += giro;
    }
    return dxUrto(s.worldX, z);
}

f32 Game::scartoPerDx(f32 manca, f32 zRel) const {
    // Quanto spostare player_.x perche' il dx cali di `manca`: muovendosi
    // l'auto si sposta sullo schermo e la strada le scorre sotto, insieme.
    if (!urtiASchermo_) return manca;
    return manca / (1.0f + AUTO_PX_PER_X / pxPerUnita(std::clamp(zRel, URTO_Z_MIN, CONTATTO_Z_MAX)));
}

} // namespace sgl
