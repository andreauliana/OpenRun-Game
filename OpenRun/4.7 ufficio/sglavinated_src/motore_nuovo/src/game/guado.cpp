// SPDX-License-Identifier: MIT
// V49 fondi_variabili, parte del gioco (Andrea 13/12: "aree di acqua in mezzo
// al percorso", "la macchina deve reagire correttamente con gli elementi della
// pista"): nel tratto allagato prima degli incroci (road/fondi_variabili.h)
// l'auto alza due ventagli di spruzzi dalle ruote dietro e, entrando, si
// sente uno splash (Mixer::suonaGuado). La guida non cambia: stessa
// velocita', stessa presa. Il disegno dell'acqua e' in render/fondi_variabili.cpp.
// Chiave assente o false: niente di questo gira.
#include "game/game.h"
#include "road/fondi_variabili.h"
#include <algorithm>
#include <cmath>

namespace sgl {
namespace {

// Le ruote stanno circa a questa distanza davanti alla telecamera (riga
// AUTO_GIOCATORE_TERRA_Y): lo splash parte quando l'acqua arriva li'.
constexpr f32 GUADO_AUTO_DZ = 880.0f;
constexpr f32 GUADO_V_MIN = 0.08f;        // sotto l'8% della punta niente spruzzi
constexpr f32 SPRUZZI_CODA_S = 0.35f;     // gli spruzzi finiscono di ricadere dopo l'uscita
constexpr i32 SPRUZZI_GOCCE = 40;         // gocce per ruota
constexpr i32 RUOTA_DX_PX = 19;           // ruote dietro a +-19 px dal centro dell'auto

u32 mescola(u32 h) {
    h ^= h >> 16; h *= 0x7FEB352Du;
    h ^= h >> 15; h *= 0x846CA68Bu;
    h ^= h >> 16;
    return h;
}

} // namespace

void Game::aggiornaGuado() {
    const f32 dt = 1.0f / (f32)frequenzaHz_;
    const f32 v = player_.speed / player_.maxSpeed();
    const bool dentro = gara_ && !arrivo_ && !player_.offroad && !playerFlipping_ && v >= GUADO_V_MIN &&
                        fondi::inGuado(road_, road_.playerZ + GUADO_AUTO_DZ);
    if (dentro && !nelGuado_) mixer_.suonaGuado();
    nelGuado_ = dentro;
    spruzziS_ = dentro ? SPRUZZI_CODA_S : std::max(0.0f, spruzziS_ - dt);
    if (dentro) spruzziV_ = v;
}

void Game::disegnaSpruzziGuado(f32 offsetX) {
    if (spruzziS_ <= 0.0f || playerFlipping_) return;
    const f32 coda = spruzziS_ / SPRUZZI_CODA_S;        // 1 in acqua, poi cala a 0
    const f32 forza = std::clamp(spruzziV_, 0.25f, 1.0f) * (0.4f + 0.6f * coda);
    const i32 cx = 160 + (i32)(offsetX * 0.035f);        // come drawPlayerCar
    const i32 terra = AUTO_GIOCATORE_TERRA_Y;
    const u32 bianco = 0xFFF2F6FFu;
    const u32 azzurro = Renderer::lerpColore(ren_.tema().acqua, 0xFFFFFFFFu, 0.55f);
    u32* px = fb_.data();
    auto punto = [&](i32 x, i32 y, u32 c, i32 lato) {
        for (i32 j = 0; j < lato; ++j)
            for (i32 i = 0; i < lato; ++i) {
                const i32 xx = x + i, yy = y + j;
                if (xx >= 0 && xx < Framebuffer::WIDTH && yy >= 0 && yy < Framebuffer::HEIGHT)
                    px[(size_t)yy * Framebuffer::WIDTH + (size_t)xx] = c;
            }
    };
    for (i32 ruota = -1; ruota <= 1; ruota += 2) {
        const i32 wx = cx + ruota * RUOTA_DX_PX;
        for (i32 g = 0; g < SPRUZZI_GOCCE; ++g) {
            const u32 h = mescola((u32)(g * 2 + (ruota > 0 ? 1 : 0)) * 0x9E3779B9u + 0x51u);
            // Ogni goccia rinasce sulla ruota a ritmo suo (fase), vola verso
            // l'esterno e in alto, poi ricade.
            const f32 p = std::fmod(tempoGiocoS_ * (2.2f + 1.2f * (f32)(h & 15u) / 15.0f) + (f32)((h >> 4) & 255u) / 255.0f, 1.0f);
            if (p > 0.92f || (f32)((h >> 12) & 255u) / 255.0f > forza + 0.15f) continue;
            const f32 vx = (f32)ruota * (14.0f + 62.0f * (f32)((h >> 20) & 255u) / 255.0f) * forza;
            const f32 vy = -(30.0f + 60.0f * (f32)((h >> 24) & 255u) / 255.0f) * forza;
            const i32 x = wx + (i32)(vx * p);
            const i32 y = terra - 2 + (i32)(vy * p + 80.0f * p * p);
            const bool grande = p < 0.6f && (h & 0x100u);
            punto(x, y, (h & 0x200u) ? bianco : azzurro, grande ? 2 : 1);
        }
    }
    // Velo d'acqua dietro l'auto, a trama: piu' fitto alla punta.
    const i32 meta = 34;
    const i32 righe = 4 + (i32)(8.0f * forza);
    const u32 fase = (u32)(tempoGiocoS_ * 30.0f);
    for (i32 r = 0; r < righe; ++r) {
        const i32 y = terra + 1 - r;
        if (y < 0 || y >= Framebuffer::HEIGHT) continue;
        for (i32 x = cx - meta; x <= cx + meta; ++x) {
            if (x < 0 || x >= Framebuffer::WIDTH) continue;
            const u32 h = mescola((u32)(x * 31 + y * 7) ^ fase);
            if ((h & 3u) == 0u && (f32)((h >> 3) & 255u) / 255.0f < forza * (1.0f - (f32)r / (f32)righe))
                px[(size_t)y * Framebuffer::WIDTH + (size_t)x] = (h & 0x800u) ? bianco : azzurro;
        }
    }
}

} // namespace sgl
