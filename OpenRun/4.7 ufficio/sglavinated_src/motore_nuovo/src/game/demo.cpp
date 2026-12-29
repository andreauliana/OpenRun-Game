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
#include "render/dissolvenza.h"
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
    // Solo un PRESS START al centro (Andrea 04/12: niente scritta DEMO). Dal
    // 29/12 niente opacita' che respira, poco retro: si accende e si spegne
    // un canale alla volta come le schermate, a colori pieni. Ciclo di 2 s:
    // 0.35 si accende, 1 resta bianca, 0.35 si spegne, 0.3 vuoto.
    constexpr f32 CAMBIO_S = 0.35f, FERMA_S = 1.0f, CICLO_S = 2.0f;
    const f32 t = std::fmod(demoT_, CICLO_S);
    const f32 luce = t < CAMBIO_S ? t / CAMBIO_S : 1.0f - (t - CAMBIO_S - FERMA_S) / CAMBIO_S;
    if (luce <= 0.0f) return;
    const char* premi = "PRESS START";
    const LivelliCanali k = livelliPercettivi(luce);
    const u32 colore = 0xFF000000u | ((u32)(255 * k.r / 256) << 16) | ((u32)(255 * k.g / 256) << 8) | (u32)(255 * k.b / 256);
    ren_.drawTesto(160 - ren_.larghezzaTesto(premi, 1) / 2, DEMO_Y, premi, luce >= 1.0f ? 0xFFFFFFFFu : colore, 1, true);
}

} // namespace sgl
