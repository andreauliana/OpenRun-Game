// SPDX-License-Identifier: MIT
// Niente oggetti che si trapassano (Andrea 29/12: "se rallento e voglio vedere
// i dettagli deve essere realistico, senza sovrapposizioni di layer in
// prospettiva"). sistemaDistanzaOggetti guarda le sagome piatte; qui si conta
// anche la profondita' dei palazzi: un cespuglio o un cartellone a meta' della
// parete finiva dentro il muro. Chi e' dentro si sposta di poco lungo la
// strada, davanti alla facciata o dopo il retro; se non c'e' posto si toglie
// (i cartelloni restano). Vale anche per i ritocchi della mappa.
#include "game/game.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sgl {

void Game::separaIngombri() {
    constexpr f32 PASSO = 60.0f;          // passo della ricerca (unita' mondo)
    constexpr f32 DAVANTI = 70.0f;        // spazio fra un oggetto e la facciata
    constexpr f32 FRA_OGGETTI = 120.0f;   // fra due sagome che si coprono
    constexpr f32 CERCA_MAX = 1500.0f;    // oltre 7 segmenti non e' piu' "lo stesso posto"
    constexpr f32 PALAZZO_LARGO = 4000.0f; // finestra di ricerca dei vicini
    struct Ingombro { f32 z0, z1, xa, xb; bool palazzo; };
    std::vector<Ingombro> posti; // ordinati per z0
    auto ingombroDi = [](const SpriteInstance& o, f32 z, f32 x) {
        const f32 mezzo = 0.5f * (f32)o.sprite->width * Renderer::SPRITE_WORLD_PX * o.scale;
        return Ingombro{z, z + (o.palazzo ? Renderer::profonditaPalazzo(o) : 0.0f), x - mezzo, x + mezzo, o.palazzo};
    };
    auto prima = [](const Ingombro& a, f32 z) { return a.z0 < z; };
    auto metti = [&](const Ingombro& n) { posti.insert(std::lower_bound(posti.begin(), posti.end(), n.z0, prima), n); };
    auto occupato = [&](const Ingombro& n) {
        for (auto it = std::lower_bound(posti.begin(), posti.end(), n.z0 - PALAZZO_LARGO, prima);
             it != posti.end() && it->z0 < n.z1 + FRA_OGGETTI; ++it) {
            const f32 sopra = std::min(n.xb, it->xb) - std::max(n.xa, it->xa);
            if (sopra <= 0.08f * std::min(n.xb - n.xa, it->xb - it->xa)) continue;
            const f32 aria = n.palazzo || it->palazzo ? DAVANTI : FRA_OGGETTI;
            if (n.z0 < it->z1 + aria && it->z0 < n.z1 + aria) return true;
        }
        return false;
    };
    auto lecito = [&](f32 da, f32 a) { // il posto nuovo non e' peggiore di quello vecchio
        if (a < 0.0f || a >= (f32)road_.totalLength()) return false;
        if (road_.galleriaAt(a) != road_.galleriaAt(da)) return false;
        const f32 ora = std::fabs(road_.incrocioD(a));
        return ora >= Road::INCROCIO_ZONA + 100.0f || ora >= std::fabs(road_.incrocioD(da));
    };
    const Sprite* lampione = viale_.attivo ? spriteViale("lampione_y") : nullptr;
    std::vector<const Sprite*> ciuffi;
    for (const std::string& nome : pezziPerRuolo(0)) ciuffi.push_back(spriteOggetto(nome));
    // Fermi: insegne del bivio al centro, oggetti animati del ponte, lampioni
    // (la luce a terra sta con loro). I ciuffi d'erba non ingombrano.
    auto fermo = [&](const SpriteInstance& o) {
        return o.anima != 0 || std::fabs(o.worldX) < Road::ROAD_HALF_WORLD || (lampione && o.sprite == lampione);
    };
    auto fuori = [&](const SpriteInstance& o) {
        return !o.sprite || std::find(ciuffi.begin(), ciuffi.end(), o.sprite) != ciuffi.end();
    };
    i32 spostati = 0, tolti = 0;
    std::vector<SpriteInstance>* liste[] = {&oggettiStrada_, &lampioni_, &cartelloni_};
    for (auto* v : liste)
        for (const SpriteInstance& o : *v)
            if (!fuori(o) && fermo(o) && !o.palazzo) metti(ingombroDi(o, o.worldZ, o.worldX));
    // Prima i palazzi, poi i cartelloni, poi il resto: si sposta chi conta meno.
    auto sistema = [&](std::vector<SpriteInstance>& v, bool palazzi, bool togli) {
        std::vector<SpriteInstance> tenuti;
        tenuti.reserve(v.size());
        for (SpriteInstance o : v) {
            if (fuori(o) || o.palazzo != palazzi || (!palazzi && fermo(o))) { tenuti.push_back(o); continue; }
            Ingombro n = ingombroDi(o, o.worldZ, o.worldX);
            bool ok = !occupato(n);
            for (f32 d = PASSO; !ok && d <= CERCA_MAX; d += PASSO)
                for (const f32 dz : {-d, d}) {
                    const f32 z = o.worldZ + dz;
                    if (!lecito(o.worldZ, z)) continue;
                    // La strada puo' cambiare larghezza: stessa distanza dal bordo.
                    const f32 dl = (road_.larghezzaAt(z) - road_.larghezzaAt(o.worldZ)) * Road::ROAD_HALF_WORLD;
                    const f32 x = o.worldX + (o.worldX < 0.0f ? -dl : dl);
                    n = ingombroDi(o, z, x);
                    if (occupato(n)) continue;
                    o.worldZ = z;
                    o.worldX = x;
                    ++spostati;
                    ok = true;
                    break;
                }
            if (!ok) {
                if (togli) { ++tolti; continue; }
                n = ingombroDi(o, o.worldZ, o.worldX);
            }
            metti(n);
            tenuti.push_back(o);
        }
        v = std::move(tenuti);
    };
    sistema(oggettiStrada_, true, true);
    sistema(lampioni_, true, false);
    sistema(cartelloni_, false, false);
    sistema(oggettiStrada_, false, true);
    sistema(lampioni_, false, true);
    std::stable_sort(lampioni_.begin(), lampioni_.end(),
                     [](const SpriteInstance& p, const SpriteInstance& q) { return p.worldZ < q.worldZ; });
    std::printf("ingombri: %d spostati, %d tolti\n", spostati, tolti);
}

} // namespace sgl
