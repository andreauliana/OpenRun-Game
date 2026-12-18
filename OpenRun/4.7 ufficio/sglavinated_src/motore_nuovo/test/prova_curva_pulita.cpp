// SPDX-License-Identifier: MIT
// Prova del blocco V49 V4 (curva_pulita), review J2: verifica indipendente del
// trigger del suono (aggiornaCurvaPulita) e che il mixer generi davvero il
// suono breve di 0.24 s. Non tocca motore ne' dati.
// Compilare e lanciare dalla radice sglavinated_src:
//   clang++ -std=c++17 -Wall -Wextra -I motore_nuovo/src \
//       motore_nuovo/test/prova_curva_pulita.cpp \
//       UFFICIO/Officina/build/libsglavinated_core.a \
//       UFFICIO/Officina/build/libxmp_lite.a \
//       -o "UFFICIO/Officina/Test area/review_v4_jr/prova_curva_pulita"
#include "audio/mixer.h"
#include "game/curva_pulita.h"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace sgl;

namespace {
int falliti = 0;

void verifica(bool ok, const char* cosa) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", cosa);
    if (!ok) ++falliti;
}

// Ingresso "curva forte tenuta al limite", tutti i criteri soddisfatti.
CurvaPulitaIngresso buona() {
    CurvaPulitaIngresso in;
    in.guida = true;
    in.pulita = true;
    in.curva = 0.5f;
    in.limite = 0.6f;
    in.velocitaRel = 0.8f;
    in.scivolata = 0.1f;
    return in;
}

int contaSuoni(CurvaPulitaStato& st, const CurvaPulitaIngresso& in, f32 secondi, f32 dt) {
    const int frame = (int)std::lround(secondi / dt);
    int n = 0;
    for (int i = 0; i < frame; ++i)
        if (aggiornaCurvaPulita(st, in, dt)) ++n;
    return n;
}
} // namespace

int main() {
    const f32 dt = 1.0f / 60.0f;

    // 1) Curva forte tenuta: un solo suono, non ripete restando appoggiati.
    {
        CurvaPulitaStato st;
        const int n = contaSuoni(st, buona(), 2.0f, dt);
        std::printf("curva tenuta 2 s: %d suoni\n", n);
        verifica(n == 1, "curva forte tenuta: un solo suono in 2 s");
    }

    // 2) Il suono arriva dopo ~0.35 s di tenuta, non prima.
    {
        CurvaPulitaStato st;
        const int prima = contaSuoni(st, buona(), 0.30f, dt);
        verifica(prima == 0, "prima di 0.35 s non suona");
        const int dopo = contaSuoni(st, buona(), 0.20f, dt);
        verifica(dopo == 1, "dopo 0.35 s suona");
    }

    // 3) Si riarma uscendo dal limite: un nuovo suono solo con un'altra curva.
    {
        CurvaPulitaStato st;
        CurvaPulitaIngresso in = buona();
        int n = contaSuoni(st, in, 2.0f, dt); // suono + pausa trascorsa
        n += contaSuoni(st, in, 1.0f, dt);    // resta appoggiato: niente
        verifica(n == 1, "restare appoggiati non fa ripartire il suono");
        in.limite = 0.0f;                    // esce dal limite: si riarma
        (void)contaSuoni(st, in, 0.1f, dt);
        n = contaSuoni(st, buona(), 1.0f, dt);
        verifica(n == 1, "uscendo e rientrando nel limite suona di nuovo");
    }

    // 4) Niente suono se sporca (ciglio/fuori strada), lenta, scivolata,
    //    con curva debole o senza guida.
    {
        const char* nomi[5] = {"pulita=false (ciglio/fuori strada)", "velocitaRel bassa",
                               "scivolata alta", "curva debole", "guida=false"};
        for (int caso = 0; caso < 5; ++caso) {
            CurvaPulitaStato st;
            CurvaPulitaIngresso in = buona();
            if (caso == 0) in.pulita = false;
            if (caso == 1) in.velocitaRel = 0.3f;
            if (caso == 2) in.scivolata = 0.8f;
            if (caso == 3) in.curva = 0.1f;
            if (caso == 4) in.guida = false;
            const int n = contaSuoni(st, in, 2.0f, dt);
            std::printf("  %s: %d suoni\n", nomi[caso], n);
            verifica(n == 0, nomi[caso]);
        }
    }

    // 5) Audio: suonaCurvaPulita accende il suono nel mixer e finisce entro 0.24 s.
    {
        Mixer m(44100);
        const int frames = 44100;
        std::vector<i16> out(2u * (size_t)frames, 0);
        m.mix(out.data(), frames, 0.0f); // niente trigger, motore a 0: silenzio
        bool silenzio = true;
        for (i16 v : out)
            if (v != 0) { silenzio = false; break; }
        verifica(silenzio, "mixer a riposo (motore 0): silenzio");

        m.suonaCurvaPulita();
        m.mix(out.data(), frames, 0.0f);
        int nonZero = 0, ultimo = -1;
        for (int i = 0; i < frames; ++i)
            if (out[2 * i] != 0 || out[2 * i + 1] != 0) { ++nonZero; ultimo = i; }
        const f32 ultimoS = (f32)ultimo / 44100.0f;
        std::printf("mixer: %d/%d frame non nulli, ultimo a %.3f s\n", nonZero, frames, (double)ultimoS);
        verifica(nonZero > 0, "suonaCurvaPulita: il mixer produce il suono");
        verifica(ultimoS <= Mixer::CURVA_PULITA_DURATA_S + 0.01f, "il suono dura al massimo 0.24 s");
    }

    std::printf("esito: %d verifiche fallite\n", falliti);
    return falliti == 0 ? 0 : 1;
}
