// SPDX-License-Identifier: MIT
// prova_core_pari.cpp — V49 J3 (U2-PARI): il core libretro da' lo stesso gioco
// del motore diretto, a parita' di tasti registrati.
//
// Confronto in lockstep (stesso processo, due istanze sgl::Game):
//   - motore diretto: sgl::Game con seed 20261015u, stessa preparazione del
//     core (radice, sprite rivali/traffico/sponsor, partenza, avviaGara,
//     mostraMenu) e stessi input Pad;
//   - core libretro: retro_init/retro_load_game/retro_run con i callback
//     frontend (video, audio, input RetroPad); stessi tasti mappati RetroPad
//     come leggiPad() in src/libretro/sglavinated_libretro.cpp.
// Per ogni frame si confrontano:
//   - immagine: framebuffer 320x224 (pixel u32) pixel per pixel;
//   - audio:    campioni int16 stereo del frame;
//   - stato:    resta nel confronto immagine+audio (un stato diverso si vede).
// Scenari: `gara` (RACE SERIES, 7 rivali + tappe), `lv_01_neon` e
// `lv_02_atomico` (SINGLE RACE con ROUTE scelta dal menu, come fa il core).
// Script dei tasti fisso e uguale per entrambi i motori (registrazione
// deterministica): Start per saltare il caricamento, navigazione menu, poi
// guida (gas, sterzo, una frenata).
//
// Uso: ./prova_core_pari [cartella_out] [livello]
//   cartella_out (opzionale): su differenza salva il primo frame diverso in
//   PPM (diretto/core) dentro <cartella_out>/core_pari_<scenario>_f<frame>_.
//   livello (opzionale, V51 UJ3): es. lv_03_foglie; prova solo quel livello
//   (SINGLE RACE) invece dei 3 scenari (gara, lv_01_neon, lv_02_atomico).
//   Senza argomenti il comportamento e' identico a prima (ctest invariato).
//   Esempi UJ3: ./prova_core_pari "UFFICIO/Officina/Test area/v51_uj3_core_lv03" lv_03_foglie
// Eseguire dalla radice sglavinated_src (dati a percorsi relativi).
// Exit code: 0 OK (tutti identici) | 1 setup/caricamento fallito |
//            2 immagine diversa | 3 audio diverso | 4 cwd errata.
// Registrazione ctest (a cura del @developer in CMakeLists.txt):
//   add_executable(prova_core_pari test/prova_core_pari.cpp
//                                   src/libretro/sglavinated_libretro.cpp)
//   target_include_directories(prova_core_pari PRIVATE src)
//   target_link_libraries(prova_core_pari PRIVATE sglavinated_core)
//   add_test(NAME core_pari COMMAND prova_core_pari)
//   set_tests_properties(core_pari PROPERTIES
//       WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/..")
#include "game/game.h"
#include "render/framebuffer.h"
#include "render/sprite_raw.h"
#include "libretro/libretro.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

using namespace sgl;

namespace {

// ---------------------------------------------------------------------------
// Stato del frontend libretro (callback) e input del frame corrente.
// ---------------------------------------------------------------------------
u64 g_heldPad = 0;          // maschera Pad del frame da passare al core
const u32* g_videoPtr = nullptr;
unsigned g_videoW = 0, g_videoH = 0;
size_t g_videoPitch = 0;
bool g_videoChiamato = false;
bool g_shutdown = false;
std::vector<i16> g_coreAudio;

int16_t inputStateCb(unsigned port, unsigned device, unsigned index, unsigned id) {
    (void)index;
    if (port != 0 || device != RETRO_DEVICE_JOYPAD) return 0; // analogico = 0
    // Inverso della mappa di leggiPad() nel core (sglavinated_libretro.cpp):
    // RetroPad B = Pad::A (gas), RetroPad A = Pad::B (freno),
    // RetroPad Y = Pad::X, RetroPad X = Pad::Y, Start/Select, croce = sterzo.
    switch (id) {
        case RETRO_DEVICE_ID_JOYPAD_B:      return (g_heldPad & Pad::A) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_A:      return (g_heldPad & Pad::B) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_Y:      return (g_heldPad & Pad::X) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_X:      return (g_heldPad & Pad::Y) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_UP:     return (g_heldPad & Pad::Up) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_DOWN:   return (g_heldPad & Pad::Down) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_LEFT:   return (g_heldPad & Pad::Left) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_RIGHT:  return (g_heldPad & Pad::Right) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_START:  return (g_heldPad & Pad::Start) ? 1 : 0;
        case RETRO_DEVICE_ID_JOYPAD_SELECT: return (g_heldPad & Pad::Select) ? 1 : 0;
        // R/L/L2/R2 non mappati: il core li userebbe come doppioni del gas/freno.
        default: return 0;
    }
}

void inputPollCb(void) {}

void videoCb(const void* data, unsigned width, unsigned height, size_t pitch) {
    g_videoChiamato = true;
    g_videoPtr = static_cast<const u32*>(data);
    g_videoW = width;
    g_videoH = height;
    g_videoPitch = pitch;
}

void audioSampleCb(int16_t left, int16_t right) {
    g_coreAudio.push_back((i16)left);
    g_coreAudio.push_back((i16)right);
}

size_t audioBatchCb(const int16_t* data, size_t frames) {
    if (data && frames > 0)
        g_coreAudio.insert(g_coreAudio.end(), (const i16*)data, (const i16*)data + frames * 2);
    return frames;
}

bool envCb(unsigned cmd, void* data) {
    switch (cmd) {
        case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT: {
            if (!data) return false;
            const enum retro_pixel_format fmt = *static_cast<const enum retro_pixel_format*>(data);
            return fmt == RETRO_PIXEL_FORMAT_XRGB8888; // come retro_load_game nel core
        }
        case RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO: return true;
        case RETRO_ENVIRONMENT_SHUTDOWN: g_shutdown = true; return true;
        case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY: return false; // basta il percorso del contenuto
        case RETRO_ENVIRONMENT_GET_LOG_INTERFACE: return false;    // log del core su stderr
        default: return false;
    }
}

// ---------------------------------------------------------------------------
// Script dei tasti (registrazione deterministica), uguale per i due motori.
// ---------------------------------------------------------------------------
constexpr i32 FRAME_TOT = 1400;
constexpr i32 FRAME_FINE_CARICAMENTO = 10; // Start sullo splash/LOADING -> Menu
constexpr i32 FRAME_GUIDA = 200;           // da qui gas/sterzo/freno fino a FRAME_TOT

std::vector<u64> creaScript(const std::string& scenario) {
    std::vector<u64> s((size_t)FRAME_TOT, 0ull);
    s[FRAME_FINE_CARICAMENTO] = Pad::Start;
    if (scenario == "gara") {
        // Menu: sel 0 = RACE SERIES, Start conferma.
        s[60] = Pad::Start;
    } else {
        // SINGLE RACE: ROUTE n = lv_0n (ordine di percorso_gara.json).
        // lv_01 e' il default del menu; ogni Right passa alla ROUTE dopo.
        i32 route = 1;
        if (scenario.size() > 3 && scenario.compare(0, 3, "lv_") == 0)
            route = std::atoi(scenario.c_str() + 3);
        if (route < 1) route = 1;
        s[60] = Pad::Down;
        for (i32 i = 1; i < route; ++i) s[(size_t)(70 + (i - 1) * 10)] = Pad::Right;
        s[(size_t)(70 + (route - 1) * 10)] = Pad::Start;
    }
    for (i32 f = FRAME_GUIDA; f < FRAME_TOT; ++f) {
        const i32 k = f - FRAME_GUIDA;
        u64 h = Pad::A; // gas
        if (k >= 300 && k < 340)      h |= Pad::Left;
        else if (k >= 380 && k < 420) h |= Pad::Right;
        else if (k >= 600 && k < 660) h |= Pad::Left;
        else if (k >= 700 && k < 760) h |= Pad::Right;
        else if (k >= 930 && k < 1020) h |= Pad::Left;
        else if (k >= 1080 && k < 1140) h |= Pad::Right;
        if (k >= 900 && k < 930) h = Pad::B; // frenata (senza gas)
        s[(size_t)f] = h;
    }
    return s;
}

// Carica i raw come avviaGioco() del core (stessi percorsi/ordine): rivali,
// traffico, sponsor (scansione di sprite_raw/sponsor), poi partenza+gara+menu.
void preparaDiretto(Game& game, const std::string& radice) {
    game.setRadiceDati(radice);
    std::error_code ec;
    std::filesystem::current_path(radice, ec);

    std::vector<Sprite> rivali;
    static const char* kRivale[7] = { "rosso", "azzurro", "giallo", "verde", "bianco", "arancio", "viola" };
    for (const char* colore : kRivale) {
        Sprite s = caricaSpriteRaw(std::string("motore_nuovo/dati/sprite_raw/rivali/auto_rivale_") +
                                   colore + "_retro.sglraw");
        if (s.width > 0) rivali.push_back(std::move(s));
    }
    game.setRivaliSprites(std::move(rivali));

    std::vector<Sprite> traffico;
    static const char* kTraffico[4] = { "utilitaria_bianca", "furgone_grigio", "berlina_blu", "camioncino_beige" };
    for (const char* nome : kTraffico) {
        Sprite s = caricaSpriteRaw(std::string("motore_nuovo/dati/sprite_raw/traffico/traffico_") +
                                   nome + "_retro.sglraw");
        if (s.width > 0) traffico.push_back(std::move(s));
    }
    game.setTrafficoSprites(std::move(traffico));

    std::vector<std::pair<std::string, Sprite>> sponsor;
    std::error_code sec;
    for (const auto& e : std::filesystem::directory_iterator("motore_nuovo/dati/sprite_raw/sponsor", sec)) {
        if (sec || !e.is_regular_file()) continue;
        const auto& p = e.path();
        if (p.extension() != ".sglraw") continue;
        const std::string stem = p.stem().string();
        const auto pos = stem.rfind('_');
        if (pos == std::string::npos) continue;
        const std::string id = stem.substr(0, pos);
        const std::string stile = stem.substr(pos + 1);
        Sprite s = caricaSpriteRaw(p.string());
        if (s.width > 0) sponsor.emplace_back(id + "/" + stile, std::move(s));
    }
    if (!sponsor.empty()) game.setSponsorSprites(std::move(sponsor));

    game.abilitaPartenza(true);
    if (!game.avviaGara()) game.init();
    game.mostraMenu();
}

void salvaPPM(const std::string& path, const u32* px) {
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", Framebuffer::WIDTH, Framebuffer::HEIGHT);
    const i32 n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    for (i32 i = 0; i < n; ++i) {
        std::fputc((int)((px[i] >> 16) & 0xFF), f);
        std::fputc((int)((px[i] >> 8) & 0xFF), f);
        std::fputc((int)(px[i] & 0xFF), f);
    }
    std::fclose(f);
}

struct EsitoScenario {
    i32 framePixelDiversi = 0;
    i32 primoFramePixel = -1;
    i32 primoPixelX = -1, primoPixelY = -1;
    u32 primoPixelDiretto = 0, primoPixelCore = 0;
    i32 frameAudioDiversi = 0;
    i32 primoFrameAudio = -1;
    i32 campioniConfrontati = 0;
    u32 hashFinale = 0;
};

// Un frame di entrambi i motori e confronto immagine+audio.
EsitoScenario eseguiScenario(const std::string& scenario, const std::string& radice,
                             const std::string& outDir) {
    EsitoScenario es;
    const std::vector<u64> script = creaScript(scenario);
    const i32 frameTot = (i32)script.size();

    // --- Motore diretto ---
    Game diretto(20261015u);
    preparaDiretto(diretto, radice);

    // --- Core libretro ---
    g_heldPad = 0;
    g_videoPtr = nullptr;
    g_videoChiamato = false;
    g_shutdown = false;
    g_coreAudio.clear();
    retro_set_environment(envCb);
    retro_set_video_refresh(videoCb);
    retro_set_audio_sample(audioSampleCb);
    retro_set_audio_sample_batch(audioBatchCb);
    retro_set_input_poll(inputPollCb);
    retro_set_input_state(inputStateCb);
    retro_init();
    retro_set_controller_port_device(0, RETRO_DEVICE_JOYPAD);
    const std::string contenuto = (std::filesystem::path(radice) / "motore_nuovo/dati/percorso_gara.json").string();
    retro_game_info info{};
    info.path = contenuto.c_str();
    info.data = nullptr;
    info.size = 0;
    info.meta = nullptr;
    if (!retro_load_game(&info)) {
        std::printf("core_pari %s: FALLITO retro_load_game\n", scenario.c_str());
        retro_deinit();
        es.primoFramePixel = -2;
        return es;
    }

    const i32 nPixel = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    u64 precDiretto = 0;
    for (i32 f = 0; f < frameTot; ++f) {
        const u64 held = script[(size_t)f];

        // Frame motore diretto (stessi tasti).
        Pad pad{};
        pad.held = held;
        pad.pressed = held & ~precDiretto;
        pad.released = precDiretto & ~held;
        precDiretto = held;
        diretto.setInput(pad);
        diretto.update();
        diretto.render();
        const u32* fbDiretto = diretto.fb().data();

        // Frame core libretro (stessi tasti via RetroPad).
        g_heldPad = held;
        g_videoPtr = nullptr;
        g_videoChiamato = false;
        g_videoW = g_videoH = 0;
        g_videoPitch = 0;
        g_coreAudio.clear();
        retro_run();

        // Confronto immagine.
        bool pixOk = true;
        if (!g_videoChiamato || !g_videoPtr || g_videoW != (unsigned)Framebuffer::WIDTH ||
            g_videoH != (unsigned)Framebuffer::HEIGHT ||
            g_videoPitch != (size_t)Framebuffer::WIDTH * sizeof(u32)) {
            pixOk = false;
        } else {
            i32 diff = 0;
            i32 primoIdx = -1;
            for (i32 i = 0; i < nPixel; ++i)
                if (fbDiretto[i] != g_videoPtr[i]) { if (primoIdx < 0) primoIdx = i; ++diff; }
            if (diff > 0) {
                pixOk = false;
                if (es.primoFramePixel < 0) {
                    es.primoFramePixel = f;
                    es.primoPixelX = primoIdx % Framebuffer::WIDTH;
                    es.primoPixelY = primoIdx / Framebuffer::WIDTH;
                    es.primoPixelDiretto = fbDiretto[primoIdx];
                    es.primoPixelCore = g_videoPtr[primoIdx];
                    if (!outDir.empty()) {
                        salvaPPM(outDir + "/core_pari_" + scenario + "_f" + std::to_string(f) + "_diretto.ppm", fbDiretto);
                        salvaPPM(outDir + "/core_pari_" + scenario + "_f" + std::to_string(f) + "_core.ppm", g_videoPtr);
                    }
                }
            }
        }
        if (!pixOk) {
            if (es.primoFramePixel < 0) es.primoFramePixel = f;
            ++es.framePixelDiversi;
        }

        // Confronto audio (int16 stereo del frame).
        const std::vector<i16>& audioDiretto = diretto.audio();
        const size_t nDir = audioDiretto.size();
        const size_t nCore = g_coreAudio.size();
        es.campioniConfrontati += (i32)nDir;
        bool audioOk = nDir == nCore;
        if (audioOk) {
            for (size_t i = 0; i < nDir; ++i)
                if (audioDiretto[i] != g_coreAudio[i]) { audioOk = false; break; }
        }
        if (!audioOk) {
            if (es.primoFrameAudio < 0) es.primoFrameAudio = f;
            ++es.frameAudioDiversi;
        }

        // Hash del frame diretto (prova ulteriore di determinismo/replay).
        es.hashFinale = diretto.frameHash();
        if (g_shutdown) {
            std::printf("core_pari %s: core ha chiesto SHUTDOWN al frame %d\n", scenario.c_str(), f);
            break;
        }
    }
    retro_unload_game();
    retro_deinit();
    return es;
}

} // namespace

int main(int argc, char** argv) {
    const std::string outDir = argc > 1 ? argv[1] : "";
    const std::string livello = argc > 2 ? argv[2] : "";
    if (!outDir.empty()) {
        std::error_code ec;
        std::filesystem::create_directories(outDir, ec);
    }

    // Radice dati: risalire dalla cartella corrente come il core (cerca il
    // marcatore dei dati), cosi' il test non dipende da un percorso fisso.
    const std::filesystem::path marcatore = "motore_nuovo/dati/livelli/lv_01_neon/livello.json";
    std::filesystem::path radice;
    {
        std::error_code ec;
        std::filesystem::path p = std::filesystem::current_path(ec);
        if (ec) {
            std::printf("core_pari: FALLITO cartella corrente non leggibile\n");
            return 4;
        }
        p = p / marcatore;
        if (!std::filesystem::exists(p, ec) || ec) {
            // Prova risalendo dalla cartella corrente (come cercaRadice nel core).
            std::filesystem::path c = std::filesystem::current_path(ec);
            for (int i = 0; i < 8 && !c.empty(); ++i) {
                if (std::filesystem::exists(c / marcatore, ec) && !ec) { radice = c; break; }
                const auto padre = c.parent_path();
                if (padre == c) break;
                c = padre;
            }
        } else {
            radice = std::filesystem::current_path(ec);
        }
    }
    if (radice.empty()) {
        std::printf("core_pari: FALLITO radice dati non trovata (eseguire dalla radice sglavinated_src)\n");
        return 4;
    }
    std::error_code ec;
    std::filesystem::current_path(radice, ec);

    // Ordine fisso: `gara` non tocca il livello scelto, poi lv_01 (default del
    // menu) e lv_02 (Right una volta da lv_01). Stesso ordine per i due motori.
    // V51 UJ3: con un livello come argomento si prova solo quello.
    std::vector<std::string> scenari;
    if (livello.empty()) {
        scenari = { "gara", "lv_01_neon", "lv_02_atomico" };
    } else {
        std::error_code ecL;
        if (livello != "gara" &&
            (!std::filesystem::is_directory(std::filesystem::path(radice) / "motore_nuovo/dati/livelli" / livello, ecL) || ecL)) {
            std::printf("core_pari: FALLITO livello sconosciuto '%s'\n", livello.c_str());
            return 1;
        }
        scenari.push_back(livello);
    }
    const i32 nScenari = (i32)scenari.size();
    i32 rc = 0;
    i32 scenariOk = 0;
    for (const std::string& sc : scenari) {
        const EsitoScenario es = eseguiScenario(sc, radice.string(), outDir);
        if (es.primoFramePixel == -2) { rc = 1; continue; }
        const bool imageOk = es.framePixelDiversi == 0;
        const bool audioOk = es.frameAudioDiversi == 0;
        if (imageOk && audioOk) ++scenariOk;
        std::printf("core_pari %s: immagine %s (%d frame diversi), audio %s (%d frame diversi, %d campioni), "
                    "frame %d, hash finale diretto %08x\n",
                    sc.c_str(), imageOk ? "IDENTICA" : "DIVERSA", es.framePixelDiversi,
                    audioOk ? "IDENTICO" : "DIVERSO", es.frameAudioDiversi, es.campioniConfrontati,
                    FRAME_TOT, es.hashFinale);
        if (!imageOk) {
            rc = (rc == 0) ? 2 : rc;
            std::printf("core_pari %s: primo scarto immagine al frame %d, pixel (%d,%d) diretto=%08x core=%08x\n",
                        sc.c_str(), es.primoFramePixel, es.primoPixelX, es.primoPixelY,
                        es.primoPixelDiretto, es.primoPixelCore);
        }
        if (!audioOk) {
            if (rc == 0) rc = 3;
            std::printf("core_pari %s: primo scarto audio al frame %d\n", sc.c_str(), es.primoFrameAudio);
        }
    }
    if (rc == 0)
        std::printf("core_pari: %d/%d scenari IDENTICI%s\n", scenariOk, nScenari,
                    livello.empty() ? " (2 livelli + gara)" : "");
    else
        std::printf("core_pari: FALLITO (%d/%d scenari identici)\n", scenariOk, nScenari);
    return rc;
}
