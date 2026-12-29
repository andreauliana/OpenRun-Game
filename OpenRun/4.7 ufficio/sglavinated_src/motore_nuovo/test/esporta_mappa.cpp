// SPDX-License-Identifier: MIT
// esporta_mappa.cpp — dove il gioco mette davvero strada, sponsor e
// decorazioni in ogni tappa (Andrea 27/12: mappa dei percorsi da annotare).
// Solo lettura: corre la gara intera con il pilota automatico, come
// prova_gate, e fotografa ogni tappa nel momento in cui viene caricata. Cosi'
// ci sono anche gli effetti del motore: cartelloni riempiti a caso, oggetti
// tolti agli incroci e in galleria, ingresso sfoltito, bivio, viale.
//
// Uso: esporta_mappa <file.json>   (dalla cartella sglavinated_src)
// Exit code: 0 ok | 1 una tappa non e' stata raggiunta | 4 cwd errata
#include "game/game.h"
#include "render/sprite_raw.h"
#include "runner/sponsor_loader.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace sgl;

namespace {

const std::string RAW = "motore_nuovo/dati/sprite_raw/scenari/";

struct SpriteNoto { std::string nome; Sprite sprite; };

bool uguali(const Sprite& a, const Sprite& b) {
    return a.width == b.width && a.height == b.height && a.pixels == b.pixels && a.palette == b.palette;
}

void aggiungiCartella(std::vector<SpriteNoto>& noti, const std::string& cartella) {
    std::vector<std::string> file;
    for (const auto& f : std::filesystem::directory_iterator(RAW + cartella))
        if (f.path().extension() == ".sglraw") file.push_back(f.path().stem().string());
    std::sort(file.begin(), file.end());
    for (const std::string& n : file) {
        Sprite s = caricaSpriteRaw(RAW + cartella + "/" + n + ".sglraw");
        if (s.width > 0) noti.push_back({cartella + "/" + n, std::move(s)});
    }
}

// Il gioco tiene solo puntatori agli sprite: il nome si ritrova dal disegno.
class Nomi {
public:
    explicit Nomi(const std::vector<SpriteNoto>& noti) : noti_(noti) {}
    const std::string& di(const Sprite* s) {
        auto it = visti_.find(s);
        if (it != visti_.end()) return it->second;
        std::string nome = "?";
        for (const SpriteNoto& n : noti_)
            if (uguali(n.sprite, *s)) { nome = n.nome; break; }
        return visti_.emplace(s, nome).first->second;
    }
private:
    const std::vector<SpriteNoto>& noti_;
    std::map<const Sprite*, std::string> visti_;
};

void scriviOggetti(std::ostream& o, const char* campo, const std::vector<SpriteInstance>& v, Nomi& nomi) {
    o << "\"" << campo << "\":[";
    bool primo = true;
    for (const SpriteInstance& s : v) {
        if (!s.sprite) continue; // gabbiani e pesci: disegnati dal codice
        o << (primo ? "" : ",") << "[" << s.worldZ << "," << s.worldX << ","
          << (f32)s.sprite->width * Renderer::SPRITE_WORLD_PX * s.scale << ",\"" << nomi.di(s.sprite) << "\"]";
        primo = false;
    }
    o << "]";
}

template <class F>
void scriviPerSegmento(std::ostream& o, const char* campo, const Road& road, F valore) {
    o << "\"" << campo << "\":[";
    for (size_t i = 0; i < road.segments().size(); ++i) o << (i ? "," : "") << valore(road.segments()[i]);
    o << "],";
}

std::string fotografa(const Game& game, const std::vector<SpriteNoto>& sponsor) {
    const std::string id = game.tappaCorrente();
    std::vector<SpriteNoto> noti = sponsor;
    aggiungiCartella(noti, id);
    aggiungiCartella(noti, "comuni");
    Nomi nomi(noti);
    const Road& road = game.road();
    std::ostringstream o;
    o << "{\"id\":\"" << id << "\",\"bivio\":" << (road.bivioAttivo() ? "true" : "false");
    if (road.bivioAttivo())
        o << ",\"bivio_inizio_z\":" << road.bivioInizioZ() << ",\"bivio_blocco_z\":" << road.bivioBloccoZ();
    o << ",";
    scriviPerSegmento(o, "curva", road, [](const RoadSegment& s) { return s.curve; });
    scriviPerSegmento(o, "quota", road, [](const RoadSegment& s) { return s.p1y; });
    scriviPerSegmento(o, "larghezza", road, [](const RoadSegment& s) { return s.larghezza; });
    scriviPerSegmento(o, "acqua", road, [](const RoadSegment& s) { return (int)s.acqua; });
    scriviPerSegmento(o, "sospeso", road, [](const RoadSegment& s) { return (int)s.sospeso; });
    scriviPerSegmento(o, "galleria", road, [](const RoadSegment& s) { return (int)s.galleria; });
    scriviPerSegmento(o, "portale", road, [](const RoadSegment& s) { return (int)s.portale; });
    o << "\"zona\":[";
    for (size_t i = 0; i < road.segments().size(); ++i)
        o << (i ? "," : "") << (int)game.zonaPaesaggioAt(((f32)i + 0.5f) * (f32)Road::SEG_LEN);
    o << "],\"incroci_z\":[";
    for (size_t i = 0; i < road.incroci().size(); ++i) o << (i ? "," : "") << road.incroci()[i];
    o << "],\"rotatorie_z\":[";
    for (size_t i = 0; i < game.rotatorieZ().size(); ++i) o << (i ? "," : "") << game.rotatorieZ()[i];
    o << "],\"viale_z\":[" << game.vialeDaZ() << "," << game.vialeFinoZ() << "],";
    scriviOggetti(o, "sponsor", game.cartelloni(), nomi); o << ",";
    scriviOggetti(o, "strada", game.oggettiStrada(), nomi); o << ",";
    scriviOggetti(o, "ponte", game.oggettiPonte(), nomi); o << ",";
    std::vector<SpriteInstance> viale = game.oggettiViale();
    viale.insert(viale.end(), game.oggettiBivioViale().begin(), game.oggettiBivioViale().end());
    scriviOggetti(o, "viale", viale, nomi); o << "}";
    return o.str();
}

// Corre la gara scegliendo i bivi (-1 sinistra, +1 destra) e fotografa le
// tappe che mancano ancora.
void corri(const std::vector<i32>& scelte, const std::vector<std::pair<std::string, Sprite>>& sprite,
           const std::vector<SpriteNoto>& sponsor, std::map<std::string, std::string>& tappe) {
    auto game = std::make_unique<Game>(20261015u); // stesso seme del runner
    game->setSponsorSprites(sprite);
    if (!game->avviaGara()) return;
    std::string ultima;
    size_t fatte = 0;
    for (i32 frame = 0; frame < 15000 && !game->state().arrivo; ++frame) {
        if (game->tappaCorrente() != ultima) {
            ultima = game->tappaCorrente();
            ++fatte;
            if (!tappe.count(ultima)) tappe[ultima] = fotografa(*game, sponsor);
            if (fatte > scelte.size()) return; // ultima tappa del giro
        }
        const GameState& s = game->state();
        const Road& road = game->road();
        f32 obiettivo = 0.0f;
        if (road.bivioAttivo() && s.latoBivio == 0 && s.playerZ > road.bivioInizioZ())
            obiettivo = (f32)scelte[fatte - 1] * Road::BIVIO_DIST;
        for (const SpriteInstance& t : game->traffico()) {
            const f32 dz = t.worldZ - s.playerZ;
            if (dz > 0.0f && dz < 5000.0f && std::abs(t.worldX - s.playerX) < 380.0f)
                obiettivo = t.worldX + (t.worldX > obiettivo ? -650.0f : 650.0f);
        }
        Pad pad;
        pad.held = (u64)Pad::A;
        if (s.playerX > obiettivo + 120.0f) pad.held |= (u64)Pad::Left;
        else if (s.playerX < obiettivo - 120.0f) pad.held |= (u64)Pad::Right;
        game->setInput(pad);
        game->update();
    }
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::printf("uso: esporta_mappa <file.json> (dalla cartella sglavinated_src)\n"); return 2; }
    if (!std::filesystem::exists("motore_nuovo/dati/percorso_gara.json")) {
        std::printf("FALLITO: dati non trovati. Lanciare dalla cartella sglavinated_src.\n");
        return 4;
    }
    const auto sprite = caricaSponsorSprite("GRAFICA/sponsor");
    std::vector<SpriteNoto> sponsor;
    for (const auto& s : sprite) sponsor.push_back({"sponsor/" + s.first, s.second});

    std::map<std::string, std::string> tappe;
    corri({-1, -1}, sprite, sponsor, tappe);
    corri({-1, 1}, sprite, sponsor, tappe);
    corri({1, 1}, sprite, sponsor, tappe);

    std::ofstream f(argv[1]);
    f << "{\"seg_len\":" << Road::SEG_LEN << ",\"tappe\":{";
    bool primo = true;
    for (const auto& t : tappe) { f << (primo ? "" : ",") << "\"" << t.first << "\":" << t.second; primo = false; }
    f << "}}\n";
    const size_t attese = Game(20261015u).elencoTappe().size();
    std::printf("esporta_mappa: %zu tappe su %zu -> %s\n", tappe.size(), attese, argv[1]);
    return tappe.size() == attese ? 0 : 1;
}
