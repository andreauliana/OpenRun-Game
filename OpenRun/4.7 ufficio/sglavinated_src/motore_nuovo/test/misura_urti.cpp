// SPDX-License-Identifier: MIT
// misura_urti — cosa si vede a schermo quando il giocatore prende un urto.
//
// Andrea 21/12: gli urti invisibili "appaiono ancora durante il percorso,
// specialmente nelle curve". Un guidatore automatico impreciso corre la gara a
// tappe; per ogni urto si guarda il fotogramma PRIMA dell'urto (dopo, il
// gioco ha gia' spostato le auto) e si scrive:
//   tipo       traffico, rivale, incrocio, cartellone, isola, ciglio,
//              testacoda, fuoristrada ("+incidente" = l'auto si ribalta)
//   curva      curvatura sotto l'auto (|curva| >= 0.2 conta come "in curva")
//   spazio     pixel vuoti fra le due carrozzerie (positivo = si sbatte senza
//              che le auto si tocchino a schermo; negativo = si toccano)
//   errore     pixel fra dove l'altra auto e' disegnata e dove l'urto la crede
//              (con urti_a_schermo acceso si usa il dx che l'urto usa davvero,
//              Game::dxUrto; spento = worldX - player.x, come oggi)
//   errore vecchio  la stessa distanza misurata col dx di prima (worldX - player.x),
//              stampata sempre accanto: mostra in un solo giro quanto pesava il
//              modello vecchio e quanto pesa quello nuovo
// Solo misura: nessun test ctest collegato, il gioco non cambia.
//
// Uso (dalla radice sglavinated_src): misura_urti [gare] [dettaglio] [urti_leggibili] [urti_a_schermo] [rivali] [urti_tra_rivali]
//   gare       numero di semi, ognuno sui 4 percorsi (default 10 = 40 gare)
//   dettaglio  1 = una riga per urto, oltre al riepilogo
//   urti_leggibili / urti_a_schermo  1 = chiave V51 U4a/U4b accesa (default 0)
//   rivali     quinto argomento, 1 = guarda solo le coppie di rivali fra loro (Andrea 29/12),
//              non gli urti del giocatore. Esempio: misura_urti 10 0 0 0 1
//                auto una dentro l'altra  coppie con |dz| < 400 e |dx| < 200 (episodi e frame)
//                contatti di fianco       coppie che si affiancano (|dz| < 750, |dx| < 250)
//                salti indietro           frame in cui un rivale arretra sulla strada
//                salti di lato            frame in cui un rivale si sposta di lato oltre 60 unita'
//              "in vista" = tutti e due fra 300 e 20000 unita' davanti al giocatore
//              rivali fermi > 5 s        episodi in cui un rivale resta quasi fermo per oltre 5 s
//   urti_tra_rivali  sesto argomento, 1 = chiave V52 S1 accesa (default 0; nel gioco e' accesa)
// Exit code: 0 misura fatta | 1 gara non avviata (cwd errata o dati mancanti).
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <memory>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <unistd.h>
// La misura legge lo stato interno della gara senza aggiungere accessi al gioco.
#define private public
#define protected public
#include "game/game.h"
#undef private
#undef protected
#include "render/sprite_raw.h"

using namespace sgl;

namespace {

std::FILE* uscita = stdout; // il referto; i messaggi di caricamento del gioco vanno a vuoto


constexpr f32 CURVA_MIN = 0.2f;      // da qui un urto conta come "in curva"
constexpr f32 AUTO_LARGA_PX = 46.0f; // carrozzeria del giocatore a schermo

struct Posizione { // un'auto nel fotogramma prima dell'urto
    f32 schermoX = 0.0f, larghezza = 0.0f, dx = 0.0f, dxVecchio = 0.0f, dz = 0.0f, pxPerUnita = 0.0f;
};

struct Conto {
    i32 n = 0, vuoti = 0;
    std::vector<f32> spazi, errori, erroriVecchio;
};

void caricaAuto(Game& g) {
    const std::string radice = "motore_nuovo/dati/sprite_raw/";
    std::vector<Sprite> rivali, traffico;
    for (const char* c : {"rosso", "azzurro", "giallo", "verde", "bianco", "arancio", "viola"}) {
        Sprite s = caricaSpriteRaw(radice + "rivali/auto_rivale_" + c + "_retro.sglraw");
        if (s.width > 0) rivali.push_back(std::move(s));
    }
    for (const char* c : {"utilitaria_bianca", "furgone_grigio", "berlina_blu", "camioncino_beige"}) {
        Sprite s = caricaSpriteRaw(radice + "traffico/traffico_" + c + "_retro.sglraw");
        if (s.width > 0) traffico.push_back(std::move(s));
    }
    g.setRivaliSprites(std::move(rivali));
    g.setTrafficoSprites(std::move(traffico));
}

// Guidatore impreciso: ondeggia fra le corsie, non sempre evita il traffico e
// ogni tanto molla lo sterzo, come chi gioca coi tasti.
void guida(Game& g, i32 frame, u32 seme, const char* scelte, i32 nScelta) {
    const GameState& s = g.state();
    Pad pad{};
    pad.held = Pad::A;
    f32 obiettivo = 450.0f * std::sin((f32)frame * 0.011f + (f32)seme);
    if (g.road_.bivioAttivo() && s.latoBivio == 0 && s.playerZ > g.road_.bivioInizioZ())
        obiettivo = (scelte[nScelta % 2] == 'S' ? -1.0f : 1.0f) * Road::BIVIO_DIST;
    for (size_t k = 0; k < g.sprites_.size(); ++k) {
        if (((size_t)(frame / 240) + k + seme) % 3 == 0) continue; // distratto
        const SpriteInstance& t = g.sprites_[k];
        const f32 dz = t.worldZ - s.playerZ;
        if (dz > 0.0f && dz < 5000.0f && std::abs(t.worldX - s.playerX) < 380.0f)
            obiettivo = t.worldX + (t.worldX > obiettivo ? -650.0f : 650.0f);
    }
    if (((u32)(frame / 9) + seme) % 7 != 0) {
        if (s.playerX > obiettivo + 150.0f) pad.held |= Pad::Left;
        else if (s.playerX < obiettivo - 150.0f) pad.held |= Pad::Right;
    }
    g.setInput(pad);
}

// Dove si vedono le auto vicine: stessa proiezione di Renderer::drawSprites.
// dx = quello che l'urto usa: a chiave accesa il dx corretto a schermo, spenta il worldX-player.x.
std::map<i32, Posizione> fotografa(const Game& g, bool urtiASchermo) {
    std::map<i32, Posizione> m;
    const auto& projs = g.ren_.projs_;
    for (size_t k = 0; k < g.sprites_.size() && k < g.spritesFonte_.size(); ++k) {
        const SpriteInstance& s = g.sprites_[k];
        const f32 dz = s.worldZ - g.road_.playerZ;
        if (!s.sprite || dz < 300.0f || dz > 1700.0f) continue;
        for (const Road::ProjectedSeg& p : projs) {
            if (p.worldZ < dz) continue;
            Posizione q;
            q.pxPerUnita = Road::DEPTH / dz * (f32)Framebuffer::WIDTH * 0.5f;
            q.schermoX = p.screenX + q.pxPerUnita * s.worldX;
            q.larghezza = (f32)s.sprite->width * q.pxPerUnita * Renderer::SPRITE_WORLD_PX * s.scale;
            q.dx = urtiASchermo ? g.dxUrto(s) : (s.worldX - g.player_.x);
            q.dxVecchio = s.worldX - g.player_.x;
            q.dz = dz;
            m[g.spritesFonte_[k]] = q;
            break;
        }
    }
    return m;
}

bool correGara(u32 seme, const char* scelte, bool dettaglio, bool urtiLeggibili, bool urtiASchermo,
               std::map<std::string, Conto>& conti) {
    Game g(seme);
    caricaAuto(g);
    if (!g.avviaGara()) return false;
    // Dopo avviaGara(): init() rilegge config.json e azzererebbe le chiavi.
    g.impostaUrtiLeggibili(urtiLeggibili); // V51 U4a: prova chiave on/off
    g.impostaUrtiASchermo(urtiASchermo);   // V51 U4b: prova chiave on/off
    i32 urti = 0, cigli = 0, nScelta = 0, tappa = 1;
    bool ribaltata = false, cartellone = false;
    f32 testacoda = 0.0f;
    for (i32 f = 0; f < 60 * 400 && !g.state().arrivo && !g.state().tempoScaduto; ++f) {
        if (g.state().tappa != tappa) { tappa = g.state().tappa; ++nScelta; }
        g.render();
        const std::map<i32, Posizione> prima = fotografa(g, urtiASchermo);
        const f32 autoX = (f32)g.autoSchermoX_;
        guida(g, f, seme, scelte, nScelta);
        g.update();

        const bool nUrto = g.urtiGara_ > urti, nCiglio = g.toccateCiglio_ > cigli;
        const bool nRibalta = g.playerFlipping_ && !ribaltata, nTestacoda = g.testacodaS_ > 0.0f && testacoda <= 0.0f;
        const bool nCartellone = g.cartelloneToccato_ && !cartellone;
        urti = g.urtiGara_;
        cigli = g.toccateCiglio_;
        ribaltata = g.playerFlipping_;
        testacoda = g.testacodaS_;
        cartellone = g.cartelloneToccato_;
        if (!nUrto && !nCiglio && !nRibalta && !nTestacoda) continue;

        std::string tipo;
        const Posizione* altra = nullptr;
        if (nCiglio) tipo = "ciglio";
        else if (nTestacoda) tipo = "testacoda";
        else if (nCartellone) tipo = "cartellone";
        else if (g.incrocioAttivo_ >= 0 && nRibalta) tipo = "incrocio";
        else {
            f32 migliore = 1e9f;
            for (const auto& [fonte, q] : prima) {
                const f32 d = std::abs(q.dx) + 0.5f * std::abs(q.dz - 1000.0f);
                if (std::abs(q.dx) > 330.0f || d >= migliore) continue;
                migliore = d;
                altra = &q;
                tipo = fonte < 0 ? "traffico" : "rivale";
            }
            if (!altra) tipo = g.incrocioAttivo_ >= 0 ? "incrocio" : g.isolaToccata_ ? "isola" : "fuoristrada";
        }
        if (nRibalta) tipo += "+incidente";
        const f32 curva = g.road_.curvaAt(g.player_.z);
        Conto& c = conti[tipo + (std::abs(curva) >= CURVA_MIN ? " in curva" : " dritto")];
        ++c.n;
        f32 spazio = 0.0f, errore = 0.0f, erroreVecchio = 0.0f;
        if (altra) {
            const f32 distanza = altra->schermoX - autoX;
            spazio = std::abs(distanza) - 0.5f * (AUTO_LARGA_PX + altra->larghezza);
            errore = std::abs(distanza - altra->dx * altra->pxPerUnita);
            erroreVecchio = std::abs(distanza - altra->dxVecchio * altra->pxPerUnita);
            c.spazi.push_back(spazio);
            c.errori.push_back(errore);
            c.erroriVecchio.push_back(erroreVecchio);
            if (spazio > 0.0f) ++c.vuoti;
        }
        if (dettaglio) {
            std::fprintf(uscita, "URTO seme %u %s f%d %s %s curva %.2f x %.0f", seme, scelte, f, g.tappaId_.c_str(), tipo.c_str(),
                        curva, g.player_.x - g.player_.centroCorsia);
            if (altra)
                std::fprintf(uscita, " dz %.0f dx %.0f spazio %.0f px errore %.0f px errore vecchio %.0f px", altra->dz,
                            altra->dx, spazio, errore, erroreVecchio);
            std::fprintf(uscita, "\n");
        }
    }
    return true;
}

// Coppie di rivali fra loro, in posizione di strada (progressoTappa, la stessa del disegno).
struct ContoRivali {
    i32 dentro = 0, dentroVista = 0, frameDentro = 0;    // auto sovrapposte
    i32 affianca = 0, affiancaVista = 0;                 // contatti di fianco
    i32 salti = 0, saltiVista = 0;                       // arretramenti sulla strada
    f32 saltoMax = 0.0f;
    i32 incidenti = 0, incidentiVista = 0;
    i32 dentroDopoVia = 0, saltiDopoVia = 0;             // come sopra, dopo i primi 10 s
    i32 botte = 0, botteVista = 0;                       // auto coinvolte in una botta (urti_tra_rivali)
    i32 traffico = 0, trafficoVista = 0, frameTraffico = 0; // rivali che attraversano il traffico (|dz|<400,|dx|<200)
    i32 saltiLato = 0, saltiLatoVista = 0;                   // salti di lato oltre 60 unita' in un fotogramma
    f32 saltoLatoMax = 0.0f;
    i32 fermi = 0, fermiVista = 0;                           // rivali fermi oltre 5 s (episodi)
    i32 vittorie[12] = {};                                   // gare vinte da ogni rivale (tempo arrivo migliore)
    i32 gareConVincitore = 0;                                // gare in cui almeno un rivale e' arrivato
};

bool correRivali(u32 seme, const char* scelte, bool dettaglio, bool urtiTraRivali, ContoRivali& c) {
    Game g(seme);
    caricaAuto(g);
    if (!g.avviaGara()) return false;
    g.impostaUrtiTraRivali(urtiTraRivali); // V52 S1: dopo avviaGara(), come le altre chiavi
    constexpr i32 N = Game::RIVALI;
    bool dentro[N][N] = {}, affianca[N][N] = {}, incidente[N] = {}, inTraffico[N] = {};
    f32 botta[N] = {};
    i32 fermoFrames[N] = {};
    i32 nScelta = 0, tappa = 1;
    for (i32 f = 0; f < 60 * 400 && !g.state().arrivo && !g.state().tempoScaduto; ++f) {
        if (g.state().tappa != tappa) { tappa = g.state().tappa; ++nScelta; }
        f32 zPrima[N];
        f32 xPrima[N];
        i32 passoPrima[N];
        for (i32 i = 0; i < N; ++i) {
            zPrima[i] = g.rivali_[i].progressoTappa;
            xPrima[i] = g.rivali_[i].x;
            passoPrima[i] = g.rivali_[i].passoPercorso;
        }
        guida(g, f, seme, scelte, nScelta);
        g.update();
        const i32 qui = g.indiceTappa(g.tappaId_);
        const auto inTappa = [&](i32 i) {
            const Game::Rivale& r = g.rivali_[i];
            return r.tempoArrivoS < 0.0f && r.passoPercorso < r.nPercorso && r.percorso[r.passoPercorso] == qui;
        };
        const auto inVista = [&](i32 i) {
            const f32 dz = g.rivali_[i].progressoTappa - g.player_.z;
            return dz > 300.0f && dz < 20000.0f;
        };
        for (i32 i = 0; i < N; ++i) {
            const Game::Rivale& r = g.rivali_[i];
            const bool inc = r.incidenteS > 0.0f;
            if (inc && !incidente[i]) { ++c.incidenti; if (inTappa(i) && inVista(i)) ++c.incidentiVista; }
            incidente[i] = inc;
            if (r.bottaS > botta[i]) { ++c.botte; if (inTappa(i) && inVista(i)) ++c.botteVista; }
            botta[i] = r.bottaS;
            const f32 indietro = zPrima[i] - r.progressoTappa;
            if (inTappa(i) && passoPrima[i] == r.passoPercorso && indietro > 1.0f) {
                ++c.salti;
                c.saltiVista += inVista(i);
                c.saltiDopoVia += f > 600;
                c.saltoMax = std::max(c.saltoMax, indietro);
                if (dettaglio) std::fprintf(uscita, "SALTO seme %u %s f%d rivale %d indietro %.0f vista %d\n", seme, scelte, f, i, indietro, (i32)inVista(i));
            }
            const f32 avanti = r.progressoTappa - zPrima[i];
            const bool fermoOra = inTappa(i) && passoPrima[i] == r.passoPercorso && !inc && std::abs(avanti) < 1.0f;
            if (fermoOra) {
                ++fermoFrames[i];
                if (fermoFrames[i] == 300) {
                    ++c.fermi;
                    c.fermiVista += inVista(i);
                    if (dettaglio) std::fprintf(uscita, "FERMO seme %u %s f%d rivale %d z %.0f vista %d\n", seme, scelte, f, i, r.progressoTappa, (i32)inVista(i));
                }
            } else {
                fermoFrames[i] = 0;
            }
            const f32 saltoLato = std::abs(r.x - xPrima[i]);
            if (inTappa(i) && passoPrima[i] == r.passoPercorso && saltoLato > 60.0f) {
                ++c.saltiLato;
                c.saltiLatoVista += inVista(i);
                c.saltoLatoMax = std::max(c.saltoLatoMax, saltoLato);
                if (dettaglio) std::fprintf(uscita, "SALTO_LATO seme %u %s f%d rivale %d dx %.0f vista %d\n", seme, scelte, f, i, saltoLato, (i32)inVista(i));
            }
            const bool inT = inTappa(i);
            bool toccaTraffico = false;
            for (size_t k = 0; k < g.sprites_.size() && k < g.spritesFonte_.size(); ++k) {
                if (g.spritesFonte_[k] >= 0) continue; // solo traffico
                const SpriteInstance& t = g.sprites_[k];
                const f32 dz = std::abs(r.progressoTappa - t.worldZ);
                const f32 dx = std::abs(r.x - t.worldX);
                if (dz < 400.0f && dx < 200.0f) { toccaTraffico = true; break; }
            }
            if (inT && toccaTraffico) ++c.frameTraffico;
            if (inT && toccaTraffico && !inTraffico[i]) {
                ++c.traffico;
                c.trafficoVista += inVista(i);
                if (dettaglio) std::fprintf(uscita, "TRAFFICO seme %u %s f%d rivale %d x %.0f z %.0f vista %d\n", seme, scelte, f, i, r.x, r.progressoTappa, (i32)inVista(i));
            }
            inTraffico[i] = inT && toccaTraffico;
            for (i32 j = 0; j < i; ++j) {
                const Game::Rivale& q = g.rivali_[j];
                const f32 dz = std::abs(r.progressoTappa - q.progressoTappa), dx = std::abs(g.scartoX(r, q)); // come si disegnano, rami del bivio compresi
                const bool insieme = inTappa(i) && inTappa(j), vista = insieme && inVista(i) && inVista(j);
                const bool d = insieme && dz < 400.0f && dx < 200.0f, a = insieme && dz < 750.0f && dx < 250.0f;
                c.frameDentro += d;
                if (d && !dentro[i][j]) {
                    ++c.dentro;
                    c.dentroVista += vista;
                    c.dentroDopoVia += f > 600;
                    if (dettaglio) std::fprintf(uscita, "DENTRO seme %u %s f%d rivali %d-%d dz %.0f dx %.0f vista %d\n", seme, scelte, f, i, j, dz, dx, (i32)vista);
                }
                if (a && !affianca[i][j]) { ++c.affianca; c.affiancaVista += vista; }
                dentro[i][j] = d;
                affianca[i][j] = a;
            }
        }
    }
    // quale rivale vince (tempo arrivo piu' basso tra i rivali; -1 = non arrivato)
    i32 vincitore = -1;
    f32 tempoVincitore = 1e30f;
    for (i32 i = 0; i < N; ++i) {
        const f32 t = g.rivali_[i].tempoArrivoS;
        if (t >= 0.0f && t < tempoVincitore) { tempoVincitore = t; vincitore = i; }
    }
    if (vincitore >= 0) { ++c.vittorie[vincitore]; ++c.gareConVincitore; }
    return true;
}

f32 mediana(std::vector<f32> v) {
    if (v.empty()) return 0.0f;
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}

} // namespace

int main(int argc, char** argv) {
    if (std::FILE* f = fdopen(dup(1), "w")) { uscita = f; std::setvbuf(uscita, nullptr, _IOLBF, 0); }
    if (!std::freopen("/dev/null", "w", stdout)) return 1;
    i32 semeDa = 1, semeA = 10;
    if (argc > 1) {
        const char* a1 = argv[1];
        const char* trattino = std::strchr(a1, '-');
        if (trattino) { semeDa = std::max(1, std::atoi(a1)); semeA = std::max(semeDa, std::atoi(trattino + 1)); }
        else { semeA = std::max(1, std::atoi(a1)); }
    }
    const bool dettaglio = argc > 2 && std::atoi(argv[2]) != 0;
    const bool urtiLeggibili = argc > 3 && std::atoi(argv[3]) != 0; // V51 U4a: 1=chiave on
    const bool urtiASchermo = argc > 4 && std::atoi(argv[4]) != 0;  // V51 U4b: 1=chiave on
    const bool urtiTraRivali = argc > 6 && std::atoi(argv[6]) != 0; // V52 S1: 1=chiave on
    if (argc > 5 && std::atoi(argv[5]) != 0) { // solo rivali fra loro
        ContoRivali c;
        for (i32 s = semeDa; s <= semeA; ++s)
            for (const char* scelte : {"SS", "SD", "DS", "DD"})
                if (!correRivali((u32)s, scelte, dettaglio, urtiTraRivali, c)) {
                    std::fprintf(uscita, "misura_urti: FALLITO, gara non avviata (lanciare dalla radice sglavinated_src)\n");
                    return 1;
                }
        std::fprintf(uscita, "\nmisura_urti rivali: %d gare semi %d-%d (urti_tra_rivali=%s)\n", (semeA - semeDa + 1) * 4, semeDa, semeA, urtiTraRivali ? "ON" : "OFF");
        std::fprintf(uscita, "auto una dentro l'altra  %d episodi (%d in vista, %d dopo i primi 10 s), %d frame\n", c.dentro, c.dentroVista, c.dentroDopoVia, c.frameDentro);
        std::fprintf(uscita, "contatti di fianco       %d (%d in vista)\n", c.affianca, c.affiancaVista);
        std::fprintf(uscita, "auto prese a botte       %d (%d in vista)\n", c.botte, c.botteVista);
        std::fprintf(uscita, "salti indietro           %d frame (%d in vista, %d dopo i primi 10 s), il piu' lungo %.0f unita'\n", c.salti, c.saltiVista, c.saltiDopoVia, c.saltoMax);
        std::fprintf(uscita, "salti di lato (>60)      %d frame (%d in vista), il piu' lungo %.0f unita'\n", c.saltiLato, c.saltiLatoVista, c.saltoLatoMax);
        std::fprintf(uscita, "incidenti dei rivali     %d (%d in vista)\n", c.incidenti, c.incidentiVista);
        std::fprintf(uscita, "attraversa traffico      %d episodi (%d in vista), %d frame\n", c.traffico, c.trafficoVista, c.frameTraffico);
        std::fprintf(uscita, "fermi oltre 5 s          %d episodi (%d in vista)\n", c.fermi, c.fermiVista);
        i32 maxV = 0, chiMax = -1;
        for (i32 i = 0; i < 12; ++i) if (c.vittorie[i] > maxV) { maxV = c.vittorie[i]; chiMax = i; }
        std::fprintf(uscita, "rivale che vince di piu' %d/%d gare (rivale %d); gare con vincitore %d\n", maxV, (semeA - semeDa + 1) * 4, chiMax, c.gareConVincitore);
        for (i32 i = 0; i < 12; ++i)
            if (c.vittorie[i] > 0) std::fprintf(uscita, "  rivale %d: %d vittorie\n", i, c.vittorie[i]);
        return 0;
    }
    std::map<std::string, Conto> conti;
    for (i32 s = semeDa; s <= semeA; ++s)
        for (const char* scelte : {"SS", "SD", "DS", "DD"})
            if (!correGara((u32)s, scelte, dettaglio, urtiLeggibili, urtiASchermo, conti)) {
                std::fprintf(uscita, "misura_urti: FALLITO, gara non avviata (lanciare dalla radice sglavinated_src)\n");
                return 1;
            }
    std::fprintf(uscita, "\nmisura_urti: %d gare semi %d-%d (urti_leggibili=%s, urti_a_schermo=%s)\n", (semeA - semeDa + 1) * 4,
                semeDa, semeA, urtiLeggibili ? "ON" : "OFF", urtiASchermo ? "ON" : "OFF");
    std::fprintf(uscita, "%-34s %6s %14s %14s %14s %14s\n", "tipo", "urti", "senza contatto", "spazio med px", "errore med px",
                "err vecchio px");
    for (const auto& [nome, c] : conti) {
        if (c.spazi.empty())
            std::fprintf(uscita, "%-34s %6d %14s %14s %14s %14s\n", nome.c_str(), c.n, "-", "-", "-", "-");
        else
            std::fprintf(uscita, "%-34s %6d %14d %14.0f %14.0f %14.0f\n", nome.c_str(), c.n, c.vuoti, mediana(c.spazi),
                        mediana(c.errori), mediana(c.erroriVecchio));
    }
    return 0;
}
