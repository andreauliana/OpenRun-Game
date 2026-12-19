// SPDX-License-Identifier: MIT
// Auto sempre visibili sotto i personaggi (Andrea 19/12: "possono esserci
// delle collisioni con macchine che non vengono visualizzate nel percorso
// [...] mi trovo a sbattere contro qualcosa che non vedo").
//
// Gesu' col fumetto sta al centro sopra l'auto del giocatore, cioe' proprio
// sulla strada davanti (circa 20-50 metri). Nelle prove un rivale e' rimasto
// li' sotto per mezzo secondo con zero pixel visibili, poi l'urto. Lo stesso
// vale per Gianni nell'angolo e per l'UFO.
//
// Qui niente cambia nello show (posizione, tempi, frasi): dove il personaggio
// copre un'auto (rivali, traffico, auto degli incroci) quei pixel tornano
// quelli dell'auto, freccia compresa. L'auto del giocatore e l'HUD restano
// sopra come prima, perche' si rimette solo cio' che dell'auto si vedeva gia'.
// Lavora solo nei fotogrammi in cui lo show e' a schermo.
#include "game/game.h"

namespace sgl {

void Game::fotoPrimaDelloShow() {
    const size_t n = (size_t)Framebuffer::WIDTH * Framebuffer::HEIGHT;
    if (fotoShow_.size() != n) fotoShow_.resize(n);
    std::copy(fb_.data(), fb_.data() + n, fotoShow_.begin());
}

void Game::autoSopraLoShow() {
    if (!personaggioDisegnato_ && !ufoDisegnato_) return;
    const size_t n = (size_t)Framebuffer::WIDTH * Framebuffer::HEIGHT;
    if (fotoShow_.size() != n) return;
    // Le auto in strada, come nella scena: rivali e traffico (sprites_) e
    // le auto di traverso dell'incrocio attivo.
    autoStrato_.clear();
    autoStrato_.insert(autoStrato_.end(), sprites_.begin(), sprites_.end());
    if (incrocioAttivo_ >= 0 && incrocioAttivo_ < (i32)road_.incroci().size()) {
        const f32 zc = road_.incroci()[(size_t)incrocioAttivo_];
        for (i32 k = 0; k < AUTO_INCROCIO; ++k) {
            const AutoIncrocio& a = autoIncrocio_[k];
            const f32 z = zc + zCorsiaIncrocio(a.verso);
            const f32 zRel = z - road_.playerZ;
            if (zRel <= Road::Z_NEAR || zRel > (f32)(Road::DRAW_DIST * Road::SEG_LEN)) continue;
            SpriteInstance s;
            s.worldZ = z;
            s.worldX = a.x;
            s.scale = INCROCIO_SCALA_AUTO;
            s.sprite = ren_.incrocioSprite(a.sprite, a.verso);
            if (s.sprite) autoStrato_.push_back(s);
        }
    }
    if (autoStrato_.empty()) return;
    // Strato delle sole auto, sulla stessa proiezione del fotogramma.
    if (fotoDopo_.size() != n) fotoDopo_.resize(n);
    if (stratoAuto_.size() != n) stratoAuto_.resize(n);
    std::copy(fb_.data(), fb_.data() + n, fotoDopo_.begin());
    fb_.clear(0u); // alfa 0: pixel senza auto
    ren_.drawSprites(autoStrato_, road_.playerZ, (f32)road_.totalLength());
    std::copy(fb_.data(), fb_.data() + n, stratoAuto_.begin());
    std::copy(fotoDopo_.begin(), fotoDopo_.end(), fb_.data());
    // Si rimette l'auto solo dove prima dello show si vedeva proprio lei e lo
    // show l'ha coperta.
    u32* d = fb_.data();
    for (size_t i = 0; i < n; ++i) {
        const u32 c = stratoAuto_[i];
        if ((c >> 24) != 0 && fotoShow_[i] == c && d[i] != c) d[i] = c;
    }
}

} // namespace sgl
