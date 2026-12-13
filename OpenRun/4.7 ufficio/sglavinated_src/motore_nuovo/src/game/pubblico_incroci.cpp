// SPDX-License-Identifier: MIT
// V49 pubblico_incroci (Andrea 13/12): "incroci cittadini con elementi del
// pubblico riciclati in quelle aree". Agli incroci a 90 gradi i gruppi di
// supporto della partenza (supporto_<a|b>_<relax|parla|esulta>, disegnati da
// Andrea) stanno sui marciapiedi: all'angolo vicino al semaforo, in attesa
// davanti alle strisce pedonali e qualche capannello piu' indietro. Prima
// chiacchierano; quando l'auto arriva lanciata esultano al passaggio.
//
// Solo sprite riciclati, nessun disegno nuovo. Stanno oltre il bordo della
// strada come i semafori: l'auto (|x| <= X_LIMIT, dentro la carreggiata) non
// li raggiunge mai, quindi niente urti da gestire.
// Chiave "pubblico_incroci" assente o false: questa parte non fa nulla e la
// resa resta identica a prima.
#include "game/game.h"
#include "render/sprite_raw.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

constexpr f32 INC_SCALA = 3.3f;             // come i gruppi della partenza (FOLLA_SCALA)
constexpr f32 INC_ANGOLO_DZ = Road::INCROCIO_MEZZA + 0.5f * Road::INCROCIO_MARCIAPIEDE + 60.0f;
constexpr f32 INC_STRISCE_DA = Road::INCROCIO_MEZZA + Road::INCROCIO_MARCIAPIEDE + 200.0f;
constexpr f32 INC_INDIETRO_DA = Road::INCROCIO_ZONA + 400.0f;
constexpr f32 INC_INDIETRO_PASSO = 900.0f;
constexpr i32 INC_INDIETRO_N = 3;
constexpr f32 INC_ESULTA_DZ = 2600.0f;      // davanti all'auto: chi la vede arrivare esulta
constexpr f32 INC_ESULTA_V = 0.6f;          // ... se va almeno al 60% della massima
constexpr f32 INC_CARTELLO_PRIMA = 14000.0f; // = CARTELLO_INCROCIO_PRIMA (game.cpp): bordo destro libero

} // namespace

void Game::preparaPubblicoIncroci() {
    pubblicoIncrocio_.clear();
    if (!pubblicoIncroci_ || road_.incroci().empty()) return;
    if (spriteSupporto_[0].width == 0) {
        static const char* NOMI[6] = {"supporto_a_relax", "supporto_a_parla", "supporto_a_esulta",
                                      "supporto_b_relax", "supporto_b_parla", "supporto_b_esulta"};
        for (i32 i = 0; i < 6; ++i)
            spriteSupporto_[(size_t)i] = caricaSpriteRaw(percorsoDati(std::string("motore_nuovo/dati/sprite_raw/pubblico/") + NOMI[i] + ".sglraw"));
    }
    if (spriteSupporto_[0].width == 0) return;
    const f32 metaGruppo = 0.5f * (f32)spriteSupporto_[0].width * Renderer::SPRITE_WORLD_PX * INC_SCALA;
    Rng rnd(seed_ ^ 0x494E4352u ^ (u32)numeroTappa_ * 0x9E3779B1u);
    i32 n = 0;
    auto metti = [&](f32 z, f32 x) {
        SpriteInstance s;
        s.worldZ = z;
        s.worldX = x;
        s.scale = INC_SCALA;
        s.sprite = &spriteSupporto_[(size_t)((n % 2) * 3)];
        pubblicoIncrocio_.push_back(s);
        ++n;
    };
    for (const f32 zc : road_.incroci()) {
        for (const f32 dz : {-1.0f, 1.0f})
            for (const f32 lato : {-1.0f, 1.0f}) {
                const f32 bordo = Road::ROAD_HALF_WORLD * road_.larghezzaAt(zc + dz * INC_ANGOLO_DZ);
                // All'angolo, accanto al semaforo (bordo + 260), un po' piu' in fuori.
                metti(zc + dz * (INC_ANGOLO_DZ + (f32)rnd.next(80)),
                      lato * (bordo + 520.0f + metaGruppo + (f32)rnd.next(260)));
                // In attesa davanti alle strisce pedonali.
                const f32 zs = zc + dz * (INC_STRISCE_DA + (f32)rnd.next(300));
                metti(zs, lato * (Road::ROAD_HALF_WORLD * road_.larghezzaAt(zs) + 160.0f + metaGruppo + (f32)rnd.next(160)));
                // Capannelli lungo il marciapiede, ogni tanto un buco.
                for (i32 k = 0; k < INC_INDIETRO_N; ++k) {
                    if (rnd.next(4) == 0) continue;
                    const f32 z = zc + dz * (INC_INDIETRO_DA + (f32)k * INC_INDIETRO_PASSO + (f32)rnd.next(400));
                    if (lato > 0.0f && std::fabs(z - (zc - INC_CARTELLO_PRIMA)) < 900.0f) continue;
                    metti(z, lato * (Road::ROAD_HALF_WORLD * road_.larghezzaAt(z) + 170.0f + metaGruppo + (f32)rnd.next(380)));
                }
            }
    }
    // Solo dentro la tappa (come gli incroci tenuti da Road).
    const f32 giro = (f32)road_.totalLength();
    pubblicoIncrocio_.erase(std::remove_if(pubblicoIncrocio_.begin(), pubblicoIncrocio_.end(),
                                           [giro](const SpriteInstance& s) { return s.worldZ <= 0.0f || s.worldZ >= giro; }),
                            pubblicoIncrocio_.end());
    std::sort(pubblicoIncrocio_.begin(), pubblicoIncrocio_.end(),
              [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
    scenaSprites_.reserve(scenaSprites_.capacity() + pubblicoIncrocio_.size()); // zero alloc per frame
}

void Game::aggiungiPubblicoIncroci() {
    if (pubblicoIncrocio_.empty()) return;
    const f32 t = (f32)clock_.frame / (f32)frequenzaHz_;
    const bool lanciata = !arrivo_ && !playerFlipping_ && player_.speed >= INC_ESULTA_V * player_.maxSpeed();
    for (size_t k = 0; k < pubblicoIncrocio_.size(); ++k) {
        SpriteInstance& s = pubblicoIncrocio_[k];
        const i32 gruppo = (i32)((k / 2 + k) % 2) * 3;
        const f32 davanti = s.worldZ - road_.playerZ;
        i32 posa;
        if (lanciata && davanti > 0.0f && davanti < INC_ESULTA_DZ) {
            const f32 fase = t * (2.4f + 0.3f * (f32)(k % 3)) + 0.29f * (f32)k;
            posa = (fase - std::floor(fase)) < 0.55f ? 2 : 0;
        } else {
            const f32 fase = t / (1.6f + 0.35f * (f32)(k % 4)) + 0.41f * (f32)k;
            posa = (fase - std::floor(fase)) < 0.5f ? 1 : 0;
        }
        s.sprite = &spriteSupporto_[(size_t)(gruppo + posa)];
    }
    aggiungiVisibili(pubblicoIncrocio_);
}

} // namespace sgl
