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
            out.xObiettivo = std::clamp(in.dxGiocRel - in.x, -650.0f, 650.0f);
            if (st.cooldown[idx] <= 0.0f && std::fabs(in.dxGiocRel) < 260.0f &&
                in.distacco > -1500.0f && in.distacco < 1500.0f) {
                ++c.sportellateCercate;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
        }
        break;
    }
    case ProfiloCR::Tontolone: {
        // Frena tardi (resta piu' lento in curva) e va largo: obiettivo verso
        // l'esterno della curva. Ogni tanto, da seme, si gira da solo.
        if (in.curva >= CURVA_V2) {
            const float lato = in.x >= 0.0f ? 1.0f : -1.0f;
            out.spostaX = true;
            out.xObiettivo = std::clamp(in.x + lato * 180.0f, -650.0f, 650.0f);
            out.impostaPasso = true;
            out.passo = in.passoMax * 0.94f;
            if (st.cooldown[idx] <= 0.0f) {
                ++c.usciteLunghe;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
            if (in.dado % 6000u == 0u) {
                out.testacoda = true;
                ++c.testacoda;
                st.cooldown[idx] = COOLDOWN_EVENTO_S;
            }
        }
        break;
    }
    case ProfiloCR::VelocePulito: {
        // Tiene la traiettoria e usa tutta la punta propria, senza scarti.
        out.impostaPasso = true;
        out.passo = in.passoMax;
        break;
    }
    case ProfiloCR::Rilassato: {
        // Ritmo tranquillo: piu' lento, nessun contenimento laterale.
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
    const std::string testo = leggiFileCR("motore_nuovo/dati/rivali_carattere.json");
    caricaCarattereRivali(carattereCR_, testo.c_str(), nomi, n);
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
        in.distacco = r.progresso - mio;
        in.dxGiocRel = r.x - xGiocRel;
        in.x = r.x;
        in.passo = r.passo;
        in.passoMax = r.passoMax;
        in.curva = std::fabs(curvaForte);
        in.inGioco = r.koS <= 0.0f && r.incidenteS <= 0.0f &&
                     r.sbandataS <= 3.0f && r.erroreS <= 0.0f;
        in.dado = seed_ * 2246822519u ^ (u32)(i + 1) * 3266489917u ^
                  (u32)frameGara_ * 668265263u;
        const CROutput out = aggiornaCarattereRivali(carattereCR_, in);
        if (out.spostaX) r.xObiettivo = out.xObiettivo;
        if (out.impostaPasso) r.passo = std::min(r.passoMax, out.passo);
        if (out.testacoda && r.incidenteS <= 0.0f && r.koS <= 0.0f) incidenteRivale(r);
    }
}

void Game::stampaContatoriCarattere() const {
    stampaContatoriCarattereRivali(carattereCR_);
}

} // namespace sgl
