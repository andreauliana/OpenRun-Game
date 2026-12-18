// SPDX-License-Identifier: MIT
// V49 V2 carattere_rivali (Andrea 17/12): profili di guida aggiuntivi per i rivali.
// Modulo nuovo: legge dati/rivali_carattere.json (nome -> profilo) e applica un
// overlay additivo. Game lo chiama SOLO con la chiave config "carattere_rivali"
// accesa (spenta di serie = gara IDENTICA, nessun pixel e nessun replay cambiato).
// Il carattere MIG1 D3 dei rivali in game.cpp (legacy 18/11) resta intoccato.
#pragma once
#include <cstddef>

namespace sgl {

enum class ProfiloCR { Regolare = 0, Carogna, Tontolone, VelocePulito, Rilassato };

struct ContatoriCR {
    int sportellateCercate = 0;
    int usciteLunghe = 0;
    int testacoda = 0;
};

struct CarattereRivaliStato {
    // Un profilo per rivale, indice = indice del rivale in Game::rivali_[].
    ProfiloCR profili[16] = {ProfiloCR::Regolare};
    int nProfili = 0;               // rivali effettivi (RIVALI)
    ContatoriCR contatori[5] = {};  // una terna per profilo
    float cooldown[16] = {};        // anti conteggio doppio, secondi residui

    ProfiloCR profilo(int i) const {
        return i >= 0 && i < nProfili ? profili[i] : ProfiloCR::Regolare;
    }
    ContatoriCR& conta(ProfiloCR p) { return contatori[(int)p]; }
};

// Carica i profili dal JSON (nome -> stringa). Chiamata una sola volta in init,
// solo con chiave accesa. Ritorna quanti nomi sono stati riconosciuti.
int caricaCarattereRivali(CarattereRivaliStato& st, const char* testoJson,
                          const char* const* nomi, int n);

struct CRInput {
    ProfiloCR profilo = ProfiloCR::Regolare;
    int indice = 0;
    float dt = 0.0f;
    float distacco = 0.0f;    // rivale - giocatore, lungo la strada
    float dxGiocRel = 0.0f;   // x rivale - x relativa del giocatore
    float x = 0.0f;           // laterale corrente del rivale
    float passo = 0.0f;
    float passoMax = 0.0f;
    float curva = 0.0f;       // curvatura con segno del tratto corrente (+ = destra)
    bool inGioco = true;      // non KO / incidente / sbandata / errore curva
    unsigned dado = 0;        // seme deterministico (frame, rivale, seed)
};

struct CROutput {
    bool spostaX = false;
    float xObiettivo = 0.0f;
    bool impostaPasso = false;
    float passo = 0.0f;
    bool testacoda = false;
};

// Aggiorna i contatori di profilo e restituisce l'overlay additivo del frame.
CROutput aggiornaCarattereRivali(CarattereRivaliStato& st, const CRInput& in);

// Diagnostica: una riga con i contatori per profilo (chiamata a fine gara).
void stampaContatoriCarattereRivali(const CarattereRivaliStato& st);

const char* nomeProfiloCR(ProfiloCR p);

} // namespace sgl
