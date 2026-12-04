// SPDX-License-Identifier: MIT
// Demo dal menu (Andrea 04/12): "screen saver" a mo' di console.
//
// Se nel menu nessuno tocca niente per Game::DEMO_ATTESA_S secondi, MenuFase
// chiama avviaDemo(): parte una corsa singola su una tappa (a ogni demo la
// seguente dell'albero) guidata da un pilota automatico. Qualsiasi tasto o
// stick chiude la demo e torna al menu con la dissolvenza solita; dopo
// Game::DEMO_DURATA_S, o al tempo scaduto / arrivo, torna al menu da sola.
// La demo non arriva mai ai risultati, quindi non scrive salvataggi.
//
// Prestazioni (Pi 400): la scena e' quella della gara; il pilota guarda solo
// gli sprite del frame (pochi) e la scritta e' un testo: nessuna
// allocazione per frame, stesso costo della guida normale.
#include "game/game.h"
#include <algorithm>
#include <cmath>

namespace sgl {

void Game::avviaDemo() {
    const std::vector<std::string> tappe = elencoTappe();
    const std::string tappa = tappe.empty() ? std::string() : tappe[demoNumero_ % (u32)tappe.size()];
    ++demoNumero_;
    demo_ = true;
    demoUscita_ = false;
    demoT_ = 0.0f;
    // Come "SINGLE RACE" del menu: stessa partenza, rivali e traffico, niente bivio.
    if (!avviaGara("motore_nuovo/dati/percorso_gara.json", true, tappa)) init("lv_01_neon");
}

void Game::aggiornaDemo(f32 dt) {
    const FaseId f = fasi_.attuale();
    // Tornati al menu (o allo splash dopo un reset): demo finita, l'input vero passa.
    if (f == FaseId::Splash || (f == FaseId::Menu && demoUscita_)) {
        demo_ = false;
        demoUscita_ = false;
        return;
    }
    const Pad& vero = input_;
    const bool tocco = vero.pressed != 0ull || vero.held != 0ull ||
                       std::abs(vero.axisLX) > 0.5f || std::abs(vero.axisLY) > 0.5f;
    if (f != FaseId::Menu) demoT_ += dt; // il tempo conta da quando si vede la strada
    if (tocco || demoT_ >= DEMO_DURATA_S || arrivo_ || tempoScaduto_) demoUscita_ = true;
    // Chiesto a ogni frame finche' il menu non arriva: se a dissolvenza in
    // corso la gara chiede FineTempo (tempo scaduto/arrivo), vince il menu.
    if (demoUscita_) fasi_.cambia(FaseId::Menu, *this);
    input_ = pilotaDemo(); // il tasto che chiude la demo non arriva al gioco
}

Pad Game::pilotaDemo() const {
    // Stessa idea del pilota dei gate (guidaBivio in prova_gate.cpp): gas
    // pieno, resta sulla carreggiata e schiva chi ha davanti.
    Pad pad{};
    pad.held = Pad::A;
    const f32 x = player_.x;
    const f32 z = player_.z;
    f32 obiettivo = 0.0f;
    const Road::Carreggiate c = road_.carreggiate(z, latoBivio_);
    if (c.doppia) obiettivo = std::abs(x - c.centro[0]) < std::abs(x - c.centro[1]) ? c.centro[0] : c.centro[1];
    for (const SpriteInstance& t : sprites_) {
        const f32 dz = t.worldZ - z;
        if (dz > 0.0f && dz < 5000.0f && std::abs(t.worldX - x) < 380.0f)
            obiettivo = t.worldX + (t.worldX > obiettivo ? -650.0f : 650.0f);
    }
    if (x > obiettivo + 120.0f) pad.held |= (u64)Pad::Left;
    else if (x < obiettivo - 120.0f) pad.held |= (u64)Pad::Right;
    return pad;
}

void Game::disegnaDemo() {
    // Sovrimpressione a parte (come il conto alla rovescia), l'HUD resta com'e'.
    if (pausa_) return;
    // Solo un PRESS START leggero al centro (Andrea 04/12: niente scritta
    // DEMO), che respira piano: l'opacita' sale e scende fra 35% e 90% in 2 s.
    // Si salva il riquadro sotto la scritta (circa 50x14 px), si disegna il
    // testo e si mescola col fondo salvato: poche centinaia di pixel a frame.
    const char* premi = "PRESS START";
    const i32 w = ren_.larghezzaTesto(premi, 1);
    const i32 x0 = std::max(0, 160 - w / 2 - 1), y0 = std::max(0, DEMO_Y - 2);
    const i32 x1 = std::min(Framebuffer::WIDTH, x0 + w + 4), y1 = std::min(Framebuffer::HEIGHT, y0 + 14);
    const i32 bw = x1 - x0, bh = y1 - y0;
    if (bw <= 0 || bh <= 0 || bw * bh > 4096) return;
    u32 fondo[4096];
    u32* px = fb_.data();
    for (i32 y = 0; y < bh; ++y)
        for (i32 x = 0; x < bw; ++x) fondo[y * bw + x] = px[(y0 + y) * Framebuffer::WIDTH + x0 + x];
    ren_.drawTesto(160 - w / 2, DEMO_Y, premi, 0xFFFFFFFFu, 1, true);
    const f32 onda = 0.5f - 0.5f * std::cos(demoT_ * 3.14159265f); // 0..1..0 ogni 2 s
    const u32 a = (u32)((0.35f + 0.55f * onda) * 256.0f);           // opacita' 0..256
    for (i32 y = 0; y < bh; ++y)
        for (i32 x = 0; x < bw; ++x) {
            u32& d = px[(y0 + y) * Framebuffer::WIDTH + x0 + x];
            const u32 f = fondo[y * bw + x];
            if (d == f) continue;
            const u32 r = (((d >> 16) & 0xFFu) * a + ((f >> 16) & 0xFFu) * (256u - a)) >> 8;
            const u32 g = (((d >> 8) & 0xFFu) * a + ((f >> 8) & 0xFFu) * (256u - a)) >> 8;
            const u32 bl = ((d & 0xFFu) * a + (f & 0xFFu) * (256u - a)) >> 8;
            d = 0xFF000000u | (r << 16) | (g << 8) | bl;
        }
}

} // namespace sgl
