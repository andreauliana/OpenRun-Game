// SPDX-License-Identifier: MIT
// Misura gara — la corsa regge in tutti i casi? (Andrea 30/12: "controllare il
// tragitto e le modalita' di gara ... che il motore funzioni bene tra tutte le
// casistiche"). Gioca gare intere con guidatori diversi e segnala quello che non
// torna. Solo misura: nessun test ctest, nessun file scritto, gioco invariato.
//
// Uso (dalla radice sglavinated_src):
//   misura_gara corsa   [semi] [guida] [dettaglio]   gara a tappe, 4 percorsi
//   misura_gara singola [semi] [guida] [dettaglio]   corsa singola, 6 livelli
//   misura_gara rivali  [semi]                       tempi dei concorrenti per tappa, sparizioni
//   misura_gara fianco  [semi] [dettaglio]           botta di fianco ai concorrenti
//   misura_gara rientro [passo]                      da fermo nell'erba si torna sempre in strada?
//   misura_gara seconda [semi]                       la seconda gara e' uguale alla prima?
// semi = quanti (4 = da 1 a 4) oppure quali (21-24 = solo quei quattro).
// In fondo a ogni comando: +chiave o -chiave accende o spegne una chiave di
// config.json solo in questa prova (es. misura_gara fianco 8 -urti_rivali).
// guida = tutte (default) oppure una di: pulita tasti distratta lenta freni
//   avanti destra sinistra caso ferma
// dettaglio = 1 stampa una riga per ogni anomalia: seme, percorso, fotogramma, tappa, z
// Exit code: 0 nessuna anomalia | 2 anomalie da guardare | 1 gara non avviata o uso errato.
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

const char* const GUIDE[] = {"pulita", "tasti", "distratta", "lenta", "freni", "avanti", "destra", "sinistra", "caso", "ferma"};
const char* const PERCORSI[] = {"SS", "SD", "DS", "DD"};
constexpr i32 FRAME_MAX = 60 * 400;
std::FILE* uscita = stdout; // il referto; i messaggi di caricamento del gioco vanno a vuoto
i32 semeDa = 1;             // primo seme (con "21-24" si provano solo quelli)
std::string radiceProva;    // copia dei dati col config.json cambiato da +chiave / -chiave, vuota = quelli del repo

// "+chiave" accende e "-chiave" spegne una chiave di config.json solo in questa
// prova: i dati veri sono collegati in una cartella temporanea, il repo non si tocca.
bool preparaChiavi(const std::vector<std::string>& chiavi) {
    namespace fs = std::filesystem;
    const fs::path veri = fs::absolute("motore_nuovo/dati");
    std::ifstream in(veri / "config.json");
    std::stringstream testo;
    testo << in.rdbuf();
    std::string cfg = testo.str();
    if (cfg.empty()) return false;
    for (const std::string& c : chiavi) {
        const std::string nome = "\"" + c.substr(1) + "\"", valore = c[0] == '+' ? "true" : "false";
        const size_t k = cfg.find(nome);
        if (k == std::string::npos) cfg.insert(cfg.find('{') + 1, "\n  " + nome + ": " + valore + ",");
        else {
            const size_t da = cfg.find(':', k) + 1;
            cfg.replace(da, cfg.find_first_of(",\n}", da) - da, " " + valore);
        }
    }
    const fs::path radice = fs::temp_directory_path() / ("misura_gara_" + std::to_string(getpid()));
    fs::create_directories(radice / "motore_nuovo/dati");
    for (const auto& voce : fs::directory_iterator(veri))
        if (voce.path().filename() != "config.json") fs::create_symlink(voce.path(), radice / "motore_nuovo/dati" / voce.path().filename());
    std::ofstream(radice / "motore_nuovo/dati/config.json") << cfg;
    radiceProva = radice.string();
    fs::current_path(radice); // il gioco legge i dati dalla cartella corrente
    return true;
}

void caricaAuto(Game& g) {
    const std::string radice = "motore_nuovo/dati/sprite_raw/";
    std::vector<Sprite> rivali, traffico;
    for (const char* c : {"rosso", "azzurro", "giallo", "verde", "bianco", "arancio", "viola"})
        if (Sprite s = caricaSpriteRaw(radice + "rivali/auto_rivale_" + c + "_retro.sglraw"); s.width > 0) rivali.push_back(std::move(s));
    for (const char* c : {"utilitaria_bianca", "furgone_grigio", "berlina_blu", "camioncino_beige"})
        if (Sprite s = caricaSpriteRaw(radice + "traffico/traffico_" + c + "_retro.sglraw"); s.width > 0) traffico.push_back(std::move(s));
    g.setRivaliSprites(std::move(rivali));
    g.setTrafficoSprites(std::move(traffico));
}

// Un guidatore. Chi sceglie la strada al bivio lo fa sempre, tranne avanti,
// destra, sinistra, caso e ferma: li' si vede cosa decide il gioco da solo.
struct Guidatore {
    std::string tipo;
    u32 seme = 1;
    const char* scelte = "SS";
    i32 bivio = 0; // quanti bivi gia' passati
    u32 casoStato = 1;
    u64 casoTasti = Pad::A;
    i32 casoFino = 0;

    u32 caso() { casoStato ^= casoStato << 13; casoStato ^= casoStato >> 17; casoStato ^= casoStato << 5; return casoStato; }

    Pad guida(const Game& g, i32 f) {
        const GameState& s = g.state();
        Pad p{};
        if (tipo == "ferma") { if (f > 600) p.held = Pad::A; } // 10 s fermo, poi solo gas
        else p.held = Pad::A;
        if (tipo == "avanti" || tipo == "ferma") return p;
        if (tipo == "destra") { p.held |= Pad::Right; return p; }
        if (tipo == "sinistra") { p.held |= Pad::Left; return p; }
        if (tipo == "caso") {
            if (f >= casoFino) {
                static constexpr u64 T[] = {Pad::A, Pad::A | Pad::Left, Pad::A | Pad::Right, Pad::B, 0, Pad::B | Pad::Left, Pad::Right, Pad::A, Pad::A | Pad::B};
                casoTasti = T[caso() % 9];
                casoFino = f + 6 + (i32)(caso() % 50);
            }
            p.held = casoTasti;
            return p;
        }
        const bool scelta = g.road_.bivioAttivo() && s.latoBivio == 0 && s.playerZ > g.road_.bivioInizioZ();
        f32 obiettivo = g.player_.centroCorsia;
        if (scelta) obiettivo = (scelte[bivio % 2] == 'S' ? -1.0f : 1.0f) * Road::BIVIO_DIST;
        else if (tipo == "distratta") obiettivo += 450.0f * std::sin((f32)f * 0.011f + (f32)seme);
        const f32 centro = obiettivo;
        for (size_t k = 0; f > 0 && k < g.sprites_.size(); ++k) { // traffico e avversari davanti (al primo fotogramma non ci sono ancora)
            if (tipo == "distratta" && ((size_t)(f / 240) + k + seme) % 3 == 0) continue;
            const SpriteInstance& t = g.sprites_[k];
            const f32 dz = t.worldZ - s.playerZ;
            if (dz > 0.0f && dz < 6000.0f && std::abs(t.worldX - obiettivo) < 380.0f)
                obiettivo = t.worldX + (t.worldX > centro ? -520.0f : 520.0f);
        }
        // Alza il piede dove la curva non si tiene (curve_impegnative).
        const f32 curva = std::max(std::abs(g.road_.curvaAt(s.playerZ + 2500.0f)), std::abs(g.road_.curvaAt(s.playerZ + 6000.0f)));
        const f32 v = s.playerSpeed / g.player_.maxSpeed();
        f32 limite = curva > 0.5f ? 1.0f - 0.6f * (curva - 0.5f) : 1.1f;
        if (tipo == "lenta") limite = 0.45f;
        if (tipo != "distratta" && v > limite) p.held &= ~(u64)Pad::A;
        if (tipo == "freni" && (f / 45) % 6 == 0) p.held = Pad::B;
        const f32 errore = (obiettivo - s.playerX) / 250.0f + g.road_.curvaAt(s.playerZ + 3000.0f) * 0.9f;
        if (tipo == "tasti" || tipo == "distratta") {
            if (errore > 0.35f) p.held |= Pad::Right;
            else if (errore < -0.35f) p.held |= Pad::Left;
        } else {
            // Come il runner: oltre meta' corsa la levetta vale anche come tasto.
            p.axisLX = std::clamp(errore, -1.0f, 1.0f);
            if (p.axisLX > 0.5f) p.held |= Pad::Right;
            else if (p.axisLX < -0.5f) p.held |= Pad::Left;
        }
        return p;
    }
};

struct Referto { // anomalie contate per nome
    std::map<std::string, i32> n;
    std::map<std::string, std::string> primo;
    bool dettaglio = false;
    std::string chi; // seme, percorso, guida
    const Game* g = nullptr;
    void segna(const char* nome, i32 f, const char* extra = "") {
        char riga[260];
        std::snprintf(riga, sizeof(riga), "%s f%d %s z %.0f x %.0f v %.0f %s", chi.c_str(), f, g->tappaId_.c_str(), g->player_.z,
                      g->player_.x - g->player_.centroCorsia, g->player_.speed, extra);
        if (n[nome]++ == 0) primo[nome] = riga;
        if (dettaglio) std::fprintf(uscita, "ANOMALIA %s: %s\n", nome, riga);
    }
};

struct Esito {
    i32 gare = 0, arrivi = 0, scaduti = 0, urti = 0, cigli = 0, ribaltate = 0;
    f32 restoMin = 1e9f, tempo = 0.0f, posizione = 0.0f, fuori = 0.0f;
    i32 frame = 0;
};

// Una gara intera, un controllo per fotogramma.
bool corri(const std::string& tipo, u32 seme, const char* scelte, const std::string& livello, Referto& r, Esito& e) {
    Game g(seme);
    caricaAuto(g);
    if (!(livello.empty() ? g.avviaGara() : g.avviaGara("motore_nuovo/dati/percorso_gara.json", true, livello))) return false;
    Guidatore pilota{tipo, seme, scelte};
    pilota.casoStato = seme * 2654435761u | 1u;
    r.g = &g;
    r.chi = "seme " + std::to_string(seme) + " " + (livello.empty() ? scelte : livello.c_str()) + " " + tipo;
    if (!livello.empty() && g.tappaId_ != livello) r.segna("livello sbagliato alla partenza", 0);
    const f32 punta = g.player_.maxSpeed();
    const f32 passoMax = punta * 60.0f; // tetto largo: oltre, l'auto e' saltata avanti
    i32 tappa = 1, fermoDa = 0, erbaDa = 0, neroDa = 0;
    std::string tappaPrec = g.tappaId_;
    i32 latoPrec = 0;
    f32 zPrec = g.player_.z, xPrec = g.player_.x, vPrec = 0.0f, restoPrec = g.tempoResiduoS();
    i32 rivFermo[Game::RIVALI] = {};
    f32 rivProg[Game::RIVALI] = {};
    for (i32 i = 0; i < Game::RIVALI; ++i) rivProg[i] = g.rivali_[i].progresso;
    bool ribaltata = false;
    i32 f = 0;
    for (; f < FRAME_MAX && !g.state().arrivo && !g.state().tempoScaduto; ++f) {
        const Pad p = pilota.guida(g, f);
        g.setInput(p);
        const bool volava = g.playerFlipping_;
        g.update();
        const f32 v = g.player_.speed, x = g.player_.x, z = g.player_.z;
        if (!std::isfinite(v) || !std::isfinite(x) || !std::isfinite(z)) { r.segna("numero non valido", f); break; }
        if (v < 0.0f || v > punta * 1.15f) r.segna("velocita' fuori scala", f);
        const bool cambio = g.state().tappa != tappa;
        if (cambio) {
            // Il ramo scelto porta alla tappa giusta dell'albero.
            const Game::Tappa* t = g.trovaTappa(tappaPrec);
            const std::string attesa = !t ? "" : latoPrec < 0 ? t->sinistra : t->destra;
            if (g.tappaId_ != attesa) r.segna("tappa diversa dal ramo scelto", f, attesa.c_str());
            if (latoPrec == 0) r.segna("tappa cambiata senza scelta", f);
            if (tipo != "avanti" && tipo != "destra" && tipo != "sinistra" && tipo != "caso" && tipo != "ferma" &&
                latoPrec != (scelte[pilota.bivio % 2] == 'S' ? -1 : 1))
                r.segna("il bivio ha scelto l'altro ramo", f);
            if (g.state().tappa != tappa + 1) r.segna("tappa saltata", f);
            if (g.tempoResiduoS() <= restoPrec) r.segna("nessun tempo extra al checkpoint", f);
            tappa = g.state().tappa;
            ++pilota.bivio;
        } else {
            if (z < zPrec - 1.0f && !g.state().arrivo) r.segna("auto tornata indietro", f);
            if (z > zPrec + passoMax) r.segna("auto saltata avanti", f);
            if (g.tempoResiduoS() > restoPrec + 0.01f) r.segna("tempo cresciuto da solo", f);
            // Quando il bivio si chiude il centro della strada diventa il ramo scelto.
            // Una botta (velocita' che crolla in un fotogramma) sposta di lato: li' lo scatto e' giusto.
            if (!volava && !g.playerFlipping_ && g.latoBivio_ == latoPrec && v > 0.8f * vPrec && std::abs(x - xPrec) > 90.0f) {
                char b[40]; std::snprintf(b, sizeof(b), "dx %.0f", x - xPrec);
                r.segna("scatto di lato", f, b);
            }
        }
        // Gas premuto e auto ferma: bloccata contro qualcosa.
        const bool gas = (p.held & Pad::A) && !(p.held & Pad::B);
        fermoDa = gas && v < 0.05f * punta ? fermoDa + 1 : 0;
        if (fermoDa == 60 * 6) r.segna("gas premuto e auto ferma da 6 s", f);
        erbaDa = g.player_.offroad ? erbaDa + 1 : 0;
        const bool guida = tipo != "avanti" && tipo != "destra" && tipo != "sinistra" && tipo != "caso" && tipo != "ferma"; // gli altri non cercano la strada
        if (erbaDa == 60 * 15 && guida) r.segna("fuori strada da 15 s", f);
        if (g.playerFlipping_ && !ribaltata) ++e.ribaltate;
        ribaltata = g.playerFlipping_;
        const i32 pos = g.posizioneGiocatore();
        if (pos < 1 || pos > Game::RIVALI + 1) r.segna("posizione fuori scala", f);
        for (i32 i = 0; i < Game::RIVALI; ++i) {
            const Game::Rivale& q = g.rivali_[i];
            if (!std::isfinite(q.x) || !std::isfinite(q.progresso)) { r.segna("rivale: numero non valido", f); break; }
            if (q.progresso < rivProg[i] - 60.0f) r.segna("rivale tornato indietro", f);
            rivFermo[i] = q.tempoArrivoS < 0.0f && f > 300 && q.progresso - rivProg[i] < 0.03f * punta ? rivFermo[i] + 1 : 0;
            if (rivFermo[i] == 60 * 6) r.segna("rivale fermo da 6 s", f, std::to_string(i).c_str());
            rivProg[i] = q.progresso;
        }
        // Lo schermo non deve mai restare vuoto (un colore solo su quasi tutto).
        if (f % 30 == 0) {
            g.render();
            const u32* px = g.fb().data();
            std::map<u32, i32> colori;
            for (i32 k = 0; k < Framebuffer::WIDTH * Framebuffer::HEIGHT; k += 7) ++colori[px[k]];
            i32 max = 0, tot = 0;
            for (const auto& [c, n] : colori) { max = std::max(max, n); tot += n; }
            neroDa = max > tot * 85 / 100 ? neroDa + 1 : 0;
            if (neroDa == 2) r.segna("schermo quasi vuoto", f);
        }
        ++e.frame;
        e.fuori += g.player_.offroad ? 1.0f : 0.0f;
        zPrec = z; xPrec = x; vPrec = v;
        restoPrec = g.tempoResiduoS();
        tappaPrec = g.tappaId_;
        latoPrec = g.latoBivio_;
    }
    if (f >= FRAME_MAX) r.segna("gara mai finita", f);
    ++e.gare;
    e.urti += g.urtiGara_;
    e.cigli += g.toccateCiglio_;
    if (g.state().arrivo) {
        ++e.arrivi;
        e.tempo += g.tempoTotaleS();
        e.restoMin = std::min(e.restoMin, g.tempoResiduoS());
        // Classifica: ordinata, tutti presenti, posizione dell'HUD uguale al posto in tabella.
        const auto& c = g.classificaArrivo();
        if ((i32)c.size() != Game::RIVALI + 1) r.segna("classifica incompleta", f);
        i32 posto = 0;
        for (size_t k = 0; k < c.size(); ++k) {
            if (k && c[k].tempoS < c[k - 1].tempoS) r.segna("classifica non ordinata", f);
            if (c[k].giocatore) posto = (i32)k + 1;
        }
        e.posizione += (f32)posto;
        if (posto != g.state().posizione) {
            char b[48]; std::snprintf(b, sizeof(b), "HUD %d classifica %d", g.state().posizione, posto);
            r.segna("posizione diversa dalla classifica", f, b);
        }
    } else if (g.state().tempoScaduto) ++e.scaduti;
    return true;
}

i32 prova(bool singola, i32 semi, const std::string& quale, bool dettaglio) {
    Referto r;
    r.dettaglio = dettaglio;
    std::vector<std::string> livelli{""};
    if (singola) { Game g(1); livelli = g.elencoTappe(); }
    std::fprintf(uscita, "%-10s %-14s %5s %7s %7s %7s %6s %5s %5s %6s %6s\n", "guida", "caso", "gare", "arrivi", "tempo", "resto", "posto", "urti", "ciglio", "ribalt", "fuori");
    bool trovata = false;
    for (const char* tipo : GUIDE) {
        if (quale != "tutte" && quale != tipo) continue;
        trovata = true;
        for (const std::string& liv : livelli)
            for (const char* sc : PERCORSI) {
                if (singola && std::strcmp(sc, "SS") != 0) continue; // senza bivi il percorso non conta
                Esito e;
                for (i32 s = semeDa; s <= semi; ++s)
                    if (!corri(tipo, (u32)s, sc, liv, r, e)) { std::fprintf(uscita, "misura_gara: FALLITO, gara non avviata (lanciare dalla radice sglavinated_src)\n"); return 1; }
                const f32 a = (f32)std::max(1, e.arrivi), n = (f32)e.gare;
                std::fprintf(uscita, "%-10s %-14s %5d %7d ", tipo, singola ? liv.c_str() : sc, e.gare, e.arrivi);
                if (e.arrivi) std::fprintf(uscita, "%6.0fs %6.0fs %6.1f ", e.tempo / a, e.restoMin, e.posizione / a);
                else std::fprintf(uscita, "%7s %7s %6s ", "-", "-", "-");
                std::fprintf(uscita, "%5.1f %5.1f %6.1f %5.0f%%\n", (f32)e.urti / n, (f32)e.cigli / n, (f32)e.ribaltate / n, 100.0f * e.fuori / (f32)std::max(1, e.frame));
            }
    }
    if (!trovata) { std::fprintf(uscita, "misura_gara: guida sconosciuta\n"); return 1; }
    std::fprintf(uscita, "(tempo e posto = media di chi arriva; resto = tempo rimasto nel caso peggiore; urti, ciglio, ribalt = a gara)\n\n");
    if (r.n.empty()) { std::fprintf(uscita, "Anomalie: nessuna\n"); return 0; }
    std::fprintf(uscita, "Anomalie:\n");
    for (const auto& [nome, n] : r.n) std::fprintf(uscita, "  %5d  %-36s primo caso: %s\n", n, nome.c_str(), r.primo[nome].c_str());
    return 2;
}

// Tempi dei concorrenti: chi corre su un'altra strada deve metterci quanto chi
// si vede. E nessuno deve sparire mentre e' in vista, nemmeno al bivio.
i32 provaRivali(i32 semi) {
    struct Tempi { std::vector<f32> insieme, altrove, giocatore; };
    std::map<std::string, Tempi> tappe;
    std::map<std::string, std::vector<f32>> totali; // per percorso
    i32 gare = 0, sparizioni = 0, sparizioniBivio = 0, comparse = 0, strappi = 0;
    std::string primoSparito, primoComparso, primoStrappo;
    i32 posti[Game::RIVALI + 2] = {};
    f32 distacco = 0.0f; i32 nDistacco = 0;
    for (i32 seme = semeDa; seme <= semi; ++seme)
        for (const char* sc : PERCORSI) {
            Game g((u32)seme);
            caricaAuto(g);
            if (!g.avviaGara()) { std::fprintf(uscita, "misura_gara: FALLITO, gara non avviata (lanciare dalla radice sglavinated_src)\n"); return 1; }
            Guidatore pilota{"pulita", (u32)seme, sc};
            i32 tappa = 1;
            f32 inizioMio = 0.0f;
            std::string mia = g.tappaId_;
            struct { i32 passo = 0; f32 da = 0.0f; i32 vicino = 0, frame = 0; bool visto = false; f32 dz = 0.0f, dx = 0.0f, progresso = 0.0f, velocita = 0.0f; } q[Game::RIVALI];
            for (i32 f = 0; f < FRAME_MAX && !g.state().arrivo && !g.state().tempoScaduto; ++f) {
                g.setInput(pilota.guida(g, f));
                const bool stessaTappa = [&] { const std::string prima = g.tappaId_; g.update(); return prima == g.tappaId_; }();
                const f32 t = g.tempoTotaleS();
                if (g.state().tappa != tappa) {
                    tappe[mia].giocatore.push_back(t - inizioMio);
                    inizioMio = t; mia = g.tappaId_; tappa = g.state().tappa; ++pilota.bivio;
                }
                const i32 qui = g.indiceTappa(g.tappaId_);
                std::array<bool, Game::RIVALI> ora{};
                std::array<f32, Game::RIVALI> dz{}, dx{};
                for (size_t k = 0; k < g.sprites_.size() && k < g.spritesFonte_.size(); ++k) {
                    const i32 i = g.spritesFonte_[k];
                    if (i < 0 || i >= Game::RIVALI) continue;
                    ora[i] = true;
                    dz[i] = g.sprites_[k].worldZ - g.road_.playerZ;
                    dx[i] = g.sprites_[k].worldX - g.player_.x;
                }
                for (i32 i = 0; i < Game::RIVALI; ++i) {
                    const Game::Rivale& r = g.rivali_[i];
                    // In vista: davanti all'auto e dentro lo schermo (il piu' lontano e' un puntino).
                    const auto dentro = [&](f32 z, f32 x) { return z > 1300.0f && z < 25000.0f && std::abs(x) * Road::DEPTH / z < 1.0f; };
                    char b[160];
                    if (q[i].visto && !ora[i] && dentro(q[i].dz, q[i].dx)) {
                        const bool bivio = g.road_.bivioAttivo() && g.player_.z > g.road_.bivioInizioZ() - 30000.0f;
                        std::snprintf(b, sizeof(b), "seme %d %s f%d %s rivale %d a %.0f unita', di lato %.0f%s", seme, sc, f, g.tappaId_.c_str(), i, q[i].dz, q[i].dx, stessaTappa ? "" : " (cambio tappa)");
                        if (sparizioni++ == 0) primoSparito = b;
                        sparizioniBivio += bivio || !stessaTappa;
                    }
                    if (!q[i].visto && ora[i] && f > 60 && r.innestoS <= 0.0f && dentro(dz[i], dx[i]) && dz[i] < 15000.0f) { // innestoS: entra di lato dall'altra strada, e' voluto
                        std::snprintf(b, sizeof(b), "seme %d %s f%d %s rivale %d a %.0f unita'%s", seme, sc, f, g.tappaId_.c_str(), i, dz[i], stessaTappa ? "" : " (cambio tappa)");
                        if (comparse++ == 0) primoComparso = b;
                    }
                    // Accanto al giocatore nessuno resta indietro di colpo: in un fotogramma si fa quasi tutto il proprio passo.
                    const f32 fatto = r.progresso - q[i].progresso, atteso = std::min(q[i].velocita, r.passo) / (f32)g.frequenzaHz_;
                    if (stessaTappa && f > 300 && r.tempoArrivoS < 0.0f && std::abs(dz[i]) < 2500.0f && ora[i] && atteso > 100.0f && fatto < 0.5f * atteso) {
                        std::snprintf(b, sizeof(b), "seme %d %s f%d %s rivale %d a %.0f unita' ne fa %.0f invece di %.0f", seme, sc, f, g.tappaId_.c_str(), i, dz[i], fatto, atteso);
                        if (strappi++ == 0) primoStrappo = b;
                    }
                    q[i].progresso = r.progresso; q[i].velocita = r.passo;
                    q[i].visto = ora[i]; q[i].dz = dz[i]; q[i].dx = dx[i];
                    if (r.tempoArrivoS >= 0.0f && q[i].passo >= r.nPercorso) continue;
                    if (r.passoPercorso != q[i].passo || r.tempoArrivoS >= 0.0f) { // tappa finita
                        const std::string id = g.tappe_[(size_t)r.percorso[q[i].passo]].id;
                        const f32 quota = (f32)q[i].vicino / (f32)std::max(1, q[i].frame);
                        const f32 durata = (r.tempoArrivoS >= 0.0f ? r.tempoArrivoS : t) - q[i].da;
                        if (quota > 0.8f) tappe[id].insieme.push_back(durata);
                        else if (quota < 0.2f) tappe[id].altrove.push_back(durata);
                        q[i].da = t; q[i].vicino = q[i].frame = 0;
                        q[i].passo = r.tempoArrivoS >= 0.0f ? r.nPercorso : r.passoPercorso;
                    }
                    ++q[i].frame;
                    q[i].vicino += r.passoPercorso < r.nPercorso && r.percorso[r.passoPercorso] == qui;
                }
            }
            ++gare;
            if (!g.state().arrivo) continue;
            tappe[mia].giocatore.push_back(g.tempoTotaleS() - inizioMio);
            const auto& c = g.classificaArrivo();
            for (size_t k = 0; k < c.size(); ++k) if (c[k].giocatore) ++posti[k + 1];
            if (c.size() > 1) { distacco += c.back().tempoS - c.front().tempoS; ++nDistacco; }
            for (i32 i = 0; i < Game::RIVALI; ++i) {
                const Game::Rivale& r = g.rivali_[i];
                std::string via;
                for (i32 k = 0; k + 1 < r.nPercorso; ++k) via += r.ramiPercorso[k] < 0 ? 'S' : 'D';
                for (const auto& voce : c)
                    if (!voce.giocatore && r.tempoArrivoS >= 0.0f && std::abs(voce.tempoS - r.tempoArrivoS) < 0.001f) { totali[via].push_back(r.tempoArrivoS); break; }
            }
        }
    const auto media = [](const std::vector<f32>& v) { f32 s = 0.0f; for (f32 x : v) s += x; return v.empty() ? 0.0f : s / (f32)v.size(); };
    std::fprintf(uscita, "\nmisura_gara rivali: %d gare\n%-16s %22s %22s %18s\n", gare, "secondi per tappa", "con il giocatore", "su un'altra strada", "giocatore pulito");
    for (const auto& [id, t] : tappe)
        std::fprintf(uscita, "%-16s %14.1f (%4zu) %15.1f (%4zu) %11.1f (%3zu)\n", id.c_str(), media(t.insieme), t.insieme.size(), media(t.altrove), t.altrove.size(), media(t.giocatore), t.giocatore.size());
    std::fprintf(uscita, "arrivo dei concorrenti per percorso:");
    for (const auto& [via, t] : totali) std::fprintf(uscita, "  %s %.1f s (%zu)", via.c_str(), media(t), t.size());
    std::fprintf(uscita, "\nposto del giocatore pulito:");
    for (i32 k = 1; k <= Game::RIVALI + 1; ++k) std::fprintf(uscita, " %d.=%d", k, posti[k]);
    std::fprintf(uscita, "\nfra primo e ultimo: %.1f s in media\n", nDistacco ? distacco / (f32)nDistacco : 0.0f);
    std::fprintf(uscita, "spariti in vista: %d (%d al bivio o al cambio tappa) %s\n", sparizioni, sparizioniBivio, primoSparito.c_str());
    std::fprintf(uscita, "comparsi di colpo: %d %s\n", comparse, primoComparso.c_str());
    std::fprintf(uscita, "rimasti indietro di colpo accanto al giocatore: %d %s\n", strappi, primoStrappo.c_str());
    return sparizioni || comparse || strappi ? 2 : 0;
}

// Botta di fianco: a ogni prova un concorrente viene messo accanto al giocatore
// (stessa velocita') e il giocatore gli sterza addosso. Si misura se il colpo
// parte, quanto si sposta l'altra auto, quanto perde e quanto resta in vista.
i32 provaFianco(i32 semi, bool dettaglio) {
    constexpr f32 V[] = {0.5f, 0.75f, 0.97f}, DZ[] = {700.0f, 850.0f, 1000.0f, 1150.0f, 1400.0f}, DX[] = {330.0f, 480.0f, 650.0f};
    struct Conto { i32 n = 0, colpi = 0, appoggi = 0, passate = 0, fuori = 0; f32 dopo = 0.0f, px = 0.0f, perde = 0.0f, perdo = 0.0f, vista = 0.0f; i32 scintille = 0, toccate = 0, lontano = 0; };
    std::map<std::string, Conto> perV, perDz, perDx, perCurva, tutto;
    std::vector<std::string> livelli;
    { Game g(1); livelli = g.elencoTappe(); }
    i32 giro = 0;
    for (i32 seme = semeDa; seme <= semi; ++seme)
        for (const std::string& liv : livelli) {
            Game g((u32)seme);
            caricaAuto(g);
            if (!g.avviaGara("motore_nuovo/dati/percorso_gara.json", true, liv)) { std::fprintf(uscita, "misura_gara: FALLITO, gara non avviata (lanciare dalla radice sglavinated_src)\n"); return 1; }
            Guidatore pilota{"pulita", (u32)seme, "SS"};
            i32 f = 0;
            const auto vai = [&](const Pad& p) { g.setInput(p); g.update(); g.render(); ++f; };
            // Il concorrente i come lo vede il motore degli urti (distanza e scarto di lato).
            const auto accanto = [&](i32 i, f32& dzq, f32& dxq) {
                for (size_t k = 0; k < g.sprites_.size() && k < g.spritesFonte_.size(); ++k)
                    if (g.spritesFonte_[k] == i) { dzq = g.sprites_[k].worldZ - g.road_.playerZ; dxq = g.dxUrto(g.sprites_[k]); return dzq > Game::URTO_Z_MIN && dzq < Game::URTO_Z_MAX; }
                return false;
            };
            // Dove si vede il concorrente i: px dal centro dell'auto del giocatore, 1e9 se non c'e'.
            const auto schermo = [&](i32 i) {
                for (size_t k = 0; k < g.sprites_.size() && k < g.spritesFonte_.size(); ++k) {
                    if (g.spritesFonte_[k] != i) continue;
                    const f32 dz = g.sprites_[k].worldZ - g.road_.playerZ;
                    if (dz < 300.0f) return 1e9f;
                    for (const Road::ProjectedSeg& p : g.ren_.projs_)
                        if (p.worldZ >= dz) return p.screenX + Road::DEPTH / dz * (f32)Framebuffer::WIDTH * 0.5f * g.sprites_[k].worldX - (f32)g.autoSchermoX_;
                }
                return 1e9f;
            };
            while (!g.state().arrivo && !g.state().tempoScaduto && f < FRAME_MAX) {
                for (i32 k = 0; k < 180; ++k) vai(pilota.guida(g, f)); // tre secondi di guida pulita fra una prova e l'altra
                if (g.state().arrivo || g.playerFlipping_ || g.player_.offroad || g.player_.z > (f32)g.road_.totalLength() - 60000.0f) {
                    if (g.player_.z > (f32)g.road_.totalLength() - 60000.0f) break;
                    continue;
                }
                const f32 v = V[giro % 3], dz = DZ[giro % 5], dxv = DX[(giro / 3) % 3];
                f32 lato = (giro / 2) % 2 ? 1.0f : -1.0f;
                ++giro;
                const f32 mioX = g.player_.x - g.player_.centroCorsia;
                if (std::abs(mioX + lato * dxv) > 640.0f) lato = -lato;
                const i32 i = giro % Game::RIVALI;
                Game::Rivale& r = g.rivali_[i];
                g.player_.speed = v * g.player_.maxSpeed();
                vai(pilota.guida(g, f));
                const f32 dt = 1.0f / (f32)g.frequenzaHz_;
                const f32 z = g.player_.z + dz + g.passoGiocatore_; // il concorrente si disegna dov'era prima del suo passo
                r.progresso += z - r.progressoTappa; // spostato accanto, in forma, senza incidenti in corso
                r.progressoTappa = z;
                r.tempoArrivoS = -1.0f; r.oltreArrivo = 0.0f; r.incidenteS = r.koS = r.sbandataS = r.erroreS = r.dannoS = r.spintaX = r.bottaS = 0.0f;
                if (r.dannoFattore != 1.0f) { r.passoMax *= r.dannoFattore; r.dannoFattore = 1.0f; }
                r.urti = 0; r.mostrato = true;
                r.x = r.xObiettivo = std::clamp(mioX + lato * dxv, -650.0f, 650.0f);
                r.passo = g.passoGiocatore_ / dt;
                const f32 passo0 = r.passo, mioV = g.player_.speed, curva = std::abs(g.road_.curvaAt(z));
                const i32 urti0 = r.urti;
                i32 colpo = -1, vista = 0;
                bool appoggio = false, passata = false, scintille = false, toccata = false, lontano = false;
                f32 dxPrima = 1e9f; // scarto di lato nel fotogramma prima, se era accanto
                f32 px0 = 0.0f, pxMax = 0.0f, vMin = 1e9f, mioMin = 1e9f;
                const i32 da = f;
                for (i32 k = 0; k < 210 && !g.state().arrivo; ++k) {
                    Pad p{};
                    p.held = Pad::A;
                    if (colpo < 0 && k < 90) p.held |= lato > 0.0f ? Pad::Right : Pad::Left;
                    else p = pilota.guida(g, f);
                    const f32 prima = schermo(i);
                    vai(p);
                    const f32 ora = schermo(i);
                    {
                        // Contatto vero: carrozzerie una sull'altra, o incrociate in questo fotogramma.
                        f32 zq = 0.0f, dxq = 0.0f;
                        const bool qui = accanto(i, zq, dxq) && !g.playerFlipping_ && !g.player_.offroad;
                        if (colpo < 0 && r.urti > urti0) lontano = dxPrima > 1e8f || std::abs(dxPrima) > g.larghezzaUrto() + 80.0f;
                        else if (colpo < 0 && qui && (std::abs(dxq) < g.larghezzaUrto() || (dxPrima < 1e8f && dxPrima * dxq < 0.0f))) toccata = true;
                        dxPrima = qui ? dxq : 1e9f;
                    }
                    if (colpo < 0 && r.urti > urti0) { colpo = k; px0 = prima; }
                    if (colpo < 0) {
                        f32 zq = 0.0f, dxq = 0.0f;
                        if (accanto(i, zq, dxq)) {
                            if (std::abs(dxq) < g.larghezzaUrto() + 8.0f) appoggio = true;
                            if (dxq * lato < -60.0f) passata = true;
                        }
                        if (k >= 90) break;
                        continue;
                    }
                    const i32 dopo = k - colpo;
                    if (dopo <= 30 && ora < 1e8f && px0 < 1e8f) pxMax = std::max(pxMax, std::abs(ora - px0));
                    if (dopo <= 60) { vMin = std::min(vMin, r.passo); mioMin = std::min(mioMin, g.player_.speed); }
                    if (dopo <= 120 && std::abs(ora) < 175.0f) ++vista;
                    if (g.scintilleRiv_[(size_t)i].t0 >= 0.0f && g.tempoGiocoS_ - g.scintilleRiv_[(size_t)i].t0 < 0.3f && std::abs(ora) < 175.0f) scintille = true;
                    if (dopo > 120) break;
                }
                char a[48];
                const auto conta = [&](Conto& c) {
                    ++c.n;
                    c.toccate += colpo >= 0 || toccata;
                    c.lontano += colpo >= 0 && lontano;
                    if (colpo >= 0) {
                        ++c.colpi; c.dopo += (f32)colpo * dt; c.px += pxMax; c.vista += (f32)vista * dt; c.scintille += scintille;
                        c.perde += 100.0f * (1.0f - vMin / std::max(1.0f, passo0)); c.perdo += 100.0f * (1.0f - mioMin / std::max(1.0f, mioV));
                        c.fuori += r.incidenteDaBotta;
                    } else if (passata) ++c.passate;
                    else if (appoggio) ++c.appoggi;
                };
                std::snprintf(a, sizeof(a), "velocita' %2.0f%%", 100.0f * v); conta(perV[a]);
                std::snprintf(a, sizeof(a), "avanti %4.0f", dz); conta(perDz[a]);
                std::snprintf(a, sizeof(a), "di lato %3.0f", dxv); conta(perDx[a]);
                conta(perCurva[curva > 0.2f ? "in curva" : "dritto"]);
                conta(tutto["tutte"]);
                if (dettaglio) std::fprintf(uscita, "PROVA seme %d %s f%d v %.2f avanti %.0f di lato %.0f curva %.2f: %s px %.0f vista %.1f s\n", seme, liv.c_str(), da, v, dz, lato * dxv, curva,
                                            colpo >= 0 ? "colpo" : passata ? "ATTRAVERSATA" : appoggio ? "solo appoggio" : "mancata", pxMax, (f32)vista * dt);
            }
        }
    std::fprintf(uscita, "\nmisura_gara fianco\n%-18s %6s %6s %8s %8s %8s %8s %9s %8s %8s %8s %9s\n", "caso", "prove", "colpi", "appoggio", "mancate", "travers.", "dopo s", "sposta px", "perde %", "perdo %", "in vista", "scintille");
    for (const auto* m : {&tutto, &perV, &perDz, &perDx, &perCurva})
        for (const auto& [nome, c] : *m) {
            const f32 n = (f32)std::max(1, c.colpi);
            std::fprintf(uscita, "%-18s %6d %5.0f%% %7.0f%% %7.0f%% %8d %8.2f %9.0f %8.0f %8.0f %7.1fs %8.0f%%\n", nome.c_str(), c.n, 100.0f * (f32)c.colpi / (f32)c.n, 100.0f * (f32)c.appoggi / (f32)c.n,
                         100.0f * (f32)(c.n - c.colpi - c.appoggi - c.passate) / (f32)c.n, c.passate, c.dopo / n, c.px / n, c.perde / n, c.perdo / n, c.vista / n, 100.0f * (f32)c.scintille / n);
        }
    std::fprintf(uscita, "(appoggio = le auto si toccano ma il colpo non parte; travers. = una passa dentro l'altra; dopo s = dallo sterzo al colpo;\n sposta px = quanto si vede spostare l'altra auto in mezzo secondo; in vista = nei 2 s dopo il colpo)\n");
    const Conto& t = tutto["tutte"];
    std::fprintf(uscita, "Solo le prove in cui le auto si toccano davvero: %d, colpi partiti %.0f%%, contatti senza colpo %d.\nColpi partiti con l'altra auto non ancora a contatto (o non accanto) il fotogramma prima: %d\n",
                 t.toccate, 100.0f * (f32)t.colpi / (f32)std::max(1, t.toccate), t.toccate - t.colpi, t.lontano);
    return t.passate ? 2 : 0;
}

// Auto ferma nell'erba, lungo tutti i livelli, da una parte e dall'altra: con
// gas e sterzo verso la strada si deve rientrare. passo = un punto ogni tante unita'.
i32 provaRientro(f32 passo) {
    i32 lenti = 0, prove = 0;
    std::fprintf(uscita, "\nmisura_gara rientro\n%-16s %6s %8s %8s %10s\n", "livello", "prove", "media s", "peggio s", "non torna");
    for (const char* liv : {"lv_01_neon", "lv_02_atomico", "lv_03_foglie", "lv_04_cromo", "lv_05_spray", "lv_06_desktop"}) {
        f32 somma = 0.0f, peggio = 0.0f; i32 n = 0, no = 0;
        std::vector<std::string> casi;
        for (f32 punto = 60000.0f;; punto += passo) {
            bool finito = false;
            for (const f32 lato : {-1.0f, 1.0f}) {
                Game g(1);
                caricaAuto(g);
                if (!g.avviaGara("motore_nuovo/dati/percorso_gara.json", true, liv)) return 1;
                Pad p;
                i32 f = 0;
                for (; f < 400; ++f) { g.setInput(p); g.update(); } // via del semaforo
                if (punto > (f32)g.road_.totalLength() - 60000.0f) { finito = true; break; }
                g.player_.z = punto; g.player_.speed = 0.0f; g.player_.x = g.player_.centroCorsia + lato * Player::OFFROAD_LIMIT * g.player_.larghezzaCorsia * 1.6f;
                i32 k = 0;
                for (; k < 60 * 12; ++k) {
                    const f32 rel = g.player_.x - g.player_.centroCorsia;
                    if (k > 0 && !g.playerFlipping_ && std::abs(rel) < Player::OFFROAD_LIMIT * g.player_.larghezzaCorsia * 0.7f) break;
                    p = Pad{}; p.held = Pad::A | (rel > 0.0f ? Pad::Left : Pad::Right);
                    g.setInput(p); g.update();
                }
                const f32 s = (f32)k / 60.0f;
                ++n; ++prove; somma += s; peggio = std::max(peggio, s);
                if (k >= 60 * 12) { ++no; char b[120]; std::snprintf(b, sizeof(b), "  NON TORNA %s z %.0f %s: x %.0f v %.0f", liv, punto, lato < 0 ? "da sinistra" : "da destra", g.player_.x - g.player_.centroCorsia, g.player_.speed); casi.push_back(b); }
            }
            if (finito) break;
        }
        lenti += no;
        std::fprintf(uscita, "%-16s %6d %8.1f %8.1f %10d\n", liv, n, somma / (f32)std::max(1, n), peggio, no);
        for (const std::string& c : casi) std::fprintf(uscita, "%s\n", c.c_str());
    }
    return lenti ? 2 : 0;
}

// Due gare di fila nella stessa partita: la seconda non deve portarsi dietro
// niente della prima (danni, fumo, tempo, velocita', concorrenti).
i32 provaSeconda(i32 semi) {
    i32 diverse = 0;
    std::fprintf(uscita, "\nmisura_gara seconda\n");
    for (i32 seme = semeDa; seme <= semi; ++seme)
        for (const char* prima : {"distratta", "avanti", "sinistra", "caso"}) {
            struct Fine { f32 tempo = 0.0f, z = 0.0f; i32 posto = 0; std::string tappa; };
            const auto gara = [&](Game& g, const std::string& tipo, i32 massimo) {
                Guidatore pilota{tipo, (u32)seme, "SD"};
                pilota.casoStato = (u32)seme * 2654435761u | 1u;
                i32 tappa = 1;
                for (i32 f = 0; f < massimo && !g.state().arrivo && !g.state().tempoScaduto; ++f) {
                    g.setInput(pilota.guida(g, f)); g.update();
                    if (g.state().tappa != tappa) { tappa = g.state().tappa; ++pilota.bivio; }
                }
                Fine e{g.tempoTotaleS(), g.player_.z, 0, g.tappaId_};
                for (const auto& v : g.classificaArrivo()) { ++e.posto; if (v.giocatore) break; }
                return e;
            };
            Game nuova((u32)seme), usata((u32)seme);
            caricaAuto(nuova); caricaAuto(usata);
            if (!nuova.avviaGara() || !usata.avviaGara()) return 1;
            gara(usata, prima, 60 * 45);
            if (!usata.avviaGara()) return 1;
            const Fine a = gara(nuova, "pulita", FRAME_MAX), b = gara(usata, "pulita", FRAME_MAX);
            const bool uguale = std::abs(a.tempo - b.tempo) < 0.001f && a.posto == b.posto && a.tappa == b.tappa;
            diverse += !uguale;
            std::fprintf(uscita, "seme %d dopo una gara '%s': prima %.2f s posto %d, seconda %.2f s posto %d  %s\n", seme, prima, a.tempo, a.posto, b.tempo, b.posto, uguale ? "uguale" : "DIVERSA");
        }
    return diverse ? 2 : 0;
}

} // namespace

int main(int argc, char** argv) {
    if (std::FILE* f = fdopen(dup(1), "w")) { uscita = f; std::setvbuf(uscita, nullptr, _IOLBF, 0); }
    if (!std::freopen("/dev/null", "w", stdout)) return 1;
    std::vector<std::string> arg, chiavi;
    for (i32 k = 1; k < argc; ++k) (argv[k][0] == '+' || argv[k][0] == '-' ? chiavi : arg).push_back(argv[k]);
    if (!chiavi.empty() && !preparaChiavi(chiavi)) { std::fprintf(uscita, "misura_gara: FALLITO, config.json non trovato (lanciare dalla radice sglavinated_src)\n"); return 1; }
    const auto parola = [&](size_t k, const char* base) { return k < arg.size() ? arg[k] : std::string(base); };
    const std::string cosa = parola(0, "corsa"), quanti = parola(1, "2"), quale = parola(2, "tutte");
    // Semi: "4" = da 1 a 4, "21-24" = solo quei quattro.
    const size_t trattino = quanti.find('-');
    if (trattino != std::string::npos) semeDa = std::max(1, std::atoi(quanti.c_str()));
    const i32 semi = std::max(semeDa, std::atoi(quanti.c_str() + (trattino == std::string::npos ? 0 : trattino + 1)));
    const auto gioca = [&]() -> i32 {
        if (cosa == "corsa" || cosa == "singola") return prova(cosa == "singola", semi, quale, parola(3, "0") != "0");
        if (cosa == "rivali") return provaRivali(semi);
        if (cosa == "fianco") return provaFianco(semi, parola(2, "0") != "0");
        if (cosa == "rientro") return provaRientro(arg.size() > 1 ? std::max(5000.0f, (f32)std::atof(quanti.c_str())) : 40000.0f);
        if (cosa == "seconda") return provaSeconda(semi);
        return -1;
    };
    const i32 esito = gioca();
    if (!radiceProva.empty()) { std::filesystem::current_path("/"); std::filesystem::remove_all(radiceProva); }
    if (esito >= 0) return esito;
    std::fprintf(uscita, "uso: misura_gara corsa|singola|rivali|fianco|rientro|seconda [semi] [guida] [dettaglio] [+chiave] [-chiave]\n");
    return 1;
}
