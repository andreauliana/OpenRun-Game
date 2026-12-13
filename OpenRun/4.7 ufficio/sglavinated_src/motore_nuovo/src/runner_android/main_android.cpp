// SPDX-License-Identifier: MIT
// Runner Android di OpenRun (blocco nuovo, 13/12): file a parte, il runner
// desktop (src/runner/main.cpp) e il nucleo non cambiano.
//
// Cosa fa in piu' del runner desktop:
//  - al primo avvio (e a ogni APK nuovo) copia i dati del gioco dall'APK alla
//    memoria interna dell'app e lavora da li': il nucleo legge e scrive file
//    con percorsi relativi (motore_nuovo/dati/..., salvataggi/), come sul Mac;
//  - il Game sta nella memoria heap (circa 300 KB: troppi per lo stack del
//    thread di SDL su Android);
//  - schermo intero orizzontale, immagine 320x224 ingrandita con le
//    proporzioni giuste; nelle bande ai lati i comandi touch;
//  - tasto Indietro = Start (pausa), cosi' non si esce per sbaglio in gara.
//
// Compilabile anche su desktop (Linux/Mac) per provarlo senza telefono: i dati
// si leggono dalla cartella corrente come se fosse l'APK e si copiano nella
// cartella preferenze di SDL.
#include "game/game.h"
#include "runner/sponsor_loader.h"
#include "render/sprite_raw.h"
#include <SDL2/SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

using namespace sgl;

namespace {

constexpr i32 MAX_TICK_PER_FRAME = 5;
constexpr u32 AUDIO_FRAME_OBIETTIVO = 2;
constexpr u32 AUDIO_MAX_FRAME_IN_CODA = MAX_TICK_PER_FRAME + 2;
constexpr f64 AUDIO_CORREZIONE_PASSO = 0.005;

// Elenco dei file dei dati, scritto dalla build Gradle dentro l'APK
// (assets/sglavinated_src/elenco_file.txt). Prima riga: "versione <impronta>".
constexpr const char* ELENCO_ASSET = "sglavinated_src/elenco_file.txt";
// File che il gioco riscrive: se c'e' gia' non si sovrascrive con un APK nuovo.
constexpr const char* FILE_DEL_GIOCATORE[] = { "motore_nuovo/dati/config.json" };

// ---------------------------------------------------------------------------
// Dati: dall'APK alla memoria interna
// ---------------------------------------------------------------------------

bool leggiTutto(SDL_RWops* rw, std::string& out) {
    out.clear();
    if (!rw) return false;
    char buf[16384];
    size_t n;
    while ((n = SDL_RWread(rw, buf, 1, sizeof(buf))) > 0) out.append(buf, n);
    SDL_RWclose(rw);
    return true;
}

std::string primaRiga(const std::string& testo) {
    const size_t a = testo.find('\n');
    return a == std::string::npos ? testo : testo.substr(0, a);
}

// Cartella scrivibile dell'app. Android: memoria interna (files/), sottocartella
// "gioco" e non "sglavinated_src": SDL cerca i percorsi relativi PRIMA nella
// memoria interna e poi nell'APK, e l'elenco va letto sempre dall'APK.
std::filesystem::path cartellaGioco() {
#ifdef __ANDROID__
    const char* interna = SDL_AndroidGetInternalStoragePath();
    if (interna) return std::filesystem::path(interna) / "gioco";
    return {};
#else
    char* pref = SDL_GetPrefPath("andreauliana", "openrun_android_prova");
    if (!pref) return {};
    std::filesystem::path p = std::filesystem::path(pref) / "gioco";
    SDL_free(pref);
    return p;
#endif
}

bool copiaFile(const std::string& daAsset, const std::filesystem::path& verso) {
    SDL_RWops* in = SDL_RWFromFile(daAsset.c_str(), "rb");
    if (!in) return false;
    std::error_code ec;
    std::filesystem::create_directories(verso.parent_path(), ec);
    const std::filesystem::path tmp = verso.string() + ".tmp";
    std::FILE* out = std::fopen(tmp.string().c_str(), "wb");
    if (!out) { SDL_RWclose(in); return false; }
    char buf[65536];
    size_t n;
    bool ok = true;
    while ((n = SDL_RWread(in, buf, 1, sizeof(buf))) > 0)
        if (std::fwrite(buf, 1, n, out) != n) { ok = false; break; }
    SDL_RWclose(in);
    if (std::fclose(out) != 0) ok = false;
    if (ok) std::filesystem::rename(tmp, verso, ec);
    return ok && !ec;
}

// Copia i dati se mancano o se l'APK e' cambiato, poi entra nella cartella.
bool preparaDati() {
    const std::filesystem::path radice = cartellaGioco();
    if (radice.empty()) { SDL_Log("dati: cartella interna non disponibile"); return false; }

    std::string elencoApk;
    if (!leggiTutto(SDL_RWFromFile(ELENCO_ASSET, "rb"), elencoApk) || elencoApk.empty()) {
        SDL_Log("dati: %s non trovato nell'APK", ELENCO_ASSET);
        return false;
    }
    const std::filesystem::path elencoCopiato = radice / "elenco_file.txt";
    std::string elencoLocale;
    leggiTutto(SDL_RWFromFile(elencoCopiato.string().c_str(), "rb"), elencoLocale);

    if (primaRiga(elencoLocale) != primaRiga(elencoApk)) {
        const u64 inizio = SDL_GetTicks64();
        size_t copiati = 0, saltati = 0, falliti = 0;
        size_t pos = elencoApk.find('\n');
        while (pos != std::string::npos && pos + 1 < elencoApk.size()) {
            const size_t fine = elencoApk.find('\n', pos + 1);
            std::string rel = elencoApk.substr(pos + 1, (fine == std::string::npos ? elencoApk.size() : fine) - pos - 1);
            pos = fine;
            if (!rel.empty() && rel.back() == '\r') rel.pop_back();
            if (rel.empty()) continue;
            const std::filesystem::path dest = radice / rel;
            bool delGiocatore = false;
            for (const char* f : FILE_DEL_GIOCATORE) delGiocatore = delGiocatore || rel == f;
            std::error_code ec;
            if (delGiocatore && std::filesystem::exists(dest, ec)) { ++saltati; continue; }
            if (copiaFile(std::string("sglavinated_src/") + rel, dest)) ++copiati;
            else { ++falliti; SDL_Log("dati: copia fallita %s", rel.c_str()); }
        }
        if (falliti == 0) {
            // L'elenco si scrive per ultimo: se la copia si interrompe, si rifa' al prossimo avvio.
            if (std::FILE* f = std::fopen(elencoCopiato.string().c_str(), "wb")) {
                std::fwrite(elencoApk.data(), 1, elencoApk.size(), f);
                std::fclose(f);
            }
        }
        SDL_Log("dati: copiati %zu file (%zu tenuti, %zu falliti) in %llu ms", copiati, saltati, falliti,
                (unsigned long long)(SDL_GetTicks64() - inizio));
    } else {
        SDL_Log("dati: gia' presenti (%s)", primaRiga(elencoApk).c_str());
    }

    std::error_code ec;
    std::filesystem::current_path(radice, ec);
    if (ec) { SDL_Log("dati: impossibile entrare in %s", radice.string().c_str()); return false; }
    std::filesystem::create_directories("salvataggi", ec);
    return std::filesystem::exists("motore_nuovo/dati/livelli/lv_01_neon/livello.json", ec);
}

// ---------------------------------------------------------------------------
// Pad fisici (Bluetooth/USB): stessa mappa del runner desktop
// ---------------------------------------------------------------------------

struct Controller {
    SDL_GameController* pad = nullptr;
    SDL_Joystick* joy = nullptr;

    void apri() {
        if (pad || joy) return;
        for (int i = 0; i < SDL_NumJoysticks(); ++i) {
            // Su Android anche i sensori e alcuni tasti di sistema appaiono come joystick:
            // si prende solo cio' che SDL riconosce come pad.
            if (SDL_IsGameController(i) && (pad = SDL_GameControllerOpen(i))) {
                const char* nome = SDL_GameControllerName(pad);
                SDL_Log("pad: %s", nome ? nome : "?");
                return;
            }
        }
    }
    void chiudi() {
        if (pad) SDL_GameControllerClose(pad);
        if (joy) SDL_JoystickClose(joy);
        pad = nullptr;
        joy = nullptr;
    }
};

u64 leggiPadFisico(const Controller& c, f32& axisLX, f32& axisLY) {
    u64 held = 0;
    if (!c.pad) return held;
    auto btn = [&](SDL_GameControllerButton b, u64 bit) {
        if (SDL_GameControllerGetButton(c.pad, b)) held |= bit;
    };
    btn(SDL_CONTROLLER_BUTTON_DPAD_UP, Pad::Up);
    btn(SDL_CONTROLLER_BUTTON_DPAD_DOWN, Pad::Down);
    btn(SDL_CONTROLLER_BUTTON_DPAD_LEFT, Pad::Left);
    btn(SDL_CONTROLLER_BUTTON_DPAD_RIGHT, Pad::Right);
    btn(SDL_CONTROLLER_BUTTON_A, Pad::A);
    btn(SDL_CONTROLLER_BUTTON_B, Pad::B);
    btn(SDL_CONTROLLER_BUTTON_X, Pad::X);
    btn(SDL_CONTROLLER_BUTTON_Y, Pad::Y);
    btn(SDL_CONTROLLER_BUTTON_START, Pad::Start);
    btn(SDL_CONTROLLER_BUTTON_BACK, Pad::Select);
    btn(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, Pad::A);
    btn(SDL_CONTROLLER_BUTTON_LEFTSHOULDER, Pad::Down);
    if (SDL_GameControllerGetAxis(c.pad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT) > 16000) held |= Pad::A;
    if (SDL_GameControllerGetAxis(c.pad, SDL_CONTROLLER_AXIS_TRIGGERLEFT) > 16000) held |= Pad::Down;
    axisLX = SDL_GameControllerGetAxis(c.pad, SDL_CONTROLLER_AXIS_LEFTX) / 32768.0f;
    axisLY = SDL_GameControllerGetAxis(c.pad, SDL_CONTROLLER_AXIS_LEFTY) / 32768.0f;
    return held;
}

// ---------------------------------------------------------------------------
// Comandi touch (prima versione, fase 1): tre zone verticali dello schermo.
//  - sinistra (0..1/3): volante analogico, la posizione del dito rispetto al
//    centro della zona da' lo sterzo (asse X come uno stick);
//  - centro: tocco in alto = Su, in basso = Giu', in mezzo = Start (menu, pausa);
//  - destra (2/3..1): in alto gas (A), in basso freno (B).
// Coordinate normalizzate 0..1 della finestra (SDL_FINGER*).
// ---------------------------------------------------------------------------

struct Dito { f32 x = 0, y = 0; };

struct Touch {
    std::map<SDL_FingerID, Dito> dita;
    bool usato = false; // dopo il primo tocco si disegnano le zone

    void evento(const SDL_Event& ev) {
        if (ev.type == SDL_FINGERDOWN || ev.type == SDL_FINGERMOTION) {
            dita[ev.tfinger.fingerId] = Dito{ ev.tfinger.x, ev.tfinger.y };
            usato = true;
        } else if (ev.type == SDL_FINGERUP) {
            dita.erase(ev.tfinger.fingerId);
        }
    }

    u64 held(f32& axisLX) const {
        u64 h = 0;
        f32 asse = 0.0f;
        for (const auto& [id, d] : dita) {
            (void)id;
            if (d.x < 1.0f / 3.0f) {
                // Centro della zona a 1/6 della larghezza; a fondo a +-1/8.
                asse = std::clamp((d.x - 1.0f / 6.0f) / 0.125f, -1.0f, 1.0f);
            } else if (d.x < 2.0f / 3.0f) {
                if (d.y < 0.3f) h |= Pad::Up;
                else if (d.y > 0.7f) h |= Pad::Down;
                else h |= Pad::Start;
            } else {
                h |= d.y < 0.6f ? Pad::A : Pad::B;
            }
        }
        axisLX = asse;
        return h;
    }
};

// Rettangolo dell'immagine 320x224 nello schermo: piu' grande possibile con le
// proporzioni giuste, centrato (bande nere ai lati sui telefoni).
SDL_Rect rettangoloImmagine(int ow, int oh) {
    const f64 s = std::min((f64)ow / Framebuffer::WIDTH, (f64)oh / Framebuffer::HEIGHT);
    const int w = (int)(Framebuffer::WIDTH * s);
    const int h = (int)(Framebuffer::HEIGHT * s);
    return SDL_Rect{ (ow - w) / 2, (oh - h) / 2, w, h };
}

// Zone touch disegnate leggere sopra tutto (solo dopo il primo tocco, e non con un pad).
void disegnaZoneTouch(SDL_Renderer* ren, int ow, int oh, const Touch& t, f32 asse, u64 held) {
    SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
    const int terzo = ow / 3;
    // Volante: barra orizzontale con il cursore alla posizione dello sterzo.
    const int cx = terzo / 2, cy = oh * 3 / 4, mezza = ow / 8;
    SDL_SetRenderDrawColor(ren, 255, 255, 255, 40);
    SDL_Rect barra{ cx - mezza, cy - oh / 80, mezza * 2, oh / 40 };
    SDL_RenderFillRect(ren, &barra);
    SDL_SetRenderDrawColor(ren, 255, 255, 255, t.dita.empty() ? 60 : 120);
    const int cursore = cx + (int)(asse * (f32)mezza);
    SDL_Rect pomello{ cursore - oh / 30, cy - oh / 30, oh / 15, oh / 15 };
    SDL_RenderFillRect(ren, &pomello);
    // Gas e freno a destra.
    SDL_Rect gas{ ow - terzo / 2 - oh / 10, oh * 3 / 10 - oh / 10, oh / 5, oh / 5 };
    SDL_Rect freno{ ow - terzo / 2 - oh / 12, oh * 8 / 10 - oh / 12, oh / 6, oh / 6 };
    SDL_SetRenderDrawColor(ren, 120, 255, 120, (held & Pad::A) ? 120 : 45);
    SDL_RenderFillRect(ren, &gas);
    SDL_SetRenderDrawColor(ren, 255, 120, 120, (held & Pad::B) ? 120 : 45);
    SDL_RenderFillRect(ren, &freno);
}

} // namespace

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;
    SDL_SetHint("SDL_GAMECONTROLLER_USE_BUTTON_LABELS", "0");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMECONTROLLER) < 0) {
        SDL_Log("SDL_Init fallita: %s", SDL_GetError());
        return 1;
    }
    if (!preparaDati()) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "OpenRun",
                                 "Dati del gioco non trovati o non copiati.", nullptr);
        SDL_Quit();
        return 2;
    }

#ifdef __ANDROID__
    const Uint32 winFlags = SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN | SDL_WINDOW_ALLOW_HIGHDPI;
    const int finW = 0, finH = 0;
#else
    const Uint32 winFlags = SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE;
    const int finW = 960, finH = 432; // proporzioni da telefono (20:9) per le prove su desktop
#endif
    SDL_Window* win = SDL_CreateWindow("OpenRun", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                       finW, finH, winFlags);
    if (!win) { SDL_Log("finestra fallita: %s", SDL_GetError()); return 1; }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) ren = SDL_CreateRenderer(win, -1, 0);
    if (!ren) { SDL_Log("renderer fallito: %s", SDL_GetError()); return 1; }
    SDL_RendererInfo info{};
    SDL_GetRendererInfo(ren, &info);
    const bool vsync = (info.flags & SDL_RENDERER_PRESENTVSYNC) != 0;
    {
        int ow = 0, oh = 0;
        SDL_GetRendererOutputSize(ren, &ow, &oh);
        SDL_DisplayMode modo{};
        SDL_GetCurrentDisplayMode(0, &modo);
        SDL_Log("video: %s, renderer %s, vsync %s, schermo %dx%d a %d Hz", SDL_GetCurrentVideoDriver(),
                info.name, vsync ? "si" : "no", ow, oh, modo.refresh_rate);
    }
    SDL_Texture* tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                         Framebuffer::WIDTH, Framebuffer::HEIGHT);

    SDL_AudioSpec want{}, have{};
    want.freq = 44100;
    want.format = AUDIO_S16SYS;
    want.channels = 2;
    want.samples = 1024;
    SDL_AudioDeviceID audioDev = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
    if (audioDev == 0) SDL_Log("audio non disponibile: %s", SDL_GetError());
    else SDL_Log("audio: %d Hz, %d canali, blocco %d campioni", have.freq, have.channels, have.samples);
    std::vector<i16> silenzio((size_t)Game::AUDIO_FRAME_SAMPLES * 2, 0);
    if (audioDev) {
        SDL_QueueAudio(audioDev, silenzio.data(), (Uint32)(silenzio.size() * sizeof(i16)));
        SDL_PauseAudioDevice(audioDev, 0);
    }

    // Stessa preparazione del runner desktop (src/runner/main.cpp), Game su heap.
    auto gioco = std::make_unique<Game>(20261015u);
    Game& game = *gioco;
    game.setSponsorSprites(caricaSponsorSprite("GRAFICA/sponsor"));
    {
        std::vector<Sprite> rivali;
        static const char* kRivale[7] = { "rosso", "azzurro", "giallo", "verde", "bianco", "arancio", "viola" };
        for (const char* c : kRivale) {
            Sprite s = caricaSpriteRaw(std::string("motore_nuovo/dati/sprite_raw/rivali/auto_rivale_") + c + "_retro.sglraw");
            if (s.width > 0) rivali.push_back(std::move(s));
        }
        game.setRivaliSprites(std::move(rivali));
        std::vector<Sprite> traffico;
        static const char* kTraffico[4] = { "utilitaria_bianca", "furgone_grigio", "berlina_blu", "camioncino_beige" };
        for (const char* n : kTraffico) {
            Sprite s = caricaSpriteRaw(std::string("motore_nuovo/dati/sprite_raw/traffico/traffico_") + n + "_retro.sglraw");
            if (s.width > 0) traffico.push_back(std::move(s));
        }
        game.setTrafficoSprites(std::move(traffico));
    }
    game.abilitaPartenza(true);
    if (!game.avviaGara()) game.init();
    game.mostraMenu();

    Controller ctrl;
    ctrl.apri();
    Touch touch;

    const u64 freq = SDL_GetPerformanceFrequency();
    const u64 tickLen = freq / (u64)game.frequenzaHz();
    const u32 tickAudioBytes = (u32)(44100 / game.frequenzaHz()) * 2 * (u32)sizeof(i16);
    u64 prev = SDL_GetPerformanceCounter();
    u64 acc = tickLen;
    u64 heldPrev = 0;
    u64 heldUltimo = 0;
    f32 asseUltimo = 0.0f;
    bool indietro = false;  // tasto Indietro tenuto (= Start)
    bool inPrimoPiano = true;
    bool running = true;

    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.scancode == SDL_SCANCODE_AC_BACK) indietro = true;
            if (ev.type == SDL_KEYUP && ev.key.keysym.scancode == SDL_SCANCODE_AC_BACK) indietro = false;
#ifndef __ANDROID__
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.scancode == SDL_SCANCODE_ESCAPE) running = false;
#endif
            touch.evento(ev);
            if (ev.type == SDL_CONTROLLERDEVICEADDED) ctrl.apri();
            if (ev.type == SDL_CONTROLLERDEVICEREMOVED) { ctrl.chiudi(); ctrl.apri(); }
            // App in secondo piano: si ferma l'orologio (al ritorno non si recuperano i tick persi).
            if (ev.type == SDL_APP_WILLENTERBACKGROUND || ev.type == SDL_APP_DIDENTERBACKGROUND) inPrimoPiano = false;
            if (ev.type == SDL_APP_DIDENTERFOREGROUND) {
                inPrimoPiano = true;
                prev = SDL_GetPerformanceCounter();
                acc = 0;
                touch.dita.clear();
                if (audioDev) SDL_ClearQueuedAudio(audioDev);
            }
        }
        if (!inPrimoPiano) { SDL_Delay(50); continue; }

        const u64 now = SDL_GetPerformanceCounter();
        acc += now - prev;
        prev = now;
        if (acc > tickLen * MAX_TICK_PER_FRAME) acc = tickLen * MAX_TICK_PER_FRAME;
        u64 passo = tickLen;
        if (audioDev) {
            const u32 inCoda = SDL_GetQueuedAudioSize(audioDev) / tickAudioBytes;
            if (inCoda > AUDIO_FRAME_OBIETTIVO) passo = tickLen + (u64)((f64)tickLen * AUDIO_CORREZIONE_PASSO);
            else if (inCoda < AUDIO_FRAME_OBIETTIVO) passo = tickLen - (u64)((f64)tickLen * AUDIO_CORREZIONE_PASSO);
        }

        bool aggiornato = false;
        bool attesaAudio = false;
        while (acc >= passo && running) {
            if (audioDev && SDL_GetQueuedAudioSize(audioDev) >= tickAudioBytes * AUDIO_MAX_FRAME_IN_CODA) {
                attesaAudio = true;
                break;
            }
            acc -= passo;

            Pad pad;
            f32 asseTouch = 0.0f;
            pad.held = leggiPadFisico(ctrl, pad.axisLX, pad.axisLY);
            pad.held |= touch.held(asseTouch);
            if (std::abs(asseTouch) > std::abs(pad.axisLX)) pad.axisLX = asseTouch;
            if (indietro) pad.held |= Pad::Start;
#ifndef __ANDROID__
            const Uint8* kb = SDL_GetKeyboardState(nullptr);
            if (kb[SDL_SCANCODE_LEFT]) pad.held |= Pad::Left;
            if (kb[SDL_SCANCODE_RIGHT]) pad.held |= Pad::Right;
            if (kb[SDL_SCANCODE_UP]) pad.held |= Pad::Up;
            if (kb[SDL_SCANCODE_DOWN]) pad.held |= Pad::Down;
            if (kb[SDL_SCANCODE_Z]) pad.held |= Pad::A;
            if (kb[SDL_SCANCODE_X]) pad.held |= Pad::B;
            if (kb[SDL_SCANCODE_RETURN]) pad.held |= Pad::Start;
#endif
            if (pad.axisLX < -0.5f) pad.held |= Pad::Left;
            if (pad.axisLX > 0.5f) pad.held |= Pad::Right;
            if (pad.axisLY < -0.5f) pad.held |= Pad::Up;
            if (pad.axisLY > 0.5f) pad.held |= Pad::Down;
            pad.pressed = pad.held & ~heldPrev;
            pad.released = heldPrev & ~pad.held;
            heldPrev = pad.held;
            heldUltimo = pad.held;
            asseUltimo = pad.axisLX;
            game.setInput(pad);

            game.update();
            if (game.uscitaRichiesta()) running = false; // voce ESCI del menu
            game.render();
            aggiornato = true;
            if (audioDev) {
                const auto& ab = game.audio();
                SDL_QueueAudio(audioDev, ab.data(), (Uint32)(ab.size() * sizeof(i16)));
            }
        }

        if (aggiornato) {
            void* px = nullptr;
            int pitch = 0;
            if (SDL_LockTexture(tex, nullptr, &px, &pitch) == 0) {
                const u32* src = game.fb().data();
                auto* dst = static_cast<Uint8*>(px);
                for (i32 y = 0; y < Framebuffer::HEIGHT; ++y)
                    SDL_memcpy(dst + (size_t)y * pitch, src + y * Framebuffer::WIDTH, Framebuffer::WIDTH * 4);
                SDL_UnlockTexture(tex);
            }
        }
        int ow = 0, oh = 0;
        SDL_GetRendererOutputSize(ren, &ow, &oh);
        const SDL_Rect dst = rettangoloImmagine(ow, oh);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
        SDL_RenderClear(ren);
        SDL_RenderCopy(ren, tex, nullptr, &dst);
        if (touch.usato && !ctrl.pad) disegnaZoneTouch(ren, ow, oh, touch, asseUltimo, heldUltimo);
        SDL_RenderPresent(ren);

        if (!vsync) {
            if (attesaAudio) SDL_Delay(1);
            else {
                const u64 dopo = SDL_GetPerformanceCounter();
                const u64 accOra = acc + (dopo - prev);
                if (accOra < tickLen) {
                    const u32 ms = (u32)((tickLen - accOra) * 1000 / freq);
                    if (ms > 1) SDL_Delay(ms - 1);
                }
            }
        }
    }

    if (audioDev) SDL_CloseAudioDevice(audioDev);
    ctrl.chiudi();
    SDL_DestroyTexture(tex);
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
