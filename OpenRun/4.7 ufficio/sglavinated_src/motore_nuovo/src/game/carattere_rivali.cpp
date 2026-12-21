// SPDX-License-Identifier: MIT
// V49 V2 carattere_rivali (Andrea 17/12). Logica nuova, separata dal core:
//  - carogna: chiude la porta al giocatore e cerca la sportellata;
//  - tontolone: frena tardi, va largo in curva, ogni tanto si gira da solo;
//  - veloce_pulito: tiene la Linea e punta alla propria velocita' di punta;
//  - rilassato: piu' lento, ritmo tranquillo;
//  - regolare: nessuna aggiunta.
// Il profilo arriva da dati/rivali_carattere.json (nome -> profilo), non dalla
// provenienza. Tutto deterministico (dado derivato dal seme del gioco), senza
// allocazioni nel ciclo di gioco. La chiave "carattere_rivali" spenta non
// chiama nulla: stessi pixel e stesso replay della base legacy 08/11.
#include "game/carattere_rivali.h"
#include "game/game.h"
#include "core/json_mini.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sgl {
namespace {

// Letto una volta in init (mai nel ciclo di gioco): file mancante = profili
// tutti "regolare", nessun crash.
std::string leggiFileCR(const char* path) {
    std::string testo;
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return testo;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) testo.append(buf, n);
    std::fclose(f);
    return testo;
}

ProfiloCR profiloDaStringa(const std::string& s) {
    if (s == "carogna") return ProfiloCR::Carogna;
    if (s == "tontolone") return ProfiloCR::Tontolone;
    if (s == "veloce_pulito") return ProfiloCR::VelocePulito;
    if (s == "rilassato") return ProfiloCR::Rilassato;
    return ProfiloCR::Regolare;
}

// Soglie del nuovo modulo: non toccano le costanti di gameplay di game.cpp.
constexpr float CURVA_V2 = 0.00045f;   // stessa soglia di "curvaQui" del core
constexpr float COOLDOWN_EVENTO_S = 0.8f;

} // namespace

const char* nomeProfiloCR(ProfiloCR p) {
    switch (p) {
        case ProfiloCR::Carogna:      return "carogna";
        case ProfiloCR::Tontolone:    return "tontolone";
        case ProfiloCR::VelocePulito: return "veloce_pulito";
        case ProfiloCR::Rilassato:    return "rilassato";
        default:                      return "regolare";
    }
}

int caricaCarattereRivali(CarattereRivaliStato& st, const char* testoJson,
                          const char* const* nomi, int n) {
    st.nProfili = 0;
    for (int i = 0; i < 16; ++i) {
        st.profili[i] = ProfiloCR::Regolare;
        st.cooldown[i] = 0.0f;
    }
    for (ContatoriCR& c : st.contatori) c = ContatoriCR{};
    if (n < 0) n = 0;
    if (n > 16) n = 16;
    st.nProfili = n;
    JsonReader j(testoJson ? testoJson : "");
    if (!j.parse() || !jsonIsObject(j.valore())) return 0;
    const JsonObject& obj = jsonAsObject(j.valore());
    int riconosciuti = 0;
    for (int i = 0; i < n; ++i) {
        JsonValue v;
        if (jsonGet(obj, nomi[i], v) && jsonIsString(v)) {
            st.profili[i] = profiloDaStringa(jsonAsString(v));
            ++riconosciuti;
        }
    }
    return riconosciuti;
}

CROutput aggiornaCarattereRivali(CarattereRivaliStato& st, const CRInput& in) {
    CROutput out;
    const int idx = in.indice >= 0 && in.indice < 16 ? in.indice : 0;
    st.cooldown[idx] = std::max(0.0f, st.cooldown[idx] - in.dt);
    if (!in.inGioco) return out;
    ContatoriCR& c = st.conta(in.profilo);

    switch (in.profilo) {
    case ProfiloCR::Carogna: {
        // Chiude la porta quando il giocatore arriva da dietro o e' affiancato:
        // sposta solo l'obiettivo laterale del rivale (mai l'auto del giocatore).
        if (in.distacco > -3000.0f && in.distacco < 7000.0f &&
            std::fabs(in.dxGiocRel) < 700.0f) {
            out.spostaX = true;
            // Linea del giocatore: xGiocRel = in.x - dxGiocRel (dx = x rivale -
            // x giocatore). Prima era dx - x = -xGiocRel, cioe' il lato opposto.
            out.xObiettivo = std::clamp(in.x - in.dxGiocRel, -650.0f, 650.0f);
            if (st.cooldown[idx] <= 0.0f && std::fabs(in.dxGiocRel) < 260.0f &&
                in.distacco > -1500.0f && in.distacco < 1500.0f) {
                ++c.sportellateCercate;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
        }
        break;
    }
    case ProfiloCR::Tontolone: {
        // Frena tardi e va largo: in curva il tetto di velocita' scende e
        // l'obiettivo laterale punta all'ESTERNO della curva (segno della
        // curvatura: positivo = curva a destra, esterno a sinistra come il
        // legacy a game.cpp "errore largo"). Ogni tanto, da seme, si gira.
        if (in.curva >= CURVA_V2 || in.curva <= -CURVA_V2) {
            const float lato = in.curva > 0.0f ? -1.0f : 1.0f;
            out.spostaX = true;
            out.xObiettivo = std::clamp(in.x + lato * 180.0f, -650.0f, 650.0f);
            out.impostaPasso = true;
            // Cap assoluto sulla punta del rivale: il gioco lo applica con
            // min(), quindi lentaCurva/elastico/ritmo restano padroni.
            out.passo = in.passoMax * 0.94f;
            if (st.cooldown[idx] <= 0.0f) {
                ++c.usciteLunghe;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
            if (in.dado % 1500u == 0u) {
                out.testacoda = true;
                ++c.testacoda;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
        }
        break;
    }
    case ProfiloCR::VelocePulito: {
        // Veloce e pulito: punta all'interno della curva (traiettoria) e usa
        // tutta la punta propria. Il passo resta un cap, mai un aumento.
        out.spostaX = true;
        out.xObiettivo = std::clamp(in.x + (in.curva >= 0.0f ? 180.0f : -180.0f),
                                    -650.0f, 650.0f);
        out.impostaPasso = true;
        out.passo = in.passoMax;
        break;
    }
    case ProfiloCR::Rilassato: {
        // Ritmo tranquillo: cap di punta al 90%, nessun contenimento laterale.
        out.impostaPasso = true;
        out.passo = in.passoMax * 0.90f;
        break;
    }
    default:
        break; // regolare: nessuna aggiunta
    }
    return out;
}

void stampaContatoriCarattereRivali(const CarattereRivaliStato& st) {
    for (int p = 0; p < 5; ++p) {
        const ContatoriCR& c = st.contatori[p];
        std::printf("V2 profilo %s: sportellate_cercate=%d uscite_lunghe=%d testacoda=%d\n",
                    nomeProfiloCR((ProfiloCR)p), c.sportellateCercate,
                    c.usciteLunghe, c.testacoda);
    }
}

// ---- Hooks di Game (definiti qui; in game.cpp entra solo la chiamata
//      dentro `if (carattereRivali_)`). ------------------------------------

void Game::preparaCarattereRivali(const char* const* nomi, int n) {
    // percorsoDati: stessa radice degli altri dati (RetroArch/Pi: setRadiceDati),
    // non la cartella corrente. Prima un fopen crudo: fuori da sglavinated_src
    // il file non si trovava e tutti restavano "regolare" in silenzio.
    const std::string testo =
        leggiFileCR(percorsoDati("motore_nuovo/dati/rivali_carattere.json").c_str());
    caricaCarattereRivali(carattereCR_, testo.c_str(), nomi, n);
    if (!nuvolaCR_.pixels.empty()) return;
    // Nuvoletta dal finestrino del rilassato: segnaposto procedurale 9x5
    // (bianco + grigio), pronto per uno sprite definitivo del @grafico.
    nuvolaCR_.width = 9;
    nuvolaCR_.height = 5;
    nuvolaCR_.palette = {0x00000000u, 0xFFF0F0F0u, 0xFFB0B0B0u};
    static const char* righe[5] = {
        "  111    ",
        " 11111   ",
        "1111111  ",
        " 122211  ",
        "  222    ",
    };
    nuvolaCR_.pixels.assign(9 * 5, 0);
    for (i32 y = 0; y < 5; ++y)
        for (i32 x = 0; x < 9; ++x)
            nuvolaCR_.pixels[(size_t)(y * 9 + x)] =
                righe[y][x] == ' ' ? 0 : (u8)(righe[y][x] - '0');
}

void Game::aggiornaCarattereRivaliV2(f32 dt) {
    const f32 mio = progressoTappePrecedenti_ + player_.z;
    const f32 xGiocRel = player_.x - player_.centroCorsia;
    for (i32 i = 0; i < RIVALI; ++i) {
        Rivale& r = rivali_[i];
        if (r.tempoArrivoS >= 0.0f) continue;
        const f32 curvaForte = road_.curvaAt(r.progressoTappa);
        CRInput in;
        in.profilo = carattereCR_.profilo(i);
        in.indice = i;
        in.dt = dt;
        // Andrea 19/12: sulla tappa del giocatore la distanza e' quella della
        // strada (come disegno e urti); il totale sbaglia dopo bivi diversi.
        const bool stessaTappa = r.passoPercorso < r.nPercorso &&
                                 r.percorso[r.passoPercorso] == indiceTappa(tappaId_);
        in.distacco = stessaTappa ? r.progressoTappa - player_.z : r.progresso - mio;
        in.dxGiocRel = r.x - xGiocRel;
        in.x = r.x;
        in.passo = r.passo;
        in.passoMax = r.passoMax;
        in.curva = curvaForte;
        in.inGioco = r.koS <= 0.0f && r.incidenteS <= 0.0f &&
                     r.sbandataS <= 3.0f && r.erroreS <= 0.0f;
        in.dado = seed_ * 2246822519u ^ (u32)(i + 1) * 3266489917u ^
                  (u32)frameGara_ * 668265263u;
        const CROutput out = aggiornaCarattereRivali(carattereCR_, in);
        if (out.spostaX) r.xObiettivo = out.xObiettivo;
        if (out.impostaPasso) r.passo = std::min(r.passo, out.passo);
        if (out.testacoda && r.incidenteS <= 0.0f && r.koS <= 0.0f) incidenteRivale(r);
    }
}

void Game::stampaContatoriCarattere() const {
    stampaContatoriCarattereRivali(carattereCR_);
}

void Game::aggiungiCarattereRivali() {
    if (nuvolaCR_.pixels.empty()) return;
    // Stessi indici di aggiungiEffettiRivali: scenaSprites_[k] e' la copia di
    // sprites_[k] (spritesFonte_[k] = indice del rivale). Una nuvoletta bianca
    // dal finestrino per i rivali "rilassato" disegnati in questo frame.
    const size_t n = std::min(sprites_.size(), spritesFonte_.size());
    for (size_t k = 0; k < n; ++k) {
        const i32 i = spritesFonte_[k];
        if (i < 0 || i >= RIVALI || k >= scenaSprites_.size()) continue;
        if (carattereCR_.profilo(i) != ProfiloCR::Rilassato) continue;
        const SpriteInstance& auto_ = scenaSprites_[k];
        if (!auto_.sprite) continue;
        const f32 unita = Renderer::SPRITE_WORLD_PX * auto_.scale;
        const f32 mezza = 0.4f * (f32)auto_.sprite->width * unita;
        const f32 alta = (f32)auto_.sprite->height * unita;
        SpriteInstance e;
        e.worldZ = auto_.worldZ - 5.0f; // appena davanti: si vede sopra l'auto
        e.worldX = auto_.worldX + mezza * 0.9f;
        e.scale = auto_.scale;
        e.sprite = &nuvolaCR_;
        e.alza = auto_.alza + alta * 0.45f;
        scenaSprites_.push_back(e);
    }
}

} // namespace sgl
