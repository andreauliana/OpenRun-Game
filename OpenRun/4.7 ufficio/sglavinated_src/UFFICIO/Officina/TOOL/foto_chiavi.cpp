// SPDX-License-Identifier: MIT
// V51 U6: foto accesa/spenta delle chiavi che non hanno un modo in prova_gate.
// Uso (dalla radice sglavinated_src):
//   ./UFFICIO/Officina/build/foto_chiavi "UFFICIO/Officina/Test area/v51_chiavi"
// Due partite identiche (stesso seme, stesso input): una con la chiave spenta,
// una accesa. Salva la coppia di frame con la differenza massima, cosi' la foto
// mostra il punto in cui la chiave cambia davvero qualcosa. Non e' un test:
// nessuna soglia, nessun exit code di giudizio (0 = eseguito, 1 = avvio fallito).
#include "game/game.h"
#include "render/framebuffer.h"
#include "render/sprite_raw.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

using namespace sgl;

static void salvaPPM(const std::string& path, const u32* px, int w, int h) {
    std::FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) { std::perror(path.c_str()); return; }
    std::fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int i = 0; i < w * h; ++i) {
        std::fputc((px[i] >> 16) & 0xFF, f);
        std::fputc((px[i] >> 8) & 0xFF, f);
        std::fputc(px[i] & 0xFF, f);
    }
    std::fclose(f);
}

struct Foto {
    int diffMax = -1;
    int frameMax = -1;
};

// Gara: confronta frame per frame le due partite e salva la coppia piu' diversa.
// aggressiva = guida da prova_gate "guida" (gas pieno + sterzo pieno in curva
// forte): serve per le chiavi che cambiano il limite di aderenza, che con la
// guida prudente non entrano mai in sovrasterzo.
// Sprite veri dei rivali, come nel runner e in prova_gate: servono per vedere
// i profili di carattere_rivali a schermo.
static void caricaRivali(Game& g) {
    static const char* kRivale[7] = { "rosso", "azzurro", "giallo", "verde", "bianco", "arancio", "viola" };
    std::vector<Sprite> sprites;
    for (const char* colore : kRivale) {
        Sprite s = caricaSpriteRaw(std::string("motore_nuovo/dati/sprite_raw/rivali/auto_rivale_") + colore + "_retro.sglraw");
        if (s.width > 0) sprites.push_back(std::move(s));
    }
    g.setRivaliSprites(std::move(sprites));
}

static Foto confrontaGara(const std::string& out, const std::string& chiave,
                          const std::string& livello,
                          const std::function<void(Game&)>& accendi, int frameTot,
                          bool aggressiva = false, bool inGara = false) {
    Foto r;
    Game a(12345u), b(12345u);
    if (inGara) {
        caricaRivali(a);
        caricaRivali(b);
        if (!a.avviaGara() || !b.avviaGara()) {
            std::printf("FALLITO: avviaGara (%s)\n", chiave.c_str());
            return r;
        }
    } else {
        a.init(livello);
        b.init(livello);
    }
    accendi(b);
    std::vector<u32> bestA, bestB;
    const int n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    for (int frame = 1; frame <= frameTot; ++frame) {
        Pad pad{};
        if (aggressiva) {
            pad.held = (u64)Pad::A;
            f32 curvaDavanti = 0.0f;
            for (int k = 0; k < 5; ++k)
                curvaDavanti += a.road().curvaAt(a.state().playerZ + (f32)k * 400.0f);
            curvaDavanti /= 5.0f;
            if (std::fabs(curvaDavanti) > 0.45f)
                pad.held |= (u64)(curvaDavanti > 0.0f ? Pad::Right : Pad::Left);
            else if (a.state().playerX > 120.0f) pad.held |= (u64)Pad::Left;
            else if (a.state().playerX < -120.0f) pad.held |= (u64)Pad::Right;
        } else {
            pad.held = (frame > 600 && (frame / 40) % 2) ? 0ull : (u64)Pad::A;
            // Sterzo semplice come nel gate: tiene l'auto vicino al centro strada,
            // cosi' anche le chiavi che cambiano la guida possono mostrarsi.
            if (a.state().playerX > 150.0f) pad.held |= (u64)Pad::Left;
            else if (a.state().playerX < -150.0f) pad.held |= (u64)Pad::Right;
        }
        a.setInput(pad);
        b.setInput(pad);
        a.update();
        b.update();
        a.render();
        b.render();
        const u32* da = a.fb().data();
        const u32* db = b.fb().data();
        int d = 0;
        for (int i = 0; i < n; ++i) d += da[i] != db[i];
        if (d > r.diffMax) {
            r.diffMax = d;
            r.frameMax = frame;
            bestA.assign(da, da + n);
            bestB.assign(db, db + n);
        }
    }
    if (r.diffMax > 0) {
        std::filesystem::create_directories(out + "/" + chiave);
        salvaPPM(out + "/" + chiave + "/" + chiave + "_spenta.ppm", bestA.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
        salvaPPM(out + "/" + chiave + "/" + chiave + "_accesa.ppm", bestB.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
    }
    return r;
}

// Menu: stessa schermata, voce OPENRUN RADIO spenta/accesa.
static Foto confrontaMenu(const std::string& out, int frameTot) {
    Foto r;
    Game a(12345u), b(12345u);
    if (!a.avviaGara() || !b.avviaGara()) {
        std::printf("FALLITO: avviaGara\n");
        return r;
    }
    a.impostaMenuV49(true, false, false);
    b.impostaMenuV49(true, true, false);
    a.mostraMenu();
    b.mostraMenu();
    auto passo = [](Game& g, u64 held, u64 pressed) {
        Pad p{};
        p.held = held;
        p.pressed = pressed;
        g.setInput(p);
        g.update();
        g.render();
    };
    passo(a, 0, Pad::Start); // Splash -> Menu
    passo(b, 0, Pad::Start);
    std::vector<u32> bestA, bestB;
    const int n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    for (int frame = 1; frame <= frameTot; ++frame) {
        passo(a, 0, 0);
        passo(b, 0, 0);
        const u32* da = a.fb().data();
        const u32* db = b.fb().data();
        int d = 0;
        for (int i = 0; i < n; ++i) d += da[i] != db[i];
        if (d > r.diffMax) {
            r.diffMax = d;
            r.frameMax = frame;
            bestA.assign(da, da + n);
            bestB.assign(db, db + n);
        }
    }
    if (r.diffMax > 0) {
        std::filesystem::create_directories(out + "/menu_radio");
        salvaPPM(out + "/menu_radio/menu_radio_spenta.ppm", bestA.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
        salvaPPM(out + "/menu_radio/menu_radio_accesa.ppm", bestB.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
    }
    return r;
}

int main(int argc, char** argv) {
    const std::string out = argc > 1 ? argv[1] : "UFFICIO/Officina/Test area/v51_chiavi";
    if (!std::filesystem::exists("motore_nuovo/dati/config.json")) {
        std::printf("FALLITO: dati non trovati. Lanciare dalla radice sglavinated_src.\n");
        return 1;
    }
    const int FRAME = 6000;
    struct Caso {
        const char* chiave;
        const char* livello;
        std::function<void(Game&)> accendi;
    };
    const Caso casi[] = {
        {"fondi_lastricato", "lv_05_spray", [](Game& g) { g.impostaFondiCitta(true, false); }},
        {"fondi_guado", "lv_05_spray", [](Game& g) { g.impostaFondiCitta(false, true); }},
        {"guida_leggibile", "lv_02_atomico", [](Game& g) { g.impostaGuidaLeggibile(true); }},
        {"curva_pulita", "lv_01_neon", [](Game& g) { g.impostaCurvaPulita(true); }},
        {"carattere_rivali", "lv_01_neon", [](Game& g) { g.impostaCarattereRivali(true); }},
    };
    for (const Caso& c : casi) {
        // guida_leggibile cambia il limite di aderenza: serve la guida aggressiva
        // per vedere la differenza (le altre chiavi usano la guida prudente).
        const bool aggressiva = std::string(c.chiave) == "guida_leggibile";
        const bool inGara = std::string(c.chiave) == "carattere_rivali";
        const Foto f = confrontaGara(out, c.chiave, c.livello, c.accendi,
                                     aggressiva ? 2700 : FRAME, aggressiva, inGara);
        if (f.diffMax > 0)
            std::printf("%s: %d px di differenza al frame %d (foto accesa/spenta salvate)\n",
                        c.chiave, f.diffMax, f.frameMax);
        else
            std::printf("%s: nessuna differenza visibile in %d frame\n", c.chiave,
                        aggressiva ? 2700 : FRAME);
    }
    const Foto m = confrontaMenu(out, 120);
    if (m.diffMax > 0)
        std::printf("menu_radio: %d px di differenza al frame %d (foto accesa/spenta salvate)\n",
                    m.diffMax, m.frameMax);
    else
        std::printf("menu_radio: nessuna differenza visibile nel menu\n");
    std::printf("curva_pulita: solo audio (trigger sonoro), nessuna foto di pixel possibile\n");
    return 0;
}
