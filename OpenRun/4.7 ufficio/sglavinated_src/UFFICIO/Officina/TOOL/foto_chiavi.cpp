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
#include <chrono>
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

static void salvaMeta(const std::string& path, const std::string& chiave,
                      int frameMax, int diffMax, int frameTot) {
    std::FILE* f = std::fopen(path.c_str(), "w");
    if (!f) { std::perror(path.c_str()); return; }
    std::fprintf(f, "chiave=%s frame=%d diff_px=%d frame_tot=%d\n", chiave.c_str(),
                 frameMax, diffMax, frameTot);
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

// Verifica rapida: due partite con chiave SPENTA (default) devono essere identiche.
// Serve per la riga "gara IDENTICO a chiave spenta" di U6.
static bool identicoSpentoGara(const std::string& livello, int frameTot, bool aggressiva,
                               bool inGara) {
    Game a(12345u), b(12345u);
    if (inGara) {
        caricaRivali(a);
        caricaRivali(b);
        if (!a.avviaGara() || !b.avviaGara()) return false;
    } else {
        a.init(livello);
        b.init(livello);
    }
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
        for (int i = 0; i < n; ++i) {
            if (da[i] != db[i]) return false;
        }
    }
    return true;
}

// Misura rapida ms/frame (update+render) OFF vs ON per U6 (nota: non sostituisce misura_pi).
static void misuraCaso(const std::string& livello,
                       const std::function<void(Game&)>& accendi, int frameTot,
                       bool aggressiva, bool inGara, double& msOff, double& msOn) {
    auto run = [&](bool on) -> double {
        Game g(12345u);
        if (inGara) { caricaRivali(g); if (!g.avviaGara()) return -1.0; }
        else g.init(livello);
        if (on) accendi(g);
        const auto t0 = std::chrono::steady_clock::now();
        for (int frame = 1; frame <= frameTot; ++frame) {
            Pad pad{};
            if (aggressiva) {
                pad.held = (u64)Pad::A;
                f32 curvaDavanti = 0.0f;
                for (int k = 0; k < 5; ++k)
                    curvaDavanti += g.road().curvaAt(g.state().playerZ + (f32)k * 400.0f);
                curvaDavanti /= 5.0f;
                if (std::fabs(curvaDavanti) > 0.45f)
                    pad.held |= (u64)(curvaDavanti > 0.0f ? Pad::Right : Pad::Left);
                else if (g.state().playerX > 120.0f) pad.held |= (u64)Pad::Left;
                else if (g.state().playerX < -120.0f) pad.held |= (u64)Pad::Right;
            } else {
                pad.held = (frame > 200 && (frame / 40) % 2) ? 0ull : (u64)Pad::A;
                if (g.state().playerX > 150.0f) pad.held |= (u64)Pad::Left;
                else if (g.state().playerX < -150.0f) pad.held |= (u64)Pad::Right;
            }
            g.setInput(pad);
            g.update();
            g.render();
        }
        const auto t1 = std::chrono::steady_clock::now();
        return std::chrono::duration<double, std::milli>(t1 - t0).count() / (double)frameTot;
    };
    msOff = run(false);
    msOn = run(true);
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
        salvaMeta(out + "/" + chiave + "/" + chiave + "_meta.txt", chiave, r.frameMax,
                  r.diffMax, frameTot);
    }
    return r;
}

// Pausa: stessa partita, Start premuto al frame 800 e rilasciato all'801 (Game::update
// commuta la pausa sul rilascio); con la chiave accesa si apre il menu pausa_menu,
// con la chiave spenta resta la sola scritta PAUSE.
static Foto confrontaPausa(const std::string& out, int frameTot) {
    Foto r;
    Game a(12345u), b(12345u);
    a.init("lv_01_neon");
    b.init("lv_01_neon");
    b.impostaPausaMenu(true);
    std::vector<u32> bestA, bestB;
    const int n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    for (int frame = 1; frame <= frameTot; ++frame) {
        Pad p{};
        p.held = (frame > 600 && (frame / 40) % 2) ? 0ull : (u64)Pad::A;
        if (a.state().playerX > 150.0f) p.held |= (u64)Pad::Left;
        else if (a.state().playerX < -150.0f) p.held |= (u64)Pad::Right;
        p.pressed = (frame == 800) ? (u64)Pad::Start : 0ull;
        // U6: senza released la pausa non si apre mai (game.cpp 2914-2924) e la
        // scheda pausa_menu restava a 0 diff in 1200 frame.
        p.released = (frame == 801) ? (u64)Pad::Start : 0ull;
        a.setInput(p);
        b.setInput(p);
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
        std::filesystem::create_directories(out + "/pausa_menu");
        salvaPPM(out + "/pausa_menu/pausa_menu_spenta.ppm", bestA.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
        salvaPPM(out + "/pausa_menu/pausa_menu_accesa.ppm", bestB.data(),
                 Framebuffer::WIDTH, Framebuffer::HEIGHT);
        salvaMeta(out + "/pausa_menu/pausa_menu_meta.txt", "pausa_menu", r.frameMax,
                  r.diffMax, frameTot);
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
        salvaMeta(out + "/menu_radio/menu_radio_meta.txt", "menu_radio", r.frameMax,
                  r.diffMax, frameTot);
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
        {"cielo_musica", "lv_01_neon", [](Game& g) { g.impostaCieloMusica(true); }},
        {"urti_leggibili", "lv_01_neon", [](Game& g) { g.impostaUrtiLeggibili(true); }},
        {"urti_a_schermo", "lv_01_neon", [](Game& g) { g.impostaUrtiASchermo(true); }},
    };
    std::filesystem::create_directories(out);
    std::string riepilogo;
    auto aggiungi = [&](const std::string& riga) {
        riepilogo += riga;
        riepilogo += "\n";
    };
    for (const Caso& c : casi) {
        // guida_leggibile cambia il limite di aderenza: serve la guida aggressiva.
        // urti_leggibili/urti_a_schermo: guida aggressiva e gara (traffico/rivali) per vedere i contatti.
        const std::string k = c.chiave;
        const bool aggressiva = (k == "guida_leggibile" || k == "urti_leggibili" || k == "urti_a_schermo");
        const bool inGara = (k == "carattere_rivali" || k == "urti_a_schermo" || k == "urti_leggibili");
        const int frameTotCaso = aggressiva ? 2700 : FRAME;
        const Foto f = confrontaGara(out, c.chiave, c.livello, c.accendi,
                                     frameTotCaso, aggressiva, inGara);
        const bool idem = identicoSpentoGara(c.livello, 600, aggressiva, inGara);
        double msOff = 0.0, msOn = 0.0;
        misuraCaso(c.livello, c.accendi, 600, aggressiva, inGara, msOff, msOn);
        char riga[640];
        if (f.diffMax > 0)
            std::snprintf(riga, sizeof(riga),
                          "%s: diff=%dpx frame=%d/%d gara_identico_spento=%s ms_off=%.2f ms_on=%.2f delta=%.2f -> %s/%s/",
                          c.chiave, f.diffMax, f.frameMax, frameTotCaso, idem ? "SI" : "NO",
                          msOff, msOn, msOn - msOff, out.c_str(), c.chiave);
        else
            std::snprintf(riga, sizeof(riga),
                          "%s: nessuna differenza visibile in %d frame gara_identico_spento=%s ms_off=%.2f ms_on=%.2f delta=%.2f -> %s/%s/",
                          c.chiave, frameTotCaso, idem ? "SI" : "NO", msOff, msOn, msOn - msOff, out.c_str(), c.chiave);
        std::printf("%s\n", riga);
        aggiungi(riga);
    }
    const Foto m = confrontaMenu(out, 120);
    {
        // identico_spento per menu: due run menu con radio spenta devono essere identici.
        Game ma(12345u), mb(12345u);
        bool idemMenu = false;
        if (ma.avviaGara() && mb.avviaGara()) {
            ma.impostaMenuV49(true, false, false);
            mb.impostaMenuV49(true, false, false);
            ma.mostraMenu();
            mb.mostraMenu();
            auto passo = [](Game& g, u64 held, u64 pressed) {
                Pad p{};
                p.held = held;
                p.pressed = pressed;
                g.setInput(p);
                g.update();
                g.render();
            };
            passo(ma, 0, Pad::Start);
            passo(mb, 0, Pad::Start);
            idemMenu = true;
            const int n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
            for (int frame = 1; frame <= 120; ++frame) {
                passo(ma, 0, 0);
                passo(mb, 0, 0);
                const u32* da = ma.fb().data();
                const u32* db = mb.fb().data();
                for (int i = 0; i < n; ++i) {
                    if (da[i] != db[i]) { idemMenu = false; break; }
                }
                if (!idemMenu) break;
            }
        }
        char riga[512];
        if (m.diffMax > 0)
            std::snprintf(riga, sizeof(riga),
                          "menu_radio: diff=%dpx frame=%d/120 identico_spento=%s -> %s/menu_radio/",
                          m.diffMax, m.frameMax, idemMenu ? "SI" : "NO", out.c_str());
        else
            std::snprintf(riga, sizeof(riga),
                          "menu_radio: nessuna differenza visibile in 120 frame identico_spento=%s -> %s/menu_radio/",
                          idemMenu ? "SI" : "NO", out.c_str());
        std::printf("%s\n", riga);
        aggiungi(riga);
    }
    const Foto p = confrontaPausa(out, 1200);
    {
        // identico_spento per pausa: due run con pausa_menu spenta devono essere identici.
        Game pa(12345u), pb(12345u);
        pa.init("lv_01_neon");
        pb.init("lv_01_neon");
        bool idemPausa = true;
        const int n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
        for (int frame = 1; frame <= 600; ++frame) {
            Pad inp{};
            inp.held = (frame > 200 && (frame / 40) % 2) ? 0ull : (u64)Pad::A;
            if (pa.state().playerX > 150.0f) inp.held |= (u64)Pad::Left;
            else if (pa.state().playerX < -150.0f) inp.held |= (u64)Pad::Right;
            inp.pressed = (frame == 300) ? (u64)Pad::Start : 0ull; // Start ignorato se chiave spenta
            pa.setInput(inp);
            pb.setInput(inp);
            pa.update();
            pb.update();
            pa.render();
            pb.render();
            const u32* da = pa.fb().data();
            const u32* db = pb.fb().data();
            for (int i = 0; i < n; ++i) {
                if (da[i] != db[i]) { idemPausa = false; break; }
            }
            if (!idemPausa) break;
        }
        char riga[512];
        if (p.diffMax > 0)
            std::snprintf(riga, sizeof(riga),
                          "pausa_menu: diff=%dpx frame=%d/1200 identico_spento=%s -> %s/pausa_menu/",
                          p.diffMax, p.frameMax, idemPausa ? "SI" : "NO", out.c_str());
        else
            std::snprintf(riga, sizeof(riga),
                          "pausa_menu: nessuna differenza visibile in 1200 frame identico_spento=%s -> %s/pausa_menu/",
                          idemPausa ? "SI" : "NO", out.c_str());
        std::printf("%s\n", riga);
        aggiungi(riga);
    }
    // curva_pulita: solo audio, nessuna foto pixel. Verifica determinismo a chiave spenta.
    {
        const bool idem = identicoSpentoGara("lv_01_neon", 600, false, false);
        char riga[512];
        std::snprintf(riga, sizeof(riga),
                      "curva_pulita: solo audio (nessuna foto pixel) identico_spento=%s (misura_pi/gara manuali)",
                      idem ? "SI" : "NO");
        std::printf("%s\n", riga);
        aggiungi(riga);
    }
    char nota2[320];
    std::snprintf(nota2, sizeof(nota2),
                  "chiavi coperte: %zu (gara/menu/pausa) + curva_pulita solo audio; jingle_radio esclusa (Andrea 18/12: no). ms_off/ms_on=misura rapida inline (600 frame); misura_pi dedicata accesa/spenta e gara IDENTICO da eseguire quando i binari sono eseguibili.",
                  (size_t)(sizeof(casi) / sizeof(casi[0])) + 2);
    std::printf("%s\n", nota2);
    aggiungi(nota2);
    {
        std::FILE* f = std::fopen((out + "/riepilogo.txt").c_str(), "w");
        if (f) {
            std::fputs(riepilogo.c_str(), f);
            std::fclose(f);
            std::printf("riepilogo: %s/riepilogo.txt\n", out.c_str());
        }
    }
    return 0;
}
