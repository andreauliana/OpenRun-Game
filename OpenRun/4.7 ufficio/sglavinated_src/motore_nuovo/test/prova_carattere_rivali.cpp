// SPDX-License-Identifier: MIT
// Prova del blocco V49 V2 (carattere_rivali): verifica i profili letti da
// dati/rivali_carattere.json e le uscite di aggiornaCarattereRivali.
// Non tocca motore ne' dati: solo chiamate al modulo nuovo (carattere_rivali.h).
// Compilare e lanciare dalla radice sglavinated_src:
//   clang++ -std=c++17 -Wall -Wextra -I motore_nuovo/src \
//       motore_nuovo/test/prova_carattere_rivali.cpp \
//       UFFICIO/Officina/build/libsglavinated_core.a \
//       UFFICIO/Officina/build/libxmp_lite.a \
//       -o "UFFICIO/Officina/Test area/review_v2_jr/prova_carattere_rivali"
#include "game/carattere_rivali.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

using namespace sgl;

namespace {
int falliti = 0;

void verifica(bool ok, const char* cosa) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", cosa);
    if (!ok) ++falliti;
}

std::string leggi(const char* path) {
    std::string testo;
    std::FILE* f = std::fopen(path, "rb");
    if (!f) return testo;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) testo.append(buf, n);
    std::fclose(f);
    return testo;
}
} // namespace

int main() {
    const char* nomi[7] = {"BOOGIE", "SPUTN", "RASTA", "KAZOMI", "DJEMBE", "BLIPPO", "CHIDO"};
    CarattereRivaliStato st;
    const std::string testo = leggi("motore_nuovo/dati/rivali_carattere.json");
    const int riconosciuti = caricaCarattereRivali(st, testo.c_str(), nomi, 7);
    std::printf("profili caricati: %d/7\n", riconosciuti);
    for (int i = 0; i < 7; ++i)
        std::printf("  %s -> %s\n", nomi[i], nomeProfiloCR(st.profilo(i)));

    verifica(riconosciuti == 7, "json rivali_carattere: 7 nomi riconosciuti");
    verifica(st.profilo(0) == ProfiloCR::Carogna, "BOOGIE = carogna");
    verifica(st.profilo(1) == ProfiloCR::VelocePulito, "SPUTN = veloce_pulito");
    verifica(st.profilo(2) == ProfiloCR::Rilassato, "RASTA = rilassato");
    verifica(st.profilo(3) == ProfiloCR::Tontolone, "KAZOMI = tontolone");
    verifica(st.profilo(4) == ProfiloCR::Regolare && st.profilo(5) == ProfiloCR::Regolare,
             "DJEMBE/BLIPPO = regolare");
    verifica(st.profilo(6) == ProfiloCR::Carogna, "CHIDO = carogna");

    const float dt = 1.0f / 60.0f;
    // Carogna: il giocatore e' a destra (xRel +200). "Chiude la porta" =
    // porta l'obiettivo sulla linea del giocatore (+200), come il legacy
    // AGGRESSIVO (game.cpp: r.xObiettivo = xGiocRel).
    {
        CRInput in;
        in.profilo = ProfiloCR::Carogna;
        in.indice = 0;
        in.dt = dt;
        in.distacco = 500.0f;
        in.x = 0.0f;
        in.dxGiocRel = in.x - 200.0f; // r.x - xGiocRel (come Game)
        in.passo = in.passoMax = 3000.0f;
        in.curva = 0.0f;
        in.inGioco = true;
        in.dado = 7u;
        const CROutput o = aggiornaCarattereRivali(st, in);
        std::printf("carogna: giocatore xRel=+200, rivale x=0 -> spostaX=%d xObiettivo=%.0f\n",
                    (int)o.spostaX, (double)o.xObiettivo);
        verifica(o.spostaX && std::fabs(o.xObiettivo - 200.0f) < 1.0f,
                 "carogna chiude la porta: xObiettivo sulla linea del giocatore (+200)");
    }

    // Tontolone: in curva (|curva| >= soglia) imposta passo piu' basso e
    // sposta il lato; il testacoda e' deterministico dal dado.
    {
        CRInput in;
        in.profilo = ProfiloCR::Tontolone;
        in.indice = 1;
        in.dt = dt;
        in.x = 100.0f;
        in.passo = in.passoMax = 3000.0f;
        in.curva = 0.001f;
        in.inGioco = true;
        in.dado = 1500u; // 1500 % 1500 == 0
        const CROutput o = aggiornaCarattereRivali(st, in);
        std::printf("tontolone curva: spostaX=%d xObiettivo=%.0f impostaPasso=%d passo=%.0f testacoda=%d\n",
                    (int)o.spostaX, (double)o.xObiettivo, (int)o.impostaPasso,
                    (double)o.passo, (int)o.testacoda);
        verifica(o.spostaX && o.impostaPasso && o.passo <= in.passoMax * 0.95f,
                 "tontolone in curva: sposta lato e cala il passo");
        verifica(o.testacoda, "tontolone: dado % 1500 == 0 -> testacoda");
        in.dado = 1501u;
        const CROutput o2 = aggiornaCarattereRivali(st, in);
        verifica(!o2.testacoda, "tontolone: dado % 1500 != 0 -> niente testacoda");
    }

    // VelocePulito e Rilassato: solo passo.
    {
        CRInput in;
        in.profilo = ProfiloCR::VelocePulito;
        in.indice = 2;
        in.dt = dt;
        in.x = 0.0f;
        in.passo = in.passoMax = 3000.0f;
        in.inGioco = true;
        const CROutput o = aggiornaCarattereRivali(st, in);
        verifica(o.impostaPasso && std::fabs(o.passo - 3000.0f) < 0.01f,
                 "veloce_pulito: passo = passoMax");

        in.profilo = ProfiloCR::Rilassato;
        in.indice = 3;
        const CROutput o3 = aggiornaCarattereRivali(st, in);
        std::printf("rilassato: impostaPasso=%d passo=%.0f (0.90*max=2700)\n",
                    (int)o3.impostaPasso, (double)o3.passo);
        verifica(o3.impostaPasso && std::fabs(o3.passo - 2700.0f) < 1.0f,
                 "rilassato: passo = 0.90 * passoMax");
    }

    // Regolare: nessuna uscita.
    {
        CRInput in;
        in.profilo = ProfiloCR::Regolare;
        in.indice = 0;
        in.dt = dt;
        in.x = 50.0f;
        in.passo = in.passoMax = 3000.0f;
        in.inGioco = true;
        const CROutput o = aggiornaCarattereRivali(st, in);
        verifica(!o.spostaX && !o.impostaPasso && !o.testacoda, "regolare: nessuna aggiunta");
    }

    std::printf("esito: %d verifiche fallite\n", falliti);
    return falliti == 0 ? 0 : 1;
}
