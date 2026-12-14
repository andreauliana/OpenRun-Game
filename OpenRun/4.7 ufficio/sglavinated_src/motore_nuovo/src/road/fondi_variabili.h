// SPDX-License-Identifier: MIT
// V49 fondi_variabili (Andrea 13/12 sera): "una o due varianti di terreno per
// alternare al continuo flickering delle righe", "zone come il ponte con un
// fondo diverso", "aree di acqua in mezzo al percorso dove ha senso", "simil
// GTA" attorno agli incroci. Zone ricavate da quello che i livelli hanno gia'
// (nessun livello.json cambiato):
//  - lastricato: attorno a ogni incrocio a 90 gradi (citta'), oltre le strisce
//    pedonali, lastre di pietra sfalsate al posto dell'asfalto a bande;
//  - cemento: l'impalcato del ponte (tratto con acqua ai lati), lastre lunghe
//    con i giunti di dilatazione;
//  - guado: prima di ogni incrocio la strada e' allagata per un tratto
//    (acqua bassa sull'asfalto); l'auto alza spruzzi e si sente lo splash.
// Le lunghezze dei motivi lungo la strada (1600-2000 unita') sono oltre il
// doppio dello spostamento per frame alla punta (~495): niente effetto
// "ruota di carro", il fondo scorre in avanti come deve.
// Chiave assente o false: nessuna di queste funzioni viene chiamata.
#pragma once

#include "core/types.h"
#include "road/road.h"
#include <cmath>
#include <vector>

namespace sgl {
namespace fondi {

enum Tipo : u8 { NESSUNO = 0, LASTRICATO = 1, CEMENTO = 2, GUADO = 3 };

constexpr f32 LASTRICATO_FINO = 14000.0f; // dal centro dell'incrocio (oltre la zona delle strisce)
constexpr f32 GUADO_CENTRO = -9000.0f;    // prima dell'incrocio (d < 0 = non ancora arrivati)
constexpr f32 GUADO_MEZZO = 3500.0f;      // mezza lunghezza del tratto allagato

// V49 citta_viva: un incrocio con un altro poco prima (isolato) non ha il
// tratto allagato davanti: l'acqua resta una sola, prima del primo incrocio.
constexpr f32 ISOLATO_ENTRO = 45000.0f;

// Distanza con segno di z dal centro dell'incrocio piu' vicino (z sul giro
// della tappa, nessun wrap fra incroci); 1e9 se il livello non ne ha.
// isolato (se dato): true se quell'incrocio ne ha un altro entro
// ISOLATO_ENTRO prima di lui (solo con citta_viva: senza, uno per tratto).
inline f32 incrocioVicinoD(const std::vector<f32>& incroci, f32 z, f32 giro, bool* isolato = nullptr) {
    if (isolato) *isolato = false;
    if (incroci.empty() || giro <= 0.0f) return 1e9f;
    f32 zz = z;
    if (zz < 0.0f || zz >= giro) {
        zz = std::fmod(zz, giro);
        if (zz < 0.0f) zz += giro;
    }
    f32 migliore = 1e9f;
    size_t q = 0;
    for (size_t k = 0; k < incroci.size(); ++k) {
        const f32 d = zz - incroci[k];
        if (std::fabs(d) < std::fabs(migliore)) { migliore = d; q = k; }
    }
    if (isolato && q > 0) *isolato = incroci[q] - incroci[q - 1] < ISOLATO_ENTRO; // incroci in ordine
    return migliore;
}

// Fondo di una riga di strada in citta' (fuori da ponti, gallerie e bivio)
// a distanza con segno d dall'incrocio piu' vicino.
inline Tipo tipoCitta(f32 d, bool isolato = false) {
    const f32 a = std::fabs(d);
    if (a < Road::INCROCIO_ZONA) return NESSUNO; // incrocio, marciapiedi e strisce come sempre
    if (!isolato && std::fabs(d - GUADO_CENTRO) < GUADO_MEZZO) return GUADO;
    return a < LASTRICATO_FINO ? LASTRICATO : NESSUNO;
}

// true se l'auto a z e' nel tratto allagato: stesse condizioni con cui il
// Renderer lo disegna (strada a una carreggiata, ne' ponte ne' galleria).
inline bool inGuado(const Road& road, f32 z) {
    const auto& segs = road.segments();
    const i32 giro = road.totalLength();
    if (segs.empty() || giro <= 0 || road.incroci().empty()) return false;
    f32 zz = std::fmod(z, (f32)giro);
    if (zz < 0.0f) zz += (f32)giro;
    if (road.bivioAttivo() && zz >= road.bivioInizioZ()) return false;
    const i32 i = std::min((i32)segs.size() - 1, (i32)(zz / (f32)Road::SEG_LEN));
    const auto& s = segs[(size_t)i];
    if (s.sospeso || s.galleria || s.acqua) return false;
    bool isolato = false;
    const f32 d = incrocioVicinoD(road.incroci(), zz, (f32)giro, &isolato);
    return tipoCitta(d, isolato) == GUADO;
}

} // namespace fondi
} // namespace sgl
