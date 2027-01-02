// SPDX-License-Identifier: MIT
#include "game/game.h"
#include "render/premiazione.h" // festa all'arrivo (Andrea 07/11)
#include "game/paesaggio.h"
#include "road/paletti_variabili.h" // V49 pali_variabili: stessi paletti per disegno e urto
#include "game/curve_impegnative.h" // Andrea 29/12: spinta delle curve
#include "road/uscita_ponte.h"      // V49 uscita_ponte: paletti e barriera sulla discesa del ponte
#include "render/scena_personaggi.h" // V49 personaggi_fumetti: personaggio e fumetto
#include "render/font_hud.h"
#include "render/font_mini.h"         // V49 personaggi_fumetti: metrica del fumetto
#include "core/json_mini.h" // lettura livello.json (campo cartelloni_sponsor)
#include "render/sprite_raw.h" // caricaSpriteRaw: skyline raw del livello, core senza SDL
#include <algorithm> // std::min/max
#include <cctype> // std::isdigit
#include <chrono> // V8: misura dei tempi di caricamento (init/avviaGara/caricaLivello)
#include <cmath> // std::fmod
#include <cstdio> // std::fopen/fread/fclose
#include <map> // std::map per la libreria di tratti
#include <utility> // std::move

// ---------------------------------------------------------------------------
// Funzioni nello spazio globale usate da prova_gate.cpp (dichiarate in game.h
// prima di namespace sgl). Evitano ambiguità con le definizioni locali statiche
// di prova_gate.cpp (usando namespace sgl + definizione in sgl creerebbe
// simboli duplicati visibili).
// ---------------------------------------------------------------------------
sgl::i32 leggiFrequenzaDaConfig() {
    std::FILE* f = std::fopen("motore_nuovo/dati/config.json", "rb");
    if (!f) return 60;
    char buf[4096];
    std::string testo;
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) testo.append(buf, n);
    std::fclose(f);
    sgl::JsonReader cfg(testo);
    if (cfg.parse() && sgl::jsonIsObject(cfg.valore())) {
        sgl::JsonValue v;
        if (sgl::jsonGet(sgl::jsonAsObject(cfg.valore()), "frequenza_hz", v) && sgl::jsonIsNumber(v)) {
            sgl::i32 hz = (sgl::i32)sgl::jsonAsNumber(v);
            if (hz > 0) return hz;
        }
    }
    return 60;
}

sgl::i32 impostaFrequenzaDaConfig(sgl::i32 hz) {
    sgl::i32 precedente = leggiFrequenzaDaConfig();
    // Cambia solo il valore di frequenza_hz: prima il file veniva riscritto
    // da zero e il gate frequenza cancellava le altre chiavi (es.
    // transizione_tema_s, persa a ogni gate_t1.sh).
    std::string testo;
    if (std::FILE* in = std::fopen("motore_nuovo/dati/config.json", "rb")) {
        char buf[4096];
        size_t n;
        while ((n = std::fread(buf, 1, sizeof(buf), in)) > 0) testo.append(buf, n);
        std::fclose(in);
    }
    const std::string valore = std::to_string(hz);
    const size_t chiave = testo.find("\"frequenza_hz\"");
    const size_t duepunti = chiave == std::string::npos ? chiave : testo.find(':', chiave);
    if (duepunti != std::string::npos) {
        size_t inizio = duepunti + 1;
        while (inizio < testo.size() && (testo[inizio] == ' ' || testo[inizio] == '\t')) ++inizio;
        size_t fine = inizio;
        while (fine < testo.size() && (std::isdigit((unsigned char)testo[fine]) || testo[fine] == '.')) ++fine;
        testo.replace(inizio, fine - inizio, valore);
    } else {
        testo = "{\n  \"frequenza_hz\": " + valore + "\n}\n";
    }
    std::FILE* f = std::fopen("motore_nuovo/dati/config.json", "wb");
    if (f) {
        std::fwrite(testo.data(), 1, testo.size(), f);
        std::fclose(f);
    }
    return precedente;
}

namespace sgl {
namespace {
constexpr f32 ROAD_SCROLL_SCALE = 72.0f;
constexpr f32 ROAD_SCROLL_SPEED_BOOST = 0.65f;
// Forza centrifuga in curva (dimensionless, si applica a speed*dt = unità/frame).
constexpr f32 CURVA_SPINTA = 0.015f; // (storico, lineare: non piu' usato)
// Guida (Andrea 06/11 sera: "col solo gas la curva si fa da sola"): la curva
// spinge fuori col QUADRATO della velocita' (forza centrifuga), unita'/s a
// curva 1 e velocita' piena. Con lo sterzo pieno alla punta (~400 unita'/s)
// le curve dolci si tengono a gas pieno, quelle forti chiedono di alzare il
// piede o frenare un attimo. Bloccato: REGOLE_AUTO_GIOCATORE.md.
constexpr f32 CURVA_SPINTA_V2 = 1200.0f;
// Sovrasterzo e derapata (Andrea 11/11, sostituisce la derapata dell'08/11:
// "nelle curve il giocatore deve correggere, sinistra e destra, le ruote che
// pattinano, il controsterzo"). Sotto il limite di aderenza l'auto e'
// incollata all'asfalto e segue lo sterzo. Oltre il limite (carico =
// |curva| x v^2 sopra PRESA_LIMITE) sterzando forte DENTRO col gas premuto la
// coda parte: l'angolo (sovrasterzo, 0..1) cresce, il muso punta dentro e
// l'auto viene tirata verso l'interno (SOVRA_LAT), lo sterzo sposta meno
// l'auto (le ruote tengono l'angolo). Il CONTROSTERZO (sterzare verso
// l'esterno) riprende la coda; sterzo al centro o alzare il piede la fanno
// rientrare piano. Se l'angolo arriva in fondo: testacoda (velocita' al 40%,
// l'auto gira su se stessa per un attimo). Le gomme che strisciano tolgono
// velocita' (SOVRA_FRENO_PER_S). Fumo, stridio e posa come la derapata di prima.
constexpr f32 PRESA_LIMITE = 0.30f;   // carico oltre cui le gomme posteriori mollano (16/11: era 0.38, "piu' derapata")
constexpr f32 PRESA_PIENA = 0.70f;    // carico a cui la coda parte alla velocita' massima (16/11: era 0.80)
constexpr f32 SOVRA_STERZO_MIN = 0.4f; // sterzo dentro che fa partire la coda (16/11: era 0.5)
constexpr f32 SOVRA_CRESCITA = 1.3f;  // angolo al secondo a carico pieno e sterzo pieno dentro
constexpr f32 SOVRA_RECUPERO = 2.4f;  // controsterzo pieno: angolo ripreso al secondo
constexpr f32 SOVRA_CALO = 0.7f;      // sterzo al centro: l'angolo cala da solo
constexpr f32 SOVRA_PRESA_TORNA = 0.8f; // sotto il limite le gomme riprendono (16/11: era 1.2, la scivolata dura di piu' in uscita)
constexpr f32 SOVRA_SENZA_GAS = 0.9f;  // gas alzato: il peso torna sulle ruote dietro
constexpr f32 SOVRA_LAT = 1500.0f;     // unita'/s verso l'interno ad angolo pieno
constexpr f32 SOVRA_PRESA_STERZO = 0.75f; // ad angolo pieno lo sterzo sposta l'auto solo del 25%
constexpr f32 SOVRA_FRENO_PER_S = 0.93f;  // velocita' persa al secondo ad angolo pieno (16/11: era 0.88, derapare costa un po' meno)
constexpr f32 TESTACODA_RESTA = 0.40f;    // velocita' che resta dopo un testacoda
constexpr f32 TESTACODA_S = 0.7f;         // l'auto gira su se stessa (pose alternate)
// Senza testacoda (chiave "testacoda" spenta, Andrea 30/12: "rimuovi, sembra si
// fermi per sbaglio"): la velocita' non cade piu'. Insistendo con sterzo e gas,
// da SOVRA_LARGA_DA in su la coda non tira piu' dentro e l'auto scivola larga
// verso il ciglio: si vede arrivare, e si riprende con gas o controsterzo.
constexpr f32 SOVRA_LARGA_DA = 0.6f;
constexpr f32 SOVRA_LARGA_RESTA = 0.3f;   // parte del tiro verso l'interno che resta ad angolo pieno
// Centrifuga (Andrea 18/11: "se mollo lo sterzo in velocita' dovrei andare
// fuori piu' facilmente"; "si percepisce la centrifuga che porta fuori,
// specie nelle curve ampie dove l'auto derapa; se mollo lo sterzo schianto").
// Oltre CENTRIFUGA_DA di carico (|curva| x v^2), con lo sterzo che NON tiene
// la curva, le gomme davanti scivolano: la spinta verso l'esterno cresce fino
// a x(1 + CENTRIFUGA_EXTRA), con fumo, stridio e coda fuori a schermo.
// Sale in CENTRIFUGA_SALITA_S (un colpetto di sterzo mollato non basta) e
// cala sterzando dentro. Arrivare al bordo mentre si scivola, sopra
// CENTRIFUGA_V_SCHIANTO della punta, e' incidente: niente piu' "tocco" che
// rallenta e basta.
constexpr f32 CENTRIFUGA_DA = 0.20f;
constexpr f32 CENTRIFUGA_EXTRA = 1.0f;
constexpr f32 CENTRIFUGA_SALITA_S = 0.35f;
constexpr f32 CENTRIFUGA_CALO_S = 0.25f;
constexpr f32 CENTRIFUGA_TIENE = 0.4f;     // sterzo dentro che tiene la curva
constexpr f32 PAREGGIO_MARGINE = 0.3f;    // spinta oltre lo sterzo pieno del 30%: scivolata piena
constexpr f32 PAREGGIO_AVVISO = 0.85f;    // dall'85% del pareggio le gomme cominciano a stridere
constexpr f32 PAREGGIO_STRIDIO = 0.45f;   // volume dello stridio d'avviso (pieno = derapata)
constexpr f32 CENTRIFUGA_SCHIANTO = 0.3f;  // scivolata oltre cui il bordo e' incidente
constexpr f32 CENTRIFUGA_V_SCHIANTO = 0.55f;
// Ciglio (Andrea 18/11: "la reazione ai lati deve essere migliore"): al tocco
// l'auto rimbalza verso la strada invece di proseguire nell'erba.
constexpr f32 CIGLIO_RIMBALZO = 380.0f;     // unita'/s verso l'interno
// Pose dello sterzo mostrate: livelli al secondo (da dritta a piena in ~0.17 s, ritorno al doppio).
constexpr f32 POSA_LIVELLI_PER_S = 24.0f;
// Partenza e pattinamento (Andrea 11/11: "al conto alla rovescia il giocatore
// puo' dare gas per partire con velocita' diverse; ora se tengo giu' tutto
// gli altri restano dietro"). In griglia il gas fa salire i giri (contagiri e
// motore): tenuti in GIRI_BUONI_MIN..GIRI_BUONI_MAX allo START la partenza e'
// pulita; al limitatore (gas tenuto a fondo) le ruote pattinano; a giri bassi
// il motore si siede. Nei primi LANCIO_S secondi la spinta e' limitata
// (LANCIO_ACC, aderenza della partenza), per tutti: nessuno scappa al via.
constexpr f32 GIRI_SALITA_S = 0.7f;     // 0 -> limitatore col gas tenuto
constexpr f32 GIRI_DISCESA_S = 0.9f;    // limitatore -> minimo a gas alzato
constexpr f32 GIRI_BUONI_MIN = 0.55f, GIRI_BUONI_MAX = 0.85f, GIRI_PERFETTI = 0.70f;
constexpr f32 GIRI_LIMITATORE = 0.95f;
constexpr f32 LANCIO_S = 3.0f;          // durata della partenza (aderenza limitata)
constexpr f32 LANCIO_ACC = 55.0f;       // unita'/s^2 a partenza perfetta (~150 su 250 in 3 s)
constexpr f32 PATTINA_S = 1.6f;         // ruote che girano a vuoto dopo una partenza a fondo
constexpr f32 PATTINA_PRESA = 0.75f;    // a pattinamento pieno la spinta cala del 75%
constexpr f32 RIPARTENZA_PATTINA = 0.5f; // dopo un incidente si riparte con un po' di pattinamento
constexpr f32 DERAPATA_DERIVA_SCHERMO = 170.0f; // scivolata visiva in piu' (unita' di offsetX; 16/11: era 120)
// Quando l'auto e' fuori strada la spinta di curva si moltiplica per questo
// fattore (<1): lo sterzo verso la strada deve poter far rientrare l'auto
// senza essere contrastato dalla spinta centrifuga.
constexpr f32 CURVA_SPINTA_OFFROAD_FACTOR = 0.25f;
// Avversari: velocita' di punta in frazione di quella del giocatore (unita' di
// strada al secondo). Prima il passo era in unita' per frame tarato a 50 Hz:
// a 60 Hz superavano il giocatore. Punta 0.94..1.04: i piu' veloci restano
// davanti a chi guida perfetto. Elastico continuo sul distacco (Andrea 23/10:
// "tutti scappano"): chi e' davanti rallenta, chi e' dietro recupera, cosi' il
// gruppo resta a pochi secondi dal giocatore e si riprende dopo un incidente.
constexpr f32 RIVALE_PUNTA_MIN = 0.94f;
constexpr f32 RIVALE_PUNTA_PASSO = 0.017f; // + 0..6 passi: 0.94..1.04
constexpr f32 RIVALE_ACCEL_TAU_S = 2.0f;   // ~63% della punta in 2 s
constexpr f32 RIVALE_ELASTICO_DISTANZA = 40000.0f; // a questo distacco l'elastico vale -/+25%
constexpr f32 RIVALE_ELASTICO_MIN = 0.80f;
constexpr f32 RIVALE_ELASTICO_MAX = 1.15f;
constexpr f32 RIVALE_LATERALE_PER_S = 400.0f;
constexpr f32 RIVALE_CURVA_SCALE = 0.3f;     // rallentamento in curva: scala |curva| del segmento
constexpr f32 RIVALE_CURVA_SLOW_MAX = 0.25f; // max rallentamento in curva estrema (25%; 29/10: prima 50%, restavano a un minuto)
constexpr f32 RIVALE_DISTANZA_MIN = 1500.0f; // distanza minima di seguito tra due rivali
constexpr f32 RIVALE_LATERALE_MIN = 250.0f;  // soglia laterale per intervenire sull'altro rivale
constexpr f32 RIVALE_SPOSTAMENTO = 200.0f;
// Andrea 19/12: rivale davanti fermo per incidente o KO (sotto questa frazione della sua punta);
// chi lo segue lo scavalca di lato a questa frazione della propria punta.
constexpr f32 RIVALE_FERMO_FRAZ = 0.25f;
constexpr f32 RIVALE_SCAVALCA_FRAZ = 0.35f;   // spostamento laterale per sorpassare di lato
// Rivali e traffico grandi come l'auto del giocatore (Andrea 27/10: "piccolini"):
// 40 px x SPRITE_WORLD_PX x 1.4 = 280 unita', l'auto del giocatore ne copre ~270.
constexpr f32 SCALA_AUTO = 1.4f;
// Traffico comune (Andrea 11/11: "un po' piccoline"): sprite 34-42 px, scala
// 1.9 = ~75 px a schermo vicino, appena sotto i rivali (48 px x 1.7). Le auto
// di lato dell'incrocio restano INCROCIO_SCALA. L'urto usa URTO_LARGHEZZA, non
// la scala: guida e collisioni invariate.
constexpr f32 SCALA_TRAFFICO = 1.9f;
// Cartello di pericolo prima di ogni incrocio (Andrea 11/11): a destra, a
// ~0.5 s dal centro a tutta velocita' (in vista da ~2.5 s prima).
constexpr f32 CARTELLO_INCROCIO_PRIMA = Game::CARTELLO_INCROCIO_PRIMA;
constexpr f32 CARTELLO_INCROCIO_SCALA = 3.4f;  // come i semafori
// Rivali (Andrea 29/10, "piu' evidenti"): un'auto e un colore per rivale
// (sprite 48x24, appena piu' grandi del traffico) e una freccia dello stesso
// colore sopra il tetto (renderer drawSegnalino). Niente nomi di piloti: in
// classifica ogni rivale e' il colore della sua auto. Stesso ordine degli
// sprite caricati da runner e test (auto_rivale_<colore>_retro).
constexpr f32 SCALA_RIVALE = 1.7f; // Andrea 07/11: rivali un po' piu' grandi (prima 1.4); alla riga delle ruote ~57 px, giocatore 50
// Andrea 05/11 notte: nomi inventati da 6 lettere al posto dei colori.
// MIG1 D4: 7 nomi, max 6 lettere, culture diverse legate ai temi dei livelli.
// Claude 09/11: AKIRA e PINGU sono nomi di opere/personaggi famosi (DIREZIONE_ARTISTICA:
// solo nomi inventati) -> KAZOMI (cromo, Giappone) e BLIPPO (desktop, bip del computer).
const char* const NOMI_RIVALI[] = {"BOOGIE", "SPUTN", "RASTA", "KAZOMI", "DJEMBE", "BLIPPO", "CHIDO"};
// Triangolo sopra i rivali (Andrea 05/11 sera): acceso nei primi
// SEGNALINO_PARTENZA_S secondi di gara, poi solo per SEGNALINO_DURATA_S quando
// un rivale entra nella fascia vicina (davanti o appena dietro). Isteresi: si
// riaccende solo dopo che il rivale e' uscito oltre SEGNALINO_LONTANO_Z.
constexpr f32 SEGNALINO_PARTENZA_S = 3.0f;
constexpr f32 SEGNALINO_DURATA_S = 2.5f;
constexpr f32 SEGNALINO_VICINO_Z = 25000.0f;
constexpr f32 SEGNALINO_LONTANO_Z = 32000.0f;
constexpr u32 COLORI_RIVALI[] = {0xFFFF3030u, 0xFF40A0FFu, 0xFFFFE020u, 0xFF40E070u,
                                 0xFFF0F0F8u, 0xFFFF9020u, 0xFFB060FFu};
// Arrivo (Andrea 29/10): pubblico dietro le transenne ai lati della strada,
// da FOLLA_PRIMA unita' prima del traguardo a FOLLA_DOPO dopo (l'auto si
// ferma li' in mezzo), un gruppo ogni FOLLA_PASSO per lato. Le persone sono
// alte come l'auto (v. Game::scalaPubblico)
constexpr f32 FOLLA_PASSO = 600.0f;
constexpr f32 FOLLA_PRIMA = 9000.0f, FOLLA_DOPO = 26000.0f;
// Partenza (Andrea 08/11): gruppi di supporto della gara clandestina a bordo
// strada, dalla griglia fin poco oltre l'ultimo rivale; piu' larghi del
// pubblico dell'arrivo (niente transenna, stanno sul prato).
constexpr f32 SUPPORTO_DA_Z = 200.0f, SUPPORTO_A_Z = 9000.0f;
constexpr f32 SUPPORTO_PASSO = 1400.0f;
constexpr f32 SUPPORTO_VISTA_Z = 30000.0f; // oltre, la partenza e' alle spalle
constexpr f32 SUPPORTO_ESULTA_S = 3.5f;    // dopo lo START esultano per qualche secondo
constexpr f32 SPUNTO_FINO_S = 15.0f;       // lo spunto proprio vale per i primi secondi di gara
constexpr f32 GIRI_ATTESA = 5200.0f;       // motore che romba fermo in griglia (gas premuto)
constexpr f32 FRENATA_ARRIVO_S = 1.6f; // da tutta velocita' a fermo dopo il traguardo
// Urti (Andrea 29/10): le auto sono solide (finestra di contatto in game.h).
// Il controllo e' "a spazzata": a 290 km/h il giocatore fa ~500 unita' per
// frame e senza spazzata salterebbe oltre l'auto davanti.
constexpr f32 URTO_Z_DAVANTI = Game::URTO_Z_MAX - 100.0f; // il giocatore si ferma qui dietro a chi ha davanti
constexpr f32 URTO_LARGHEZZA = Game::URTO_LARGHEZZA;
constexpr f32 URTO_SPINTA_TRAFFICO = 900.0f;  // unita'/s: il traffico respinge forte
constexpr f32 URTO_SPINTA_RIVALE = 550.0f;    // sportellata tra piloti
constexpr f32 URTO_TRAFFICO_DOPO = 0.70f;     // tamponamento: velocita' = 70% di quella del veicolo
constexpr f32 URTO_RIVALE_DOPO = 0.95f;       // tamponamento di un rivale: quasi la sua velocita'
constexpr f32 URTO_EFFETTO_TRAFFICO_S = 0.55f, URTO_EFFETTO_RIVALE_S = 0.35f;
// Ciglio (Andrea 29/10): sotto questa frazione della punta uscire di strada
// non e' una botta.
constexpr f32 CIGLIO_V_MIN = 0.2f;
// Botte da cui l'auto fuma dal cofano.
constexpr i32 DANNI_FUMO = 5;
// Memoria degli urti di fianco (Andrea 06/11 sera): ogni sportellata pesa 1
// (traffico 1.5) e si dimentica di 1 ogni COLPI_OBLIO_S secondi; a
// COLPI_INCIDENTE, se si va ancora forte, l'auto vola e fa un incidente.
constexpr f32 COLPI_INCIDENTE = 3.5f;
constexpr f32 COLPI_OBLIO_S = 5.0f;
constexpr f32 COLPI_V_MIN = 0.4f;
// Rivali con memoria dei danni: ogni botta del giocatore toglie RIVALE_DANNO
// alla loro punta (fino a 3 botte); alla 4a vanno KO per RIVALE_KO_S secondi.
constexpr f32 RIVALE_DANNO = 0.03f;
constexpr i32 RIVALE_KO_URTI = 4;
constexpr f32 RIVALE_KO_S = 4.0f;
// Incidente dei rivali (Andrea 18/11: "anche i rivali possono rallentare e
// fare un incidente, per esempio all'incrocio"): l'auto salta, gira su se
// stessa e si ferma; poi riparte da ferma. Succede prendendo in pieno
// un'auto dell'incrocio oltre RIVALE_INCIDENTE_V della punta o tamponando
// forte il traffico (una volta su tre, sempre per chi sbaglia le curve).
constexpr f32 RIVALE_INCIDENTE_S = 2.6f;
constexpr f32 RIVALE_INCIDENTE_GIRO_S = 0.8f; // salto e giravolta
constexpr f32 RIVALE_INCIDENTE_ALZA = 520.0f; // quota massima del salto (unita' mondo)
// auto_pesanti (Andrea 30/12: "non mi piace tanto le macchine quando volano in
// alto, mi sembra un po' irreale", belle invece quando "sbattono completamente
// di lato"): il rivale si stacca appena e scivola di lato; il giocatore rotola
// sull'asfalto, alto quanto serve alla carrozzeria per girare, dalla parte in
// cui stava andando.
constexpr f32 RIVALE_INCIDENTE_ALZA_PESANTE = 75.0f; // ~10 px accanto al giocatore (prima ~70)
constexpr f32 RIBALTA_MEZZA_LARGA_PX = 25.0f, RIBALTA_MEZZA_ALTA_PX = 14.0f; // carrozzeria a schermo
constexpr f32 RIVALE_INCIDENTE_V = 0.45f;
constexpr f32 RIVALE_TAMPONA_V = 1.4f;        // piu' veloce di tanto del veicolo davanti: botta
// Errori in curva (Andrea 18/11: "i rivali reagiscono come me al percorso,
// secondo probabilita'"): entrando in una curva forte ognuno tira un dado.
// Su 100: 6 normale, 3 prudente, 10 aggressivo e vendicativo, 25 chi sbaglia
// le curve; meno per i piu' bravi. Errore = va largo per RIVALE_ERRORE_S,
// perde velocita'; uno su cinque (oltre l'80% della punta) e' incidente.
constexpr f32 RIVALE_CURVA_FORTE = 0.45f;
constexpr f32 RIVALE_ERRORE_S = 1.2f;
constexpr f32 RIVALE_ERRORE_LARGO = 380.0f;
// Comparsa dei rivali (Andrea 18/11): chi non era in vista entra solo
// oltre RIVALE_ENTRA_LONTANO (piccolo all'orizzonte) o sotto
// RIVALE_ENTRA_VICINO (arriva da dietro e sorpassa).
constexpr f32 RIVALE_ENTRA_VICINO = 2000.0f;
constexpr f32 RIVALE_ENTRA_LONTANO = 42000.0f;
// bivi_realistici: ingresso di lato di chi arriva da un'altra strada.
constexpr f32 RIVALE_INNESTO_Z = 3000.0f;   // entro queste unita' di strada dopo il checkpoint
constexpr f32 RIVALE_INNESTO_S = 1.6f;
constexpr f32 RIVALE_INNESTO_DX = 5000.0f;  // da quanto lontano, di lato
// Cartelloni: toccarli forte e' un incidente, piano una botta.
constexpr f32 CARTELLONE_V_INCIDENTE = 0.5f;
// Paletti a bordo strada (renderer, ogni 600 unita'): con l'auto oltre
// PALO_X dal centro corsia si abbattono e volano via.
constexpr f32 PALO_PASSO = 600.0f;
constexpr f32 PALO_X = 860.0f;
constexpr f32 PALO_VOLO_S = 0.7f;
// Andrea 18/11 ("il paletto non si anima piu'"): il paletto si abbatte quando
// passa accanto all'AUTO, che a schermo sta ~900 unita' davanti alla
// telecamera (riga delle ruote 219). Prima il conto partiva dalla telecamera:
// il paletto era gia' dietro, sotto lo schermo, e il volo non si vedeva mai.
constexpr f32 PALO_AUTO_Z = 900.0f;
// Rientro in strada dal fuori strada: piccolo sobbalzo.
constexpr f32 RIENTRO_S = 0.35f;
// Sotto questa frazione della punta il fuori strada non porta all'incidente.
constexpr f32 OFFROAD_INCIDENTE_V = 0.3f;
// Rivali (Andrea 29/10): nessuna fuga impossibile e nessuno "appiccicato".
// Entro +-RIVALE_LIBERO_S secondi di distacco ognuno va del suo ritmo; oltre,
// chi e' davanti cala fino a -15% e chi e' dietro spinge fino a +25%.
constexpr f32 RIVALE_LIBERO_S = 3.0f;
constexpr f32 RIVALE_ELASTICO_RAMPA_S = 5.0f;
// Andrea 18/11 (gara un po' meno dura e piu' realistica): punta massima dei
// rivali e rincorsa di chi e' rimasto molto indietro (era +25%: rientrava
// troppo in fretta).
constexpr f32 RIVALE_PUNTA_TETTO = 0.96f;
constexpr f32 RIVALE_RINCORSA = 0.15f;
// rivali_realistici (Andrea 31/12: "in qualche caso i rivali superano il player
// correndo molto, questo risulta irreale"): con la rincorsa arrivavano al 112%
// della punta del giocatore e lo passavano cosi'. Ora nemmeno chi rincorre va
// piu' forte di un giocatore pulito a tutto gas.
constexpr f32 RIVALE_TETTO_VERO = 0.98f;
constexpr f32 NERVOSO_PER_S = 720.0f; // rivali_nervosi: chi ondeggia si sposta piu' svelto
// bivi_realistici: chi corre su un'altra strada non incontra il traffico e gli
// incroci (ci sono solo sulla tappa del giocatore); misurato in 32 gare, quel
// tempo vale circa il 3% del passo.
constexpr f32 RIVALE_TRAFFICO_LONTANO = 0.97f;
constexpr f32 RIVALE_RITMO = 0.035f;          // +-3.5% di ritmo che cambia piano nel tempo
// Tempo medio sul giro rispetto alla punta: serve a stimare il loro arrivo.
constexpr f32 RIVALE_MEDIA_PUNTA = 0.88f;
// Rivale che raggiunge un veicolo del traffico: cambia corsia per tempo e,
// se e' gia' attaccato, si accoda.
constexpr f32 RIVALE_SCHIVA_DIST = 12000.0f;   // traffico entro questa distanza davanti
constexpr f32 RIVALE_SCHIVA_LATERALE = 330.0f; // sovrapposizione laterale (unita' mondo)
constexpr f32 RIVALE_SCHIVA_MARGINE = 480.0f;  // passa a questa distanza laterale dal veicolo
constexpr f32 RIVALE_SCHIVA_PER_S = 1500.0f;   // cambio corsia rapido per schivare
// Sportellata piu' facile (Andrea 11/11 sera: "e' difficile colpire di lato
// un'altra auto, non gira di lato abbastanza in fretta"). Sterzando verso
// un'auto vicina (da poco dietro a SPORTELLATA_Z_AVANTI davanti) lo scarto
// di lato e' piu' secco (SPORTELLATA_GUIZZO); arrivandole addosso di lato con
// almeno SPORTELLATA_V_LAT unita'/s il colpo vale anche sul suo muso (fino a
// SPORTELLATA_Z_DIETRO dietro la finestra di contatto: prima li' ci si
// passava attraverso) e sulla sua coda (fino a SPORTELLATA_Z_DAVANTI davanti:
// prima ci si infilava dietro); piu' lo scarto e' veloce piu' il rivale viene
// spostato (fino a +SPORTELLATA_FORZA_EXTRA).
constexpr f32 SPORTELLATA_V_LAT = 300.0f;
constexpr f32 SPORTELLATA_GUIZZO = 1.45f;
constexpr f32 SPORTELLATA_Z_AVANTI = 600.0f;
constexpr f32 SPORTELLATA_Z_DIETRO = 250.0f;
constexpr f32 SPORTELLATA_Z_DAVANTI = 250.0f;
constexpr f32 SPORTELLATA_FORZA_EXTRA = 0.6f;
// Gomme che lavorano in curva (Andrea 11/11 sera: "curve lunghe piu'
// realistiche, un'auto da corsa grossa e forte"). Tenere la curva costa
// velocita': sterzando dentro, l'auto perde CURVA_ATTRITO x carico al secondo
// (carico = |curva| x v^2). In una curva lunga a 0.45 la punta scende di
// circa il 7-10%, in quella dopo la galleria (0.26) di circa il 4%: si esce
// piu' forte se si sterza il giusto o si alza un attimo il piede. Le gomme
// si sentono (stridio leggero, CURVA_STRIDIO).
constexpr f32 CURVA_ATTRITO = 0.12f;
constexpr f32 CURVA_STRIDIO = 0.30f;
// Voce dello sterzo (Andrea 18/11, effetto nuovo): il jingle vocale parte
// quando la sgommata supera SOGLIA con lo sterzo oltre STERZO_MIN. Poi tace
// finche' la sgommata non scende sotto RIARMO (curva finita) e comunque per
// almeno PAUSA_S secondi: una volta per curva, non a ogni frame.
constexpr f32 VOCE_STERZO_SOGLIA = 0.40f;
constexpr f32 VOCE_STERZO_RIARMO = 0.15f;
constexpr f32 VOCE_STERZO_MIN = 0.60f;
constexpr f32 VOCE_STERZO_PAUSA_S = 8.0f;
// Evento raro (Andrea 18/11 sera: "il 15% di quello che suona adesso"): a
// ogni occasione buona la voce parte solo con questa probabilita' (su 100).
// Le occasioni scartate contano come suonate (riarmo e pausa uguali), cosi'
// la frequenza e' proprio il 15% di prima.
constexpr u32 VOCE_STERZO_PROBABILITA = 15;
// V49 voce_wicked_chiara (Andrea 13/12: "non si riesce a capire quando esce
// fuori"): niente caso. La voce parte ogni volta che si tiene una sgommata
// vera (gomme che stridono, SOGLIA) per WICKED_TENUTA_S di fila, sopra
// WICKED_V della punta, restando in strada. Poi come prima: una volta per
// curva e non prima di PAUSA_S. Misurato (pilota automatico, 6 livelli x 2
// min): ~2 al minuto guidando al limite; il caso al 15% ne dava ~0.75.
constexpr f32 WICKED_TENUTA_S = 1.0f;
constexpr f32 WICKED_V = 0.85f;
constexpr f32 AFFIANCATA_DX = 650.0f;          // auto "affiancata" per lo sterzo pieno della sportellata
// Chi arriva da dietro passa accanto al giocatore a questa distanza laterale
// (Andrea 08/11: prima si spostava sull'altro lato della strada e non lo si
// poteva mai toccare di fianco).
constexpr f32 RIVALE_SORPASSO_DX = 360.0f;
constexpr f32 RIVALE_X_MAX = 650.0f;           // laterale massimo di un rivale (unita' di corsia)
// Traffico comune (Andrea 27/10): pochi veicoli lenti, uno ogni 3-4 s a tutta
// velocita'. Velocita' 35-55% della punta del giocatore.
constexpr f32 TRAFFICO_VEL_MIN = 0.35f;
constexpr f32 TRAFFICO_VEL_PASSO = 0.05f;        // + 0..4 passi
constexpr f32 TRAFFICO_PRIMO = 30000.0f;         // primo veicolo, davanti alla griglia
constexpr f32 TRAFFICO_DISTANZA_MIN = 45000.0f;  // fra un veicolo e il successivo
constexpr u32 TRAFFICO_DISTANZA_VAR = 25000u;    // + 0..25000
constexpr f32 TRAFFICO_DIETRO = 3000.0f;         // superato di tanto: torna davanti
constexpr f32 TRAFFICO_MARGINE_BIVIO = 2000.0f;  // nessun veicolo nuovo nella zona del bivio
constexpr f32 TRAFFICO_CODA = 3000.0f;           // stessa corsia: si accoda a chi e' davanti
constexpr f32 TRAFFICO_DIETRO_MARGINE_X = 160.0f; // da dietro: corsia del giocatore con un po' di margine (27/11)
constexpr f32 TRAFFICO_LATERALE_PER_S = 900.0f;
constexpr f32 TRAFFICO_CORSIA = 1200.0f;         // larghezza corsia = mezza strada normale
// Sollevamento: parte sopra il 98% della velocita' massima con curva quasi
// nulla, sale in ~0.8 s fino a SOLLEVAMENTO_MAX_PX, ondeggia piano e ricade
// in ~0.3 s appena si frena, si curva o si esce di strada.
// BLOCCATO (Andrea 06/11): sollevamento e salti dell'auto in REGOLE_AUTO_GIOCATORE.md, gli agenti non li cambiano.
constexpr f32 SOLLEVAMENTO_SOGLIA_V = 0.98f; // ~287 km/h, ~8 s di gas pieno in rettilineo
constexpr f32 SOLLEVAMENTO_CURVA_MAX = 0.15f;
constexpr f32 SOLLEVAMENTO_MAX_PX = 3.0f; // Andrea 08/11 sera: si stacca appena, niente razzo (07/11 era 7)
constexpr f32 RAZZO_ATTESA_S = 1.0f;      // secondi alla punta in rettilineo prima del decollo
constexpr f32 PONTE_GIUNTO_M = 12.0f;     // giunti del ponte: un "tac" ogni 12 m (~7 al secondo alla punta)
constexpr f32 SOLLEVAMENTO_SALITA_S = 0.8f;
constexpr f32 SOLLEVAMENTO_DISCESA_S = 0.3f;
// Passaggio assistito al bivio (feedback Andrea 23/10): niente spinta delle
// curve, niente crash, l'auto e' accompagnata verso il centro del ramo piu'
// vicino (lo sterzo vince sempre, cosi' si sceglie ancora il ramo). Entra in
// mezzo secondo e a inizio tappa nuova si spegne in 2.5 s.
constexpr f32 ASSIST_ENTRATA_S = 0.5f;
constexpr f32 ASSIST_USCITA_S = 2.5f;
constexpr f32 ASSIST_RICHIAMO_TAU_S = 0.6f;
constexpr u32 CARTELLONI_OGNI_SEG = 10;     // in media un cartellone ogni 10 segmenti (~10%)
// Oggetti decorativi (Andrea 27/10 sera): mai sul tracciato, a bordo strada o
// sparsi nel paesaggio. Distanze dal bordo della carreggiata, unita' mondo.
constexpr f32 OGGETTI_PASSO_Z = 1600.0f;     // una fila ogni 1600 unita' di strada
constexpr f32 OGGETTI_BORDO_MIN = 250.0f;    // fascia bordo strada: da 250 ...
constexpr f32 OGGETTI_BORDO_MAX = 900.0f;    // ... a 900 dal bordo
constexpr f32 OGGETTI_PAESAGGIO_MAX = 5000.0f; // fascia paesaggio: fino a 5000 dal bordo
constexpr f32 OGGETTO_ALTEZZA_MONDO = 1280.0f; // oggetti alti: altezza a schermo come ~2 auto
constexpr f32 BIVIO_ISTERESI = 300.0f;     // unita' mondo: cambio di ramo seguito solo se piu' vicini all'altro di tanto
constexpr f32 ASSIST_RICHIAMO_MAX = 250.0f; // unita'/s, sotto lo sterzo (>= 510 in alto)
constexpr f32 VELOCITA_MAX_KMH = 293.0f; // velocita' massima mostrata (come l'originale)
constexpr f32 TEMPO_EXTRA_AVVISO_S = 2.5f; // "TEMPO EXTRA" a schermo dopo un checkpoint
// Salto sui dossi (Andrea 29/10): se la strada scende piu' in fretta di quanto
// la gravita' tiri giu' l'auto, l'auto si stacca e vola per inerzia.
constexpr f32 SALTO_GRAVITA = 7000.0f;     // unita' mondo / s^2 (piu' bassa = salti piu' frequenti)
constexpr f32 SALTO_SOGLIA_V = 0.6f;       // sotto il 60% della velocita' massima resta incollata
constexpr f32 SALTO_PX_PER_UNITA = 0.02f;  // quota sopra la strada -> pixel a schermo (06/11: dimezzato)
constexpr f32 SALTO_MAX_PX = 6.0f;
constexpr f32 SALTO_V_DISCONTINUITA = 60000.0f; // oltre: salto di quota del tracciato, non un dosso

// Legge un file intero (vuoto se manca): solo in init, mai nel ciclo di gioco.
std::string leggiFileTesto(const std::string& path) {
    std::string testo;
    std::FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return testo;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) testo.append(buf, n);
    std::fclose(f);
    return testo;
}

// AUTO1 A2: posizioni dei componenti dell'auto da auto_giocatore.json
// (dati/sprite_raw/giocatore/, G-A1 del @grafico). Ogni voce di "fotogrammi"
// da' i centri in texel della griglia "griglia" (64x32); i nomi sono quelli
// dei fotogrammi d'agente e si mappano sulle pose del motore. Se il file
// manca o e' illeggibile i componenti restano senza posizioni: il Renderer
// usa il disegno sintetico di oggi, mai un crash.
void caricaPuntiComponentiGiocatore(Renderer& ren, const std::string& percorso) {
    JsonReader j(leggiFileTesto(percorso));
    if (!j.parse() || !jsonIsObject(j.valore())) {
        std::printf("giocatore: %s illeggibile: componenti senza posizioni\n", percorso.c_str());
        return;
    }
    const JsonObject& radice = jsonAsObject(j.valore());
    JsonValue gv, fv;
    if (jsonGet(radice, "griglia", gv) && jsonIsObject(gv)) {
        const JsonObject& g = jsonAsObject(gv);
        JsonValue wv, hv;
        if (jsonGet(g, "w", wv) && jsonIsNumber(wv) && jsonGet(g, "h", hv) && jsonIsNumber(hv))
            ren.impostaGrigliaComponenti((i32)jsonAsNumber(wv), (i32)jsonAsNumber(hv));
    }
    if (!jsonGet(radice, "fotogrammi", fv) || !jsonIsObject(fv)) return;
    const JsonObject& fotogrammi = jsonAsObject(fv);
    auto leggiPunto = [](const JsonObject& o, const char* chiave, f32 out[2]) {
        JsonValue v;
        if (!jsonGet(o, chiave, v) || !jsonIsArray(v)) return false;
        const JsonArray& a = jsonAsArray(v);
        if (a.size() < 2 || !jsonIsNumber(a[0]) || !jsonIsNumber(a[1])) return false;
        out[0] = (f32)jsonAsNumber(a[0]);
        out[1] = (f32)jsonAsNumber(a[1]);
        return true;
    };
    struct Mappa { const char* nome; i32 posa; };
    static const Mappa MAPPA[] = {
        {"auto_giocatore_dritta", POSA_GIOCATORE_DRITTA},
        {"auto_giocatore_sterzo_sx_leggero", POSA_GIOCATORE_SX_1},
        {"auto_giocatore_sterzo_sx_leggero", POSA_GIOCATORE_SX_2},
        {"auto_giocatore_sterzo_sx_forte", POSA_GIOCATORE_SX_3},
        {"auto_giocatore_sterzo_sx_forte", POSA_GIOCATORE_SX_4},
        {"auto_giocatore_sterzo_dx_leggero", POSA_GIOCATORE_DX_1},
        {"auto_giocatore_sterzo_dx_leggero", POSA_GIOCATORE_DX_2},
        {"auto_giocatore_sterzo_dx_forte", POSA_GIOCATORE_DX_3},
        {"auto_giocatore_sterzo_dx_forte", POSA_GIOCATORE_DX_4},
        {"auto_giocatore_salita", POSA_GIOCATORE_SALITA},
        {"auto_giocatore_discesa", POSA_GIOCATORE_DISCESA},
    };
    for (const Mappa& m : MAPPA) {
        JsonValue vo;
        if (!jsonGet(fotogrammi, m.nome, vo) || !jsonIsObject(vo)) continue;
        const JsonObject& o = jsonAsObject(vo);
        Renderer::PuntiComponenti p;
        if (leggiPunto(o, "ruota_sx", p.ruotaSx) && leggiPunto(o, "ruota_dx", p.ruotaDx) &&
            leggiPunto(o, "fanale_sx", p.fanaleSx) && leggiPunto(o, "fanale_dx", p.fanaleDx) &&
            leggiPunto(o, "scarico_sx", p.scaricoSx) && leggiPunto(o, "scarico_dx", p.scaricoDx)) {
            p.validi = true;
            ren.impostaPuntiComponenti(m.posa, p);
        }
    }
}

// Espande il campo "tracciato" di livello.json in descrittori di strada.
// Ogni voce e' una stringa (nome tratto) oppure un oggetto
// {"tratto": "nome", "lunghezza": 500, ...override...}; le definizioni base
// sono in motore_nuovo/dati/tracciati/tratti.json.
// Restituisce true se almeno un tratto e' espanso. Se manca il file, la
// libreria e' illeggibile o una voce e' sconosciuta, quella voce e' saltata;
// quando out resta vuoto il chiamante usa il campo "segmenti" (compatibile
// con i tracciati gia' esistenti).
// Campi di un tratto (libreria tratti.json o override nel livello): solo quelli
// presenti sovrascrivono d. "larghezza": 1 = 2 corsie, 2 = 4 corsie.
// "dune" + "onde": dossi sopra la quota del tratto (v. Road::SegmentDesc).
void leggiCampiTratto(const JsonObject& o, Road::SegmentDesc& d) {
    JsonValue cv, hv, lv, ev, uv, wv, dv, ov, av;
    if (jsonGet(o, "curva", cv) && jsonIsNumber(cv)) d.curva = (f32)jsonAsNumber(cv);
    if (jsonGet(o, "collina", hv) && jsonIsNumber(hv)) d.collina = (f32)jsonAsNumber(hv);
    if (jsonGet(o, "lunghezza", lv) && jsonIsNumber(lv)) {
        i32 l = (i32)jsonAsNumber(lv);
        if (l > 0) d.lunghezza = l;
    }
    if (jsonGet(o, "entrata", ev) && jsonIsNumber(ev)) {
        i32 e = (i32)jsonAsNumber(ev);
        if (e >= 0) d.entrata = e;
    }
    if (jsonGet(o, "uscita", uv) && jsonIsNumber(uv)) {
        i32 u = (i32)jsonAsNumber(uv);
        if (u >= 0) d.uscita = u;
    }
    if (jsonGet(o, "larghezza", wv) && jsonIsNumber(wv)) {
        d.larghezza = std::clamp((f32)jsonAsNumber(wv), 1.0f, 2.0f);
    }
    if (jsonGet(o, "dune", dv) && jsonIsNumber(dv)) d.dune = std::clamp((f32)jsonAsNumber(dv), -0.2f, 0.2f);
    if (jsonGet(o, "onde", ov) && jsonIsNumber(ov)) d.onde = std::max(0, (i32)jsonAsNumber(ov));
    if (jsonGet(o, "acqua", av) && jsonIsNumber(av)) d.acqua = (f32)jsonAsNumber(av);
    JsonValue aq;
    if (jsonGet(o, "acqua_quota", aq) && jsonIsNumber(aq)) d.acquaQuota = std::clamp((f32)jsonAsNumber(aq), -1.0f, 1.0f);
    JsonValue sv;
    if (jsonGet(o, "sospeso", sv) && jsonIsNumber(sv)) d.sospeso = (f32)jsonAsNumber(sv);
    // PERC1 D2: densita' di traffico del tratto (moltiplicatore, default 1.0).
    JsonValue tv;
    if (jsonGet(o, "traffico", tv) && jsonIsNumber(tv))
        d.traffico = std::clamp((f32)jsonAsNumber(tv), 0.2f, 2.0f);
    // PERC1 D4: galleria del tratto (0/1, default 0).
    JsonValue gv;
    if (jsonGet(o, "galleria", gv) && jsonIsNumber(gv)) d.galleria = (f32)jsonAsNumber(gv);
    // Incroci a 90 gradi del tratto (Andrea 08/11, citta').
    JsonValue iv;
    if (jsonGet(o, "incroci", iv) && jsonIsNumber(iv)) d.incroci = std::clamp((i32)jsonAsNumber(iv), 0, 4);
}

// nomi (facoltativo): il nome di ogni tratto letto, nello stesso ordine di out
// (serve al paesaggio a zone).
bool leggiTracciato(const JsonValue& campoTracciato, std::vector<Road::SegmentDesc>& out,
                    std::vector<std::string>* nomi = nullptr) {
    if (!jsonIsArray(campoTracciato)) return false;
    const JsonArray& arr = jsonAsArray(campoTracciato);
    if (arr.empty()) return false;

    JsonReader tratti(leggiFileTesto("motore_nuovo/dati/tracciati/tratti.json"));
    if (!tratti.parse()) return false;
    const JsonValue* radice = &tratti.valore();
    if (!radice || !jsonIsObject(*radice)) return false;
    JsonValue campoLib;
    if (!jsonGet(jsonAsObject(*radice), "tratti", campoLib) || !jsonIsObject(campoLib)) return false;
    const JsonObject& lib = jsonAsObject(campoLib);

    std::map<std::string, Road::SegmentDesc> libreria;
    for (const auto& kv : lib) {
        if (!jsonIsObject(kv.second)) continue;
        const JsonObject& o = jsonAsObject(kv.second);
        Road::SegmentDesc d;
        leggiCampiTratto(o, d);
        libreria.emplace(kv.first, d);
    }

    out.clear();
    if (nomi) nomi->clear();
    for (const JsonValue& v : arr) {
        Road::SegmentDesc d;
        const JsonObject* o = nullptr;
        std::string nome;
        if (jsonIsString(v)) {
            nome = jsonAsString(v);
        } else if (jsonIsObject(v)) {
            o = &jsonAsObject(v);
            JsonValue idv;
            if (!jsonGet(*o, "tratto", idv) || !jsonIsString(idv)) continue;
            nome = jsonAsString(idv);
        } else {
            continue;
        }
        auto it = libreria.find(nome);
        if (it == libreria.end()) continue;
        d = it->second;
        if (o) leggiCampiTratto(*o, d); // override del livello
        if (d.lunghezza > 0) {
            out.push_back(d);
            if (nomi) nomi->push_back(nome);
        }
    }
    return !out.empty();
}
}

std::string Game::percorsoDati(const std::string& relativo) const {
    return radiceDati_.empty() ? relativo : radiceDati_ + "/" + relativo;
}

Game::Game() : Game(12345u) {}

Game::Game(u32 seed) : seed_(seed), rng_(seed_), fb_(), pal_(), ren_(fb_, pal_), showManager_(seed_) {
    audioBuf_.resize(AUDIO_FRAME_SAMPLES * 2, 0);
    sprites_.reserve(6); // niente allocazioni per traffico dopo il primo frame
    scenaSprites_.reserve(16); // cresce a init() con i cartelloni
    ren_.impostaOggettiTerra(&oggettiTerra_); // boe, barche, faro sotto il ponte (Andrea 07/11)
    {
        // Semaforo degli incroci (Andrea 08/11: "sempre verde"): palo grigio,
        // scatola scura, rosso e giallo spenti, verde acceso. 9x36 pixel.
        static const char* righe[36] = {
            " 2222222 ", " 2222222 ", " 2233322 ", " 2233322 ", " 2233322 ", " 2222222 ",
            " 2244422 ", " 2244422 ", " 2244422 ", " 2222222 ", " 2265522 ", " 2255522 ",
            " 2255522 ", " 2222222 ", " 2222222 ", "   711   ", "   711   ", "   711   ",
            "   711   ", "   711   ", "   711   ", "   711   ", "   711   ", "   711   ",
            "   711   ", "   711   ", "   711   ", "   711   ", "   711   ", "   711   ",
            "   711   ", "   711   ", "   711   ", "   711   ", "  71111  ", "  11111  "};
        semaforo_.width = 9;
        semaforo_.height = 36;
        semaforo_.palette = {0x00000000u, 0xFF5E5E68u, 0xFF1C1C22u, 0xFF4A1C1Cu, 0xFF4A421Cu,
                             0xFF3CEB6Eu, 0xFFC8FFD2u, 0xFF9A9AA6u};
        semaforo_.pixels.assign(9 * 36, 0);
        for (i32 y = 0; y < 36; ++y)
            for (i32 x = 0; x < 9; ++x)
                semaforo_.pixels[(size_t)(y * 9 + x)] = righe[y][x] == ' ' ? 0 : (u8)(righe[y][x] - '0');
    }
    {
        // Cartello "incrocio pericoloso" (Andrea 11/11): triangolo bordato di
        // rosso, fondo crema, croce nera, palo grigio. 17x33 pixel; ombra a
        // destra con dithering a scacchiera (rosso/rosso scuro, crema/crema
        // scura), niente colori in piu'. Oggetto a se', non e' un cartellone sponsor.
        static const char* righe[33] = {
            "        1        ", "       112       ", "       111       ", "      11321      ",
            "      11312      ", "     1135312     ", "     1135421     ", "    113353421    ",
            "   11333533421   ", "   11355555312   ", "  1133335334312  ", "  1133335333421  ",
            " 113333333333421 ", " 111111111111112 ", "21212121212121212", "       667       ",
            "       666       ", "       667       ", "       666       ", "       667       ",
            "       666       ", "       667       ", "       666       ", "       667       ",
            "       666       ", "       667       ", "       666       ", "       667       ",
            "       666       ", "       667       ", "       666       ", "       667       ",
            "      76667      "};
        cartelloIncrocio_.width = 17;
        cartelloIncrocio_.height = 33;
        cartelloIncrocio_.palette = {0x00000000u, 0xFFE8203Cu, 0xFF8A1028u, 0xFFF4EED8u, 0xFFC8C0A8u,
                                     0xFF141418u, 0xFF9A9AA6u, 0xFF5E5E68u};
        cartelloIncrocio_.pixels.assign(17 * 33, 0);
        for (i32 y = 0; y < 33; ++y)
            for (i32 x = 0; x < 17; ++x)
                cartelloIncrocio_.pixels[(size_t)(y * 17 + x)] = righe[y][x] == ' ' ? 0 : (u8)(righe[y][x] - '0');
    }
    for (const char* n : {"lato_berlina_gialla", "lato_berlina_verde", "lato_furgone_bianco", "lato_bus_rosso"})
        ren_.aggiungiIncrocioSprite(caricaSpriteRaw(percorsoDati(std::string("motore_nuovo/dati/sprite_raw/traffico_incrocio/") + n + ".sglraw")));
    ren_.impostaLogo(caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/ui/logo_openrun.sglraw"))); // logo ufficiale di Andrea (04/12), menu e splash
    ren_.impostaLogoGrande(caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/ui/logo_openrun_grande.sglraw"))); // schermata iniziale (29/12)
}

// V50 (18/12, Andrea): distanza minima tra oggetti vicini. Gli oggetti mobili
// (paesaggio, scenografia) si spostano verso l'esterno quando toccano un vicino
// o un cartellone sponsor, e se non c'e' spazio vengono tolti. Cartelloni e
// oggetti fissi non si toccano mai. Deterministico: ordine per profondita'.
namespace {
void sistemaDistanzaOggetti(std::vector<SpriteInstance>& mobili, const std::vector<SpriteInstance>& fissi,
                            i32& spostati, i32& tolti) {
    constexpr f32 FINESTRA_Z = 300.0f;   // oltre questa distanza in profondita' non si toccano
    constexpr f32 DISTANZA_MIN = 120.0f; // spazio libero minimo tra le sagome (unita' mondo)
    constexpr f32 SPOSTA_MAX = 600.0f;   // quanto un oggetto puo' allontanarsi dal bordo
    constexpr f32 FUORI_VISTA = 1800.0f; // oltre questa distanza dal bordo: solo niente sovrapposizioni
    struct Ingombro { f32 z, x, mezzo; };
    auto mezzoDi = [](const SpriteInstance& o) -> f32 {
        return o.sprite ? 0.5f * (f32)o.sprite->width * Renderer::SPRITE_WORLD_PX * o.scale : 0.0f;
    };
    std::vector<Ingombro> libero;
    libero.reserve(fissi.size() + mobili.size());
    for (const SpriteInstance& f : fissi)
        if (f.sprite) libero.push_back({f.worldZ, f.worldX, mezzoDi(f)});
    std::sort(mobili.begin(), mobili.end(), [](const SpriteInstance& a, const SpriteInstance& b) {
        return a.worldZ != b.worldZ ? a.worldZ < b.worldZ : a.worldX < b.worldX;
    });
    std::vector<SpriteInstance> tenuti;
    tenuti.reserve(mobili.size());
    // Gli oggetti gia' sistemati vanno in z crescente: quelli rimasti oltre la
    // finestra non servono piu' (Andrea 29/12, caricamento piu' corto).
    const size_t nFissi = libero.size();
    size_t primo = nFissi;
    for (SpriteInstance m : mobili) {
        if (!m.sprite) continue;
        while (primo < libero.size() && std::fabs(libero[primo].z - m.worldZ) >= FINESTRA_Z) ++primo;
        const f32 mezzo = mezzoDi(m);
        const f32 x0 = m.worldX;
        const f32 lato = x0 < 0.0f ? -1.0f : 1.0f;
        bool ok = false;
        for (i32 tentativo = 0; tentativo < 4 && !ok; ++tentativo) {
            ok = true;
            for (size_t j = nFissi > 0 ? 0 : primo; j < libero.size(); j = j + 1 == nFissi ? primo : j + 1) {
                const Ingombro& k = libero[j];
                if (std::fabs(k.z - m.worldZ) >= FINESTRA_Z) continue;
                if ((k.x < 0.0f) != (m.worldX < 0.0f)) continue; // lati opposti: non si toccano
                // Lontano dalla strada (fuori dalla vista da vicino) basta non sovrapporsi:
                // li' restano anche vicinanze leggere (Andrea 19/12).
                const f32 spazio = std::fabs(m.worldX) < FUORI_VISTA ? DISTANZA_MIN : 0.0f;
                const f32 minimo = mezzo + k.mezzo + spazio;
                const f32 distanza = std::fabs(m.worldX - k.x);
                if (distanza >= minimo) continue;
                ok = false;
                // Un vicino piu' esterno non si scavalca: questo oggetto va tolto.
                if (std::fabs(k.x) > std::fabs(m.worldX)) { tentativo = 4; break; }
                m.worldX += lato * (minimo - distanza);
                break;
            }
            if (std::fabs(m.worldX - x0) > SPOSTA_MAX) break;
        }
        // Lontano dalla strada un oggetto che non trova spazio resta dov'e': da
        // li' la vicinanza non si nota. Vicino alla strada si toglie.
        const bool lontano = std::fabs(m.worldX) >= FUORI_VISTA;
        if (!lontano && (!ok || std::fabs(m.worldX - x0) > SPOSTA_MAX)) { ++tolti; continue; }
        if (lontano && std::fabs(m.worldX - x0) > SPOSTA_MAX) m.worldX = x0 + lato * SPOSTA_MAX;
        if (m.worldX != x0) ++spostati;
        libero.push_back({m.worldZ, m.worldX, mezzo});
        tenuti.push_back(m);
    }
    mobili = std::move(tenuti);
}
} // namespace

void Game::caricaLivello(const std::string& livelloId) {
    for (i32 passo = 0; passo < PASSI_LIVELLO; ++passo) caricaLivelloPasso(livelloId, passo);
}

void Game::caricaLivelloPasso(const std::string& livelloId, i32 passo) {
    // I passi del caricamento, in ordine. Separati perche' la tappa seguente si
    // prepara un passo per fotogramma (game/passaggio_tappa.cpp, Andrea 29/12).
    const auto cronoInizio = std::chrono::steady_clock::now();
    if (passo == 0) msLivello_ = 0.0f;
    switch (passo) {
    case 0: caricaTracciato(livelloId); break;
    case 1: caricaOggettiStrada(livelloId); break; // DECO1 2c: sprite da tema_grafico.oggetti_bordo_strada
    case 2: sistemaOggettiStrada(livelloId); break;
    case 3: preparaViale(livelloId); break; // Andrea 20/12: via Monsignor Nogara (game/viale.cpp)
    case 4:
        applicaRitocchi(livelloId); // Andrea 29/12: oggetti sistemati sulla mappa (game/ritocchi.cpp)
        separaIngombri(livelloId); // Andrea 29/12: niente oggetti dentro i palazzi (game/ingombri.cpp)
        break;
    default: ordinaSpriteFissi(); break;
    }
    // V8: riga di misura, ms di tutti i passi insieme (solo log, niente logica).
    msLivello_ += std::chrono::duration<f32, std::milli>(std::chrono::steady_clock::now() - cronoInizio).count();
    if (passo == PASSI_LIVELLO - 1) std::printf("CARICAMENTO livello %s %.1f ms\n", livelloId.c_str(), (double)msLivello_);
}

void Game::caricaTracciato(const std::string& livelloId) {
    // Tracciato da dati: legge il campo "segmenti" (array di {curva, collina,
    // lunghezza}) da motore_nuovo/dati/livelli/<livelloId>/livello.json.
    // Se il campo manca o il file e' illeggibile, usa il fallback deterministico
    // hardcoded sotto. Stesso seme = stesso tracciato (determinismo).
    // livello.json letto e analizzato una volta sola: ne usano i dati
    // sia i segmenti sia i cartelloni (prima il file veniva letto due volte).
    JsonReader livello(leggiFileTesto(percorsoDati("motore_nuovo/dati/livelli/" + livelloId + "/livello.json")));
    const JsonValue* radiceLivello = livello.parse() ? &livello.valore() : nullptr;
    leggiTemaDaFile(radiceLivello); // colori di ambiente e stile dei cartelloni
    leggiNotte(radiceLivello);      // Andrea 20/12: blocco "notte" (game/notte.cpp)
    leggiSole(radiceLivello);       // Andrea 29/12: blocco "sole" (render/sole.cpp)
    leggiViale(radiceLivello);      // Andrea 20/12: blocco "viale" (game/viale.cpp)

    std::vector<Road::SegmentDesc> descs;
    std::vector<std::string> nomiTratti; // per il paesaggio a zone
    bool daFile = false;
    road_.impostaBivioSeg(Road::BIVIO_SEG);
    if (radiceLivello && jsonIsObject(*radiceLivello)) {
        const JsonObject& rootLivello = jsonAsObject(*radiceLivello);
        JsonValue campoBivio;
        if (jsonGet(rootLivello, "bivio_segmenti", campoBivio) && jsonIsNumber(campoBivio))
            road_.impostaBivioSeg((i32)jsonAsNumber(campoBivio));
        JsonValue campoTracciato;
        if (jsonGet(rootLivello, "tracciato", campoTracciato) && jsonIsArray(campoTracciato)) {
            daFile = leggiTracciato(campoTracciato, descs, &nomiTratti) && !descs.empty();
        }
    }
    if (!daFile) {
        nomiTratti.clear();
        daFile = leggiSegmentiDaFile(radiceLivello, descs) && !descs.empty();
    }
    // Incroci per livello (Andrea 11/11: "potrebbe essere messo da qualche
    // altra parte"): campo opzionale "incroci" di livello.json, {"tratto": n}
    // o {"tratto#2": n} come per il paesaggio. Aggiunge incroci al tratto di
    // quel livello senza toccare tratti.json: curve, colline e lunghezze uguali.
    if (radiceLivello && jsonIsObject(*radiceLivello) && nomiTratti.size() == descs.size()) {
        JsonValue campoIncroci;
        if (jsonGet(jsonAsObject(*radiceLivello), "incroci", campoIncroci) && jsonIsObject(campoIncroci)) {
            const JsonObject& perTratto = jsonAsObject(campoIncroci);
            std::map<std::string, i32> volte;
            for (size_t k = 0; k < descs.size(); ++k) {
                const i32 n = ++volte[nomiTratti[k]];
                JsonValue v;
                if ((jsonGet(perTratto, nomiTratti[k] + "#" + std::to_string(n), v) ||
                     jsonGet(perTratto, nomiTratti[k], v)) && jsonIsNumber(v))
                    descs[k].incroci = std::clamp((i32)jsonAsNumber(v), 0, 4);
            }
        }
    }
    applicaCittaViva(descs); // V49 citta_viva: un isolato in piu' (chiave spenta = nulla)
    // Paesaggio a zone (Andrea 06/11): zona di ogni tratto da livello.json
    // "paesaggio" (base + tratti, "nome#2" = seconda volta che il tratto
    // compare). Senza il campo resta il posizionamento sparso di prima.
    leggiPaesaggio(radiceLivello);
    // V49 V9 scenografia: il campo nuovo si legge solo con la chiave accesa
    // (game/scenografia.h). Spenta o campo assente: nessuna voce, oggi.
    scenografiaVoci_.clear();
    if (scenografia_) leggiScenografia(radiceLivello, scenografiaVoci_);
    zonaSeg_.clear();
    std::vector<u8> zonePattern;
    if (paesaggioAttivo_ && nomiTratti.size() == descs.size()) {
        std::map<std::string, i32> volte;
        for (const std::string& nome : nomiTratti) {
            const i32 n = ++volte[nome];
            Zona z = zonaPredefinitaTratto(nome, paesaggioBase_);
            auto it = paesaggioTratti_.find(nome + "#" + std::to_string(n));
            if (it == paesaggioTratti_.end()) it = paesaggioTratti_.find(nome);
            if (it != paesaggioTratti_.end()) z = it->second;
            zonePattern.push_back((u8)z);
        }
    }
    if (daFile) {
        // Ripeti il pattern finche' il giro ha almeno 2*DRAW_DIST segmenti
        // ("lunghezza" conta segmenti): il tracciato e' un circuito; con troppo
        // pochi segmenti la proiezione con wrap mostrerebbe segmenti troppo lontani.
        std::vector<Road::SegmentDesc> pattern = std::move(descs);
        descs.clear();
        i32 segTotali = 0;
        const i32 minSeg = Road::DRAW_DIST * 2;
        while (segTotali < minSeg) {
            for (size_t p = 0; p < pattern.size(); ++p) {
                const Road::SegmentDesc& d = pattern[p];
                descs.push_back(d);
                const i32 n = d.lunghezza > 0 ? d.lunghezza : 1;
                segTotali += n;
                if (!zonePattern.empty()) zonaSeg_.insert(zonaSeg_.end(), (size_t)n, zonePattern[p]);
            }
        }
        road_.build(descs, seed_);
        // Una zona per segmento della Road (stesso conteggio di build()).
        if (!zonaSeg_.empty()) zonaSeg_.resize(road_.segments().size(), (u8)paesaggioBase_);
        // Portali nei passaggi di zona (Andrea 07/11, transizioni piu'
        // interessanti): portale con pannelli entrando e uscendo
        // dall'autostrada, arco di luci entrando e uscendo dalla citta'.
        // Mai nella zona del bivio (due carreggiate) ne' sul ponte.
        const i32 nZ = (i32)zonaSeg_.size();
        const i32 limite = nZ - road_.bivioSeg() - Road::BIVIO_RETTILINEO_PRIMA;
        for (i32 i = 1; i < nZ && i < limite; ++i) {
            const Zona prima = (Zona)zonaSeg_[(size_t)(i - 1)], ora = (Zona)zonaSeg_[(size_t)i];
            if (prima == ora || road_.segments()[(size_t)i].sospeso) continue;
            u8 tipo = 0;
            if (ora == Zona::Autostrada || prima == Zona::Autostrada) tipo = 2;
            else if (ora == Zona::Citta || prima == Zona::Citta) tipo = 3;
            if (tipo) road_.impostaPortale(i, tipo);
        }
    } else {
        // Fallback deterministico (hardcoded): 400 segmenti con pattern inventato.
        std::vector<f32> curves, hills;
        for (i32 i = 0; i < 400; ++i) {
            f32 c = 0.0f, h = 0.0f;
            if (i % 60 < 20) c = 0.6f;        // curva a destra
            if (i % 60 < 20 && i % 120 >= 60) c = -0.6f; // curva a sinistra
            if (i % 90 < 30) h = 0.15f;       // salita
            if (i % 90 < 30 && i % 180 >= 90) h = -0.15f; // discesa
            curves.push_back(c);
            hills.push_back(h);
        }
        road_.build(curves, hills, seed_);
    }

    // Cartelloni sponsor bordo strada.
    // Fonte dati: campo "cartelloni_sponsor" di
    // motore_nuovo/dati/livelli/<livelloId>/livello.json (scritto da @livelli,
    // voce 48): per ogni voce si usano segmento, lato e sponsor_id.
    // Se il campo manca (o il file e' illeggibile), si usa il posizionamento
    // casuale deterministico storico (Rng con seed_, seme di partita): scelta a
    // caso solo se il dato manca nel file. Campi mancanti dentro una voce
    // presente (lato, sponsor_id sconosciuto) si scelgono anch'essi con Rng(seed_).
    // Tutte le allocazioni avvengono qui (init): zero alloc nel ciclo di gioco.
    cartelloni_.clear();
    if (!sponsorSpriteIdx_.empty()) {
        const f32 latoSx = -1600.0f; // bordo strada sinistro (unita' mondo)
        const f32 latoDx = 1600.0f;  // bordo strada destro
        const i32 nSeg = (i32)road_.segments().size();
        std::vector<bool> segmentoOccupato(nSeg, false);
        Rng rndCartelloni(seed_);

        // 1) Posizioni esplicite da livello.json (campo cartelloni_sponsor).
        //    leggiCartelloniDaFile segna i segmenti usati in segmentoOccupato.
        const bool daFile = leggiCartelloniDaFile(radiceLivello, segmentoOccupato);

        // 2) Densita' totale cartelloni ~8-12% dei segmenti (Andrea 27/10 sera:
        //    erano troppi al 25%, ora circa un terzo: 1 segmento su 10). I segmenti senza
        //    cartellone esplicito vengono riempiti in modo deterministico
        //    (seed di tappa), senza sovrapporre le posizioni esplicite del file.
        //    Tutte le allocazioni avvengono qui (init): zero alloc per frame.
        i32 k = (i32)cartelloni_.size();
        for (i32 i = 0; i < nSeg; ++i) {
            if (segmentoOccupato[(size_t)i]) continue;
            if (rndCartelloni.next(CARTELLONI_OGNI_SEG) != 0) continue; // ~1 segmento su 10 con cartellone
            if (road_.sospesoAt((f32)(i * Road::SEG_LEN))) continue; // ponte e rampe: niente cartelloni sospesi nel vuoto
            SpriteInstance b;
            b.worldZ = (f32)(i * Road::SEG_LEN);
            b.worldX = (k & 1) ? latoDx : latoSx; // lato alternato: distribuzione bilanciata
            b.scale = 1.0f;
            b.sprite = ren_.sponsorSprite(sponsorSpriteIdx_[(size_t)sponsorDelLivello(rndCartelloni)]);
            b.paletteBase = 0;
            cartelloni_.push_back(b);
            segmentoOccupato[(size_t)i] = true;
            ++k;
        }
        const double densita = nSeg > 0 ? (double)cartelloni_.size() / (double)nSeg : 0.0;
        std::printf("cartelloni sulla pista: %zu (da file %s, densita ~%.1f%% del percorso)\n",
                    cartelloni_.size(), daFile ? "sì" : "no", densita * 100.0);
    }
    scenaSprites_.reserve(sprites_.capacity() + cartelloni_.size()); // zero alloc per frame a regime
    // Galleria (PERC1 D4): dentro la galleria niente cartelloni sponsor.
    cartelloni_.erase(std::remove_if(cartelloni_.begin(), cartelloni_.end(),
                                     [&](const SpriteInstance& b) { return road_.galleriaAt(b.worldZ); }),
                      cartelloni_.end());
    scenaSprites_.reserve(sprites_.capacity() + cartelloni_.size());

    // Skyline della tappa (DECO1 2b): raw del livello da
    // motore_nuovo/dati/sprite_raw/scenari/<livello>/skyline.sglraw (id del
    // catalogo tema_grafico.skyline, letto in leggiTemaDaFile). Caricato in
    // caricaLivello, quindi si rinnova a ogni cambio tappa (init e fineTappa):
    // cielo piatto se il raw manca o e' illeggibile. Zero alloc nel ciclo di gioco.
    Sprite skyline = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + livelloId + "/skyline.sglraw"));
    preparaNotte(livelloId); // Andrea 20/12: notte (lampioni; lo skyline notturno e' gia' nel PNG)
    if (skyline.width > 0) ren_.impostaSkyline(std::move(skyline));
    else ren_.impostaSkyline(Sprite{});
}

void Game::sistemaOggettiStrada(const std::string& livelloId) {
    // Strada larga (piu' corsie): cartelloni e oggetti si spostano con il
    // bordo, cosi' restano fuori dalla carreggiata. Il cartello del bivio
    // (worldX 0) non si sposta; al bivio la larghezza e' sempre 1.
    for (std::vector<SpriteInstance>* fissi : {&cartelloni_, &oggettiStrada_}) {
        for (SpriteInstance& f : *fissi) {
            const f32 extra = (road_.larghezzaAt(f.worldZ) - 1.0f) * Road::ROAD_HALF_WORLD;
            if (f.worldX < 0.0f) f.worldX -= extra;
            else if (f.worldX > 0.0f) f.worldX += extra;
        }
    }
    {
        // V50 (18/12): distanza minima tra oggetti vicini e dai cartelloni sponsor.
        i32 spostati = 0, tolti = 0;
        sistemaDistanzaOggetti(oggettiStrada_, cartelloni_, spostati, tolti);
        std::printf("distanza oggetti %s: %d spostati, %d tolti\n", livelloId.c_str(), spostati, tolti);
    }
}

namespace {
std::string nomeOggettoDaId(const std::string& id);
}

void Game::caricaOggettiStrada(const std::string& livelloId) {
    std::fill(std::begin(idxFrecce_), std::end(idxFrecce_), -1);
    // DECO1 2c: carica gli sprite raw degli oggetti bordo strada dichiarati in
    // tema_grafico.oggetti_bordo_strada e ne fissa le posizioni a bordo strada
    // (seme fisso, zero alloc nel ciclo di gioco).
    // Sono puramente decorativi: NON generano collisione (oggetti non solidi).
    oggettiStrada_.clear();
    oggettiTerra_.clear();
    ren_.clearOggettoSprites();
    oggettoPerNome_.clear();
    // V49 uscita_ponte: discesa dopo il ponte, per paesaggio, paletti e barriera.
    if (uscitaPonte_) {
        segnaUscitaPonte(road_, uscitaSeg_);
        ren_.impostaUscitaPonte(&uscitaSeg_);
    }
    const i32 nOggetti = (i32)oggettiBordoStrada_.size();
    const f32 giro = (f32)road_.totalLength();
    // Indice sprite per ogni id: registra prima tutti gli sprite, cosi' i
    // puntatori restituiti da oggettoSprite() restano validi (nessuna rialloc
    // dopo la creazione delle istanze).
    std::vector<i32> idxPerId(nOggetti, -1);
    for (i32 j = 0; j < nOggetti; ++j) {
        std::string nome = nomeOggettoDaId(oggettiBordoStrada_[j]);
        Sprite s = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + livelloId + "/" + nome + ".sglraw"));
        if (s.width > 0) oggettoPerNome_[nome] = idxPerId[j] = ren_.aggiungiOggettoSprite(std::move(s));
    }
    // Ponte (Andrea 06/11): niente pannelli o ringhiere ai lati. Il ponte
    // resta aperto sull'acqua, "l'emozione di correre sospesi": il bordo e'
    // solo il filo grigio/bianco del parapetto basso (Renderer).
    const bool conBivio = tappaConBivio(livelloId);
    const f32 zBivioInizio = conBivio ? road_.bivioInizioZ() : giro;
    if (paesaggioAttivo_ && !zonaSeg_.empty() && giro > 0.0f) {
        // Paesaggio a zone (Andrea 06/11): prima si registrano tutti gli sprite
        // (i puntatori del Renderer restano validi), poi si dispongono.
        auto carica = [&](const std::string& cartella, const std::string& nome) {
            Sprite s = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + cartella + "/" + nome + ".sglraw"));
            if (s.width <= 0) return -1;
            const i32 idx = ren_.aggiungiOggettoSprite(std::move(s));
            oggettoPerNome_[cartella == livelloId ? nome : cartella + "/" + nome] = idx;
            return idx;
        };
        std::vector<std::vector<i32>> idxRuolo(4);
        for (size_t r = 0; r < 4; ++r)
            for (const std::string& id : paesaggioPezzi_[r]) {
                const i32 idx = carica(livelloId, nomeOggettoDaId(id));
                if (idx >= 0) idxRuolo[r].push_back(idx);
            }
        const i32 idxDx = carica("comuni", "freccia_curva_dx");
        const i32 idxSx = carica("comuni", "freccia_curva_sx");
        // PERC1 D3: frecce con segno del dosso per curve cieche (dune > 0), se presenti.
        const i32 idxCrestaDx = carica("comuni", "freccia_cresta_dx");
        const i32 idxCrestaSx = carica("comuni", "freccia_cresta_sx");
        const i32 frecce[4] = {idxDx, idxSx, idxCrestaDx, idxCrestaSx};
        std::copy(frecce, frecce + 4, idxFrecce_);
        // Pezzi comuni del ponte: registrati prima di prendere i puntatori.
        const char* kPonte[6] = {"boa", "barca", "scoglio", "faro", "ombrellone", "motoscafo"};
        i32 idxPonte[6];
        for (i32 q = 0; q < 6; ++q) idxPonte[q] = carica("comuni", kPonte[q]);
        // Galleria (PERC1 G2): trama delle pareti e plafoniera del grafico.
        ren_.impostaGalleriaSprites(carica("comuni", "parete_galleria"), carica("comuni", "luce_galleria"));
        PezziPaesaggio pz;
        for (i32 j = 0; j < nOggetti; ++j) {
            const Sprite* s = idxPerId[j] >= 0 ? ren_.oggettoSprite(idxPerId[j]) : nullptr;
            if (!s) continue;
            (s->height >= 96 ? pz.lampioni : pz.arredo).push_back(s); // alti = lampioni e pali
        }
        std::vector<const Sprite*>* ruoli[4] = {&pz.ciuffi, &pz.cespugli, &pz.alberi, &pz.edifici};
        for (size_t r = 0; r < 4; ++r)
            for (i32 idx : idxRuolo[r]) ruoli[r]->push_back(ren_.oggettoSprite(idx));
        pz.frecciaDx = idxDx >= 0 ? ren_.oggettoSprite(idxDx) : nullptr;
        pz.frecciaSx = idxSx >= 0 ? ren_.oggettoSprite(idxSx) : nullptr;
        pz.frecciaCrestaDx = idxCrestaDx >= 0 ? ren_.oggettoSprite(idxCrestaDx) : nullptr;
        pz.frecciaCrestaSx = idxCrestaSx >= 0 ? ren_.oggettoSprite(idxCrestaSx) : nullptr;
        pz.densitaAlberi = paesaggioDensitaAlberi_;
        disponiPaesaggio(road_, zonaSeg_, pz, zBivioInizio, seed_, oggettiStrada_);
        if (trafficoColori_) { // Andrea 20/12: carrozzerie coi colori disegnati per questo livello
            std::vector<const Sprite*> pezzi = pz.edifici;
            pezzi.insert(pezzi.end(), pz.arredo.begin(), pz.arredo.end());
            pezzi.insert(pezzi.end(), pz.lampioni.begin(), pz.lampioni.end());
            coloraTrafficoDaLivello(pezzi);
        }
        // PERC1 D4: niente oggetti/cartelloni/alberi dentro la galleria.
        oggettiStrada_.erase(std::remove_if(oggettiStrada_.begin(), oggettiStrada_.end(),
                                            [&](const SpriteInstance& o) { return road_.galleriaAt(o.worldZ); }),
                             oggettiStrada_.end());
        // Dintorni del ponte (Andrea 07/11): boe, barche, scogli e faro sul
        // mare, alberi e cespugli sul prato basso sotto le rampe.
        PezziPonte pp;
        const Sprite** dest[6] = {&pp.boa, &pp.barca, &pp.scoglio, &pp.faro, &pp.ombrellone, &pp.motoscafo};
        for (i32 q = 0; q < 6; ++q) *dest[q] = idxPonte[q] >= 0 ? ren_.oggettoSprite(idxPonte[q]) : nullptr;
        disponiTerraPonte(road_, pz, pp, seed_, oggettiTerra_);
        if (uscitaPonte_) disponiUscitaPonte(road_, uscitaSeg_, pz, pp, seed_, oggettiTerra_); // V49 uscita_ponte
        caricaScenografia(livelloId); // V49 V9: dopo l'ultimo uso dei puntatori del paesaggio
        std::printf("paesaggio %s: %zu oggetti a zone\n", livelloId.c_str(), oggettiStrada_.size());
        return;
    }
    if (giro <= 0.0f) return;
    if (nOggetti == 0) { caricaScenografia(livelloId); return; }
    // Posizioni (Andrea 27/10 sera): mai sul tracciato. Per ogni fila, un
    // oggetto a bordo strada (lato alternato) e uno nel paesaggio dal lato
    // opposto, a distanza variabile dal seme (deterministico). La distanza si
    // misura dal bordo della carreggiata al bordo dello sprite, quindi anche gli
    // oggetti larghi restano fuori strada. Nella zona del bivio la carreggiata e'
    // larga quanto i due rami: lo stesso margine parte dal bordo esterno dei rami.
    const f32 bordo = Road::ROAD_WIDTH * 0.5f;
    const f32 bordoBivio = Road::BIVIO_DIST + bordo;
    Rng rnd(seed_ ^ 0x4F474745u);
    i32 k = 0;
    for (f32 z = OGGETTI_PASSO_Z; z < giro - OGGETTI_PASSO_Z; z += OGGETTI_PASSO_Z, ++k) {
        const f32 bordoQui = z >= zBivioInizio ? bordoBivio : bordo;
        for (i32 fascia = 0; fascia < 2; ++fascia) {
            const i32 j = (i32)rnd.next((u32)nOggetti);
            const Sprite* sprite = idxPerId[j] >= 0 ? ren_.oggettoSprite(idxPerId[j]) : nullptr;
            if (!sprite) continue;
            // Scala: gli oggetti alti (ridisegnati 32x96 e oltre) arrivano a
            // OGGETTO_ALTEZZA_MONDO; quelli piccoli restano a 4x come prima.
            const f32 scala = std::clamp(OGGETTO_ALTEZZA_MONDO / ((f32)sprite->height * Renderer::SPRITE_WORLD_PX), 1.0f, 4.0f);
            const f32 metaLarghezza = 0.5f * (f32)sprite->width * Renderer::SPRITE_WORLD_PX * scala;
            const f32 da = fascia == 0 ? OGGETTI_BORDO_MIN : OGGETTI_BORDO_MAX;
            const f32 a = fascia == 0 ? OGGETTI_BORDO_MAX : OGGETTI_PAESAGGIO_MAX;
            const f32 distanza = da + (a - da) * (f32)rnd.next(1000) / 1000.0f;
            const f32 lato = ((k + fascia) & 1) ? 1.0f : -1.0f;
            SpriteInstance o;
            o.worldZ = z + (f32)rnd.next((u32)(OGGETTI_PASSO_Z * 0.5f)); // file non allineate
            // ponte, rampe e gallerie (PERC1 D4): niente oggetti nel vuoto/dentro
            if (road_.sospesoAt(o.worldZ) || road_.galleriaAt(o.worldZ)) continue;
            o.worldX = lato * (bordoQui + distanza + metaLarghezza);
            o.scale = scala;
            o.sprite = sprite;
            o.paletteBase = 0;
            oggettiStrada_.push_back(o);
        }
    }
    caricaScenografia(livelloId); // V49 V9 (percorso senza paesaggio a zone)
}

void Game::caricaScenografia(const std::string& livelloId) {
    // V49 V9: chiave accesa e voci lette da livello.json. Gli sprite si
    // registrano tutti prima di prendere i puntatori (come il paesaggio),
    // poi si dispongono: zero allocazioni nel ciclo di gioco.
    if (!scenografia_ || scenografiaVoci_.empty()) return;
    std::vector<i32> idx;
    idx.reserve(scenografiaVoci_.size());
    for (const VoceScenografia& v : scenografiaVoci_) {
        const std::string nome = nomeOggettoDaId(v.oggetto);
        Sprite s = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + livelloId + "/" + nome + ".sglraw"));
        idx.push_back(s.width > 0 ? ren_.aggiungiOggettoSprite(std::move(s)) : -1);
    }
    const i32 n = disponiScenografia(road_, scenografiaVoci_, idx, ren_, oggettiStrada_);
    std::printf("scenografia %s: %d oggetti in piu' (chiave accesa)\n", livelloId.c_str(), n);
}

void Game::leggiPaesaggio(const JsonValue* radice) {
    // livello.json "paesaggio": {"base": "aperto", "tratti": {"autostrada":
    // "autostrada", "rettilineo_corto#2": "citta", ...}, "ciuffi": [id],
    // "cespugli": [id], "alberi": [id], "edifici": [id] (dal piu' alto),
    // "densita_alberi": 1.0}. Id del catalogo grafico, come oggetti_bordo_strada.
    paesaggioAttivo_ = false;
    paesaggioBase_ = Zona::Aperto;
    paesaggioTratti_.clear();
    for (auto& v : paesaggioPezzi_) v.clear();
    paesaggioDensitaAlberi_ = 1.0f;
    if (!radice || !jsonIsObject(*radice)) return;
    JsonValue pv;
    if (!jsonGet(jsonAsObject(*radice), "paesaggio", pv) || !jsonIsObject(pv)) return;
    const JsonObject& p = jsonAsObject(pv);
    paesaggioAttivo_ = true;
    JsonValue v;
    if (jsonGet(p, "base", v) && jsonIsString(v)) paesaggioBase_ = zonaDaNome(jsonAsString(v), Zona::Aperto);
    if (jsonGet(p, "tratti", v) && jsonIsObject(v))
        for (const auto& kv : jsonAsObject(v))
            if (jsonIsString(kv.second)) paesaggioTratti_[kv.first] = zonaDaNome(jsonAsString(kv.second), paesaggioBase_);
    static const char* kRuoli[4] = {"ciuffi", "cespugli", "alberi", "edifici"};
    for (size_t r = 0; r < 4; ++r) {
        JsonValue a;
        if (!jsonGet(p, kRuoli[r], a) || !jsonIsArray(a)) continue;
        for (const JsonValue& id : jsonAsArray(a))
            if (jsonIsString(id)) paesaggioPezzi_[r].push_back(jsonAsString(id));
    }
    if (jsonGet(p, "densita_alberi", v) && jsonIsNumber(v))
        paesaggioDensitaAlberi_ = std::clamp((f32)jsonAsNumber(v), 0.0f, 3.0f);
}

void Game::caricaMusica() {
    // dati/audio/playlist.json: "menu": {"file": "musica/x.xm", "titolo": "..."}
    // e "gara": [{...}, ...]. Senza file o brani si gioca con il solo motore (nessun crash).
    if (musicaCaricata_) return;
    musicaCaricata_ = true;
    // Motore campionato (Andrea 13/11): senza i WAV resta il motore sintetico di prima.
    mixer_.caricaMotore(percorsoDati("motore_nuovo/dati/audio/motore/"));
    // Stridio delle gomme registrato (Andrea 21/12): senza il file resta la sintesi.
    mixer_.caricaStridio(percorsoDati("motore_nuovo/dati/audio/effetti/stridio.wav"));
    mixer_.caricaBotta(percorsoDati("motore_nuovo/dati/audio/effetti/botta.wav"));
    mixer_.caricaPaletto(percorsoDati("motore_nuovo/dati/audio/effetti/paletto.wav"));
    mixer_.caricaPattinata(percorsoDati("motore_nuovo/dati/audio/effetti/pattinata.wav"));
    // Voce dello sterzo (Andrea 18/11): senza il file si gioca senza voce.
    mixer_.caricaVoceSterzo(percorsoDati("motore_nuovo/dati/audio/effetti/voce_sterzo.wav"));
    JsonReader r(leggiFileTesto(percorsoDati("motore_nuovo/dati/audio/playlist.json")));
    if (!r.parse() || !jsonIsObject(r.valore())) return;
    auto aggiungi = [this](const JsonValue& b) {
        JsonValue fv, tv;
        if (!jsonIsObject(b) || !jsonGet(jsonAsObject(b), "file", fv) || !jsonIsString(fv)) return false;
        const std::string titolo = jsonGet(jsonAsObject(b), "titolo", tv) && jsonIsString(tv) ? jsonAsString(tv) : "";
        if (mixer_.aggiungiBrano(percorsoDati("motore_nuovo/dati/audio/" + jsonAsString(fv)), titolo)) return true;
        std::printf("radio: brano non leggibile %s\n", jsonAsString(fv).c_str());
        return false;
    };
    JsonValue menu, gara;
    if (jsonGet(jsonAsObject(r.valore()), "menu", menu) && aggiungi(menu)) branoMenu_ = 0;
    primoBranoGara_ = mixer_.numTracks();
    if (jsonGet(jsonAsObject(r.valore()), "gara", gara) && jsonIsArray(gara))
        for (const JsonValue& b : jsonAsArray(gara)) aggiungi(b);
    numBraniGara_ = mixer_.numTracks() - primoBranoGara_;
    // Andrea 16/11: brano proprio per l'ultima tappa della gara a tappe
    // (quella senza bivio, che finisce all'arrivo). Facoltativo.
    JsonValue ultima;
    if (jsonGet(jsonAsObject(r.valore()), "ultima_tappa", ultima) && aggiungi(ultima))
        branoUltimaTappa_ = mixer_.numTracks() - 1;
}

void Game::aggiornaRadio() {
    // Menu: il suo brano. Dalla partenza ai risultati: i brani della gara,
    // uno per tappa a giro; ogni nuova gara parte dal brano successivo.
    const FaseId f = fasi_.attuale();
    const bool inGara = f != FaseId::Splash && f != FaseId::Menu;
    if (inGara && !radioInGara_) {
        ++radioGara_;
        // V49 menu_radio: la gara parte col brano scelto nel menu.
        radioScelta_ = menuRadio() && sceltaRadio_ >= 0;
        tappaScelta_ = numeroTappa_;
        radioGaraScelta_ = radioGara_;
    }
    radioInGara_ = inGara;
    const i32 braniGara = numBraniGara_;
    i32 voluto = branoMenu_;
    if (inGara && braniGara > 0)
        voluto = primoBranoGara_ + (radioGara_ + std::max(0, numeroTappa_ - 1)) % braniGara;
    // Ultima tappa della gara a tappe (niente bivio dopo): il suo brano, se c'e'.
    // In corsa singola restano i brani della gara.
    if (inGara && branoUltimaTappa_ >= 0 && !corsaSingola_ && numeroTappa_ > 1) {
        const Tappa* t = trovaTappa(tappaId_);
        if (t && t->sinistra.empty() && t->destra.empty()) voluto = branoUltimaTappa_;
    }
    // V49 menu_radio: nel menu suona il brano scelto; in gara resta finche'
    // non cambia la tappa o si passa al prossimo col tasto R (poi radio di sempre).
    if (menuRadio() && sceltaRadio_ >= 0) {
        if (!inGara) voluto = sceltaRadio_;
        else if (radioScelta_) {
            if (numeroTappa_ != tappaScelta_ || radioGara_ != radioGaraScelta_) radioScelta_ = false;
            else voluto = sceltaRadio_;
        }
    }
    if (voluto >= 0 && voluto != mixer_.currentTrack()) {
        if (jingleRadio_) mixer_.suonaJingleRadio(); // V49: jingle tra un brano e l'altro
        mixer_.selezionaBrano(voluto);
    }
}

void Game::radioMenuPasso(i32 passo) {
    const i32 n = mixer_.numTracks();
    if (n <= 0) return;
    const i32 da = sceltaRadio_ >= 0 ? sceltaRadio_ : mixer_.currentTrack();
    sceltaRadio_ = ((da + passo) % n + n) % n;
}

const char* Game::titoloRadioMenu() const {
    return mixer_.titoloBrano(sceltaRadio_ >= 0 ? sceltaRadio_ : mixer_.currentTrack());
}

void Game::impostaMenuV49(bool decorato, bool radio, bool jingle) {
    menuDecorato_ = decorato;
    menuRadio_ = radio;
    jingleRadio_ = jingle;
    if (menuDecorato_) preparaSfondoMenu();
}

// V51 U6: accende carattere_rivali come la chiave di config.json, senza scrivere
// nei dati del repo. Nessun effetto a chiave spenta (valore iniziale false).
void Game::impostaCarattereRivali(bool c) {
    carattereRivali_ = c;
    if (c) preparaCarattereRivali(NOMI_RIVALI, RIVALI);
}

void Game::preparaSfondoMenu() {
    if (sfondoMenu_.pronto()) return;
    std::vector<std::string> percorsi;
    for (const std::string& id : elencoTappe())
        percorsi.push_back(percorsoDati("motore_nuovo/dati/sprite_raw/scenari/" + id + "/skyline.sglraw"));
    sfondoMenu_.carica(percorsi);
}

void Game::init(const std::string& livelloId) {
    // V8 (Caricamento): init e' tutto il caricamento di avvio (config.json,
    // livello, sprite dell'auto, frasi.json, musica). Questo tempo e' anche
    // il tempo con cui il menu si presenta (la fase parte da qui, sopra il
    // livello gia' caricato). Riga di log catturata dal gate.
    const auto cronoInizio = std::chrono::steady_clock::now();
    // Legge la frequenza logica da dati/config.json (default 60 Hz).
    // Tutto il core usa dt in secondi: stesso comportamento a 50 e 60 Hz.
    frequenzaHz_ = 60;
    JsonReader cfg(leggiFileTesto("motore_nuovo/dati/config.json"));
    if (cfg.parse() && jsonIsObject(cfg.valore())) {
        JsonValue v;
        if (jsonGet(jsonAsObject(cfg.valore()), "frequenza_hz", v) && jsonIsNumber(v)) {
            i32 hz = (i32)jsonAsNumber(v);
            if (hz > 0) frequenzaHz_ = hz;
        }
        JsonValue vt;
        if (jsonGet(jsonAsObject(cfg.valore()), "transizione_tema_s", vt) && jsonIsNumber(vt)) {
            f32 val = (f32)jsonAsNumber(vt);
            if (val >= 0.0f) transizioneTemaS_ = val;
        }
        JsonValue vb;
        if (jsonGet(jsonAsObject(cfg.valore()), "bump_rallenta", vb) && jsonIsNumber(vb)) {
            f32 val = (f32)jsonAsNumber(vb);
            if (val > 0.0f && val <= 1.0f) bumpRallentaFattore_ = val;
        }
        JsonValue vd;
        if (jsonGet(jsonAsObject(cfg.valore()), "bump_durata_s", vd) && jsonIsNumber(vd)) {
            f32 val = (f32)jsonAsNumber(vd);
            if (val >= 0.0f) bumpDurataS_ = val;
        }
        JsonValue vs;
        if (jsonGet(jsonAsObject(cfg.valore()), "bump_spinta_laterale", vs) && jsonIsNumber(vs)) {
            f32 val = (f32)jsonAsNumber(vs);
            if (val >= 0.0f) bumpSpintaLaterale_ = val;
        }
        // Ciglio (Andrea 29/10): quanto rallenta il primo tocco, per quanti
        // secondi lo si ricorda, da che velocita' il tocco seguente e' un incidente.
        auto leggi = [&cfg](const char* chiave, f32& dove, f32 minimo, f32 massimo) {
            JsonValue vc;
            if (jsonGet(jsonAsObject(cfg.valore()), chiave, vc) && jsonIsNumber(vc)) {
                const f32 val = (f32)jsonAsNumber(vc);
                if (val >= minimo && val <= massimo) dove = val;
            }
        };
        leggi("ciglio_rallenta", ciglioRallenta_, 0.1f, 1.0f);
        leggi("ciglio_memoria_s", ciglioMemoriaDurataS_, 0.0f, 60.0f);
        leggi("ciglio_crash_velocita", ciglioCrashVelocita_, 0.0f, 2.0f); // > 1 = mai incidente
        leggi("tempo_extra_fattore", tempoExtraFattore_, 0.1f, 2.0f);
        leggi("fuori_strada_punta", player_.erbaPunta, 0.0f, 1.0f); // Andrea 29/12
        leggi("danno_giocatore_s", dannoGiocatoreS_, 1.0f, 600.0f);
        leggi("danno_rivali_s", dannoRivaliS_, 1.0f, 600.0f);
        // V49 (Andrea 13/12): chiavi vero/falso; assenti o non bool = spente.
        auto leggiSiNo = [&cfg](const char* chiave, bool& dove) {
            JsonValue vc;
            if (jsonGet(jsonAsObject(cfg.valore()), chiave, vc) && std::holds_alternative<bool>(vc.v))
                dove = std::get<bool>(vc.v);
        };
        leggiSiNo("bande_lunghe", bandeLunghe_);
        leggiSiNo("contagiri_pulito", contagiriPulito_);
        leggiSiNo("colori_megadrive", coloriMegadrive_); // prova, Andrea 1/1
        leggiSiNo("pali_variabili", paliVariabili_);
        leggiSiNo("personaggi_fumetti", personaggiFumetti_);
        leggiSiNo("fumetti_italiano", fumettiItaliano_);
        leggiSiNo("ufo_rapisce", ufoRapisce_);
        leggiSiNo("menu_decorato", menuDecorato_);
        leggiSiNo("menu_radio", menuRadio_);
        leggiSiNo("jingle_radio", jingleRadio_);
        leggiSiNo("voce_wicked_chiara", voceWickedChiara_);
        leggiSiNo("botto_incidente", bottoIncidente_);
        leggiSiNo("camera_mobile", cameraMobile_);
        leggiSiNo("pubblico_incroci", pubblicoIncroci_);
        leggiSiNo("effetti_rivali", effettiRivali_);
        leggiSiNo("rivale_fuori", rivaleFuori_);
        leggiSiNo("urti_rivali", urtiRivali_); // Andrea 28/12
        leggiSiNo("botta_piena", bottaPiena_); // V53 D1
        leggiSiNo("rivali_attenti", rivaliAttenti_); // V53 D3
        leggiSiNo("rivali_schivano", rivaliSchivano_); // V54 P3
        leggiSiNo("rivali_nervosi", rivaliNervosi_); // Andrea 31/12
        leggiSiNo("fisica_rivali", fisicaRivali_); // Andrea 01/01/2027
        leggiSiNo("rivali_realistici", rivaliRealistici_); // Andrea 31/12
        leggiSiNo("scia_visibile", sciaVisibile_);
        leggiSiNo("fondi_variabili", fondiVariabili_);
        leggiSiNo("fondi_lastricato", fondiLastricato_);
        leggiSiNo("fondi_guado", fondiGuado_);
        leggiSiNo("uscita_ponte", uscitaPonte_);
        leggiSiNo("curve_impegnative", curveImpegnative_);
        leggiSiNo("bivi_realistici", biviRealistici_); // Andrea 30/12 (game/bivi_realistici.cpp)
        leggiSiNo("testacoda", testacodaAttivo_); // Andrea 30/12
        leggiSiNo("rilascio_realistico", rilascioRealistico_); // Andrea 31/12
        leggiSiNo("auto_pesanti", autoPesanti_); // Andrea 30/12
        leggiSiNo("ponti_cinema", pontiCinema_);
        leggiSiNo("citta_viva", cittaViva_);
        leggiSiNo("coda_traffico", codaTraffico_);
        leggiSiNo("pausa_menu", pausaMenu_); // V49 V1
        leggiSiNo("carattere_rivali", carattereRivali_); // V49 V2
        leggiSiNo("curva_pulita", curvaPulita_); // V49 V4
        leggiSiNo("guida_leggibile", guidaLeggibile_); // V49 V5
        leggiSiNo("urti_leggibili", urtiLeggibili_); // V51 U4a
        leggiSiNo("paletti_graduali", palettiGraduali_); // Andrea 1/1, con urti_bordo
        leggiSiNo("urti_bordo", urtiBordo_); // Andrea 31/12 (game/bordo_strada.cpp)
        leggiSiNo("urti_a_schermo", urtiASchermo_);  // V51 U4b
        leggiSiNo("urti_tra_rivali", urtiTraRivali_); // V52 S1
        leggiSiNo("danno_a_tempo", dannoATempo_); // Andrea 29/12
        leggiSiNo("cielo_musica", cieloMusica_); // V49 V6
        leggiSiNo("palazzi_profondi", palazziProfondi_); // Andrea 20/12
        leggiSiNo("lontananza_tenue", lontananzaTenue_); // Andrea 29/12
        leggiSiNo("traffico_colori", trafficoColori_);   // Andrea 20/12
        if (!scenografiaForzata_) leggiSiNo("scenografia", scenografia_); // V49 V9
        // V49 "cordoli": "bianchi" (di sempre), "tema" o "pieni".
        JsonValue vcord;
        if (jsonGet(jsonAsObject(cfg.valore()), "cordoli", vcord) && jsonIsString(vcord)) {
            const std::string& c = jsonAsString(vcord);
            cordoli_ = c == "tema" ? 1 : (c == "pieni" ? 2 : 0);
        }
    }
    ren_.impostaBandeLunghe(bandeLunghe_);
    ren_.impostaContagiriPulito(contagiriPulito_);
    ren_.impostaPaliVariabili(paliVariabili_);
    ren_.impostaCordoli(cordoli_);
    ren_.impostaFondiVariabili(fondiVariabili_); // V49 fondi_variabili
    ren_.impostaFondiCitta(fondiLastricato_, fondiGuado_);
    ren_.impostaPontiCinema(pontiCinema_);       // V49 ponti_cinema
    ren_.impostaCieloMusica(cieloMusica_);       // V49 V6 cielo_musica
    ren_.impostaPalazziProfondi(palazziProfondi_); // Andrea 20/12 palazzi_profondi
    ren_.impostaLontananzaTenue(lontananzaTenue_); // Andrea 29/12 lontananza_tenue
    showManager_.impostaCoerente(personaggiFumetti_); // V49: show coerenti coi personaggi
    if (menuDecorato_) preparaSfondoMenu();
    road_.impostaCameraMobile(cameraMobile_); // V49 camera_mobile
    preparaEffettiRivali(); // V49 effetti_rivali: sprite di scintille e fumo (chiave spenta = niente)
    if (carattereRivali_) preparaCarattereRivali(NOMI_RIVALI, RIVALI); // V49 V2

    gara_ = false;
    prossima_.reset(); // nessuna tappa preparata da una gara prima
    sfondoAnticipato_ = false;
    ren_.impostaStradaOltre(nullptr);
    road_.impostaBivio(false);
    latoBivio_ = 0;
    tempoScaduto_ = false;
    km_ = 0.0f;
    leggiHud();
    caricaLivello(livelloId);
    notteForza_ = notte_.attiva ? 1.0f : 0.0f; // Andrea 20/12: a inizio gara la notte c'e' gia'
    fariNotte_ = notte_.fari;

    // P1 punto 4 + RIV punto 3: sprite vero dell'auto del giocatore in finto 3D
    // alla OutRun. Un fotogramma per posa dal catalogo auto.giocatore.* (stato
    // "pronto", @grafico): dritta, sterzo leggero/forte a sinistra e destra,
    // salita, discesa. Caricati una volta all'avvio; se un raw manca resta il
    // rettangolo sintetico, mai un crash.
    // Pose dell'auto (Andrea 06/11): solo quelle di Andrea in
    // sprite_raw/giocatore/pose/ (TOOLS/converti_pose_auto.py). L'auto degli
    // agenti usata come riserva e' stata tolta il 16/11 (pulizia v4.7).
    static const char* const POSE[POSA_GIOCATORE_COUNT] = {
        "auto_dritta", "auto_sx1", "auto_sx2", "auto_sx3", "auto_sx4",
        "auto_dx1", "auto_dx2", "auto_dx3", "auto_dx4", "auto_salita", "auto_discesa"};
    for (i32 k = 0; k < POSA_GIOCATORE_COUNT; ++k)
        ren_.impostaGiocatoreSprite(k, caricaSpriteRaw(percorsoDati(
            std::string("motore_nuovo/dati/sprite_raw/giocatore/pose/") + POSE[k] + ".sglraw")));
    // Stop accesi delle pose (facoltativi): auto_stop_<posa>.sglraw.
    for (i32 k = 0; k < POSA_GIOCATORE_COUNT; ++k)
        ren_.impostaStopSprite(k, caricaSpriteRaw(percorsoDati(
            std::string("motore_nuovo/dati/sprite_raw/giocatore/pose/auto_stop_") + (POSE[k] + 5) + ".sglraw")));
    // Capelli mossi della passeggera (Andrea 18/11, facoltativi): auto_<posa>_b.sglraw.
    for (i32 k = 0; k < POSA_GIOCATORE_COUNT; ++k)
        ren_.impostaCapelliSprite(k, caricaSpriteRaw(percorsoDati(
            std::string("motore_nuovo/dati/sprite_raw/giocatore/pose/") + POSE[k] + "_b.sglraw")));
    // AUTO1 A2: componenti dell'auto (G-A1, @grafico): ruote, luci stop e
    // fumo, piu' le posizioni per fotogramma di auto_giocatore.json. Caricati
    // una volta per partita; se un raw o il file mancano vale il disegno
    // sintetico di oggi, mai un crash.
    for (i32 k = 0; k < 3; ++k)
        ren_.impostaRuotaSprite(k, caricaSpriteRaw(percorsoDati(
            std::string("motore_nuovo/dati/sprite_raw/giocatore/ruota_") + std::to_string(k + 1) + ".sglraw")));
    ren_.impostaLuciStopSprite(caricaSpriteRaw(percorsoDati(
        "motore_nuovo/dati/sprite_raw/giocatore/luci_stop.sglraw")));
    for (i32 k = 0; k < 3; ++k)
        ren_.impostaFumoSprite(k, caricaSpriteRaw(percorsoDati(
            std::string("motore_nuovo/dati/sprite_raw/giocatore/fumo_") + std::to_string(k + 1) + ".sglraw")));
    caricaPuntiComponentiGiocatore(ren_, percorsoDati(
        "motore_nuovo/dati/sprite_raw/giocatore/auto_giocatore.json"));
    if (ren_.giocatoreSprite(POSA_GIOCATORE_DRITTA)->width <= 0)
        std::printf("giocatore: raw motore_nuovo/dati/sprite_raw/giocatore/pose/auto_dritta.sglraw mancante\n");

    road_.playerZ = 0.0f;
    road_.playerX = 0.0f;
    player_.z = 0.0f;
    player_.x = 0.0f;
    player_.speed = 0.0f;
    tempoGiocoS_ = 0; // secondo contatore di gioco riparte con la partita
    playerFlipping_ = false;
    sollevamento_ = 0.0f;
    razzoAttesaS_ = 0.0f;
    sgommata_ = 0.0f;
    latoSgommata_ = 0;
    derapata_ = 0.0f;
    sovrasterzo_ = 0.0f;
    centrifuga_ = 0.0f;
    sciolto_ = 0.0f;
    avvisoPareggio_ = 0.0f;
    versoAltroRamoS_ = 0.0f; // bivi_realistici
    curvaPulitaStato_ = CurvaPulitaStato{}; // V49 V4
    guidaLeggibileStato_ = GuidaLeggibileStato{}; // V49 V5
    voceSterzoArmata_ = true;
    voceSterzoAttesaS_ = 0.0f;
    sgommataTenutaS_ = 0.0f;
    posaLivello_ = 0.0f;
    latoSovra_ = 1;
    testacodaS_ = 0.0f;
    pattinamento_ = 0.0f;
    giriGriglia_ = 0.0f;
    grigliaPrec_ = false;
    lancioS_ = -1.0f;
    lancioPresa_ = 1.0f;
    player_.raddrizza();
    player_.spintaLat = 0.0f;
    player_.presaSterzo = 1.0f;
    player_.accelMax = 1.0e9f;
    saltoMaxAltezza_ = 0.0f;
    atterraggioS_ = -1.0f;
    forzaAtterraggio_ = 0.0f;
    sollevamentoFaseS_ = 0.0f;
    saltoAltezza_ = 0.0f;
    saltoVY_ = 0.0f;
    saltoQuotaPrec_ = -1e9f;
    saltoVStradaPrec_ = 0.0f;
    tempoExtraS_ = 0.0f;
    urtoEffettoS_ = 0.0f;
    arrivoS_ = 0.0f;
    fermoS_ = -1.0f;
    folla_.clear();
    supporto_.clear();
    partenzaT_ = -1.0f;
    contoPrec_ = -1;
    mixer_.setMusicaFerma(false);
    ren_.setLineaArrivo(false);
    assistenzaBivio_ = 0.0f;
    ramoProvvisorio_ = 0;
    centroRamoPrec_ = 0.0f;
    playerFlipFrame_ = 0;
    offroadFrames_ = 0;
    playerBump_ = false;
    playerBumpTimer_ = 0.0f;
    playerBumpSpintaX_ = 0.0f;
    urtiGara_ = 0;
    toccateCiglio_ = 0;
    azzeraDannoGiocatore();
    dallUrtoS_ = -1.0f;
    latoUrto_ = 0;
    offroadPrec_ = false;
    ciglioMemoriaS_ = 0.0f;
    azzeraBordo();
    showManager_.reset(seed_); // stesso seed = stessi show (determinismo)
    ufoVisivo_.reset();
    ufoGaraS_ = 0.0f;
    ufoBersaglio_ = BersaglioUfo{};
    ufoPausaS_ = UFO_PRIMO_S;
    ufoChiamato_ = false;
    ufoPubblicoPrima_ = false;
    ufoPassaEBasta_ = false;
    serieUrti_ = 0.0f;
    consiglioDato_ = false;

    // Testi fumetti da frasi.json (dati, CC-BY-4.0 Andrea): carica una volta,
    // verifica l'invariante personaggio<->frase, collega a DisegnoShow per il
    // layout del fumetto. Percorso relativo come livello.json (regola: niente
    // path assoluti). Tutte le allocazioni stanno qui (init).
    testiFrasi_.carica(percorsoDati("motore_nuovo/dati/frasi.json").c_str(), fumettiItaliano_);
    testiFrasi_.verifica(); // log su false: dati incoerenti
    disegnoShow_.setTesti(&testiFrasi_);
    ShowLayout lay = disegnoShow_.layout();
    lay.schermoW = Framebuffer::WIDTH;   // 320x224
    lay.schermoH = Framebuffer::HEIGHT;
    disegnoShow_.setLayout(lay);
    if (personaggiFumetti_) preparaPersonaggiFumetti(); // V49: metrica del fumetto e pose

    state_.seed = seed_;
    state_.frame = 0;

    caricaMusica();
    // Campioni per tick: 735 a 60 Hz, 882 a 50 Hz (la musica non resta a corto).
    audioBuf_.assign((size_t)(44100 / frequenzaHz_) * 2, 0);
    fasi_.cambia(FaseId::Gara, *this); // blocco R2: free-play (init senza gara) guida subito
    // V8: totale del caricamento di avvio (init = anche la base del menu).
    const f32 msInit = std::chrono::duration<f32, std::milli>(
        std::chrono::steady_clock::now() - cronoInizio).count();
    std::printf("CARICAMENTO init %s %.1f ms\n", livelloId.c_str(), (double)msInit);
}

namespace {
// "#RRGGBB" -> 0xFFRRGGBB; false se il testo non e' un colore valido.
bool leggiColore(const JsonObject& o, const char* chiave, u32& out) {
    JsonValue v;
    if (!jsonGet(o, chiave, v) || !jsonIsString(v)) return false;
    const std::string& t = jsonAsString(v);
    if (t.size() != 7 || t[0] != '#') return false;
    u32 rgb = 0;
    for (size_t i = 1; i < 7; ++i) {
        const char c = t[i];
        u32 n;
        if (c >= '0' && c <= '9') n = (u32)(c - '0');
        else if (c >= 'a' && c <= 'f') n = (u32)(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') n = (u32)(c - 'A' + 10);
        else return false;
        rgb = (rgb << 4) | n;
    }
    out = 0xFF000000u | rgb;
    return true;
}
} // namespace

namespace {
i32 numero(const JsonObject& o, const char* chiave, i32 predefinito) {
    JsonValue v;
    return jsonGet(o, chiave, v) && jsonIsNumber(v) ? (i32)jsonAsNumber(v) : predefinito;
}
bool coppia(const JsonObject& o, const char* chiave, i32& a, i32& b) {
    JsonValue v;
    if (!jsonGet(o, chiave, v) || !jsonIsArray(v)) return false;
    const JsonArray& arr = jsonAsArray(v);
    if (arr.size() < 2 || !jsonIsNumber(arr[0]) || !jsonIsNumber(arr[1])) return false;
    a = (i32)jsonAsNumber(arr[0]);
    b = (i32)jsonAsNumber(arr[1]);
    return true;
}
bool rgb(const JsonObject& o, const char* chiave, u32& out) {
    JsonValue v;
    if (!jsonGet(o, chiave, v) || !jsonIsArray(v)) return false;
    const JsonArray& arr = jsonAsArray(v);
    if (arr.size() < 3) return false;
    u32 c = 0xFF000000u;
    for (i32 i = 0; i < 3; ++i) {
        if (!jsonIsNumber(arr[i])) return false;
        c |= ((u32)jsonAsNumber(arr[i]) & 0xFFu) << (16 - 8 * i);
    }
    out = c;
    return true;
}
std::string stringa(const JsonObject& o, const char* chiave) {
    JsonValue v;
    return jsonGet(o, chiave, v) && jsonIsString(v) ? jsonAsString(v) : std::string();
}
// Estrae il nome dello sprite da un id di catalogo tipo "oggetto.lv_01_neon.palo_neon"
// (tutto dopo l'ultimo punto): usato per risolvere il file raw per livello.
std::string nomeOggettoDaId(const std::string& id) {
    const size_t pos = id.rfind('.');
    if (pos == std::string::npos || pos + 1 >= id.size()) return id;
    return id.substr(pos + 1);
}
} // namespace

std::vector<std::string> Game::pezziPerRuolo(size_t ruolo) const {
    std::vector<std::string> nomi;
    for (const std::string& id : paesaggioPezzi_[ruolo]) nomi.push_back(nomeOggettoDaId(id));
    return nomi;
}

void Game::leggiHud() {
    // dati/ui/hud.json (variante B): letto una volta; senza file resta l'HUD a barre.
    if (ren_.haHud()) return;
    JsonReader file(leggiFileTesto(percorsoDati("motore_nuovo/dati/ui/hud.json")));
    if (!file.parse() || !jsonIsObject(file.valore())) return;
    JsonValue elenco;
    if (!jsonGet(jsonAsObject(file.valore()), "elementi", elenco) || !jsonIsArray(elenco)) return;
    std::vector<HudElemento> elementi;
    for (const JsonValue& v : jsonAsArray(elenco)) {
        if (!jsonIsObject(v)) continue;
        const JsonObject& o = jsonAsObject(v);
        HudElemento e;
        e.id = stringa(o, "id");
        e.tipo = stringa(o, "tipo");
        e.label = stringa(o, "label");
        e.testo = stringa(o, "testo");
        e.x = numero(o, "x", 0); e.y = numero(o, "y", 0);
        e.w = numero(o, "w", 0); e.h = numero(o, "h", 0);
        coppia(o, "barra_pos", e.x, e.y);
        e.w = numero(o, "barra_w", e.w); e.h = numero(o, "barra_h", e.h);
        coppia(o, "label_pos", e.lx, e.ly);
        coppia(o, "valore_pos", e.vx, e.vy);
        coppia(o, "pos", e.tx, e.ty);
        e.scalaValore = numero(o, "scala_valore", 1);
        e.scala = numero(o, "scala", 1);
        e.scalaLabel = numero(o, "scala_label", 0);
        e.valoreTitolo = stringa(o, "font_valore") == "titolo";
        e.destra = stringa(o, "allinea") == "destra";
        rgb(o, "colore", e.colore);
        rgb(o, "colore_label", e.coloreLabel);
        rgb(o, "colore_bordo", e.coloreBordo);
        rgb(o, "colore_riempimento", e.coloreRiempimento);
        if (e.tipo == "testo" || e.tipo == "barra") elementi.push_back(std::move(e));
    }
    ren_.impostaHud(std::move(elementi));
}

void Game::leggiTemaDaFile(const JsonValue* radice) {
    // Default storici: livelli senza "colori" o "tema_grafico" restano come prima.
    TemaColori tema;
    tema.sabbia = 0; // 0 = non indicata nel livello: si ricava dal prato sotto
    sponsorLivello_.clear();
    if (radice && jsonIsObject(*radice)) {
        const JsonObject& root = jsonAsObject(*radice);
        JsonValue colori;
        if (jsonGet(root, "colori", colori) && jsonIsObject(colori)) {
            const JsonObject& c = jsonAsObject(colori);
            leggiColore(c, "cielo", tema.cielo);
            leggiColore(c, "erba", tema.erba);
            leggiColore(c, "erba_alt", tema.erbaAlt);
            leggiColore(c, "rumble", tema.rumbleAlt);
            leggiColore(c, "acqua", tema.acqua);
            leggiColore(c, "acqua_alt", tema.acquaAlt);
            leggiColore(c, "sabbia", tema.sabbia); // riva sotto le rampe del ponte (facoltativo)
        }
        tempoLimiteTappaS_ = numero(root, "tempo_limite_s", 60);
        sollevamentoAttivo_ = false;
        JsonValue fx, solleva;
        if (jsonGet(root, "moduli_fx", fx) && jsonIsObject(fx) &&
            jsonGet(jsonAsObject(fx), "sollevamento_auto_alta_velocita", solleva) &&
            std::holds_alternative<bool>(solleva.v))
            sollevamentoAttivo_ = std::get<bool>(solleva.v);
        JsonValue grafica, sponsor, skyline, oggetti;
        if (jsonGet(root, "tema_grafico", grafica) && jsonIsObject(grafica) &&
            jsonGet(jsonAsObject(grafica), "sponsor", sponsor) && jsonIsArray(sponsor))
            for (const JsonValue& s : jsonAsArray(sponsor))
                if (jsonIsString(s)) sponsorLivello_.push_back(jsonAsString(s));
        if (jsonGet(jsonAsObject(grafica), "skyline", skyline) && jsonIsString(skyline))
            skylineId_ = jsonAsString(skyline);
        if (jsonGet(jsonAsObject(grafica), "oggetti_bordo_strada", oggetti) && jsonIsArray(oggetti)) {
            oggettiBordoStrada_.clear();
            for (const JsonValue& o : jsonAsArray(oggetti))
                if (jsonIsString(o)) oggettiBordoStrada_.push_back(jsonAsString(o));
        }
    }
    // Spiaggia sotto le rampe del ponte: se il livello non la indica, un
    // beige spinto verso il prato del tema (di notte resta scura).
    if (tema.sabbia == 0) tema.sabbia = Renderer::lerpColore(0xFFD8C08Au, tema.erba, 0.35f);
    ren_.impostaTema(tema);
}

bool Game::avviaGara(const std::string& fileTappe, bool soloPrimaTappa, const std::string& tappaScelta) {
    // V8 (Caricamento): avvio di una gara completa (tappe + init della prima
    // tappa + rivali + griglia di partenza). Riga di log catturata dal gate.
    const auto cronoInizio = std::chrono::steady_clock::now();
    // Albero delle tappe (dati/percorso_gara.json): ogni tappa indica la tappa
    // a sinistra e a destra del bivio finale; senza rami e' un arrivo.
    tappe_.clear();
    JsonReader file(leggiFileTesto(percorsoDati(fileTappe)));
    std::string partenza;
    if (file.parse() && jsonIsObject(file.valore())) {
        const JsonObject& root = jsonAsObject(file.valore());
        JsonValue v, elenco;
        if (jsonGet(root, "partenza", v) && jsonIsString(v)) partenza = jsonAsString(v);
        if (jsonGet(root, "tappe", elenco) && jsonIsArray(elenco)) {
            for (const JsonValue& t : jsonAsArray(elenco)) {
                if (!jsonIsObject(t)) continue;
                const JsonObject& o = jsonAsObject(t);
                Tappa tappa;
                JsonValue campo;
                if (!jsonGet(o, "id", campo) || !jsonIsString(campo)) continue;
                tappa.id = jsonAsString(campo);
                if (jsonGet(o, "sinistra", campo) && jsonIsString(campo)) tappa.sinistra = jsonAsString(campo);
                if (jsonGet(o, "destra", campo) && jsonIsString(campo)) tappa.destra = jsonAsString(campo);
                tappe_.push_back(tappa);
            }
        }
    }
    if (soloPrimaTappa && !tappaScelta.empty() && trovaTappa(tappaScelta)) partenza = tappaScelta;
    if (partenza.empty() || !trovaTappa(partenza)) return false;

    corsaSingola_ = soloPrimaTappa; // prima di init(): caricaOggettiStrada guarda il bivio
    init(partenza);
    // Lunghezza nominale di ogni tappa: serve ai rivali per il proprio percorso
    // (RIV punto 1). Calcolata una volta sola, qui: dopo init(), che legge
    // le chiavi di config (bivi_realistici vuole anche le curve).
    lunghezzeTappe_.clear();
    lunghezzeTappe_.reserve(tappe_.size());
    curveTappe_.assign(tappe_.size(), {});
    for (size_t k = 0; k < tappe_.size(); ++k)
        lunghezzeTappe_.push_back(lunghezzaNominaleTappa(tappe_[k].id, biviRealistici_ && !corsaSingola_ ? &curveTappe_[k] : nullptr));
    gara_ = true;
    tappaId_ = partenza;
    numeroTappa_ = 1;
    progressoTappePrecedenti_ = 0.0f;
    frameGara_ = 0;
    arrivo_ = false;
    tempoResiduoS_ = (f32)tempoLimiteTappaS_; // tempo della prima tappa (secondi)
    preparaBivio();
    preparaArrivo();
    inizializzaRivali();
    preparaPartenza();
    aggiornaStatoGara();
    posizionePrec_ = state_.posizione;
    sorpassoS_ = 0.0f;
    fasi_.cambia(FaseId::Gara, *this); // blocco R2: avviaGara() parte guidando (gate, runner --subito)
    // V8: totale avvio gara (include l'init della prima tappa, loggato sopra).
    const f32 msGara = std::chrono::duration<f32, std::milli>(
        std::chrono::steady_clock::now() - cronoInizio).count();
    std::printf("CARICAMENTO gara %s %.1f ms\n", partenza.c_str(), (double)msGara);
    return true;
}

std::vector<std::string> Game::elencoTappe(const std::string& fileTappe) const {
    std::vector<std::string> ids;
    JsonReader file(leggiFileTesto(percorsoDati(fileTappe)));
    JsonValue elenco;
    if (file.parse() && jsonIsObject(file.valore()) &&
        jsonGet(jsonAsObject(file.valore()), "tappe", elenco) && jsonIsArray(elenco))
        for (const JsonValue& t : jsonAsArray(elenco)) {
            JsonValue campo;
            if (jsonIsObject(t) && jsonGet(jsonAsObject(t), "id", campo) && jsonIsString(campo))
                ids.push_back(jsonAsString(campo));
        }
    return ids;
}

bool Game::tappaConBivio(const std::string& id) const {
    const Tappa* t = trovaTappa(id);
    return !corsaSingola_ && t && !t->sinistra.empty() && !t->destra.empty();
}

const Game::Tappa* Game::trovaTappa(const std::string& id) const {
    for (const Tappa& t : tappe_)
        if (t.id == id) return &t;
    return nullptr;
}

i32 Game::indiceTappa(const std::string& id) const {
    for (size_t i = 0; i < tappe_.size(); ++i)
        if (tappe_[i].id == id) return (i32)i;
    return -1;
}

f32 Game::lunghezzaNominaleTappa(const std::string& livelloId, std::vector<f32>* curve) const {
    // Stessa espansione di caricaLivello (tracciato + ripetizione fino a
    // 2*DRAW_DIST segmenti), ma senza costruire la Road: serve ai rivali per
    // sapere dove finisce la tappa in cui corrono.
    JsonReader livello(leggiFileTesto(percorsoDati("motore_nuovo/dati/livelli/" + livelloId + "/livello.json")));
    const JsonValue* radice = livello.parse() ? &livello.valore() : nullptr;
    std::vector<Road::SegmentDesc> descs;
    bool daFile = false;
    if (radice && jsonIsObject(*radice)) {
        const JsonObject& root = jsonAsObject(*radice);
        JsonValue campo;
        if (jsonGet(root, "tracciato", campo) && jsonIsArray(campo))
            daFile = leggiTracciato(campo, descs) && !descs.empty();
        if (!daFile) daFile = leggiSegmentiDaFile(radice, descs) && !descs.empty();
    }
    if (!daFile) return 0.0f;
    const std::vector<Road::SegmentDesc> pattern = descs;
    i32 segTotali = 0;
    const i32 minSeg = Road::DRAW_DIST * 2;
    while (segTotali < minSeg) // stesso ciclo di caricaLivello: il giro si ripete
        for (const Road::SegmentDesc& d : pattern) segTotali += d.lunghezza > 0 ? d.lunghezza : 1;
    if (curve) profiloCurve(*radice, pattern, *curve); // bivi_realistici
    return (f32)segTotali * (f32)Road::SEG_LEN;
}

void Game::avanzaTappaRivale(Rivale& r) {
    // Il rivale ha superato la fine della sua tappa: passa alla tappa scelta
    // dal suo percorso. Ultima tappa (senza rami) = traguardo: registra il tempo.
    for (i32 guardia = 0; guardia < RIVALE_MAX_TAPPE; ++guardia) {
        if (r.passoPercorso < 0 || r.passoPercorso >= r.nPercorso) return;
        const i32 idx = r.percorso[r.passoPercorso];
        if (idx < 0 || idx >= (i32)lunghezzeTappe_.size()) return;
        const f32 lung = lunghezzeTappe_[(size_t)idx];
        if (r.progressoTappa < lung) return;
        if (r.passoPercorso + 1 >= r.nPercorso) { // tappa d'arrivo: tempo sul traguardo
            r.progressoTappa = lung;
            if (r.tempoArrivoS < 0.0f) r.tempoArrivoS = tempoTotaleS();
            return;
        }
        r.progressoTappa -= lung;
        ++r.passoPercorso;
        // Ramo del bivio di QUESTA tappa (Andrea 18/11): prima restava quello
        // della tappa lasciata e il rivale appariva sul ramo sbagliato.
        if (r.passoPercorso < r.nPercorso && r.ramiPercorso[r.passoPercorso] != 0)
            r.ramo = r.ramiPercorso[r.passoPercorso];
    }
}

TemaColori Game::temaDiTappa(const std::string& id) const {
    // Solo i colori di ambiente di livello.json (come leggiTemaDaFile), senza
    // caricare il livello: servono per il terreno oltre il checkpoint.
    TemaColori tema;
    JsonReader livello(leggiFileTesto(percorsoDati("motore_nuovo/dati/livelli/" + id + "/livello.json")));
    if (livello.parse() && jsonIsObject(livello.valore())) {
        JsonValue colori;
        if (jsonGet(jsonAsObject(livello.valore()), "colori", colori) && jsonIsObject(colori)) {
            const JsonObject& c = jsonAsObject(colori);
            leggiColore(c, "cielo", tema.cielo);
            leggiColore(c, "erba", tema.erba);
            leggiColore(c, "erba_alt", tema.erbaAlt);
            leggiColore(c, "rumble", tema.rumbleAlt);
            leggiColore(c, "acqua", tema.acqua);
            leggiColore(c, "acqua_alt", tema.acquaAlt);
        }
    }
    return tema;
}

void Game::sfoltisciIngressoTappa() {
    // Andrea 11/11: all'inizio di una tappa nuova gli elementi del tema
    // entrano gradualmente. Nei primi INGRESSO_Z la densita' sale da zero;
    // gli oggetti grandi (edifici, torri) arrivano solo dopo, cosi' non c'e'
    // lo stacco di un muro di palazzi subito dopo il checkpoint.
    constexpr f32 INGRESSO_INIZIO_Z = 4000.0f;   // subito dopo il checkpoint: strada libera
    constexpr f32 INGRESSO_Z = 70000.0f;         // densita' piena (circa 2.5 s alla punta)
    constexpr f32 GRANDI_DA_Z = 62000.0f;        // edifici: oltre la vista al checkpoint, poi densita' che sale
    constexpr f32 GRANDI_Z = 130000.0f;
    constexpr f32 ALTO_MONDO = 1800.0f;          // oltre questa altezza (unita' mondo) e' "grande"
    std::vector<const Sprite*> ciuffi;
    for (const std::string& nome : pezziPerRuolo(0)) ciuffi.push_back(spriteOggetto(nome));
    auto tieni = [&](const SpriteInstance& o, u32 k) {
        if (o.worldZ >= GRANDI_Z) return true;
        if (o.worldZ >= ritocchiDa_ && o.worldZ < ritocchiA_ &&
            std::find(ciuffi.begin(), ciuffi.end(), o.sprite) == ciuffi.end()) return true; // la mappa di Andrea e' gia' sfoltita
        const f32 alto = o.sprite ? (f32)o.sprite->height * Renderer::SPRITE_WORLD_PX * o.scale : 0.0f;
        const bool grande = alto > ALTO_MONDO;
        const f32 da = grande ? GRANDI_DA_Z : INGRESSO_INIZIO_Z;
        const f32 a = grande ? GRANDI_Z : INGRESSO_Z;
        const f32 p = std::clamp((o.worldZ - da) / (a - da), 0.0f, 1.0f);
        u32 h = k * 2654435761u ^ (u32)o.worldZ;
        h ^= h >> 15; h *= 0x2C1B3C6Du; h ^= h >> 12;
        return (f32)(h % 1000u) < p * p * 1000.0f;
    };
    for (std::vector<SpriteInstance>* fissi : {&oggettiStrada_, &cartelloni_}) {
        std::vector<SpriteInstance> tenuti;
        tenuti.reserve(fissi->size());
        u32 k = 0;
        for (const SpriteInstance& o : *fissi)
            if (tieni(o, ++k)) tenuti.push_back(o);
        *fissi = std::move(tenuti);
    }
}

void Game::preparaBivio() {
    // Bivio solo se la tappa ha due rami; il cartello sta nello spartitraffico
    // poco prima del punto in cui la scelta si blocca.
    const bool rami = tappaConBivio(tappaId_);
    road_.impostaBivio(rami);
    latoBivio_ = 0;
    ren_.togliTemaOltre();
    if (!rami) return;
    // Colori dei rami sui cartelli (niente nomi: i tragitti restano interni)
    // e colori del terreno oltre il checkpoint.
    if (const Tappa* t = trovaTappa(tappaId_)) {
        temaMeta_[0] = temaDiTappa(t->sinistra);
        temaMeta_[1] = temaDiTappa(t->destra);
        ren_.impostaColoriBivio(temaMeta_[0].rumbleAlt, temaMeta_[1].rumbleAlt);
    }
    const f32 inizio = road_.bivioInizioZ() - 4000.0f;
    std::vector<SpriteInstance> tenuti;
    tenuti.reserve(cartelloni_.size() + 1);
    const Sprite* cartello = nullptr;
    for (const SpriteInstance& c : cartelloni_) {
        if (!cartello) cartello = c.sprite;
        if (c.worldZ < inizio) tenuti.push_back(c);
    }
    // Primo sponsor della tappa, come il resto dei cartelloni.
    const i32 idx = sponsorLivello_.empty() ? -1 : risolviSponsorSprite(sponsorLivello_.front());
    if (idx >= 0) cartello = ren_.sponsorSprite(sponsorSpriteIdx_[idx]);
    if (cartello) {
        SpriteInstance b;
        b.worldZ = road_.bivioBloccoZ() - 1500.0f;
        b.worldX = 0.0f;
        b.sprite = cartello;
        tenuti.push_back(b);
    }
    cartelloni_ = std::move(tenuti);
    if (viale_.attivo) preparaVerdeBivio(); // Andrea 28/12: finale del viale (game/viale.cpp)
    ordinaSpriteFissi();
}

void Game::inizializzaRivali() {
    scintilleRiv_.fill(ScintilleRivale{}); // V49 effetti_rivali: niente scintille di una gara prima
    rivaliFuori_ = 0;                       // V49 rivale_fuori
    colpiDati_ = 0;
    sciaSentita_ = false;
    nelGuado_ = false; spruzziS_ = 0.0f;   // V49 fondi_variabili
    // Griglia di partenza: gli avversari partono davanti, in due file, e hanno
    // ognuno una velocita' di punta un po' sotto quella del giocatore.
    Rng rnd(seed_ ^ 0x52495641u);
    static_assert(sizeof(NOMI_RIVALI) / sizeof(NOMI_RIVALI[0]) == RIVALI &&
                  sizeof(COLORI_RIVALI) / sizeof(COLORI_RIVALI[0]) == RIVALI, "un nome e un colore per rivale");
    // MIG1 D3: carattere per rivale, seme fisso e deterministico (tutti e 4 i tipi presenti).
    i32 caratteri[RIVALI] = {RIV_CAR_AGGRESSIVO, RIV_CAR_PRUDENTE, RIV_CAR_VENDICATIVO,
                              RIV_CAR_SBAGLIA_CURVA, RIV_CAR_NORMALE, RIV_CAR_NORMALE, RIV_CAR_NORMALE};
    Rng rndCar(seed_ ^ 0x43415241u);
    for (i32 i = RIVALI - 1; i > 0; --i) {
        const i32 j = (i32)rndCar.next((u32)(i + 1));
        std::swap(caratteri[i], caratteri[j]);
    }
    i32 normali = 0; // rivali_nervosi: chi sbaglia le curve e i primi due senza carattere
    for (i32 i = 0; i < RIVALI; ++i) {
        Rivale& r = rivali_[i];
        r.progresso = 900.0f + (f32)(i / 2) * 1200.0f + (f32)(i % 2) * 400.0f;
        r.progressoTappa = r.progresso; // griglia di partenza dentro la prima tappa
        r.x = (i % 2 == 0) ? -450.0f : 450.0f;
        r.xObiettivo = r.x;
        r.passo = 0.0f;
        const f32 puntaGiocatore = player_.maxSpeed() * ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST);
        r.passoMax = puntaGiocatore * (RIVALE_PUNTA_MIN + RIVALE_PUNTA_PASSO * (f32)rnd.next(7));
        r.ramo = (i % 2 == 0) ? -1 : 1;
        r.colore = 9 + (i % 4); // arancio, ciano, giallo, rosso
        r.bravura = 0.92f + 0.04f * (f32)rnd.next(5); // bravura propria (0.92..1.08), seme fisso
        r.passoMax *= r.bravura; // la bravura scala la velocita' di punta (punte e elastico invariati)
        // Mai piu' veloci del giocatore a tutto gas (29/10): una guida pulita puo' vincere.
        // Andrea 18/11 ("la gara coi rivali e' un po' troppo difficile"): al
        // massimo il 96% della punta (era 99%).
        r.passoMax = std::min(r.passoMax, puntaGiocatore * RIVALE_PUNTA_TETTO);
        r.spriteIdx = nSpriteRivali_ > 0 ? i % nSpriteRivali_ : -1; // sprite rivale (RIV punto b)
        r.ritmoFase = 0.9f * (f32)i;
        r.ritmoVel = 0.15f + 0.04f * (f32)rnd.next(5);
        // RIV punto 1: ogni rivale ha la sua sequenza deterministica di tappe
        // da percorso_gara.json, scelta col seme del gioco. Parte dalla stessa
        // tappa del giocatore; a ogni bivio usa la propria sorgente RNG
        // (seed = seed_ ^ 0x52495641u ^ i) per garantire percorsi diversi
        // tra rivali ma coerenti per seed. Il percorso e' memorizzato in
        // r.percorso[] e i rami scelti in r.ramiPercorso[], con nPercorso
        // elementi. Tempo d'arrivo registrato in r.tempoArrivoS (>=0 quando
        // finito).
        r.urti = 0;
        r.spintaX = 0.0f;
        r.bottaS = 0.0f;
        r.bottaVistaS = 0.0f;
        r.dannoS = 0.0f;
        r.dannoFattore = 1.0f;
        r.koS = 0.0f;
        r.sbandataS = 0.0f;
        r.carattere = caratteri[i];
        r.vendettaS = 0.0f;
        r.nervoso = r.carattere == RIV_CAR_SBAGLIA_CURVA || (r.carattere == RIV_CAR_NORMALE && normali++ < 2);
        r.nervosoS = r.nervosoFase = 0.0f;
        // Spunto proprio (Andrea 08/11), da una sorgente a parte per non
        // cambiare le altre estrazioni del seme: 1.5..2.5 s.
        Rng rndSpunto(seed_ ^ 0x53505554u ^ (u32)(i * 7919));
        r.spuntoS = 1.5f + 0.2f * (f32)rndSpunto.next(6);
        // Spunto allo START (Andrea 11/11): c'e' chi parte perfetto, chi
        // pattina e chi si siede; sorgente a parte, come lo spunto.
        Rng rndLancio(seed_ ^ 0x4C414E43u ^ (u32)(i * 104729));
        const u32 tipo = rndLancio.next(10);
        r.lancioPattinaS = 0.0f;
        if (tipo < 2) { r.lancioQ = 0.95f; r.lancioPattinaS = 0.8f + 0.2f * (f32)rndLancio.next(4); }
        else if (tipo < 4) r.lancioQ = 0.70f + 0.05f * (f32)rndLancio.next(3);
        else if (tipo < 9) r.lancioQ = 0.85f + 0.05f * (f32)rndLancio.next(4);
        else r.lancioQ = 1.10f;
        r.lancioRitardoS = 0.05f * (f32)rndLancio.next(6);
        r.vLancio = 0.0f;
        r.nPercorso = 0;
        r.passoPercorso = 0;
        r.tempoArrivoS = -1.0f;
        r.oltreArrivo = 0.0f;
        r.segnalinoS = 0.0f;
        r.vicino = false;
        // Sorgente RNG per le scelte del bivio di questo rivale (deterministico
        // per index di rivale, garantisce percorsi differenti ma coerenti).
        Rng rndBivio(seed_ ^ 0x52495641u ^ (u32)i);
        i32 cur = indiceTappa(tappaId_);
        // RIV punto 1: percorso deterministico dal seme, parte dalla tappa del giocatore.
        // Se la tappa non fosse trovata, si usa un percorso di arrivo immediato.
        if (cur < 0) {
            r.percorso[0] = 0;
            r.ramiPercorso[0] = 0;
            r.nPercorso = 1;
        } else {
            while (cur >= 0 && r.nPercorso < RIVALE_MAX_TAPPE) {
                r.percorso[r.nPercorso] = cur;
                const Tappa& t = tappe_[(size_t)cur];
                // Corsa singola: anche i rivali finiscono alla prima tappa
                // (prima facevano tutto l'albero e arrivavano sempre dopo).
                if (t.sinistra.empty() || t.destra.empty() || corsaSingola_) {
                    r.ramiPercorso[r.nPercorso] = 0;
                    ++r.nPercorso;
                    break;
                }
                const i32 scelta = biviRealistici_ ? ramoRivale(i, r.nPercorso) : rndBivio.next(2) == 0 ? -1 : 1;
                r.ramiPercorso[r.nPercorso] = scelta;
                ++r.nPercorso;
                cur = indiceTappa(scelta < 0 ? t.sinistra : t.destra);
            }
            // Safety: se il loop termina per raggiungere il limite massimo di tappe,
            // assicurarsi che l'ultimo ramo sia impostato correttamente.
            if (r.nPercorso >= RIVALE_MAX_TAPPE) {
                r.nPercorso = RIVALE_MAX_TAPPE - 1;
                r.ramiPercorso[r.nPercorso] = 0;
            }
        }
        // Andrea 18/11 ("il rivale sparisce in corsa"): al bivio il rivale si
        // disegna sul ramo che prende davvero. Prima il ramo disegnato era
        // pari/dispari e la tappa dopo veniva dal percorso: chi stava sul ramo
        // del giocatore spariva alla check line (e viceversa).
        if (r.nPercorso > 0 && r.ramiPercorso[0] != 0) r.ramo = r.ramiPercorso[0];
        r.incidenteS = 0.0f;
        r.inCurvaForte = false;
        r.erroreS = 0.0f;
        r.innestoS = 0.0f;
        r.mostrato = true;
        r.disegnatoOra = false;
    }
    classifica_.clear();
    rndRivali_ = Rng(seed_ ^ 0x4C414E45u);
    sprites_.clear();
    spritesFonte_.clear();
    spritesFonte_.reserve(RIVALI + TRAFFICO);
    sprites_.reserve(RIVALI + TRAFFICO);
    inizializzaTraffico();
}

namespace {
// traffico_colori (Andrea 20/12): come nel cabinato OutRun, piu' varieta' di
// traffico senza disegni nuovi cambiando i colori della carrozzeria. Sono
// "carrozzeria" il colore piu' chiaro fra i due piu' usati dello sprite e
// tutti i colori che ne sono una versione piu' scura o piu' chiara (stesso
// rapporto sui tre canali, per esempio l'ombra del cofano). Vetri, gomme,
// fanali e targa hanno altri rapporti e restano come li ha disegnati Andrea.
constexpr u32 COLORI_CARROZZERIA[6] = {
    0xFF248C8Cu, // verde acqua
    0xFFC49628u, // senape
    0xFF802430u, // bordeaux
    0xFF306E3Cu, // verde bosco
    0xFF8C6EAAu, // lilla
    0xFFE0DED2u, // panna
};
Sprite ricoloraCarrozzeria(const Sprite& base, u32 nuovo) {
    Sprite s = base;
    if (s.palette.size() < 2) return s;
    std::vector<i32> conta(s.palette.size(), 0);
    for (u8 p : s.pixels) if (p < conta.size()) ++conta[p];
    i32 a = -1, b = -1;
    for (i32 i = 1; i < (i32)conta.size(); ++i) {
        if (a < 0 || conta[i] > conta[a]) { b = a; a = i; }
        else if (b < 0 || conta[i] > conta[b]) b = i;
    }
    auto ch = [](u32 c, i32 k) { return (f32)((c >> (16 - 8 * k)) & 0xFF); };
    auto somma = [&ch](u32 c) { return ch(c, 0) + ch(c, 1) + ch(c, 2); };
    const i32 rif = (b > 0 && somma(s.palette[b]) > somma(s.palette[a])) ? b : a;
    const u32 cr = s.palette[rif];
    for (i32 i = 1; i < (i32)s.palette.size(); ++i) {
        if (conta[i] < 10) continue; // dettagli piccoli (targa, riflessi)
        const u32 c = s.palette[i];
        f32 r[3];
        bool ok = true;
        for (i32 k = 0; k < 3; ++k) {
            const f32 den = ch(cr, k);
            if (den < 8.0f) { ok = false; break; }
            r[k] = ch(c, k) / den;
        }
        if (!ok) continue;
        const f32 lo = std::min({r[0], r[1], r[2]}), hi = std::max({r[0], r[1], r[2]});
        const f32 k = (r[0] + r[1] + r[2]) / 3.0f;
        // 0.105 e 0.33: con i toni della palette l'ombra non e' esattamente
        // proporzionale e le gomme non devono passare per carrozzeria.
        if (hi - lo > 0.105f || k < 0.33f || k > 1.25f) continue;
        u32 out = 0xFF000000u;
        for (i32 q = 0; q < 3; ++q)
            out |= (u32)std::clamp((i32)std::lround(ch(nuovo, q) * k), 0, 255) << (16 - 8 * q);
        s.palette[i] = out;
    }
    return s;
}
} // namespace

// traffico_colori (Andrea 20/12: "colore basato sul livello o sulle nostre
// palette, non a caso"): i colori delle carrozzerie si prendono dai disegni
// del livello (palazzi, arredo, lampioni). Si contano i pixel di ogni colore
// saturo e di luminosita' media; si tengono i 3 piu' usati con tinte diverse
// (almeno 40 gradi). Se il livello ne ha meno, restano i colori di riserva.
void Game::coloraTrafficoDaLivello(const std::vector<const Sprite*>& pezzi) {
    struct Voce { u32 c; i32 n; };
    std::vector<Voce> voci;
    for (const Sprite* sp : pezzi) {
        if (!sp || sp->palette.empty()) continue;
        std::vector<i32> conta(sp->palette.size(), 0);
        for (u8 p : sp->pixels) if (p > 0 && p < conta.size()) ++conta[p];
        for (size_t i = 1; i < conta.size(); ++i) {
            if (conta[i] == 0) continue;
            const u32 c = sp->palette[i] | 0xFF000000u;
            auto it = std::find_if(voci.begin(), voci.end(), [c](const Voce& v) { return v.c == c; });
            if (it != voci.end()) it->n += conta[i]; else voci.push_back({c, conta[i]});
        }
    }
    auto hsv = [](u32 c, f32& h, f32& sat, f32& val) {
        const f32 r = (f32)((c >> 16) & 255) / 255.0f, g = (f32)((c >> 8) & 255) / 255.0f, b = (f32)(c & 255) / 255.0f;
        const f32 mx = std::max({r, g, b}), mn = std::min({r, g, b}), d = mx - mn;
        val = mx;
        sat = mx > 0.0f ? d / mx : 0.0f;
        h = 0.0f;
        if (d > 0.0f) {
            if (mx == r) h = 60.0f * std::fmod((g - b) / d + 6.0f, 6.0f);
            else if (mx == g) h = 60.0f * ((b - r) / d + 2.0f);
            else h = 60.0f * ((r - g) / d + 4.0f);
        }
    };
    std::sort(voci.begin(), voci.end(), [](const Voce& a, const Voce& b) { return a.n != b.n ? a.n > b.n : a.c < b.c; });
    u32* const scelti = coloriTraffico_;
    f32 tinte[VARIANTI_TRAFFICO];
    i32 n = 0;
    // Primo giro severo (colori vivi, tinte lontane), secondo piu' largo se
    // il livello ha pochi colori vivi (lv_01: magenta e blu notte).
    for (i32 giro = 0; giro < 2; ++giro) {
        const f32 satMin = giro == 0 ? 0.35f : 0.2f, valMin = giro == 0 ? 0.35f : 0.25f;
        const f32 distTinta = giro == 0 ? 40.0f : 25.0f;
        for (const Voce& v : voci) {
            if (n >= VARIANTI_TRAFFICO) break;
            f32 h, sat, val;
            hsv(v.c, h, sat, val);
            if (sat < satMin || val < valMin || val > 0.97f) continue;
            bool diversa = true;
            for (i32 k = 0; k < n; ++k) {
                const f32 dh = std::abs(h - tinte[k]);
                if (std::min(dh, 360.0f - dh) < distTinta || scelti[k] == v.c) diversa = false;
            }
            if (!diversa) continue;
            tinte[n] = h;
            scelti[n++] = v.c;
        }
    }
    nColoriTraffico_ = n;
    applicaColoriTraffico();
}

void Game::applicaColoriTraffico() {
    if (nVariantiTraffico_ <= 0) return;
    const u32* const scelti = coloriTraffico_;
    const i32 n = nColoriTraffico_;
    for (i32 i = 0; i < nSpriteTraffico_; ++i)
        for (i32 v = 0; v < VARIANTI_TRAFFICO; ++v) {
            const u32 colore = v < n ? scelti[(v + i) % n] : COLORI_CARROZZERIA[(i + 2 * v) % 6];
            ren_.sostituisciTrafficoSprite(nSpriteTraffico_ + i * VARIANTI_TRAFFICO + v,
                                           ricoloraCarrozzeria(*ren_.trafficoSprite(i), colore));
        }
}

void Game::setTrafficoSprites(std::vector<Sprite> sprites) {
    ren_.clearTrafficoSprites();
    nSpriteTraffico_ = 0;
    for (auto& s : sprites) {
        if (s.width > 0) {
            ren_.aggiungiTrafficoSprite(std::move(s));
            ++nSpriteTraffico_;
        }
    }
    // traffico_colori: le varianti stanno dopo gli originali, sempre pronte;
    // la chiave decide solo se i veicoli le usano.
    nVariantiTraffico_ = 0;
    for (i32 i = 0; i < nSpriteTraffico_; ++i)
        for (i32 v = 0; v < VARIANTI_TRAFFICO; ++v)
            ren_.aggiungiTrafficoSprite(ricoloraCarrozzeria(*ren_.trafficoSprite(i), COLORI_CARROZZERIA[(i + 2 * v) % 6]));
    if (nSpriteTraffico_ > 0) nVariantiTraffico_ = VARIANTI_TRAFFICO;
}

void Game::impostaGiocatoreSprite(Sprite sprite) {
    // P1 punto 4: sprite vero dell'auto del giocatore, caricato una volta;
    // se il raw manca drawPlayerCar resta sul rettangolo sintetico.
    ren_.impostaGiocatoreSprite(std::move(sprite));
}

f32 Game::xCorsia(i32 corsia, f32 z) const {
    // Corsie larghe TRAFFICO_CORSIA: +-600 sulla strada normale, +-1800 per
    // le esterne quando la strada e' larga 2 (4 corsie). Le esterne seguono il
    // bordo mentre la strada si allarga o si stringe.
    const f32 meta = Road::ROAD_HALF_WORLD * road_.larghezzaAt(z);
    const f32 lato = corsia < 0 ? -1.0f : 1.0f;
    const f32 centro = lato * ((f32)std::abs(corsia) - 0.5f) * TRAFFICO_CORSIA;
    const f32 limite = std::max(0.5f * TRAFFICO_CORSIA, meta - 0.5f * TRAFFICO_CORSIA);
    return std::clamp(centro, -limite, limite);
}

void Game::inizializzaTraffico() {
    // Seme fisso per tappa: stessa partita = stesso traffico.
    rndTraffico_ = Rng(seed_ ^ 0x54524146u);
    for (Veicolo& v : traffico_) v.attivo = false;
    f32 z = TRAFFICO_PRIMO;
    for (Veicolo& v : traffico_) {
        piazzaVeicolo(v, z);
        if (!v.attivo) break;
        // PERC1 D2: dove il tratto ha `traffico` > 1 le auto stanno piu' vicine
        // (distanza divisa per il moltiplicatore del segmento del veicolo).
        z = v.z + (TRAFFICO_DISTANZA_MIN + (f32)rndTraffico_.next(TRAFFICO_DISTANZA_VAR)) /
                      road_.trafficoAt(v.z);
    }
}

void Game::piazzaVeicolo(Veicolo& v, f32 z) {
    if (z > road_.bivioInizioZ() - TRAFFICO_MARGINE_BIVIO) { // bivio e arrivo liberi
        v.attivo = false;
        return;
    }
    v.attivo = true;
    v.z = z;
    const i32 lato = rndTraffico_.next(2) == 0 ? -1 : 1;
    const bool largo = road_.larghezzaAt(z) >= 1.75f; // 4 corsie: anche le esterne
    v.corsia = lato * (largo ? 1 + (i32)rndTraffico_.next(2) : 1);
    v.x = xCorsia(v.corsia, z);
    const f32 punta = player_.maxSpeed() * ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST);
    v.passo = punta * (TRAFFICO_VEL_MIN + TRAFFICO_VEL_PASSO * (f32)rndTraffico_.next(5));
    v.ramo = rndTraffico_.next(2) == 0 ? -1 : 1;
    v.spriteIdx = nSpriteTraffico_ > 0 ? (i32)rndTraffico_.next((u32)nSpriteTraffico_) : -1;
    // traffico_colori: variante scelta da un hash della posizione, non da
    // rndTraffico_, cosi' traffico, gara e replay restano identici.
    v.variante = 0;
    if (trafficoColori_ && nVariantiTraffico_ > 0 && v.spriteIdx >= 0) {
        u32 h = (u32)(i32)z * 2654435761u ^ (u32)v.spriteIdx * 40503u;
        h ^= h >> 15;
        h *= 0x2C1B3C6Du;
        h ^= h >> 12;
        v.variante = (i32)(h % (u32)(nVariantiTraffico_ + 1));
    }
}

void Game::aggiornaTraffico(f32 dt) {
    if (arrivo_) return;
    // Chi e' stato superato torna davanti, oltre la vista (nessuna comparsa
    // improvvisa) e dopo il veicolo piu' avanti.
    const f32 vista = (f32)((Road::DRAW_DIST + 2) * Road::SEG_LEN);
    f32 zLibero = road_.playerZ + vista;
    // V48 W2: la tappa del giocatore e' costante del frame: una sola lettura
    // di tappaId_/indiceTappa invece di una per ogni veicolo di traffico.
    const i32 tappaGiocatoreTraffico = indiceTappa(tappaId_);
    for (const Veicolo& v : traffico_)
        if (v.attivo) zLibero = std::max(zLibero, v.z + TRAFFICO_DISTANZA_MIN / road_.trafficoAt(v.z));
    for (Veicolo& v : traffico_) {
        if (!v.attivo || v.z < road_.playerZ - TRAFFICO_DIETRO) {
            // PERC1 D2: anche il respawn rispetta la densita' del tratto.
            piazzaVeicolo(v, zLibero + (f32)rndTraffico_.next(TRAFFICO_DISTANZA_VAR) /
                                       road_.trafficoAt(zLibero));
            if (v.attivo) zLibero = v.z + TRAFFICO_DISTANZA_MIN / road_.trafficoAt(v.z);
            continue;
        }
        f32 passo = v.passo;
        for (const Veicolo& a : traffico_) { // stessa corsia, piu' lento davanti: si accoda
            if (&a == &v || !a.attivo || std::abs(a.x - v.x) > 300.0f) continue;
            const f32 dz = a.z - v.z;
            if (dz > 0.0f && dz < TRAFFICO_CODA)
                passo = std::min(passo, codaTraffico_ && a.passoOra >= 0.0f ? a.passoOra : a.passo); // V49 coda_traffico
        }
        // Andrea 27/11 ("sbatto contro un'auto del traffico che non vedo"): chi
        // arriva da dietro non passa sotto l'auto del giocatore. Il traffico non
        // cambia corsia: se e' dietro la carrozzeria, nella stessa corsia, si
        // accoda alla velocita' del giocatore (come i rivali da dietro). Prima
        // passava sotto la telecamera e sbucava nella zona d'urto, coperto
        // dall'auto del giocatore: la botta arrivava senza vedere nulla.
        if (gara_ && dt > 0.0f && v.z < road_.bivioInizioZ()) {
            const f32 dzGiocatore = v.z - road_.playerZ;
            if (dzGiocatore <= Game::URTO_Z_MIN && dzGiocatore > Game::URTO_Z_MIN - TRAFFICO_CODA &&
                std::abs(dxUrto(v.x, dzGiocatore)) < URTO_LARGHEZZA + TRAFFICO_DIETRO_MARGINE_X)
                passo = std::min(passo, passoGiocatore_ / dt);
        }
        // PERC1 D2: stessa regola verso i rivali sulla tappa del giocatore. Con
        // piu' auto il traffico non deve tamponare un rivale lento (curva o KO):
        // si accoda invece di attraversarlo.
        {
            for (const Rivale& r : rivali_) {
                if (r.tempoArrivoS >= 0.0f) continue;
                if (!(r.passoPercorso < r.nPercorso && r.percorso[r.passoPercorso] == tappaGiocatoreTraffico)) continue;
                if (std::abs(r.x - v.x) > 300.0f) continue;
                const f32 dz = r.progressoTappa - v.z;
                if (dz > 0.0f && dz < TRAFFICO_CODA) passo = std::min(passo, r.passo);
            }
        }
        v.passoOra = passo; // V49 coda_traffico (letto solo con la chiave accesa)
        v.z += passo * dt;
        // Dove la strada si stringe la corsia esterna finisce: il veicolo
        // rientra guardando 1 s avanti, prima che il bordo lo raggiunga.
        const f32 qui = xCorsia(v.corsia, v.z), avanti = xCorsia(v.corsia, v.z + passo);
        f32 obiettivo = std::abs(avanti) < std::abs(qui) ? avanti : qui;
        // PERC1 D2: con il traffico piu' denso due auto affiancate non devono
        // fondersi nella stessa corsia quando la strada si stringe. Chi deve
        // rientrare aspetta che l'altro sia passato: chi e' dietro si accoda.
        for (const Veicolo& a : traffico_) {
            if (&a == &v || !a.attivo) continue;
            if (std::abs(a.z - v.z) > TRAFFICO_CODA) continue;
            if (std::abs(a.x - obiettivo) > 300.0f) continue; // corsia libera
            if (a.z > v.z) passo = std::min(passo, a.passo * 0.9f);
            obiettivo = qui; // resta largo finche' l'altro non e' lontano
            break;
        }
        const f32 lat = TRAFFICO_LATERALE_PER_S * dt;
        v.x = v.x < obiettivo ? std::min(obiettivo, v.x + lat) : std::max(obiettivo, v.x - lat);
    }
}

void Game::aggiungiSpriteTraffico() {
    if (arrivo_) return;
    for (i32 k = 0; k < TRAFFICO; ++k) {
        const Veicolo& v = traffico_[k];
        if (!v.attivo) continue;
        const f32 zRel = v.z - road_.playerZ;
        if (zRel <= 0.0f || zRel > 60000.0f) continue;
        // Al bivio ogni veicolo segue il suo ramo, come gli avversari.
        const Road::Carreggiate c = road_.carreggiate(v.z, latoBivio_);
        const i32 indice = latoBivio_ == 0 ? (v.ramo < 0 ? 0 : 1) : (v.ramo == latoBivio_ ? 0 : 1);
        SpriteInstance s;
        s.worldZ = road_.playerZ + zRel;
        s.worldX = c.centro[indice] + v.x * (c.doppia ? c.fattore : 1.0f);
        s.scale = SCALA_TRAFFICO;
        s.sprite = ren_.trafficoSprite(v.variante > 0 && v.spriteIdx >= 0
                                           ? nSpriteTraffico_ + v.spriteIdx * nVariantiTraffico_ + v.variante - 1
                                           : v.spriteIdx);
        s.paletteBase = 10; // sagoma sintetica se manca lo sprite
        sprites_.push_back(s);
        spritesFonte_.push_back(-1 - k);
    }
}

void Game::aggiornaRivali() {
    const f32 giro = (f32)road_.totalLength();
    const f32 dt = 1.0f / (f32)frequenzaHz_;
    const f32 avvicinaBase = 1.0f - std::exp(-dt / RIVALE_ACCEL_TAU_S);
    // V48 W2 (30/11, Pi 400): tempoTotaleS() e' una divisione (frameGara_ /
    // frequenzaHz_) il cui valore non cambia dentro il frame (frameGara_ viene
    // incrementato in Game::update dopo aggiornaGuida/aggiornaRivali). Prima
    // veniva chiamata una volta qui e una per ognuno degli 8 rivali piu' una per
    // ogni sprite rivale aggiunto (oltre 10 divisioni/frame in tutti e 6 i
    // livelli). La calcolo una volta e riutilizzo lo STESSO float in ogni punto:
    // stessi rami di partenza, stessi segnalini, resa e replay IDENTICI.
    const f32 tGaraFrame = tempoTotaleS();
    const bool spunto = tGaraFrame < SPUNTO_FINO_S;
    const bool fermi = inPartenza(); // griglia: tutti fermi fino allo START
    const f32 velocitaGiocatore = passoGiocatore_ / dt; // unita' al secondo
    const f32 puntaGiocatore = player_.maxSpeed() * ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST);
    const f32 mio = progressoTappePrecedenti_ + player_.z;
    sprites_.clear();
    spritesFonte_.clear();
    for (Rivale& r : rivali_) r.disegnatoOra = false;
    const i32 tappaGiocatore = indiceTappa(tappaId_);
    // V48 W2 (30/11, Pi 400): bivioAttivo() e bivioInizioZ() dipendono solo da
    // bivio_/totalLen_ del tracciato, invarianti per tutto aggiornaRivali. Prima
    // venivano richiamati per ogni coppia rivale/veicolo di traffico nel controllo
    // "ramo diverso" (8 rivali x decine di veicoli) e di nuovo per ogni rivale nel
    // controllo "nel bivio": bivioInizioZ() rifaceva la sottrazione
    // totalLen_ - BIVIO_SEG*SEG_LEN a ogni chiamata. Li leggo una volta qui e
    // riutilizzo gli STESSI bool/float con gli STESSI operatori e lo STESSO ordine
    // nei due confronti: stessi rami, stessi passi dei rivali, resa e replay
    // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate, nessuna
    // costante di gameplay toccata.
    const bool bivioAttivoFrame = road_.bivioAttivo();
    const f32 bivioInizioFrame = road_.bivioInizioZ();
    // Tappa oltre la check line sul ramo scelto dal giocatore (-1 prima della scelta).
    i32 tappaDopo = -1;
    if (latoBivio_ != 0 && !corsaSingola_)
        if (const Tappa* t = trovaTappa(tappaId_))
            tappaDopo = indiceTappa(latoBivio_ < 0 ? t->sinistra : t->destra);
    // Andatura di un rivale: curva, distacco, ritmo, danni e incidenti. Con
    // bivi_realistici (Andrea 30/12) vale uguale anche per chi e' su un'altra
    // strada: prima li' andava sempre alla punta e guadagnava ~5 s a tappa.
    const auto andatura = [&](Rivale& r, f32 curvaQui, f32 avvicina, bool lancioRivale, f32 passoLancio, f32 strada) {
        const f32 lentaCurva = strada * (1.0f - std::clamp(curvaQui * RIVALE_CURVA_SCALE * r.bravura,
                                                           0.0f, RIVALE_CURVA_SLOW_MAX));
        // Elastico solo lontano dal giocatore: vicino ognuno va del suo ritmo
        // (sorpassi veri, niente gruppo incollato); lontano davanti rallenta
        // quanto basta perche' una guida pulita lo riprenda, lontano dietro spinge.
        const f32 distacco = biviRealistici_ ? distaccoGara(r) : r.progresso - mio;
        const f32 distaccoS = distacco / puntaGiocatore;
        f32 elastico = 1.0f;
        if (fisicaRivali_) elastico = 1.0f; // ognuno corre la sua gara, ovunque sia il giocatore
        else if (distaccoS > RIVALE_LIBERO_S)
            elastico = 1.0f - 0.15f * std::min(1.0f, (distaccoS - RIVALE_LIBERO_S) / RIVALE_ELASTICO_RAMPA_S);
        else if (distaccoS < -RIVALE_LIBERO_S)
            elastico = 1.0f + RIVALE_RINCORSA * std::min(1.0f, (-distaccoS - RIVALE_LIBERO_S) / RIVALE_ELASTICO_RAMPA_S);
        if (moltoDanneggiato(r) || r.dannoS > 0.0f) elastico = std::min(elastico, 1.0f); // niente rincorsa finche' e' danneggiato
        r.ritmoFase += r.ritmoVel * dt;
        const f32 ritmo = 1.0f + RIVALE_RITMO * std::sin(r.ritmoFase);
        f32 vuole = r.passoMax * elastico * ritmo * lentaCurva;
        if (fisicaRivali_) vuole = std::min(vuole, passoInCurva(curvaQui)); // nessuno tiene una curva meglio del giocatore
        if (rivaliRealistici_) vuole = std::min(vuole, puntaGiocatore * RIVALE_TETTO_VERO);
        if (lancioRivale) r.passo = std::min(vuole, passoLancio);
        else if (fisicaRivali_ && !spunto) spingiRivale(r, vuole, dt);
        else r.passo += (vuole - r.passo) * avvicina;
        if (r.koS > 0.0f) {
            // KO (4a botta): quasi fermo a bordo strada, poi riparte piano.
            r.koS = std::max(0.0f, r.koS - dt);
            r.passo = std::min(r.passo, r.passoMax * (0.25f + 0.5f * (1.0f - r.koS / RIVALE_KO_S)));
        }
        if (r.incidenteS > 0.0f) {
            // Incidente (Andrea 18/11): si ferma in ~0.6 s, resta fermo, poi
            // riparte da zero (la ripresa e' quella normale, RIVALE_ACCEL_TAU_S).
            r.incidenteS = std::max(0.0f, r.incidenteS - dt);
            const f32 trascorso = RIVALE_INCIDENTE_S - r.incidenteS;
            const f32 tetto = urtiRivali_ ? tettoIncidente(r) : -1.0f;
            r.passo = std::min(r.passo, r.passoMax * (tetto >= 0.0f ? tetto : 0.6f * std::max(0.0f, 1.0f - trascorso / 0.6f)));
            r.xObiettivo = r.x < 0.0f ? -RIVALE_X_MAX : RIVALE_X_MAX; // scivola verso il bordo, non resta in mezzo
        }
        // MIG1 D2: sbandata dopo sportellata, recupero graduale in ~5 s.
        if (r.sbandataS > 0.0f) {
            r.sbandataS = std::max(0.0f, r.sbandataS - dt);
            const f32 k = r.sbandataS / 5.0f; // 1 subito dopo il colpo, 0 a recupero completo
            if (urtiRivali_) r.passo = std::min(r.passo, r.passoMax * tettoSbandata(r)); // un tetto, non un freno a ogni frame
            else r.passo *= 1.0f - 0.12f * k;
        }
    };
    const auto erroriInCurva = [&](Rivale& r, i32 i, f32 zLocale, f32 curvaForte) {
        const f32 curvaQui = std::abs(curvaForte);
        // Errori in curva (Andrea 18/11), deterministici: dado dal seme, dal
        // rivale e da dove comincia la curva.
        {
            if (!r.inCurvaForte && curvaQui >= RIVALE_CURVA_FORTE && !fermi && r.incidenteS <= 0.0f && r.koS <= 0.0f) {
                r.inCurvaForte = true;
                const u32 dado = (seed_ * 2246822519u ^ (u32)(i + 1) * 3266489917u ^ (u32)(i64)(zLocale / 1000.0f) * 668265263u) % 1000u;
                f32 prob = r.carattere == RIV_CAR_SBAGLIA_CURVA ? 250.0f
                         : r.carattere == RIV_CAR_PRUDENTE ? 30.0f
                         : (r.carattere == RIV_CAR_AGGRESSIVO || r.carattere == RIV_CAR_VENDICATIVO) ? 100.0f : 60.0f;
                prob *= std::clamp(2.0f - r.bravura, 0.8f, 1.2f);
                if ((f32)dado < prob) {
                    r.erroreS = RIVALE_ERRORE_S;
                    r.xObiettivo = std::clamp(r.x + (curvaForte > 0.0f ? -1.0f : 1.0f) * RIVALE_ERRORE_LARGO, -RIVALE_X_MAX, RIVALE_X_MAX);
                    if (dado % 5u == 0u && r.passo >= 0.8f * r.passoMax) incidenteRivale(r);
                }
            } else if (curvaQui < 0.3f) {
                r.inCurvaForte = false;
            }
            if (r.erroreS > 0.0f) {
                r.erroreS = std::max(0.0f, r.erroreS - dt);
                r.passo *= std::pow(0.82f, dt); // gomme che strisciano: -18% al secondo
            }
        }
    };
    for (i32 i = 0; i < RIVALI; ++i) {
        Rivale& r = rivali_[i];
        if (urtiTraRivali_ && r.bottaS > 0.0f) r.bottaS = std::max(0.0f, r.bottaS - dt);
        const f32 xPrimaFrame = r.x, obiettivoPrima = r.xObiettivo, passoPrima = r.passo;
        if (urtiRivali_ || urtiTraRivali_) aggiornaBottaRivale(i, dt);
        limitaSaltoLatoRivale(r, xPrimaFrame);
        aggiornaDannoRivale(r, dt);
        if (r.tempoArrivoS >= 0.0f) {
            // Gia' al traguardo: fuori dalla corsa. Finche' il giocatore non
            // arriva, chi ha appena passato la linea davanti a lui prosegue al
            // suo passo oltre il traguardo invece di sparire (Andrea 16/11).
            if ((!arrivo_ || biviRealistici_) && r.nPercorso > 0 && r.percorso[r.nPercorso - 1] == tappaGiocatore &&
                tappaGiocatore >= 0 && tappaGiocatore < (i32)lunghezzeTappe_.size() &&
                r.oltreArrivo < 60000.0f) {
                r.oltreArrivo += r.passo * dt;
                // Arrivato il giocatore la sua quota riparte da zero sulla linea:
                // chi era davanti prosegue da li' (prima spariva in quel frame).
                // Chi arriva dopo di lui non gli passa attraverso.
                if (!arrivo_) aggiungiSpriteRivale(r, i, lunghezzeTappe_[(size_t)tappaGiocatore] + r.oltreArrivo);
                else if (r.mostrato) aggiungiSpriteRivale(r, i, r.oltreArrivo);
            }
            continue;
        }
        const f32 avvicina = spunto ? 1.0f - std::exp(-dt / r.spuntoS) : avvicinaBase;
        // Partenza (Andrea 11/11): nei primi SPUNTO_FINO_S secondi i rivali
        // accelerano come il giocatore (stessa spinta, Player::spintaA), con la
        // stessa aderenza limitata nei primi LANCIO_S secondi e ognuno col suo
        // spunto (riflessi, pattinamento, motore seduto). Prima si avvicinavano
        // alla punta con un esponenziale e chi teneva il gas a fondo li passava
        // tutti in un secondo e mezzo.
        const f32 tGara = tGaraFrame; // V48 W2: stessa divisione, calcolata una volta per frame
        const bool lancioRivale = partenzaAbilitata_ && spunto;
        f32 passoLancio = 1.0e9f;
        if (lancioRivale) {
            if (!fermi && tGara >= r.lancioRitardoS) {
                f32 acc = Player::spintaA(r.vLancio);
                if (tGara < LANCIO_S) {
                    f32 q = r.lancioQ;
                    if (tGara < r.lancioRitardoS + r.lancioPattinaS) q *= 1.0f - PATTINA_PRESA;
                    acc = std::min(acc, LANCIO_ACC * q);
                }
                r.vLancio = std::min(player_.maxSpeed(), r.vLancio + acc * dt);
            }
            const f32 vRelR = r.vLancio / player_.maxSpeed();
            passoLancio = r.vLancio * ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST * vRelR) *
                          (r.passoMax / puntaGiocatore);
        }
        const bool sullaTappa = r.passoPercorso < r.nPercorso &&
                                r.percorso[r.passoPercorso] == tappaGiocatore;
        if (!sullaTappa) {
            // RIV punto 1: fuori dalla tappa del giocatore il rivale prosegue
            // col suo ritmo, ma non si vede (la strada caricata non e' la sua)
            // e non interagisce con traffico e bivi del giocatore.
            if (biviRealistici_) {
                const f32 curva = curvaTappa(r.percorso[r.passoPercorso], r.progressoTappa);
                bool ramoMio = false;
                i32 ramoVisto = 0;
                const bool inVista = zOltreCheckLine(r, tappaGiocatore, tappaDopo, ramoMio, ramoVisto) >= 0.0f;
                andatura(r, std::abs(curva), avvicina, lancioRivale, passoLancio, inVista ? 1.0f : RIVALE_TRAFFICO_LONTANO);
                erroriInCurva(r, i, r.progressoTappa, curva);
            } else {
                r.ritmoFase += r.ritmoVel * dt;
                const f32 ritmo = 1.0f + RIVALE_RITMO * std::sin(r.ritmoFase);
                if (lancioRivale) r.passo = std::min(r.passoMax * ritmo, passoLancio);
                else r.passo += (r.passoMax * ritmo - r.passo) * avvicina;
            }
            if (urtiTraRivali_) { // oltre la check line, finche' si vedono, restano in fila
                bool ramoMio = false;
                i32 ramoVisto = 0;
                if (zOltreCheckLine(r, tappaGiocatore, tappaDopo, ramoMio, ramoVisto) >= 0.0f) tieniFila(i);
            }
            if (fermi) r.passo = 0.0f;
            const f32 distanza = r.passo * dt;
            r.progresso += distanza;
            r.progressoTappa += distanza;
            avanzaTappaRivale(r);
            // Andrea 16/11: chi ha gia' passato la check line resta visibile
            // oltre la linea, sulla strada che il giocatore vede davanti.
            bool mioRamo = false;
            i32 ramoUscita = 0;
            const f32 oltre = zOltreCheckLine(r, tappaGiocatore, tappaDopo, mioRamo, ramoUscita);
            if (oltre >= 0.0f) aggiungiSpriteRivale(r, i, oltre, mioRamo, ramoUscita);
            continue;
        }
        const f32 zLocale = r.progressoTappa; // dentro la tappa (la strada del giocatore)
        // Rallenta in curva in base alla curvatura del segmento (piu' curva = piu' lento),
        // attenuato dalla bravura: i rivali piu' bravi soffrono meno la curva.
        // V48 W2 (30/11, Pi 400): `road_.curvaAt(zLocale)` dipende solo da
        // zLocale (costante del rivale in questo frame) e dal tracciato, che non
        // cambia durante aggiornaRivali. Prima veniva ricalcolato fino a tre
        // volte per rivale (qui, nello sbaglio in curva e nel blocco errori in
        // curva): ogni chiamata fa indiceSegmento (divisione intera + eventuale
        // fmod), otto rivali per frame in tutti e 6 i livelli. Hoistato una
        // volta qui con gli STESSI operandi e lo STESSO ordine: stesso float in
        // ogni uso, stessi rami, stessi obiettivi/passo dei rivali, resa e replay
        // IDENTICI. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate, nessuna
        // costante di gameplay toccata.
        const f32 curvaForte = road_.curvaAt(zLocale);
        const f32 curvaQui = std::abs(curvaForte);
        andatura(r, curvaQui, avvicina, lancioRivale, passoLancio, 1.0f);
        // Chi arriva da dietro non tampona il giocatore: cambia corsia e resta
        // alla sua velocita' solo finche' e' ancora dritto dietro di lui.
        // Andrea 19/12 ("urti con auto che non vedo, nei tracciati piu'
        // avanti"): la distanza dal giocatore e' quella sulla strada di questa
        // tappa (zLocale - player_.z, la stessa del disegno e dell'urto). Prima
        // si usava `distacco`, che somma le tappe gia' fatte: dopo un bivio
        // preso su un ramo diverso valeva migliaia di unita' in piu' o in meno,
        // il rivale non si accorgeva del giocatore e gli passava sotto,
        // sbucando nella zona d'urto coperto dalla sua auto.
        const f32 dietroLocale = zLocale - player_.z;
        // Dove si vede, come la botta. Andrea 30/12 ("la botta di fianco ancora non
        // la vedo molto bene"): conta anche la strada larga; prima li' chi era a
        // due corsie di distanza risultava addosso e finiva di colpo dietro.
        const f32 larga = urtiRivali_ ? road_.carreggiate(zLocale, latoBivio_).fattore : 1.0f;
        const f32 dxGiocatore = dxUrto(r.x * larga + player_.centroCorsia, dietroLocale);
        if (dietroLocale < Game::URTO_Z_MIN && dietroLocale > Game::URTO_Z_MIN - 4000.0f && std::abs(dxGiocatore) < 400.0f) {
            const f32 xGioc = player_.x - player_.centroCorsia;
            f32 lato = dxGiocatore > 1.0f ? 1.0f : (dxGiocatore < -1.0f ? -1.0f : (xGioc > 0.0f ? -1.0f : 1.0f));
            if (std::abs(xGioc + lato * RIVALE_SORPASSO_DX) > RIVALE_X_MAX) lato = -lato; // niente spazio: dall'altra parte
            r.xObiettivo = std::clamp(xGioc + lato * RIVALE_SORPASSO_DX, -RIVALE_X_MAX, RIVALE_X_MAX);
            if (dietroLocale > Game::URTO_Z_MIN - 800.0f && std::abs(dxGiocatore) < URTO_LARGHEZZA)
                r.passo = std::min(r.passo, velocitaGiocatore);
        }
        if (fisicaRivali_) sorpassaPiano(r, dietroLocale - URTO_Z_MIN, dt);
        // Distanza minima tra rivali: chi raggiunge un altro rivale rallenta e,
        // se molto vicino, si sposta di lato per superarlo (corsia libera).
        for (i32 j = 0; j < RIVALI; ++j) {
            if (j == i) continue;
            const Rivale& q = rivali_[j];
            // q davanti a r (29/10: prima il segno era invertito e a rallentare
            // era chi stava davanti: i rivali si incollavano in fila a un terzo della velocita').
            // Distanza dentro la tappa (Claude 08/11): chi e' arrivato qui da un
            // ramo diverso ha un progresso totale diverso ma corre sulla stessa
            // strada; col progresso totale due rivali si disegnavano uno sopra l'altro.
            if (q.tempoArrivoS >= 0.0f || q.passoPercorso >= q.nPercorso ||
                q.percorso[q.passoPercorso] != tappaGiocatore) continue;
            const f32 dz = q.progressoTappa - r.progressoTappa;
            if (dz > 0.0f && dz < RIVALE_DISTANZA_MIN && std::abs(r.x - q.x) < RIVALE_LATERALE_MIN &&
                (!urtiTraRivali_ || (std::abs(scartoX(r, q)) < RIVALE_LATERALE_MIN && !vuoleToccare(r, q)))) {
                // Andrea 19/12 ("all'incrocio, se mi blocco per un incidente,
                // TUTTI si fermano misteriosamente e mi aspettano"): davanti
                // c'e' un rivale fermo per un incidente o un KO. Prima chi
                // seguiva frenava a 0.95 della sua velocita', cioe' a zero, a
                // piu' di meta' distanza, dove il sorpasso non partiva mai: si
                // formava una fila ferma. Ora si sposta subito di lato e lo
                // passa piano (l'auto solida qui sotto tiene comunque il distacco).
                const bool davantiFermo = !fermi && (q.incidenteS > 0.0f || q.koS > 0.0f) &&
                                          q.passo < RIVALE_FERMO_FRAZ * q.passoMax;
                // Alla partenza (Andrea 11/11) la griglia e' piu' stretta della
                // distanza minima: nessuno alza il piede, conta solo l'auto
                // solida (meta' distanza, sotto); chi parte male fa da tappo.
                if (davantiFermo) r.passo = std::min(r.passo, std::max(q.passo, RIVALE_SCAVALCA_FRAZ * r.passoMax));
                else if (!lancioRivale || dz < RIVALE_DISTANZA_MIN * 0.5f) r.passo = std::min(r.passo, q.passo * 0.95f);
                if (dz < RIVALE_DISTANZA_MIN * 0.5f || davantiFermo) {
                    // Sorpasso dal lato libero; al bordo si passa dall'altra parte.
                    f32 dir = r.x > q.x ? 1.0f : (r.x < q.x ? -1.0f : (r.x <= 0.0f ? 1.0f : -1.0f));
                    if (std::abs(r.xObiettivo) >= RIVALE_X_MAX - 1.0f && r.xObiettivo * dir > 0.0f) dir = -dir;
                    r.xObiettivo = std::clamp(r.xObiettivo + dir * RIVALE_SPOSTAMENTO, -RIVALE_X_MAX, RIVALE_X_MAX);
                }
            }
        }
        // PERC1 D2: auto solide anche fra rivali (Andrea 29/10: "i rivali non
        // restano appiccicati"). Il confronto usa la quota dentro la tappa
        // (progressoTappa, la stessa del disegno): `progresso` somma anche le
        // tappe gia' percorse, che per due rivali possono valere lunghezze
        // diverse e quindi nascondere una coppia affiancata. Chi sta dietro
        // resta almeno a meta' distanza minima.
        // V52 S2: con urti_tra_rivali alza il piede, senza tornare indietro.
        if (urtiTraRivali_) tieniFila(i);
        for (i32 j = 0; j < RIVALI && !urtiTraRivali_; ++j) {
            if (j == i) continue;
            const Rivale& q = rivali_[j];
            // Chi ha gia' tagliato il traguardo non fa da muro sulla linea
            // (16/11: i rivali dietro restavano fermi e poi scattavano indietro).
            if (q.tempoArrivoS >= 0.0f) continue;
            if (!(q.passoPercorso < q.nPercorso && q.percorso[q.passoPercorso] == tappaGiocatore)) continue;
            if (std::abs(r.x - q.x) >= RIVALE_LATERALE_MIN) continue;
            const f32 dzTappa = q.progressoTappa - r.progressoTappa;
            if (dzTappa > 0.0f && dzTappa < RIVALE_DISTANZA_MIN * 0.5f) {
                const f32 sposta = RIVALE_DISTANZA_MIN * 0.5f - dzTappa;
                r.progresso -= sposta;
                r.progressoTappa -= sposta;
                r.passo = std::min(r.passo, q.passo);
            }
        }
        // Traffico davanti nella stessa corsia: cambia corsia per tempo e, se
        // e' gia' attaccato, si accoda finche' non si e' spostato.
        bool schiva = false;
        if (zLocale > 0.0f && zLocale < giro) {
            const Road::Carreggiate cSchiva = road_.carreggiate(zLocale, latoBivio_);
            const f32 f = std::max(0.5f, cSchiva.fattore);
            const f32 xMondo = r.x * f;
            const i32 indiceR = latoBivio_ == 0 ? (r.ramo < 0 ? 0 : 1) : (r.ramo == latoBivio_ ? 0 : 1);
            const f32 xMondoR = cSchiva.centro[indiceR] + r.x * cSchiva.fattore;
            for (const Veicolo& v : traffico_) {
                if (!v.attivo) continue;
                const f32 dz = v.z - zLocale;
                if (dz <= 0.0f || dz > RIVALE_SCHIVA_DIST) continue;
                if (bivioAttivoFrame && v.z >= bivioInizioFrame && v.ramo != r.ramo) continue; // V48 W2: getters hoistati
                f32 dx = xMondo - v.x;
                f32 xMondoV = v.x;
                f32 obiettivo = v.x + (dx >= 0.0f ? 1.0f : -1.0f) * RIVALE_SCHIVA_MARGINE;
                if (rivaliAttenti_) {
                    const i32 indiceV = latoBivio_ == 0 ? (v.ramo < 0 ? 0 : 1) : (v.ramo == latoBivio_ ? 0 : 1);
                    xMondoV = cSchiva.centro[indiceV] + v.x * (cSchiva.doppia ? cSchiva.fattore : 1.0f);
                    dx = xMondoR - xMondoV;
                    obiettivo = xMondoV + (dx >= 0.0f ? 1.0f : -1.0f) * RIVALE_SCHIVA_MARGINE;
                }
                if (std::abs(dx) >= RIVALE_SCHIVA_LATERALE) continue;
                schiva = true;
                if (fisicaRivali_) { // se sterzando non si libera in tempo, frena prima di arrivarci
                    const f32 arrivaS = (dz - 900.0f) / std::max(1.0f, r.passo - v.passo);
                    if (r.passo > v.passo && (RIVALE_SCHIVA_LATERALE - std::abs(dx)) > arrivaS * sterzataRivale(r) * 0.8f)
                        r.passo = std::min(r.passo, passoPerFermarsi(v.passo, dz - 900.0f));
                }
                if (rivaliAttenti_) {
                    f32 obiettivoLane = (obiettivo - cSchiva.centro[indiceR]) / std::max(0.001f, cSchiva.fattore);
                    if (std::abs(obiettivoLane) > RIVALE_X_MAX)
                        obiettivo = xMondoV - (dx >= 0.0f ? 1.0f : -1.0f) * RIVALE_SCHIVA_MARGINE;
                    obiettivoLane = (obiettivo - cSchiva.centro[indiceR]) / std::max(0.001f, cSchiva.fattore);
                    r.xObiettivo = std::clamp(obiettivoLane, -RIVALE_X_MAX, RIVALE_X_MAX);
                } else {
                    if (std::abs(obiettivo) > RIVALE_X_MAX * f) // non c'e' spazio: dall'altra parte
                        obiettivo = v.x - (dx >= 0.0f ? 1.0f : -1.0f) * RIVALE_SCHIVA_MARGINE;
                    r.xObiettivo = std::clamp(obiettivo / f, -RIVALE_X_MAX, RIVALE_X_MAX);
                }
                if (rivaliSchivano_) frenaPerTraffico(r, v, dz, dx); // V54 P3
                if (dz < 900.0f && std::abs(dx) < 250.0f) {
                    // Arriva addosso troppo forte (Andrea 18/11): botta, e a
                    // volte incidente; prima si accodava di colpo senza toccare.
                    if (r.incidenteS <= 0.0f && r.passo > v.passo * RIVALE_TAMPONA_V && !fermi) {
                        const u32 h = (u32)i * 2654435761u ^ (u32)(i64)v.z;
                        if (r.carattere == RIV_CAR_SBAGLIA_CURVA || h % 3u == 0u) incidenteRivale(r);
                        else r.segnalinoS = std::max(r.segnalinoS, SEGNALINO_DURATA_S);
                        r.passo = std::min(r.passo, v.passo * 0.8f);
                    }
                    r.passo = std::min(r.passo, v.passo);
                    if (rivaliAttenti_) r.passo = std::min(r.passo, v.passo * 0.92f); // V53 D3: non affiancare il traffico alla stessa velocita'
                    spintaEvitaTraffico(r);
                }
            }
        }
        // fisica_rivali: una corsia sola che evita tutti quelli lenti davanti, giocatore compreso.
        if (fisicaRivali_ && !spunto && !(bivioAttivoFrame && zLocale >= bivioInizioFrame) && scegliCorsia(i, larga, dxGiocatore, velocitaGiocatore)) schiva = true;
        // MIG1 D3: carattere (deterministico, mai teletrasporti: solo obiettivi/passo).
        if (r.vendettaS > 0.0f) r.vendettaS = std::max(0.0f, r.vendettaS - dt);
        const f32 xGiocRel = player_.x - player_.centroCorsia;
        const f32 dxGiocRel = r.x - xGiocRel;
        // KO, incidente o sbandata (Andrea 18/11): niente carattere, si fa da
        // parte. Prima l'aggressivo KO tornava davanti al giocatore quasi fermo
        // e lo bloccava a forza di tamponamenti.
        const bool fuoriGioco = r.koS > 0.0f || r.incidenteS > 0.0f || r.sbandataS > 3.0f || moltoDanneggiato(r);
        if (fuoriGioco) {
        } else if (r.carattere == RIV_CAR_AGGRESSIVO) { // Andrea 19/12: distanze sulla tappa (dietroLocale), non sul totale
            // Chiude la traiettoria: se il giocatore arriva da dietro, si mette davanti.
            if (!(rivaliAttenti_ && schiva) && dietroLocale > 0.0f && dietroLocale < 7000.0f && std::abs(dxGiocRel) < 700.0f)
                r.xObiettivo = std::clamp(xGiocRel, -RIVALE_X_MAX, RIVALE_X_MAX);
        } else if (r.carattere == RIV_CAR_PRUDENTE) {
            // Tiene piu' distanza: se troppo vicino al giocatore lateralmente, si scosta.
            if (!(rivaliAttenti_ && schiva) && std::abs(dietroLocale) < 5000.0f && std::abs(dxGiocRel) < 550.0f) {
                const f32 via = dxGiocRel >= 0.0f ? 1.0f : -1.0f;
                if (std::abs(r.xObiettivo + via * 120.0f) <= RIVALE_X_MAX)
                    r.xObiettivo = std::clamp(r.xObiettivo + via * 120.0f, -RIVALE_X_MAX, RIVALE_X_MAX);
            }
        } else if (r.carattere == RIV_CAR_VENDICATIVO) {
            // Dopo una sportellata del giocatore lo cerca per restituirla.
            if (!(rivaliAttenti_ && schiva) && r.vendettaS > 0.0f && std::abs(dietroLocale) < 12000.0f &&
                !(dietroLocale < Game::URTO_Z_MIN && dietroLocale > Game::URTO_Z_MIN - 4000.0f))
                r.xObiettivo = std::clamp(xGiocRel, -RIVALE_X_MAX, RIVALE_X_MAX);
        } else if (r.carattere == RIV_CAR_SBAGLIA_CURVA) {
            // Ogni tanto sbaglia in curva (deterministico, da ritmoFase).
            if (!(rivaliAttenti_ && schiva) && curvaQui > 0.00045f && std::sin(r.ritmoFase * 1.7f + (f32)i * 2.1f) > 0.72f) {
                const f32 latoSbaglio = curvaForte > 0.0f ? -1.0f : 1.0f;
                r.xObiettivo = std::clamp(r.xObiettivo + latoSbaglio * 220.0f, -RIVALE_X_MAX, RIVALE_X_MAX);
                r.passo *= 0.97f;
            }
        }
        if (urtiTraRivali_ && !schiva && !fuoriGioco) cercaContatto(i);
        nervosismoRivale(r, dietroLocale, dxGiocatore, !schiva && !fuoriGioco && !fermi && r.xObiettivo == obiettivoPrima && r.sbandataS <= 0.0f && r.erroreS <= 0.0f &&
                         !(bivioAttivoFrame && zLocale >= bivioInizioFrame), dt);
        erroriInCurva(r, i, zLocale, curvaForte);
        if (fisicaRivali_ && !spunto) limitaFrenataRivale(r, passoPrima, dt);
        if (r.bottaVistaS > 0.0f) restaInVista(r, dietroLocale, dt); // botta_piena
        if (fermi) r.passo = 0.0f;
        r.progresso += r.passo * dt;
        r.progressoTappa += r.passo * dt;
        avanzaTappaRivale(r);
        // Tappa finita o traguardo raggiunto in questo frame: non si disegna
        // piu' sulla strada del giocatore.
        if (r.tempoArrivoS >= 0.0f || r.passoPercorso >= r.nPercorso ||
            r.percorso[r.passoPercorso] != tappaGiocatore) {
            // Ha passato la check line in questo frame: si continua a vederlo
            // oltre la linea (prima spariva qui e ricompariva al passaggio del giocatore).
            bool mioRamo = false;
            i32 ramoUscita = 0;
            f32 oltre = zOltreCheckLine(r, tappaGiocatore, tappaDopo, mioRamo, ramoUscita);
            if (r.tempoArrivoS >= 0.0f && !arrivo_) oltre = r.progressoTappa; // traguardo appena passato
            if (oltre >= 0.0f) aggiungiSpriteRivale(r, i, oltre, mioRamo, ramoUscita);
            continue;
        }
        // Le auto sono solide: chi arriva da dietro non attraversa il giocatore.
        const bool nelBivio = bivioAttivoFrame && zLocale >= bivioInizioFrame; // V48 W2: getters hoistati
        // Andrea 19/12: stessa distanza sulla tappa (vedi dietroLocale) e il
        // fermo vale per la quota che si disegna e che urta (progressoTappa);
        // prima si correggeva solo `progresso` e l'auto disegnata passava oltre.
        // Andrea 30/12: la quota nuova si disegna al prossimo fotogramma, quando
        // anche il giocatore e' andato avanti. Senza contare il suo passo chi gli
        // stava accanto tornava indietro di 470 unita' in un fotogramma e spariva.
        const f32 fermoZ = player_.z + Game::URTO_Z_MIN + (urtiRivali_ ? passoGiocatore_ : 0.0f);
        if (!nelBivio && dietroLocale <= Game::URTO_Z_MIN && r.progressoTappa > fermoZ &&
            std::abs(dxGiocatore) < URTO_LARGHEZZA && !arrivo_) {
            const f32 indietro = r.progressoTappa - fermoZ;
            r.progresso -= indietro;
            r.progressoTappa -= indietro;
            r.passo = std::min(r.passo, velocitaGiocatore);
        }
        // In griglia (Andrea 10/11) i rivali restano fermi anche di lato:
        // scansandosi toccavano l'auto del giocatore, la botta le dava il
        // 10% di velocita' e partiva da sola prima dello START.
        if (fermi) r.xObiettivo = r.x;
        const f32 xPrimaLato = r.x;
        const f32 laterale = (schiva ? (fisicaRivali_ ? sterzataRivale(r) : RIVALE_SCHIVA_PER_S) : r.nervosoFase > 0.0f ? NERVOSO_PER_S : RIVALE_LATERALE_PER_S) * dt;
        if (urtiTraRivali_ && !fermi) spostaRivale(i, r.x + std::clamp(r.xObiettivo - r.x, -laterale, laterale), dt, true); // V52 S1
        else if (r.x < r.xObiettivo) r.x = std::min(r.xObiettivo, r.x + laterale);
        else if (r.x > r.xObiettivo) r.x = std::max(r.xObiettivo, r.x - laterale);
        limitaSaltoLatoRivale(r, xPrimaFrame); // V53 D3: limite sul totale del frame, non solo sul passo

        const f32 zRel = zLocale - road_.playerZ;
        // Triangolo: si accende quando il rivale entra nella fascia vicina.
        const f32 distAss = std::abs(zRel);
        if (!r.vicino && distAss < SEGNALINO_VICINO_Z) { r.vicino = true; r.segnalinoS = SEGNALINO_DURATA_S; }
        else if (r.vicino && distAss > SEGNALINO_LONTANO_Z) r.vicino = false;
        if (r.segnalinoS > 0.0f) r.segnalinoS = std::max(0.0f, r.segnalinoS - dt);
        if (zLocale >= giro + 60000.0f) continue;
        aggiungiSpriteRivale(r, i, zLocale);
    }
    // V49 V2: overlay dei profili di guida, solo con chiave accesa.
    if (carattereRivali_) aggiornaCarattereRivaliV2(dt);
    for (Rivale& r : rivali_) r.mostrato = r.disegnatoOra;
}

f32 Game::zOltreCheckLine(const Rivale& r, i32 tappaGiocatore, i32 tappaDopo, bool& mioRamo, i32& ramo) const {
    // Rivale gia' nella tappa oltre la check line: quota sulla strada che il
    // giocatore vede davanti = lunghezza della tappa del giocatore + quanto ha
    // gia' fatto nella nuova. Sul ramo scelto dal giocatore se la sua tappa e'
    // quella che segue (anche se ci e' arrivato da un altro percorso), sul suo
    // ramo se ha appena lasciato la tappa del giocatore per l'altra strada.
    // -1 se non va disegnato.
    mioRamo = false;
    ramo = 0;
    if (r.tempoArrivoS >= 0.0f || r.passoPercorso >= r.nPercorso || r.progressoTappa > 60000.0f) return -1.0f;
    if (tappaGiocatore < 0 || tappaGiocatore >= (i32)lunghezzeTappe_.size()) return -1.0f;
    const f32 lung = lunghezzeTappe_[(size_t)tappaGiocatore];
    if (tappaDopo >= 0 && r.percorso[r.passoPercorso] == tappaDopo) {
        mioRamo = true;
        return lung + r.progressoTappa;
    }
    if (r.passoPercorso >= 1 && r.percorso[r.passoPercorso - 1] == tappaGiocatore) {
        ramo = r.ramiPercorso[r.passoPercorso - 1]; // il ramo da cui e' uscito, non quello del bivio dopo
        return lung + r.progressoTappa;
    }
    return -1.0f;
}

void Game::aggiungiSpriteRivale(Rivale& r, i32 i, f32 zLocale, bool mioRamo, i32 ramo) {
    const f32 zRel = zLocale - road_.playerZ;
    if (zRel <= 0.0f || zRel > 60000.0f) return;
    // Andrea 18/11: niente rivali che compaiono a meta' strada. Chi non era
    // in vista entra solo da lontano (ancora piccolo) o da sotto la telecamera
    // (sorpasso); altrimenti resta nascosto finche' non ci arriva.
    // bivi_realistici: chi arriva qui da un'altra strada entra di lato al
    // checkpoint, dove le due strade si uniscono (prima restava invisibile
    // davanti al giocatore anche per 10 secondi).
    if (biviRealistici_ && !r.mostrato && r.passoPercorso > 0 && ramo == 0 && r.progressoTappa < RIVALE_INNESTO_Z)
        r.innestoS = RIVALE_INNESTO_S;
    if (!r.mostrato && r.innestoS <= 0.0f && zRel > RIVALE_ENTRA_VICINO && zRel < RIVALE_ENTRA_LONTANO) return;
    r.disegnatoOra = true;
    // Sul bivio ogni avversario segue il suo ramo (anche oltre la check line).
    const Road::Carreggiate c = road_.carreggiate(zLocale, latoBivio_);
    const i32 ramoQui = ramo != 0 ? ramo : r.ramo;
    const i32 indice = mioRamo ? 0 : latoBivio_ == 0 ? (ramoQui < 0 ? 0 : 1) : (ramoQui == latoBivio_ ? 0 : 1);
    SpriteInstance s;
    s.worldZ = road_.playerZ + zRel;
    s.worldX = c.centro[indice] + r.x * c.fattore;
    if (r.innestoS > 0.0f) {
        r.innestoS = std::max(0.0f, r.innestoS - 1.0f / (f32)frequenzaHz_);
        const f32 t = r.innestoS / RIVALE_INNESTO_S;
        // Chi aveva preso la sinistra viene dalla strada piu' a destra, e viceversa.
        s.worldX -= (f32)r.ramiPercorso[r.passoPercorso - 1] * RIVALE_INNESTO_DX * t * t * (3.0f - 2.0f * t);
    }
    s.scale = SCALA_RIVALE;
    s.sprite = r.spriteIdx >= 0 ? ren_.rivaleSprite(r.spriteIdx) : nullptr; // RIV punto b: sprite vero se disponibile
    s.paletteBase = r.colore;
    const bool segnalinoAcceso = tempoTotaleS() < SEGNALINO_PARTENZA_S || r.segnalinoS > 0.0f;
    s.segnalino = segnalinoAcceso ? COLORI_RIVALI[r.spriteIdx >= 0 ? r.spriteIdx : i] : 0u;
    if (r.incidenteS > 0.0f) {
        // Incidente: salta e gira su se stesso (specchiato a scatti), poi
        // resta fermo di traverso sulla strada.
        const f32 t = RIVALE_INCIDENTE_S - r.incidenteS;
        if (t < RIVALE_INCIDENTE_GIRO_S) {
            s.alza = (autoPesanti_ ? RIVALE_INCIDENTE_ALZA_PESANTE : RIVALE_INCIDENTE_ALZA) * std::sin(3.14159f * t / RIVALE_INCIDENTE_GIRO_S);
            s.specchia = ((i32)(t / 0.08f) & 1) != 0;
        }
    }
    sprites_.push_back(s);
    spritesFonte_.push_back(i);
}

void Game::incidenteRivale(Rivale& r) {
    r.incidenteS = RIVALE_INCIDENTE_S;
    r.incidenteDaBotta = false;
    r.segnalinoS = std::max(r.segnalinoS, SEGNALINO_DURATA_S);
    r.sbandataS = 0.0f;
}

void Game::fineTappa(f32 avanzo) {
    // Fine del tracciato in gara: il ramo scelto porta alla tappa seguente;
    // una tappa senza rami e' l'arrivo.
    const Tappa* t = corsaSingola_ ? nullptr : trovaTappa(tappaId_); // corsa singola: una tappa e arrivo
    const std::string prossima = !t ? std::string() : (latoBivio_ < 0 ? t->sinistra : t->destra);
    if (prossima.empty() || !trovaTappa(prossima)) {
        if (!arrivo_) {
            arrivo_ = true;
            arrivoS_ = 0.0f;
            fermoS_ = -1.0f;
            velocitaArrivo_ = player_.speed;
            posizioneArrivo_ = posizioneGiocatore();
            calcolaClassifica(); // posizione d'arrivo dal tempo di ognuno
        }
        return;
    }
    // La tappa scelta e' pronta da quando la scelta al bivio si e' bloccata
    // (game/passaggio_tappa.cpp); se manca ancora un passo si finisce qui.
    while (!tappaPronta(prossima)) preparaProssimaTappa(prossima);
    const f32 giroFinito = (f32)road_.totalLength();
    progressoTappePrecedenti_ += giroFinito;
    // Traffico: resta solo chi e' davanti sul ramo scelto (continua nella
    // tappa nuova); gli altri tornano davanti quando serve.
    for (Veicolo& v : traffico_) {
        if (v.attivo && v.ramo == latoBivio_ && v.z > giroFinito) v.z -= giroFinito;
        else v.attivo = false;
    }
    prendiProssimaTappa(); // tracciato, oggetti, tema e sfondo della tappa nuova
    tappaId_ = prossima;
    ++numeroTappa_;
    mixer_.suonaCheckpoint(); // passaggio sotto il CHECKPOINT
    if (!tempoScaduto_) {
        tempoBonusS_ = (i32)std::lround((f32)tempoLimiteTappaS_ * tempoExtraFattore_);
        tempoResiduoS_ += (f32)tempoBonusS_; // checkpoint: tempo extra (secondi)
        tempoExtraS_ = TEMPO_EXTRA_AVVISO_S;
    }
    saltoQuotaPrec_ = -1e9f; // tracciato nuovo: la quota riparte
    road_.playerZ = avanzo;
    player_.z = avanzo;
    road_.playerX = player_.x;
}

i32 Game::posizioneGiocatore() const {
    const f32 mio = progressoTappePrecedenti_ + player_.z;
    i32 pos = 1;
    for (const Rivale& r : rivali_)
        if (biviRealistici_ ? distaccoGara(r) > 0.0f : r.progresso > mio) ++pos;
    return pos;
}

void Game::aggiornaStatoGara() {
    state_.gara = gara_;
    state_.tappa = numeroTappa_;
    state_.latoBivio = latoBivio_;
    state_.concorrenti = RIVALI + 1;
    state_.posizione = arrivo_ ? posizioneArrivo_ : posizioneGiocatore();
    state_.arrivo = arrivo_;
    state_.frameGara = frameGara_;
    state_.tempoResiduoFrame = (u32)tempoResiduoS_;
    state_.tempoScaduto = tempoScaduto_;
}

void Game::setInput(const Pad& pad) {
    input_ = pad;
}

i32 Game::risolviSponsorSprite(const std::string& sponsorId) const {
    if (sponsorId.empty()) return -1;
    for (size_t i = 0; i < sponsorId_.size(); ++i)
        if (sponsorId_[i] == sponsorId) return (i32)i;
    return -1; // sconosciuto: il chiamante sceglie a caso (seeded RNG)
}

i32 Game::sponsorDelLivello(Rng& rnd) const {
    // Per id e non per posizione: l'ordine di caricamento cambia fra runner e core.
    // Chiamare solo con almeno uno sprite caricato.
    if (!sponsorLivello_.empty()) {
        const i32 i = risolviSponsorSprite(sponsorLivello_[rnd.next((u32)sponsorLivello_.size())]);
        if (i >= 0) return i;
    }
    return (i32)rnd.next((u32)sponsorSpriteIdx_.size());
}

void Game::setSponsorSprites(std::vector<std::pair<std::string, Sprite>> sprites) {
    sponsorSpriteIdx_.clear();
    ren_.clearSponsorSprites(); // non accumulare sprite sponsor tra test/esegui
    sponsorId_.clear();
    sponsorSpriteIdx_.reserve(sprites.size());
    sponsorId_.reserve(sprites.size());
    for (auto& p : sprites) {
        sponsorId_.push_back(std::move(p.first));
        sponsorSpriteIdx_.push_back(ren_.aggiungiSponsorSprite(std::move(p.second)));
    }
    // Possesso esclusivo del Renderer; puntatori stabili dopo questa chiamata.
}

void Game::setSkylineSprite(Sprite sprite) {
    // Consegnato dal runner (o dal test) prima di init(); applicato in
    // caricaLivello() alla tappa che viene caricata, poi svuotato.
    skylineSprite_ = std::move(sprite);
}

void Game::setRivaliSprites(std::vector<Sprite> sprites) {
    // RIV punto b: consegna gli sprite delle auto rivali (decodati dal runner o
    // dal test dai raw prodotti da png_a_raw.py) prima di avviaGara()/init().
    // Senza sprite si mantiene la sagoma sintetica del renderer (retrocompatibile).
    ren_.clearRivaliSprites();
    nSpriteRivali_ = 0;
    for (auto& s : sprites) {
        if (s.width > 0) {
            ren_.aggiungiRivaleSprite(std::move(s));
            ++nSpriteRivali_;
        }
    }
    std::printf("sprite rivali caricati: %d/%d\n", nSpriteRivali_, RIVALI);
}

bool Game::leggiSegmentiDaFile(const JsonValue* radice, std::vector<Road::SegmentDesc>& out) const {
    if (!radice) return false; // file assente o non valido: init() usa il fallback hardcoded
    const JsonValue& root = *radice;
    JsonValue campo;
    if (!jsonIsObject(root) ||
        !jsonGet(jsonAsObject(root), "segmenti", campo) ||
        !jsonIsArray(campo)) {
        return false; // campo mancante: init() usa il fallback hardcoded
    }

    const JsonArray& arr = jsonAsArray(campo);
    out.clear();
    out.reserve(arr.size()); // tutte le alloc in init

    for (const JsonValue& v : arr) {
        if (!jsonIsObject(v)) continue;
        const JsonObject& o = jsonAsObject(v);

        JsonValue cv, hv, lv;
        if (!jsonGet(o, "curva", cv) || !jsonIsNumber(cv)) continue; // curva obbligatoria
        if (!jsonGet(o, "collina", hv) || !jsonIsNumber(hv)) continue; // collina obbligatoria
        Road::SegmentDesc d;
        d.curva = (f32)jsonAsNumber(cv);
        d.collina = (f32)jsonAsNumber(hv);
        if (jsonGet(o, "lunghezza", lv) && jsonIsNumber(lv)) {
            i32 len = (i32)jsonAsNumber(lv);
            if (len > 0) d.lunghezza = len;
        }
        out.push_back(d);
    }
    return !out.empty();
}

bool Game::leggiCartelloniDaFile(const JsonValue* radice, std::vector<bool>& segmentoOccupato) {
    if (!radice) return false; // file assente o non valido: init() usa il fallback casuale deterministico
    const JsonValue& root = *radice;
    JsonValue campo;
    if (!jsonIsObject(root) ||
        !jsonGet(jsonAsObject(root), "cartelloni_sponsor", campo) ||
        !jsonIsArray(campo)) {
        return false; // campo mancante: init() usa il fallback casuale deterministico
    }

    const JsonArray& arr = jsonAsArray(campo);
    cartelloni_.reserve(cartelloni_.size() + arr.size()); // tutte le alloc in init
    Rng rndCampi(seed_); // campi mancanti dentro una voce presente

    // Guardia: senza sprite sponsor caricati l'indice sotto e' fuori range
    // (o modulo per zero). init() chiama questa funzione solo se non vuota,
    // ma la guardia rende la funzione sicura anche da altre chiamate.
    if (sponsorSpriteIdx_.empty()) return false;

    for (const JsonValue& v : arr) {
        if (!jsonIsObject(v)) continue;
        const JsonObject& o = jsonAsObject(v);

        JsonValue segV;
        if (!jsonGet(o, "segmento", segV) || !jsonIsNumber(segV)) continue; // segmento obbligatorio
        const i32 segmento = (i32)jsonAsNumber(segV);
        if (segmento >= 0 && segmento < (i32)road_.segments().size())
            segmentoOccupato[(size_t)segmento] = true; // posizionamento esplicito del file
        if (road_.sospesoAt((f32)segmento * (f32)Road::SEG_LEN)) continue; // ponte e rampe: niente cartelloni nel vuoto

        f32 worldX;
        JsonValue latoV;
        if (jsonGet(o, "lato", latoV) && jsonIsString(latoV)) {
            const std::string& lato = jsonAsString(latoV);
            if (lato == "destro") worldX = 1600.0f;
            else if (lato == "sinistro") worldX = -1600.0f;
            else worldX = (rndCampi.next(2) == 0) ? -1600.0f : 1600.0f; // lato non valido: a caso (seed)
        } else {
            worldX = (rndCampi.next(2) == 0) ? -1600.0f : 1600.0f; // lato mancante: a caso (seed)
        }

        std::string sponsorId;
        JsonValue idV;
        if (jsonGet(o, "sponsor_id", idV) && jsonIsString(idV)) sponsorId = jsonAsString(idV);
        i32 spriteIdx = risolviSponsorSprite(sponsorId);
        if (spriteIdx < 0) {
            // sponsor a caso fra quelli della tappa (seed).
            // Guardia: senza sprite registrati (setSponsorSprites non chiamato)
            // l'accesso sotto andrebbe fuori range (modulo per zero). init()
            // usa allora il posizionamento cartelloni di fallback.
            if (sponsorSpriteIdx_.empty()) return false;
            spriteIdx = sponsorDelLivello(rndCampi);
        }

        SpriteInstance b;
        b.worldZ = (f32)segmento * (f32)Road::SEG_LEN;
        b.worldX = worldX;
        b.scale = 1.0f;
        b.sprite = ren_.sponsorSprite(sponsorSpriteIdx_[(size_t)spriteIdx]);
        b.paletteBase = 0;
        cartelloni_.push_back(b);
    }
    return true;
}

void Game::update() {
    // Logica deterministica, nessun orologio di sistema.
    f32 dt = 1.0f / (f32)frequenzaHz_; // un frame di gioco, in secondi (frequenza da config.json)
    if (demo_) aggiornaDemo(dt); // Demo dal menu (Andrea 04/12): guida il pilota automatico
    // Pausa (Andrea 08/11): solo in gara, a corsa aperta.
    if (fasi_.attuale() == FaseId::Gara && !arrivo_ && !tempoScaduto_) {
        if (pausaMenu_ && pausa_) {
            // V49 V1 pausa_menu: a pausa aperta Start/A li gestisce
            // aggiornaPausaMenu (sotto). Qui niente toggle, altrimenti il
            // rilascio di Start riaprirebbe subito la pausa (review J2).
            startSolo_ = false;
        } else {
            if (input_.pressed & Pad::Start) startSolo_ = true;
            if (input_.held & (Pad::B | Pad::Select)) startSolo_ = false;
            if ((input_.released & Pad::Start) && startSolo_) {
                if (pausaMenu_) {
                    // V49 V1: Start apre la pausa (non la chiude a toggle).
                    pausa_ = true;
                    pausaMenuStato_ = PausaMenuStato{};
                } else {
                    pausa_ = !pausa_;
                }
                startSolo_ = false;
            }
        }
    } else {
        pausa_ = false;
        startSolo_ = false;
    }
    if (pausa_) {
        // Tutto fermo; la musica continua piano e ovattata, motore spento.
        mixer_.setOvattato(0.85f);
        mixer_.setSgommata(0.0f);
        mixer_.setPattinata(0.0f);
        mixer_.mix(audioBuf_.data(), (i32)audioBuf_.size() / 2, -1.0f); // -1: motore in pausa (niente nuova accensione)
        if (pausaMenu_) {
            const PausaMenuAzione az = aggiornaPausaMenu(pausaMenuStato_, input_);
            if (az == PausaMenuAzione::Continua) {
                pausa_ = false;
            } else if (az == PausaMenuAzione::VaiMenu) {
                pausa_ = false;
                fasi_.cambia(FaseId::Menu, *this); // dissolvenza (vedi fasi.cpp)
            }
        }
        return;
    }
    ren_.aggiornaTransizioneTema(dt); // transizione graduale tema tra tappe (FORK1 punto 6)
    ren_.avanzaTempo(dt);             // lampeggi delle luci del ponte e dei portali (Andrea 07/11)
    fasi_.aggiorna(*this, dt);        // blocco R2: macchina a stati (menu, risultati, ...)
    aggiornaRadio();
    if (gara_ && scenaStrada()) aggiornaPartenza(dt); // conto alla rovescia e bip
    // Musica ferma in griglia: la traccia riparte dall'inizio con lo START
    // (nel menu la partenza preparata all'avvio non conta).
    mixer_.setMusicaFerma(gara_ && scenaStrada() && inPartenza());
    if (scenaStrada()) {
        aggiornaGuida(dt);
        aggiornaIncroci(dt);
        aggiornaSegnale(dt);
    } else {
        aggiornaMenu(dt);
    }
    // Aggiorna stato esportato (comune a tutte le fasi).
    state_.frame = clock_.frame;
    state_.playerSpeed = player_.speed;
    state_.playerX = player_.x;
    state_.playerZ = player_.z;
    state_.playerOffroad = player_.offroad;
    state_.playerFlipping = playerFlipping_;
    state_.playerFlipFrame = playerFlipFrame_;
    if (gara_) {
        if (!arrivo_ && !tempoScaduto_ && !inPartenza()) { // il cronometro parte allo START
            ++frameGara_;
            if (tempoResiduoS_ > 0.0f) tempoResiduoS_ -= dt;
            if (tempoResiduoS_ <= 0.0f) tempoScaduto_ = true; // game over
        }
        aggiornaStatoGara();
        // Sorpasso: la posizione migliora, la POS dell'HUD si accende per un attimo.
        if (!arrivo_ && posizionePrec_ > 0 && state_.posizione < posizionePrec_) sorpassoS_ = SORPASSO_S;
        posizionePrec_ = state_.posizione;
        if (sorpassoS_ > 0.0f) sorpassoS_ = std::max(0.0f, sorpassoS_ - dt);
        // Tempo scaduto o arrivo: FineTempo, poi Risultati (blocco R2).
        if (fasi_.attuale() == FaseId::Gara && (tempoScaduto_ || arrivo_))
            fasi_.cambia(FaseId::FineTempo, *this);
    }
    clock_.tick();
}

void Game::aggiornaGuida(f32 dt) {
    if (playerFlipping_) {
        passoGiocatore_ = 0.0f;
        ++playerFlipFrame_;
        const u32 frameFlip = (u32)(FLIP_ANIMATION_S * (f32)frequenzaHz_);
        // Si riparte dal punto dell'incidente, al centro della propria corsia.
        // Al bivio con la scelta ancora aperta centroCorsia e' 0, cioe' lo
        // spartitraffico: si ripartiva in mezzo ai rami e si ribaltava per
        // sempre (prova di Andrea 23/10). Si riparte sul ramo piu' vicino.
        f32 xRipartenza = player_.centroCorsia;
        const Road::Carreggiate cr = road_.carreggiate(player_.z, latoBivio_);
        if (cr.doppia && latoBivio_ == 0)
            xRipartenza = playerXIncidente_ < 0.0f ? cr.centro[0] : cr.centro[1];
        // Rientro animato: nella seconda meta' del ribaltamento l'auto scivola
        // dolcemente verso il centro invece di comparirci di colpo.
        const f32 t = std::clamp(2.0f * (f32)playerFlipFrame_ / (f32)frameFlip - 1.0f, 0.0f, 1.0f);
        const f32 morbido = t * t * (3.0f - 2.0f * t);
        player_.x = playerXIncidente_ + (xRipartenza - playerXIncidente_) * morbido;
        road_.playerX = player_.x;
        if (playerFlipFrame_ >= frameFlip) {
            playerFlipping_ = false;
            playerFlipFrame_ = 0;
            offroadFrames_ = 0;
            azzeraBordo(); // qui e non in ribalta(): l'auto resta dov'e' finche' rotola
            player_.x = xRipartenza;
            player_.speed = 0.0f;
            player_.offroad = false;
            road_.playerX = player_.x;
            player_.smorzaLaterale(0.0f);
            player_.spintaLat = 0.0f;
            sovrasterzo_ = 0.0f;
            centrifuga_ = 0.0f;
            testacodaS_ = 0.0f;
            if (gara_) {
                liberaRipartenza();
                pattinamento_ = RIPARTENZA_PATTINA; // si riparte da fermi: le ruote girano un attimo a vuoto
            }
        }
        if (gara_) { // gli avversari e il traffico non aspettano
            aggiornaTraffico(dt);
            aggiornaRivali();
            aggiungiSpriteTraffico();
        }
    } else {
        player_.asfaltoUnito = 0.0f;
        // Corsia dell'auto: al bivio e' il ramo piu' vicino.
        const Road::Carreggiate carr = road_.carreggiate(player_.z, latoBivio_);
        if (latoBivio_ == 0 && !carr.doppia) {
            player_.centroCorsia = 0.0f;
            player_.larghezzaCorsia = carr.fattore; // > 1 dove la strada si allarga
        } else if (latoBivio_ == 0) {
            // Scelta ancora aperta: corsia = ramo seguito, cosi' l'auto
            // segue il ramo mentre si apre fino a BIVIO_DIST. Con il centro
            // fisso a 0 il clamp X_LIMIT (900) la teneva sullo spartitraffico,
            // fuori strada, e al blocco scattava di 100 unita' (gate
            // bivio_uscita, 25/10). Il ramo si sceglie una volta (lato dell'auto,
            // a parita' lo sterzo) e cambia solo se l'auto e' chiaramente piu'
            // vicina all'altro: prima la scelta "piu' vicino" e il richiamo
            // usavano due regole diverse a x = 0 e l'auto restava in mezzo.
            if (ramoProvvisorio_ == 0) {
                // Lato dello sterzo se il giocatore sterza, altrimenti lato dell'auto.
                const i32 sterzo = sterzoBivio();
                ramoProvvisorio_ = sterzo != 0 ? sterzo : (player_.x < 0.0f ? -1 : 1);
                centroRamoPrec_ = carr.centro[ramoProvvisorio_ < 0 ? 0 : 1];
            }
            if (biviRealistici_) sceltaRamo(carr, dt);
            const i32 attuale = ramoProvvisorio_ < 0 ? 0 : 1;
            const f32 dAttuale = std::abs(player_.x - carr.centro[attuale]);
            const f32 dAltro = std::abs(player_.x - carr.centro[1 - attuale]);
            if (!biviRealistici_ && dAltro + BIVIO_ISTERESI < dAttuale) {
                ramoProvvisorio_ = -ramoProvvisorio_;
                centroRamoPrec_ = carr.centro[1 - attuale];
            }
            player_.centroCorsia = carr.centro[ramoProvvisorio_ < 0 ? 0 : 1];
            player_.larghezzaCorsia = carr.fattore;
        } else {
            const i32 vicino = std::abs(player_.x - carr.centro[0]) <= std::abs(player_.x - carr.centro[1]) ? 0 : 1;
            player_.centroCorsia = carr.centro[vicino];
            player_.larghezzaCorsia = carr.fattore;
        }
        // Partenza (Andrea 11/11): in griglia il gas fa salire i giri; allo
        // START i giri decidono lo spunto (pulito, pattinamento o motore seduto).
        if (inPartenza()) {
            const bool gasGriglia = (input_.held & (Pad::A | Pad::Up)) != 0;
            giriGriglia_ = gasGriglia ? std::min(1.0f, giriGriglia_ + dt / GIRI_SALITA_S)
                                      : std::max(0.0f, giriGriglia_ - dt / GIRI_DISCESA_S);
            grigliaPrec_ = true;
        } else if (grigliaPrec_) {
            grigliaPrec_ = false;
            avviaLancio(giriGriglia_);
        }
        Pad comandi = input_;
        if (arrivo_ || tempoScaduto_) comandi = Pad{}; // dopo arrivo o tempo scaduto l'auto va per inerzia
        if (inPartenza()) comandi = Pad{};             // in griglia fino allo START (il gas fa solo rombare)
        player_.input(comandi, dt);
        // Andrea 31/12: senza gas l'auto si ferma in pochi secondi; a tempo scaduto
        // e all'arrivo resta lo scivolamento lungo di sempre.
        player_.frenoMotore = rilascioRealistico_ && !arrivo_ && !tempoScaduto_;
        // Sportellata (Andrea 08/11): sterzando verso un'auto affiancata lo
        // sterzo resta pieno anche alla punta, cosi' la si puo' colpire di lato.
        player_.caloPunta = Player::caloPuntaNormale();
        player_.guizzo = 1.0f;
        if (std::abs(player_.sterzo()) > 0.1f && !playerFlipping_) {
            const f32 giro = (f32)road_.totalLength();
            for (const auto& s : sprites_) {
                f32 dz = std::fmod(s.worldZ - road_.playerZ, giro);
                if (dz < 0.0f) dz += giro;
                const f32 dx = dxUrto(s.worldX, dz);
                if (dz > Game::URTO_Z_MIN - 300.0f && dz < Game::URTO_Z_MAX + SPORTELLATA_Z_AVANTI &&
                    std::abs(dx) < AFFIANCATA_DX && dx * player_.sterzo() > 0.0f) {
                    player_.caloPunta = 0.0f;
                    if (gara_) player_.guizzo = SPORTELLATA_GUIZZO; // scarto secco verso l'auto (11/11 sera)
                    break;
                }
            }
        }
        // Aderenza della partenza e ruote che pattinano: limitano la spinta.
        {
            if (lancioS_ >= 0.0f) lancioS_ = lancioS_ + dt > LANCIO_S ? -1.0f : lancioS_ + dt;
            if (pattinamento_ > 0.0f)
                pattinamento_ = std::max(0.0f, pattinamento_ - dt / (player_.gas() ? PATTINA_S : 0.3f));
            f32 cap = 1.0e9f;
            if (lancioS_ >= 0.0f)
                cap = LANCIO_ACC * (lancioPresa_ + (1.0f - lancioPresa_) * std::min(1.0f, lancioS_ / 1.5f));
            if (pattinamento_ > 0.0f) cap = std::min(cap, LANCIO_ACC * (1.0f - PATTINA_PRESA * pattinamento_));
            player_.accelMax = cap;
        }
        player_.update(dt);
        // Incrocio (Andrea 08/11): la strada perpendicolare e' asfalto, non erba.
        if (player_.offroad && std::fabs(road_.incrocioD(road_.playerZ)) < Road::INCROCIO_MEZZA) player_.offroad = false;
        if (arrivo_) frenataArrivo(dt);

        road_.playerX = player_.x;
        const f32 roadScrollScale = ROAD_SCROLL_SCALE *
            (1.0f + ROAD_SCROLL_SPEED_BOOST * player_.speed / player_.maxSpeed());
        const f32 zPrima = road_.playerZ;
        passoGiocatore_ = player_.speed * dt * roadScrollScale;
        // Auto solide: il giocatore non passa attraverso chi ha davanti; si
        // ferma sulla sua coda (anche se in un frame percorrerebbe di piu').
        bool tampona = false;
        i32 tamponato = 0;
        f32 dxTamponato = 0.0f;
        if (gara_ && !playerFlipping_) {
            for (size_t k = 0; k < sprites_.size() && k < spritesFonte_.size(); ++k) {
                if (rivaleInVolo(spritesFonte_[k])) continue; // urti_rivali: sta volando sopra
                const f32 dz = sprites_[k].worldZ - road_.playerZ;
                const f32 dx = dxUrto(sprites_[k]);
                // Solo chi e' ancora davanti alla carrozzeria; chi e' gia' a fianco e' un urto laterale.
                if (dz < URTO_Z_DAVANTI - 50.0f || std::abs(dx) >= larghezzaUrto()) continue;
                const f32 libero = std::max(0.0f, dz - URTO_Z_DAVANTI + passoFonte(spritesFonte_[k]) * dt);
                if (passoGiocatore_ > libero) {
                    passoGiocatore_ = libero;
                    tampona = true;
                    tamponato = spritesFonte_[k];
                    dxTamponato = dx;
                }
            }
            if (tampona) {
                if (!playerBump_ && assistenzaBivio_ <= 0.0f && !arrivo_) urto(tamponato, dxTamponato, true);
                // Spinge sulla coda: la velocita' resta quella di chi sta davanti.
                const f32 vDavanti = passoFonte(tamponato) / roadScrollScale;
                player_.speed = std::max(0.05f * player_.maxSpeed(), std::min(player_.speed, vDavanti));
            }
        }
        passoGiocatore_ = fermaSuOstacoli(passoGiocatore_, dt); // urti_bordo (game/bordo_strada.cpp)
        // Contachilometri coerente con il tachimetro: a 290 km/h ~80 m al secondo.
        km_ += player_.speed / player_.maxSpeed() * VELOCITA_MAX_KMH / 3600.0f * dt;
        road_.advance(passoGiocatore_);
        if (gara_ && road_.playerZ < zPrima) fineTappa(road_.playerZ); // fine del tracciato
        player_.z = road_.playerZ;
        // DECO1 2e: parallasse in curva dello skyline, proporzionale allo scorrere
        // avanti della strada. Andrea 29/12: prima era "esagerato" (-0.10: fino a
        // 2500 px al secondo e verso l'interno della curva, contro alberi e
        // cartelli), poi "una via di mezzo, in base anche alla velocita' del
        // veicolo". Va verso l'esterno come il resto del paesaggio; piano resta
        // calmo, alla punta arriva a circa 500 px al secondo (la prospettiva
        // esatta sarebbe 0.04 px per unita').
        constexpr f32 SKYLINE_PX_PIANO = 0.006f, SKYLINE_PX_PUNTA = 0.020f;
        const f32 vSkyline = std::clamp(player_.speed / player_.maxSpeed(), 0.0f, 1.0f);
        const f32 pxPerUnita = SKYLINE_PX_PIANO + (SKYLINE_PX_PUNTA - SKYLINE_PX_PIANO) * vSkyline;
        const f32 curva = road_.curvaAt(player_.z);
        ren_.scorrereSkyline(curva * passoGiocatore_ * pxPerUnita);
        // Bivio: oltre il punto di blocco la scelta e' fatta; l'auto viene
        // ricentrata sul ramo scelto (stessa immagine, nessuno scatto).
        bool sceltaFattaOra = false;
        if (road_.bivioAttivo() && latoBivio_ == 0 && player_.z >= road_.bivioBloccoZ()) {
            latoBivio_ = player_.x < 0.0f ? -1 : 1;
            if (fisicaRivali_) inseguiAlBivio();
            ramoProvvisorio_ = 0;
            player_.x -= (f32)latoBivio_ * Road::BIVIO_DIST;
            player_.centroCorsia = 0.0f;
            road_.playerX = player_.x;
            secondiDaSceltaBivio_ = 0.0f;
            sceltaFattaOra = true;
            // Oltre il checkpoint il terreno ha gia' i colori della meta.
            ren_.impostaTemaOltre(temaMeta_[latoBivio_ < 0 ? 0 : 1]);
        }
        if (latoBivio_ != 0 && !arrivo_) avvicinaProssimaTappa(dt); // Andrea 29/12 (game/passaggio_tappa.cpp)
        if (!sceltaFattaOra && latoBivio_ != 0) {
            secondiDaSceltaBivio_ += dt;
        }
        road_.setSecondiDaSceltaBivio(secondiDaSceltaBivio_);

        // Le curve spingono l'auto verso l'esterno, con intensita' crescente alla velocita'.
        // Le curve ora durano centinaia di metri: la spinta resta sotto lo sterzo
        // (a curva 0.8 e velocita' massima circa 7 unita'/frame contro 11 di sterzo),
        // cosi' la curva si tiene sterzando.
        guidaRotatoria(zPrima); // game/viale.cpp: zero dove non ci sono rotatorie
        const bool nelBivio = road_.bivioAttivo() && player_.z >= road_.bivioInizioZ();
        assistenzaBivio_ = nelBivio ? std::min(1.0f, assistenzaBivio_ + dt / ASSIST_ENTRATA_S)
                                    : std::max(0.0f, assistenzaBivio_ - dt / ASSIST_USCITA_S);
        const f32 curvaQui = road_.curvaAt(player_.z);
        const f32 vRel = player_.speed / player_.maxSpeed();
        // curve_impegnative (Andrea 29/12): 1 = spinta di prima (game/curve_impegnative.h).
        const f32 spintaCurva = CURVA_SPINTA_V2 * (curveImpegnative_
            ? fattoreCurveImpegnative(road_.larghezzaAt(player_.z), road_.sospesoAt(player_.z)) : 1.0f);
        // Sovrasterzo (Andrea 11/11): oltre il limite di aderenza, sterzando
        // forte dentro col gas, la coda parte; il controsterzo la riprende.
        {
            const f32 sterzo = player_.sterzo();
            const f32 carico = std::abs(curvaQui) * vRel * vRel;
            const f32 eccesso = std::clamp((carico - PRESA_LIMITE) / (PRESA_PIENA - PRESA_LIMITE), 0.0f, 1.0f);
            const f32 dentro = sterzo * curvaQui > 0.0f ? std::abs(sterzo) : 0.0f;
            f32 angolo = std::abs(sovrasterzo_);
            if (angolo < 0.02f && eccesso > 0.0f) latoSovra_ = curvaQui > 0.0f ? 1 : -1; // muso verso l'interno
            const bool libera = !player_.offroad && !playerFlipping_ && !arrivo_ && testacodaS_ <= 0.0f &&
                                assistenzaBivio_ <= 0.0f;
            if (libera) {
                if (eccesso > 0.0f && dentro >= SOVRA_STERZO_MIN && player_.gas())
                    angolo += eccesso * dentro * SOVRA_CRESCITA * dt;
                // Controsterzo: conta lo sterzo verso il lato opposto al muso.
                const f32 controMuso = sterzo * (f32)latoSovra_ < 0.0f ? std::abs(sterzo) : 0.0f;
                if (controMuso > 0.0f) angolo -= controMuso * SOVRA_RECUPERO * dt;
                else if (dentro < SOVRA_STERZO_MIN) angolo -= SOVRA_CALO * dt;
                if (eccesso <= 0.0f) angolo -= SOVRA_PRESA_TORNA * dt;
                if (!player_.gas()) angolo -= SOVRA_SENZA_GAS * dt;
            } else {
                angolo -= 3.0f * dt;
            }
            angolo = std::clamp(angolo, 0.0f, 1.0f);
            if (testacodaAttivo_ && angolo >= 1.0f && libera) {
                // Testacoda: la coda non e' stata ripresa.
                testacodaS_ = TESTACODA_S;
                player_.speed *= TESTACODA_RESTA;
                player_.smorzaLaterale(0.3f);
                angolo = 0.0f;
                // urti_leggibili (Andrea 29/12: "collisioni con oggetti che non ho
                // visualizzato", erano due testacoda in curva a Udine): niente
                // scintille, scossa e suono di botta se non si tocca niente.
                // Restano gomme che stridono, fumo e auto che gira.
                if (!urtiLeggibili_) {
                    segnaBotta(latoSovra_ > 0 ? -1 : 1);
                    urtoTraffico_ = false;
                    urtoEffettoDurataS_ = URTO_EFFETTO_RIVALE_S;
                    urtoEffettoS_ = urtoEffettoDurataS_;
                    mixer_.suonaUrto(false);
                }
            }
            // Centrifuga (Andrea 18/11): sterzo mollato (o verso fuori) in una
            // curva veloce, l'auto scivola verso l'esterno.
            {
                const f32 oltre = std::clamp((carico - CENTRIFUGA_DA) / (PRESA_PIENA - CENTRIFUGA_DA), 0.0f, 1.0f);
                const f32 tiene = std::clamp(dentro / CENTRIFUGA_TIENE, 0.0f, 1.0f);
                // Pareggio (Andrea 18/11, nota sullo sterzo di riferimento): ogni
                // curva ha la sua velocita' giusta, quella a cui lo sterzo pieno
                // tiene la linea. Piu' forte, anche a sterzo pieno l'auto scivola
                // fuori: la spinta supera lo sterzo e la centrifuga si vede.
                const f32 capacita = std::max(1.0f, player_.sterzoPieno());
                const f32 spintaFuori = spintaCurva * std::abs(curvaQui) * vRel * vRel;
                const f32 pareggio = std::clamp((spintaFuori / capacita - 1.0f) / PAREGGIO_MARGINE, 0.0f, 1.0f);
                // curve_impegnative: sterzo mollato, la curva porta fuori anche piano.
                sciolto_ = aggiornaSciolto(sciolto_, curvaQui, tiene, curveImpegnative_ && libera && !nelBivio, dt);
                const f32 obiettivo = libera && angolo < 0.05f ? std::max(oltre * (1.0f - tiene), pareggio) : 0.0f;
                // Avviso (Andrea 18/11, proposta 4 del documento): a sterzo pieno
                // dentro, vicino al pareggio, le gomme stridono piano prima che
                // l'auto scivoli: si sente il limite.
                const f32 rapporto = spintaFuori / capacita;
                avvisoPareggio_ = libera && dentro >= 0.9f && vRel > 0.5f
                    ? std::clamp((rapporto - PAREGGIO_AVVISO) / (1.0f - PAREGGIO_AVVISO), 0.0f, 1.0f) : 0.0f;
                centrifuga_ = obiettivo > centrifuga_ ? std::min(obiettivo, centrifuga_ + dt / CENTRIFUGA_SALITA_S)
                                                      : std::max(obiettivo, centrifuga_ - dt / CENTRIFUGA_CALO_S);
            }
            // Gomme che lavorano: tenere la curva costa un po' di velocita'.
            if (libera && dentro > 0.0f) player_.speed *= std::pow(1.0f - CURVA_ATTRITO * carico, dentro * dt);
            sovrasterzo_ = angolo * (f32)latoSovra_;
            if (angolo > 0.0f) player_.speed *= std::pow(SOVRA_FRENO_PER_S, angolo * dt);
            player_.presaSterzo = 1.0f - SOVRA_PRESA_STERZO * angolo;
            if (testacodaS_ > 0.0f) {
                testacodaS_ = std::max(0.0f, testacodaS_ - dt);
                player_.presaSterzo = 0.0f; // mentre gira lo sterzo non serve
            }
            // Fumo, stridio e posa della derapata seguono l'angolo e il pattinamento.
            const f32 visivo = std::max({angolo, testacodaS_ > 0.0f ? 1.0f : 0.0f, 0.85f * centrifuga_});
            derapata_ = visivo > derapata_ ? std::min(visivo, derapata_ + dt / 0.15f)
                                           : std::max(visivo, derapata_ - dt / 0.30f);
        }
        // V49 V5 guida_leggibile (chiave config, spenta di serie): oltre il
        // limite prima si allarga. Il tetto all'angolo della coda lascia il
        // muso meno tirato dentro (SOVRA_LAT) e l'auto va larga; il testacoda
        // (angolo 1) arriva solo dopo aver insistito con sterzo e gas. Il tetto
        // e' un massimo: peso, sovrasterzo e recupero col controsterzo restano.
        if (guidaLeggibile_) {
            GuidaLeggibileIngresso gl;
            gl.guida = !arrivo_ && !inPartenza() && !playerFlipping_ && testacodaS_ <= 0.0f &&
                       assistenzaBivio_ <= 0.0f;
            gl.offroad = player_.offroad;
            gl.oltreLimite = std::abs(curvaQui) * vRel * vRel > PRESA_LIMITE;
            gl.sterzo = player_.sterzo();
            gl.curva = curvaQui;
            gl.gas = player_.gas();
            const GuidaLeggibileUscita gu = aggiornaGuidaLeggibile(guidaLeggibileStato_, gl, dt);
            sovrasterzo_ = std::clamp(sovrasterzo_, -gu.limiteAngolo, gu.limiteAngolo);
        }
        const f32 spinta = spintaCurva * pesoVelocitaCurva(vRel, sciolto_) * (player_.offroad ? CURVA_SPINTA_OFFROAD_FACTOR : 1.0f) *
                           (1.0f + CENTRIFUGA_EXTRA * centrifuga_);
        // Verso l'ESTERNO (Andrea 08/11): curva > 0 = curva a destra, spinge a
        // sinistra; si tiene la curva sterzando DENTRO (destra in curva a destra).
        // Prima il segno era invertito e la curva tirava verso l'interno.
        // Dall'11/11 la spinta passa per la velocita' laterale dell'auto (peso,
        // Player::vLat): si sente arrivare e in uscita lo slancio resta.
        f32 tiroCoda = SOVRA_LAT * sovrasterzo_;
        if (!testacodaAttivo_)
            tiroCoda *= 1.0f - (1.0f - SOVRA_LARGA_RESTA) *
                std::clamp((std::abs(sovrasterzo_) - SOVRA_LARGA_DA) / (1.0f - SOVRA_LARGA_DA), 0.0f, 1.0f);
        player_.spintaLat = (-curvaQui * spinta + tiroCoda) * (1.0f - assistenzaBivio_);
        if (assistenzaBivio_ > 0.0f) {
            // Richiamo morbido verso il centro del ramo piu' vicino.
            const Road::Carreggiate c = road_.carreggiate(player_.z, latoBivio_);
            f32 centro = player_.centroCorsia;
            // Il giocatore sterza verso l'altro ramo: nessun aiuto finche' non ci
            // arriva (prima l'aiuto tirava dalla parte opposta e l'auto restava in mezzo).
            bool aiuto = true;
            if (c.doppia && latoBivio_ == 0 && ramoProvvisorio_ != 0) {
                // L'auto si sposta insieme al ramo che si apre (prima lo inseguiva
                // a 250 unita'/s mentre il ramo si allontanava piu' in fretta:
                // ~4 s nell'erba dello spartitraffico e -40% di velocita').
                centro = c.centro[ramoProvvisorio_ < 0 ? 0 : 1];
                const i32 sterzo = sterzoBivio();
                aiuto = sterzo == 0 || sterzo == ramoProvvisorio_;
                if (aiuto || biviRealistici_) player_.x += (centro - centroRamoPrec_) * assistenzaBivio_;
                centroRamoPrec_ = centro;
            }
            f32 richiamo = (centro - player_.x) * (1.0f - std::exp(-dt / ASSIST_RICHIAMO_TAU_S));
            const f32 maxPasso = ASSIST_RICHIAMO_MAX * dt;
            richiamo = std::clamp(richiamo, -maxPasso, maxPasso);
            if (aiuto) player_.x += richiamo * assistenzaBivio_;
        }
        if (biviRealistici_ && latoBivio_ == 0 && ramoProvvisorio_ != 0) tieniSulRamo(dt);
        player_.vincolaAllaCorsia();

        // All'arrivo l'auto torna giu' e resta a terra (Andrea 06/11).
        const bool allaPunta = sollevamentoAttivo_ && !player_.offroad && !arrivo_ && !playerFlipping_ &&
            player_.speed >= (curveImpegnative_ ? CURVE_IMP_SOLLEVAMENTO_V : SOLLEVAMENTO_SOGLIA_V) * player_.maxSpeed() * player_.statoMotore && // danneggiata: conta la sua punta, se no resta a terra e prende le auto agli incroci
            std::abs(curvaQui) <= SOLLEVAMENTO_CURVA_MAX;
        razzoAttesaS_ = allaPunta ? razzoAttesaS_ + dt : 0.0f;
        const bool inVolo = allaPunta && razzoAttesaS_ >= RAZZO_ATTESA_S;
        const f32 obiettivo = inVolo ? 1.0f : 0.0f;
        const f32 passoSoll = dt / (inVolo ? SOLLEVAMENTO_SALITA_S : SOLLEVAMENTO_DISCESA_S);
        sollevamento_ = sollevamento_ < obiettivo ? std::min(obiettivo, sollevamento_ + passoSoll)
                                                  : std::max(obiettivo, sollevamento_ - passoSoll);
        sollevamentoFaseS_ = sollevamento_ > 0.0f ? sollevamentoFaseS_ + dt : 0.0f;
        // Sgommata (Andrea 07/11): sterzando forte dentro una curva veloce le
        // gomme fumano dal lato esterno; anche a sterzo pieno alla punta.
        {
            const f32 sterzo = player_.sterzo();
            const f32 forza = -curvaQui * vRel * vRel; // + = spinta verso destra (verso l'esterno)
            f32 obiettivoSg = 0.0f;
            if (!player_.offroad && !playerFlipping_ && !arrivo_) {
                if (std::abs(sterzo) > 0.4f && sterzo * forza < 0.0f)
                    obiettivoSg = std::clamp((std::abs(forza) - 0.25f) / 0.45f, 0.0f, 1.0f);
                if (std::abs(sterzo) > 0.9f && vRel > 0.8f) obiettivoSg = std::max(obiettivoSg, 0.45f);
                obiettivoSg = std::max(obiettivoSg, derapata_); // derapata: fumo pieno
            }
            if (!playerFlipping_) obiettivoSg = std::max(obiettivoSg, pattinamento_); // ruote a vuoto
            if (obiettivoSg > 0.0f)
                latoSgommata_ = forza > 0.05f ? 1 : forza < -0.05f ? -1 : (sterzo < 0.0f ? 1 : -1);
            // Pattinamento in rettilineo: fumo da tutte e due le ruote dietro, a turno.
            if (pattinamento_ > derapata_ && std::abs(forza) <= 0.05f)
                latoSgommata_ = ((i32)(tempoGiocoS_ * 15.0f) & 1) ? 1 : -1;
            sgommata_ = obiettivoSg > sgommata_ ? std::min(obiettivoSg, sgommata_ + dt / 0.15f)
                                                : std::max(obiettivoSg, sgommata_ - dt / 0.3f);
        }
        if (atterraggioS_ >= 0.0f) atterraggioS_ = atterraggioS_ + dt > 1.0f ? -1.0f : atterraggioS_ + dt;
        aggiornaSalto(dt);
        if (tempoExtraS_ > 0.0f) tempoExtraS_ -= dt;
        aggiornaDannoGiocatore(dt);
        if (urtoEffettoS_ > 0.0f) urtoEffettoS_ = std::max(0.0f, urtoEffettoS_ - dt);
        if (dallUrtoS_ >= 0.0f) dallUrtoS_ = dallUrtoS_ + dt > 5.0f ? -1.0f : dallUrtoS_ + dt;
        // Il tocco del ciglio si dimentica solo guidando in strada.
        if (ciglioMemoriaS_ > 0.0f && !player_.offroad) ciglioMemoriaS_ = std::max(0.0f, ciglioMemoriaS_ - dt);
        colpiMemoria_ = std::max(0.0f, colpiMemoria_ - dt / COLPI_OBLIO_S);
        serieUrti_ = std::max(0.0f, serieUrti_ - dt / COLPI_OBLIO_S);
        if (serieUrti_ <= 0.0f) consiglioDato_ = false;
        if (rientroS_ >= 0.0f) rientroS_ = rientroS_ + dt > RIENTRO_S ? -1.0f : rientroS_ + dt;
        // MIG1 D1: il paletto a terra resta finche' non esce dietro l'auto
        // (poi lo slot si libera); il volo dura PALO_VOLO_S, poi e' appoggiato.
        for (Detrito& d : detriti_) {
            if (d.t < 0.0f) continue;
            d.t = std::min(d.t + dt, PALO_VOLO_S);
            // (anche se la z riparte da capo: tappa nuova o giro)
            if (road_.playerZ - d.z > PALO_PASSO * 2.0f || d.z - road_.playerZ > PALO_PASSO * 4.0f) d.t = -1.0f;
        }
        abbattiPali(zPrima);
        aggiornaBordo(dt); // urti_bordo (game/bordo_strada.cpp)

        // Fuori strada a lungo e ancora forte: incidente. Piano nell'erba
        // l'auto rallenta e basta (Andrea 06/11 sera), il conteggio riparte.
        if (player_.offroad && assistenzaBivio_ <= 0.0f && player_.speed >= std::max(OFFROAD_INCIDENTE_V, player_.erbaPunta + 0.05f) * player_.maxSpeed())
            ++offroadFrames_;
        else if (!player_.offroad || assistenzaBivio_ > 0.0f) offroadFrames_ = 0;
        else if (offroadFrames_ > 0) --offroadFrames_; // botta nell'erba (cartellone): il conto cala, non riparte da zero (11/11)

        if (gara_) {
            if (!inPartenza()) aggiornaTraffico(dt); // la strada aspetta lo START
            aggiornaRivali();
            aggiungiSpriteTraffico();
            // V47 V1: scia dietro un'auto. Il "sorpasso al pelo" (+0,5 s e un suono), nato
            // qui senza una richiesta di Andrea, e' tolto il 30/12: non scattava mai.
            if (!inPartenza() && !arrivo_ && !playerFlipping_) {
                bool inScia = false;
                for (const SpriteInstance& s : sprites_) {
                    const f32 dz = s.worldZ - road_.playerZ;
                    if (dz > 0.0f && dz < 1500.0f && std::abs(s.worldX - player_.x) < 350.0f) inScia = true;
                }
                sciaS_ = inScia ? sciaS_ + dt : std::max(0.0f, sciaS_ - dt * 2.0f);
                if (sciaVisibile_) segnaScia(); // V49: soffio all'entrata in scia
                if (sciaS_ >= 1.0f && !player_.offroad) {
                    player_.speed = std::max(player_.speed, std::min(player_.maxSpeed() * 1.02f * player_.statoMotore, player_.speed + 50.0f * dt));
                }
            } else {
                sciaS_ = 0.0f;
            }
        } else if (trafficoAttivo_) spawnTraffic();
        if (fondiVariabili_ && fondiGuado_) aggiornaGuado(); // V49: splash e spruzzi nel tratto allagato (game/guado.cpp)
        // RIV (Andrea 27/10): separare il contatto con gli avversari (sprites_) da
        // quello con i cartelloni. Urto con un avversario = bump: spinta laterale
        // leggera + rallentamento (~ -15%), nessun ribaltamento, controlli sempre
        // attivi. Contatto con un cartellone = nessun ribaltamento (ostacolo
        // decorativo a bordo strada). Il ribaltamento resta solo per fuori strada
        // prolungato.
        const bool toccaRivale = assistenzaBivio_ <= 0.0f && collisioneRivaleVicino();
        const bool toccaCartellone = !urtiBordo_ && assistenzaBivio_ <= 0.0f && collisioneCartelloneVicino();
        const bool toccaQualcosa = toccaRivale || toccaCartellone;
        if (toccaCartellone && !cartelloneToccato_ && !playerFlipping_ && !arrivo_) {
            // Cartellone (Andrea 06/11 sera: gli oggetti reagiscono): forte = incidente,
            // piano = botta secca, si perde velocita'.
            ++urtiGara_;
            const i32 lato = player_.x - player_.centroCorsia > 0.0f ? 1 : -1;
            segnaBotta(lato);
            if (player_.speed >= CARTELLONE_V_INCIDENTE * player_.maxSpeed()) ribalta();
            else {
                player_.speed *= 0.6f;
                urtoTraffico_ = true;
                urtoEffettoDurataS_ = URTO_EFFETTO_TRAFFICO_S;
                urtoEffettoS_ = urtoEffettoDurataS_;
                mixer_.suonaUrto(true);
            }
        }
        cartelloneToccato_ = toccaCartellone;

        if (toccaRivale && !inCollision_ && !playerFlipping_ && !playerBump_ && !arrivo_) {
            // Contatto di fianco (o rimasto dopo un tamponamento): urto con
            // l'auto piu' vicina, avversario o traffico.
            const f32 giro = (f32)road_.totalLength();
            f32 dxMin = 1e9f;
            i32 fonte = 0;
            bool trovata = false;
            for (size_t k = 0; k < sprites_.size() && k < spritesFonte_.size(); ++k) {
                if (rivaleInVolo(spritesFonte_[k])) continue;
                f32 dz = std::fmod(sprites_[k].worldZ - road_.playerZ, giro);
                if (dz < 0.0f) dz += giro;
                const f32 dx = dxUrto(sprites_[k]);
                if (dz > Game::URTO_Z_MIN && dz < Game::URTO_Z_MAX && std::abs(dx) < larghezzaUrto() &&
                    std::abs(dx) < std::abs(dxMin)) {
                    dxMin = dx;
                    fonte = spritesFonte_[k];
                    trovata = true;
                }
            }
            if (trovata) urto(fonte, dxMin, false);
            inCollision_ = true;
        } else if (!toccaQualcosa) {
            inCollision_ = false;
        }

        // Durante il bump: spinta laterale che decade, controlli sempre attivi
        // (l'auto non si ferma e puo' continuare a sterzare/accelerare).
        if (playerBump_) {
            playerBumpTimer_ -= dt;
            const f32 t = std::clamp(playerBumpTimer_ / bumpDurataS_, 0.0f, 1.0f);
            player_.x += playerBumpSpintaX_ * t * dt;
            if (playerBumpTimer_ <= 0.0f) {
                playerBump_ = false;
                playerBumpSpintaX_ = 0.0f;
            }
        }

        // Fianco a fianco (auto tra URTO_Z_MIN e il punto di tamponamento):
        // MIG1 D2: colpo di sterzo rapido verso un'auto affiancata -> sportellata.
        // Altrimenti non si sterza dentro la sua carrozzeria, si resta appoggiati.
        if (!playerFlipping_) {
            const f32 giro = (f32)road_.totalLength();
            for (size_t k = 0; k < sprites_.size() && k < spritesFonte_.size(); ++k) {
                const auto& s = sprites_[k];
                if (rivaleInVolo(spritesFonte_[k])) continue;
                f32 dz = std::fmod(s.worldZ - road_.playerZ, giro);
                if (dz < 0.0f) dz += giro;
                const f32 dx = dxUrto(s);
                const bool fianco = dz > Game::URTO_Z_MIN && dz < URTO_Z_DAVANTI - 50.0f && std::abs(dx) < larghezzaUrto();
                // Muso dell'altra auto contro il nostro fianco dietro (11/11 sera).
                // ... o il nostro muso contro la sua coda, poco davanti.
                const bool quarto = gara_ && std::abs(dx) < larghezzaUrto() &&
                    ((dz > Game::URTO_Z_MIN - SPORTELLATA_Z_DIETRO && dz <= Game::URTO_Z_MIN) ||
                     (dz >= URTO_Z_DAVANTI - 50.0f && dz < Game::URTO_Z_MAX + SPORTELLATA_Z_DAVANTI));
                // Andrea 19/12 ("sbatto contro qualcosa che non vedo"): un'auto
                // che arriva da dietro (piu' veloce) col muso ancora dietro la
                // nostra carrozzeria ha la base sotto il bordo dello schermo e
                // non si vede. Non e' una botta per il giocatore: e' lei che si
                // scansa e resta dietro. Chi stiamo passando noi l'abbiamo vista
                // davanti: li' la sportellata resta.
                if (quarto && dz <= Game::URTO_Z_MIN && !fianco &&
                    passoFonte(spritesFonte_[k]) * dt > passoGiocatore_) {
                    scansaDaDietro(spritesFonte_[k], s.worldZ, dx);
                    continue;
                }
                if (fianco || quarto) {
                    const f32 sterzo = player_.sterzo();
                    // Sportellata: si sterza verso l'auto e ci si arriva con
                    // abbastanza velocita' laterale. (Prima serviva un colpo di
                    // sterzo di 0.22 in un frame, ma la rampa ne fa al massimo
                    // 0.13: non partiva mai.)
                    if (!playerBump_ && assistenzaBivio_ <= 0.0f && !arrivo_ && dx * sterzo > 0.0f &&
                        dx * player_.vLat > 0.0f && std::abs(player_.vLat) > SPORTELLATA_V_LAT) {
                        urto(spritesFonte_[k], dx, false);
                        break;
                    }
                    if (fianco) {
                        const f32 target = dx > 0.0f ? larghezzaUrto() : -larghezzaUrto();
                        player_.x += scartoPerDx(dx - target, dz);
                        if (dx * player_.vLat > 0.0f) player_.smorzaLaterale(0.0f); // appoggiati: niente slancio dentro la carrozzeria
                    }
                }
            }
        }
        if (bottaPiena_) bottaPiena(dt); // V53 D1
        sterzoPrec_ = player_.sterzo();

        // Ciglio (Andrea 29/10): uscire di strada e' un tocco del ciglio. Il
        // primo rallenta e resta in memoria; il seguente, se si va ancora forte,
        // e' un incidente. Al bivio l'aiuto tiene l'auto: nessun tocco.
        const bool entraFuori = player_.offroad && !offroadPrec_;
        if (!player_.offroad && offroadPrec_ && !playerFlipping_ && player_.speed > 0.15f * player_.maxSpeed())
            rientroS_ = 0.0f; // si torna sull'asfalto: piccolo sobbalzo
        offroadPrec_ = player_.offroad;
        if (entraFuori && assistenzaBivio_ <= 0.0f && !playerFlipping_ && !arrivo_ &&
            player_.speed >= CIGLIO_V_MIN * player_.maxSpeed()) {
            if (centrifuga_ >= CENTRIFUGA_SCHIANTO && player_.speed >= CENTRIFUGA_V_SCHIANTO * player_.maxSpeed()) {
                // Fuori di curva scivolando (Andrea 18/11): schianto.
                ++toccateCiglio_;
                segnaBotta(player_.x - player_.centroCorsia > 0.0f ? 1 : -1);
                if (!urtiLeggibili_) mixer_.suonaUrto(true);
                centrifuga_ = 0.0f;
                ribalta();
            } else if (bordoAperto(road_.playerZ + PALO_AUTO_Z)) {
                urtoCordolo(); // urti_bordo: il tocco arriva col paletto
            } else {
                toccaCiglio();
            }
        }

        // Ribaltamento per fuori strada prolungato (mai per contatto con
        // rivali o cartelloni).
        if (offroadFrames_ >= (u32)(OFFROAD_CRASH_S * (f32)frequenzaHz_) && !playerFlipping_ && !playerBump_ && !arrivo_)
            ribalta();

        // V49 V4 curva_pulita (chiave config, spenta di serie): un suono breve
        // quando una curva forte e' tenuta al limite senza ciglio, fuori strada
        // o testacoda. Solo un effetto nuovo: la guida non cambia.
        if (curvaPulita_) {
            CurvaPulitaIngresso ci;
            ci.guida = !arrivo_ && !inPartenza() && !playerFlipping_ && testacodaS_ <= 0.0f;
            ci.pulita = !player_.offroad && !player_.sulBordo && ciglioMemoriaS_ <= 0.0f;
            ci.curva = curvaQui;
            ci.limite = avvisoPareggio_;
            ci.velocitaRel = vRel;
            ci.scivolata = derapata_;
            if (aggiornaCurvaPulita(curvaPulitaStato_, ci, dt)) mixer_.suonaCurvaPulita();
        }
    }

    // 5) Personaggi/gameplay (blocco D): fatti del frame -> stato show.
    //    Il risultato e' consultabile via showDati()/showAttivo()/livelloEscalation()/ufoDati()
    //    da renderer, HUD e moduli fx; il modulo gameplay non dipende da SDL né da orologi.
    StatoGameplayInput gi;
    gi.frame = clock_.frame;
    gi.dt = dt;            // secondi dal frame precedente (1/frequenzaHz_)
    tempoGiocoS_ += dt;    // contatore secondi di gioco (frequenza indipendente)
    gi.stage = 0;          // prototipo: stage 0 (prTab[0]); multi-stage in blocco D/K
    gi.inGara = true;      // no menu/demo in questo prototipo
    gi.inputAttivo = (input_.held != 0ull);
    gi.offRoad = player_.offroad;
    showManager_.impostaScenaOccupata(ufoVisivo_.attivo()); // Andrea 29/12: UFO, Gesu' e Gianni uno alla volta
    showManager_.aggiorna(gi); // risultato letto da showDati() / disegnoShow_
    disegnoShow_.aggiorna(tempoGiocoS_, showManager_); // stesso tempo (secondi)!
    // V49 personaggi_fumetti: uno show periodico si disegna solo se e' partito
    // con l'escalation almeno a 2 (Andrea 19/12; prima 1) ("errori ripetuti: personaggi piu' frequenti").
    if (personaggiFumetti_) {
        const DatiShow& ds = showManager_.datiShow();
        if (ds.attivo && ds.tempoInizio != periodicoInizioS_) {
            periodicoInizioS_ = ds.tempoInizio;
            periodicoDisegnabile_ = ds.origine == gameplay::OrigineShow::Periodico &&
                                    showManager_.livelloEscalation() >= gameplay::ShowManager::LIVELLO_PERIODICO_VISTO;
        }
        // UFO da vedere: scappa se Gesu' aspetta di entrare per un incidente;
        // gli altri show aspettano loro che sia passato (show.h, scenaOccupata).
        const bool showVisto = ds.attivo &&
            (ds.origine != gameplay::OrigineShow::Periodico || periodicoDisegnabile_);
        ufoGaraS_ += dt;
        const bool ufoPassava = ufoVisivo_.attivo();
        // Un rapimento cominciato si finisce, poi scappa: prima l'omino spariva a mezz'aria.
        ufoVisivo_.aggiorna(ufoGaraS_, (showVisto || showManager_.gesuInAttesa()) && !ufoBersaglio_.attivo);
        aggiornaSorpresaUfo(dt, showVisto);
        // Passaggio finito (anche in fuga): il prossimo Gianni ne parla.
        if (ufoPassava && !ufoVisivo_.attivo() && ufoFrame_[0].width > 0 && !demo_)
            showManager_.ufoVisto();
    }

    // 6) Audio sintetico del motore: i giri seguono la marcia (Andrea 16/11,
    // cambio automatico a tre marce): salgono in ogni marcia e calano a ogni
    // cambiata, cosi' le marce si sentono.
    f32 rpm = 1200.0f + player_.giri() * 6800.0f;
    if (player_.speed < 1.0f) rpm = 0.0f; // ferma: minimo (sotto)
    // In griglia il gas fa rombare il motore a vuoto (l'auto resta ferma).
    if (inPartenza()) {
        rpm = 900.0f + giriGriglia_ * (GIRI_ATTESA + 1800.0f);
        if (giriGriglia_ >= GIRI_LIMITATORE) rpm -= 500.0f * (0.5f + 0.5f * std::sin(tempoGiocoS_ * 60.0f)); // limitatore
    } else if (pattinamento_ > 0.0f) {
        rpm = std::max(rpm, 3000.0f + 4500.0f * pattinamento_); // ruote a vuoto: il motore urla
    }
    rpm = std::max(rpm, 800.0f); // auto ferma: il motore resta al minimo (Andrea 13/11)
    // Musica ovattata fuori strada e durante l'incidente (Andrea 07/11).
    mixer_.setOvattato(playerFlipping_ ? 1.0f : (player_.offroad ? 0.75f : 0.0f));
    // Ruote che pattinano: registrazione loro (Andrea 21/12). Senza il file
    // suonano con lo stridio della curva, come prima.
    const bool pattinaSua = mixer_.haPattinata();
    const f32 pattina = 0.8f * pattinamento_;
    mixer_.setPattinata(playerFlipping_ ? 0.0f : pattina);
    const f32 pattinaStridio = pattinaSua ? 0.0f : pattina;
    const f32 curvaStridio = pattinaSua && pattina > 0.0f ? 0.0f : CURVA_STRIDIO * sgommata_;
    mixer_.setSgommata(playerFlipping_ ? 0.0f : std::max({derapata_, pattinaStridio, curvaStridio,
                                                         PAREGGIO_STRIDIO * avvisoPareggio_})); // gomme che stridono in derapata
    // V49 V5 guida_leggibile (chiave config): stridio della curva solo vicino al
    // limite con sterzo a fondo (l'avviso del pareggio); derapata e pattinamento restano.
    if (guidaLeggibile_)
        mixer_.setSgommata(stridioGuidaLeggibile(curvaStridio, PAREGGIO_STRIDIO * avvisoPareggio_,
                                                derapata_, pattinaStridio, playerFlipping_));
    // Voce dello sterzo (Andrea 18/11): insieme allo stridio, una volta per curva.
    voceSterzoAttesaS_ = std::max(0.0f, voceSterzoAttesaS_ - dt);
    if (sgommata_ < VOCE_STERZO_RIARMO) voceSterzoArmata_ = true;
    if (voceWickedChiara_) {
        const bool tiene = sgommata_ >= VOCE_STERZO_SOGLIA && !player_.offroad && !playerFlipping_ &&
                           !arrivo_ && !inPartenza() && player_.speed >= WICKED_V * player_.maxSpeed();
        sgommataTenutaS_ = tiene ? sgommataTenutaS_ + dt : 0.0f;
        if (voceSterzoArmata_ && voceSterzoAttesaS_ <= 0.0f && sgommataTenutaS_ >= WICKED_TENUTA_S) {
            mixer_.suonaVoceSterzo();
            voceSterzoArmata_ = false;
            voceSterzoAttesaS_ = VOCE_STERZO_PAUSA_S;
        }
    } else if (voceSterzoArmata_ && voceSterzoAttesaS_ <= 0.0f && sgommata_ >= VOCE_STERZO_SOGLIA &&
        std::abs(player_.sterzo()) >= VOCE_STERZO_MIN && !playerFlipping_ && !arrivo_ && !inPartenza()) {
        // Il frame del momento entra nel tiro: ogni partita e' diversa (dipende
        // da come si guida), ma con gli stessi input il risultato e' lo stesso.
        const u32 tiro = (rndVoce_.next() ^ ((u32)clock_.frame * 2654435761u)) % 100u;
        if (tiro < VOCE_STERZO_PROBABILITA) mixer_.suonaVoceSterzo();
        voceSterzoArmata_ = false;
        voceSterzoAttesaS_ = VOCE_STERZO_PAUSA_S;
    }
    mixer_.mix(audioBuf_.data(), (i32)audioBuf_.size() / 2, rpm);
    visualizzatore_.aggiorna(mixer_.info(), dt);
    if (cieloMusica_) ren_.aggiornaCieloMusica(mixer_.info(), dt); // V49 V6 cielo_musica
    aggiornaNotte(dt); // Andrea 20/12: la notte arriva col tema della tappa

    // Replay: registra gli input se attivo.
    if (replay_.active()) replay_.record(input_.pressed | input_.held);
}

void Game::aggiornaMenu(f32 dt) {
    // Fase senza guida (menu/splash/risultati): show e orologio, nessun input di guida.
    tempoGiocoS_ += dt;
    StatoGameplayInput gi;
    gi.frame = clock_.frame;
    gi.dt = dt;
    gi.stage = 0;
    gi.inGara = false;
    gi.inputAttivo = (input_.held != 0ull);
    gi.offRoad = false;
    showManager_.aggiorna(gi);
    disegnoShow_.aggiorna(tempoGiocoS_, showManager_);
    // Menu e risultati: solo la radio (motore spento), piena.
    mixer_.setOvattato(0.0f);
    mixer_.setSgommata(0.0f);
    mixer_.setPattinata(0.0f);
    mixer_.mix(audioBuf_.data(), (i32)audioBuf_.size() / 2, 0.0f);
}

// Prova Mega Drive (Andrea 1/1): a fine disegno ogni canale va al piu' vicino degli
// 8 livelli della console (512 colori in tutto). Spento = nessun costo, nessun cambio.
static void coloriMegaDrive(Framebuffer& fb) {
    static const std::array<u8, 256> gradino = [] {
        static const i32 kLivelli[8] = {0, 52, 87, 116, 144, 172, 206, 255};
        std::array<u8, 256> t{};
        for (i32 v = 0; v < 256; ++v) {
            i32 m = 0;
            for (i32 l : kLivelli) if (std::abs(l - v) < std::abs(m - v)) m = l;
            t[(size_t)v] = (u8)m;
        }
        return t;
    }();
    u32* p = fb.data();
    for (i32 i = 0; i < Framebuffer::WIDTH * Framebuffer::HEIGHT; ++i) {
        const u32 c = p[i];
        p[i] = 0xFF000000u | (u32)gradino[(c >> 16) & 0xFF] << 16 | (u32)gradino[(c >> 8) & 0xFF] << 8 | gradino[c & 0xFF];
    }
}

void Game::render() {
    disegna();
    if (coloriMegadrive_) coloriMegaDrive(fb_);
}

void Game::disegna() {
    if (!scenaStrada()) {
        // Schermate di menu/risultati: niente strada, disegna la fase corrente.
        fondoRetinato(fb_, 0, 0, Framebuffer::WIDTH - 1, Framebuffer::HEIGHT - 1);
        // V49 menu_decorato: splash e menu sopra lo skyline della route.
        const FaseId fase = fasi_.attuale();
        // Andrea 14/12: splash e menu sul fondo semplice di sempre; lo skyline
        // della route solo su SINGLE RACE (routeMenu_ >= 0), come anteprima.
        if (menuDecorato() && fase == FaseId::Menu && routeMenu_ >= 0) {
            const SfondoMenu::Pannello pan = {72, menuRadio() ? 103 : 120, 247, menuRadio() ? 203 : 196};
            sfondoMenu_.disegna(ren_, fb_, routeMenu_, tempoGiocoS_, pan); // niente striscia in basso (14/12)
        }
        fasi_.disegna(ren_, fb_);
        fasi_.dissolvenza(fb_);
        return;
    }
    fb_.clear(pal_[7]); // cielo
    {
        // Paletti abbattuti: quello in piedi non si disegna piu' (Andrea 18/11).
        f32 zp[12]; i32 lp[12]; i32 np = 0;
        for (const Detrito& d : detriti_)
            if (d.t >= 0.0f && np < 12) { zp[np] = d.z; lp[np] = d.lato; ++np; }
        ren_.impostaPaliAbbattuti(zp, lp, np);
    }
    ren_.drawRoad(road_, player_.x, road_.playerZ, latoBivio_);
    disegnaFondoViale(); // Andrea 20/12: spartitraffico e carreggiata opposta (viale)
    if (prossimaInVista()) prossima_->disegnaFondoVialeOltre(ren_, road_); // bordi del viale gia' oltre il checkpoint
    // Merge traffico + cartelloni in un buffer riutilizzato (zero alloc a regime)
    // e disegna tutto in ordine di distanza (dietro prima).
    // Cartelloni e oggetti sono fissi e ordinati per worldZ: si prendono solo
    // quelli nel tratto visibile (ricerca binaria) invece di copiarli e
    // ordinarli tutti a ogni frame (migliaia di sprite, conta sul Pi 400).
    scenaSprites_ = sprites_;
    aggiungiVisibili(cartelloni_);
    aggiungiVisibili(oggettiStrada_);
    if (!lampioni_.empty()) aggiungiVisibili(lampioni_); // Andrea 20/12: notte
    aggiungiVerdeBivio(); // Andrea 28/12: finale del viale (game/viale.cpp)
    aggiungiSpriteIncroci();
    // Pubblico all'arrivo: compare quando il traguardo entra nella vista.
    // Ognuno esulta col suo ritmo, piu' forte dopo che il giocatore e' arrivato.
    const f32 vista = (f32)((Road::DRAW_DIST + 2) * Road::SEG_LEN);
    if (!folla_.empty() && (arrivo_ || road_.playerZ > (f32)road_.totalLength() - vista - FOLLA_PRIMA)) {
        const f32 t = (f32)clock_.frame / (f32)frequenzaHz_;
        // V48 W2 (30/11, Pi 400): la fase del pubblico e' sempre >= 0 (t, k e
        // ritmo non negativi), quindi std::fmod(fase, 1.0f) restituisce
        // esattamente `fase - std::floor(fase)`: stessa frazione in [0,1),
        // stessi sprite scelti, resa e replay IDENTICI. Evita una divisione
        // float a persona (~120 persone/frame all'arrivo, in tutti i livelli).
        // drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccate, nessuna costante
        // di gameplay toccata.
        for (size_t k = 0; k < folla_.size(); ++k) {
            const f32 ritmo = (arrivo_ ? 3.0f : 1.4f) + 0.5f * (f32)(k % 3);
            const f32 fase = t * ritmo + 0.37f * (f32)k;
            const bool su = (fase - std::floor(fase)) < 0.5f;
            folla_[k].sprite = &spriteFolla_[((k / 2 + k) % 2) * 2 + (su ? 1 : 0)];
        }
        aggiungiVisibili(folla_);
    }
    // Gruppi di supporto alla partenza (Andrea 08/11): prima del via
    // chiacchierano (relax / parla, ognuno col suo ritmo), allo START esultano.
    if (!supporto_.empty() && !arrivo_ && road_.playerZ < SUPPORTO_VISTA_Z) {
        const f32 t = (f32)clock_.frame / (f32)frequenzaHz_;
        const f32 dalVia = partenzaT_ >= 0.0f ? partenzaT_ - PARTENZA_VIA_S : 1e9f;
        // V48 W2 (30/11, Pi 400): stessa identita' del pubblico: in entrambi i
        // rami la fase e' >= 0, quindi il resto modulo 1 e' `fase - floor(fase)`.
        // Stessi sprite di supporto scelti, resa e replay IDENTICI.
        for (size_t k = 0; k < supporto_.size(); ++k) {
            const i32 gruppo = (i32)((k / 2 + k) % 2) * 3;
            i32 posa = 0;
            if (dalVia >= 0.0f && dalVia < SUPPORTO_ESULTA_S) {
                const f32 fase = dalVia * (2.4f + 0.3f * (f32)(k % 3)) + 0.29f * (f32)k;
                posa = (fase - std::floor(fase)) < 0.55f ? 2 : 0;
            } else {
                const f32 fase = t / (1.6f + 0.35f * (f32)(k % 4)) + 0.41f * (f32)k;
                posa = (fase - std::floor(fase)) < 0.5f ? 1 : 0;
            }
            supporto_[k].sprite = &spriteSupporto_[(size_t)(gruppo + posa)];
        }
        aggiungiVisibili(supporto_);
    }
    if (pubblicoIncroci_) aggiungiPubblicoIncroci(); // V49: gente ai marciapiedi degli incroci
    if (cittaViva_) aggiungiFumoIncroci();           // V49: fumo dai capannelli degli incroci
    if (effettiRivali_) aggiungiEffettiRivali();     // V49: scintille, fumo e polvere dei rivali
    if (carattereRivali_) aggiungiCarattereRivali(); // V49 V2: nuvoletta del rilassato
    ren_.disegnaOmbreSole(oggettiStrada_, road_.playerZ); // Andrea 29/12: un solo sole per livello
    raccogliLuciNotte(); // Andrea 29/12: niente luci attraverso alberi e palazzi
    ren_.drawSprites(scenaSprites_, road_.playerZ, (f32)road_.totalLength());
    disegnaNotte(); // Andrea 20/12: notte del livello (prima dell'auto e dell'HUD)
    const bool steeringLeft = !arrivo_ && (input_.held & Pad::Left) != 0;
    const bool steeringRight = !arrivo_ && (input_.held & Pad::Right) != 0;
    const f32 steeringLean = steeringLeft == steeringRight
        ? 0.0f : (steeringLeft ? -0.32f : 0.32f);
    // Incidente (Andrea 29/10: rientro pulito): nel primo 40% l'auto salta e
    // fa un giro su se stessa, poi atterra con un rimbalzo e il fumo delle
    // gomme; nella seconda meta' scivola dritta al centro della corsia
    // (aggiornaGuida) e riparte da ferma.
    const f32 kFlip = playerFlipping_
        ? std::min(1.0f, (f32)playerFlipFrame_ / (f32)(u32)(FLIP_ANIMATION_S * (f32)frequenzaHz_)) : 0.0f;
    const f32 kGiro = std::min(1.0f, kFlip / 0.4f);
    f32 flipPx = 0.0f;
    if (playerFlipping_)
        flipPx = kFlip < 0.4f ? 30.0f * std::sin(3.14159f * kGiro) // vola e gira in aria (Andrea 06/11 sera)
                              : (kFlip < 0.5f ? 3.0f * std::sin(3.14159f * (kFlip - 0.4f) / 0.1f) : 0.0f);
    const f32 fumoFlipS = playerFlipping_ && kFlip >= 0.4f ? (kFlip - 0.4f) * FLIP_ANIMATION_S : -1.0f;
    // Con le pose disegnate (Andrea 06/11) la curva la mostra la posa: l'auto
    // resta orizzontale, appoggiata alla strada. L'inclinazione forte serve
    // solo alla vecchia sagoma a rettangoli.
    const bool conPose = ren_.giocatoreSprite(POSA_GIOCATORE_DRITTA)->width > 0;
    f32 giroRibalta = 6.2831853f * kGiro * kGiro * (3.0f - 2.0f * kGiro);
    if (autoPesanti_ && playerFlipping_) {
        if (kFlip < 0.4f)
            flipPx = RIBALTA_MEZZA_LARGA_PX * std::abs(std::sin(giroRibalta)) +
                     RIBALTA_MEZZA_ALTA_PX * std::abs(std::cos(giroRibalta)) - RIBALTA_MEZZA_ALTA_PX;
        giroRibalta *= ribaltaVerso_;
    }
    const f32 rollAngle = playerFlipping_
        ? giroRibalta
        : (conPose ? 0.0f : steeringLean * 1.5f) +
          (player_.offroad ? (player_.x < 0.0f ? -1.0f : 1.0f) * (conPose ? 0.05f : 0.18f) : 0.0f);
    // Razzo: galleggia su e giu' piano (Andrea 07/11).
    const f32 ondeggio = 0.8f + 0.2f * std::sin(sollevamentoFaseS_ * 4.0f);
    const f32 saltoPx = std::min(SALTO_MAX_PX, saltoAltezza_ * SALTO_PX_PER_UNITA);
    // Urto: sobbalzo e scodata (piu' forti col traffico), poi la scena trema.
    f32 urtoK = 0.0f, sobbalzoPx = 0.0f, scodata = 0.0f;
    if (urtoEffettoS_ > 0.0f) {
        urtoK = urtoEffettoS_ / urtoEffettoDurataS_;
        sobbalzoPx = (urtoTraffico_ ? 9.0f : 5.0f) * std::sin(3.14159f * (1.0f - urtoK));
        scodata = (urtoTraffico_ ? 0.35f : 0.18f) * urtoK * std::sin(urtoEffettoS_ * 45.0f);
    }
    // Fuori strada: l'auto trema sul terreno; rientrando sull'asfalto un
    // piccolo sobbalzo (Andrea 06/11 sera).
    if (player_.offroad && !playerFlipping_ && player_.speed > 0.05f * player_.maxSpeed())
        sobbalzoPx += (f32)(((u32)(tempoGiocoS_ * 30.0f)) & 1u) * (1.0f + player_.speed / player_.maxSpeed());
    if (rientroS_ >= 0.0f) sobbalzoPx += 4.0f * std::sin(3.14159f * rientroS_ / RIENTRO_S);
    // Atterraggio di un salto: l'auto schiaccia le sospensioni per 0.2 s.
    if (atterraggioS_ >= 0.0f && atterraggioS_ < 0.2f)
        sobbalzoPx -= (1.0f + 2.0f * forzaAtterraggio_) * std::sin(3.14159f * atterraggioS_ / 0.2f);
    // Ponte: i giunti di dilatazione danno un "tac" ritmato sotto le ruote.
    if (road_.sospesoAt(road_.playerZ) && !playerFlipping_ && saltoAltezza_ <= 0.0f && sollevamento_ < 0.2f &&
        player_.speed > 0.3f * player_.maxSpeed() && std::fmod(km_ * 1000.0f, PONTE_GIUNTO_M) < 1.5f)
        sobbalzoPx += 1.0f;
    // Arrivo: frenata con il muso che si abbassa e una scodata, poi un
    // rimbalzo quando l'auto si ferma.
    // Stop accesi anche in gara (Andrea 27/11): col freno premuto (B o Giu')
    // si accendono, prima solo dopo il traguardo. Niente durante l'incidente.
    bool frena = player_.freno() && !playerFlipping_;
    if (arrivo_) {
        const f32 k = velocitaArrivo_ > 0.0f ? 1.0f - player_.speed / velocitaArrivo_ : 1.0f;
        frena = fermoS_ < 0.4f;
        if (fermoS_ < 0.0f) {
            scodata += 0.22f * std::sin(3.14159f * k);
            sobbalzoPx -= 2.0f;
        } else if (fermoS_ < 0.8f) {
            sobbalzoPx += 3.0f * std::exp(-fermoS_ * 6.0f) * std::sin(fermoS_ * 22.0f);
        }
    }
    const f32 sollevamentoPx = playerFlipping_ ? flipPx : sollevamento_ * ondeggio * SOLLEVAMENTO_MAX_PX + saltoPx + sobbalzoPx;
    // Premiazione (Andrea 07/11): quando l'auto e' ferma sul traguardo, festa
    // a tema della tappa d'arrivo e per posizione (render/premiazione.*).
    DatiPremiazione premio;
    if (arrivo_ && fermoS_ >= 0.0f) {
        premio.tema = temaPremioDaLivello(tappaId_);
        premio.posizione = posizioneArrivo_;
        premio.tempoS = fermoS_;
        premio.autoX = 160 + (i32)((player_.x - player_.centroCorsia) * 0.035f);
        premio.soloAmbiente = fasi_.attuale() == FaseId::Risultati;
    }
    disegnaPremiazioneDietro(fb_, premio);
    DanniAuto danni;
    danni.segni = std::min(urtiGara_ + toccateCiglio_, DanniAuto::DANNI_MAX);
    danni.dallUrtoS = dallUrtoS_;
    danni.lato = latoUrto_;
    danni.fumo = (dannoATempo_ ? fumaGiocatore() : urtiGara_ + toccateCiglio_ >= DANNI_FUMO) && !playerFlipping_;
    danni.tempoS = tempoGiocoS_;
    // RIV punto 3: fotogramma dell'auto in finto 3D alla OutRun. Priorita' allo
    // sterzo (leggero/forte a sinistra e destra); senza sterzo la salita o la
    // discesa, misurata sulla quota a due segmenti davanti e dietro (non sui
    // sobbalzi). Durante l'incidente resta il fotogramma dritto.
    const f32 curvaMedia = curvaMediaAuto(), forzaCurva = forzaCurvaSchermo(); // game/urti_schermo.cpp
    i32 posaGiocatore = POSA_GIOCATORE_DRITTA;
    if (!playerFlipping_) {
        constexpr f32 SOGLIA_PENDENZA = 80.0f; // unita' di quota su 4 segmenti (~10% di pendenza)
        const f32 sterzo = player_.sterzo();
        const f32 dz = 2.0f * (f32)Road::SEG_LEN;
        const f32 pendenza = road_.quotaAt(road_.playerZ + dz) - road_.quotaAt(road_.playerZ - dz);
        // 4 livelli di sterzo per lato (Andrea 06/11).
        const f32 a = std::abs(sterzo);
        const i32 livello = a >= 0.9f ? 4 : a >= 0.65f ? 3 : a >= 0.4f ? 2 : a >= 0.15f ? 1 : 0;
        // Curve (Andrea 07/11, "reagire bene alle curve"): sterzando dentro una
        // curva veloce l'auto mostra una posa piu' girata dello sterzo da solo,
        // come se la carrozzeria lavorasse contro la spinta.
        i32 livelloCurva = livello;
        if (livello > 0 && sterzo * forzaCurva < 0.0f) {
            const f32 f = std::abs(forzaCurva);
            livelloCurva = std::min(4, livello + (f > 0.55f ? 2 : f > 0.2f ? 1 : 0));
        }
        // Derapata: muso tutto dentro la curva mentre la coda va fuori.
        if (livello > 0 && derapata_ > 0.3f) livelloCurva = 4;
        // Pose di mezzo (Andrea 18/11, "usare bene gli sprite nuovi"): la posa
        // mostrata passa per auto_sx2/dx2 andando e tornando dallo sterzo
        // pieno (~0.17 s da dritta a piena), come nei cabinati. Prima lo
        // sterzo digitale saltava dritta -> sx4 in 2 frame e la posa di mezzo
        // quasi non si vedeva.
        f32 obiettivoPosa = livello > 0 ? (sterzo < 0.0f ? -1.0f : 1.0f) * (f32)livelloCurva : 0.0f;
        // Centrifuga a sterzo mollato: il muso resta girato dentro la curva
        // (posa di mezzo) mentre l'auto scivola fuori.
        if (livello == 0 && centrifuga_ > 0.3f && std::abs(curvaMedia) > 0.01f)
            obiettivoPosa = curvaMedia > 0.0f ? 2.0f : -2.0f;
        {
            // Cambio di lato: verso il centro al doppio (si vede comunque la posa di mezzo).
            const bool versoCentro = obiettivoPosa * posaLivello_ < 0.0f || std::abs(obiettivoPosa) < std::abs(posaLivello_);
            const f32 passoPosa = POSA_LIVELLI_PER_S * (versoCentro ? 2.0f : 1.0f) / (f32)std::max(1, frequenzaHz_);
            posaLivello_ = obiettivoPosa > posaLivello_ ? std::min(obiettivoPosa, posaLivello_ + passoPosa)
                                                         : std::max(obiettivoPosa, posaLivello_ - passoPosa);
        }
        const i32 livelloMostrato = (i32)std::lround(std::abs(posaLivello_));
        if (livelloMostrato > 0)
            posaGiocatore = (posaLivello_ < 0.0f ? POSA_GIOCATORE_SX_1 : POSA_GIOCATORE_DX_1) + std::min(4, livelloMostrato) - 1;
        // Sovrasterzo (Andrea 11/11): la carrozzeria punta dentro la curva anche
        // mentre si controsterza (le ruote vanno fuori, il muso resta dentro).
        const f32 angolo = std::abs(sovrasterzo_);
        if (angolo > 0.15f) {
            const i32 liv = angolo > 0.6f ? 4 : angolo > 0.4f ? 3 : 2;
            posaGiocatore = (sovrasterzo_ < 0.0f ? POSA_GIOCATORE_SX_1 : POSA_GIOCATORE_DX_1) + liv - 1;
        }
        // Testacoda: l'auto gira su se stessa, pose piene alternate.
        if (testacodaS_ > 0.0f)
            posaGiocatore = (((i32)(testacodaS_ * 10.0f)) & 1) ? POSA_GIOCATORE_SX_4 : POSA_GIOCATORE_DX_4;
        else if (pendenza > SOGLIA_PENDENZA) posaGiocatore = POSA_GIOCATORE_SALITA;
        else if (pendenza < -SOGLIA_PENDENZA) posaGiocatore = POSA_GIOCATORE_DISCESA;
    }
    // Durante l'incidente la carrozzeria resta del suo colore (non quello del fuori strada).
    EffettiAuto fx;
    fx.tempoS = tempoGiocoS_;
    fx.razzo = playerFlipping_ ? 0.0f : sollevamento_;
    fx.sgommata = sgommata_;
    fx.latoSgommata = latoSgommata_;
    fx.polvere = player_.offroad && !playerFlipping_ && player_.maxSpeed() > 0.0f
        ? std::min(1.0f, 1.4f * player_.speed / player_.maxSpeed()) : 0.0f;
    fx.atterraggioS = atterraggioS_;
    fx.forzaAtterraggio = forzaAtterraggio_;
    // Capelli al vento (Andrea 18/11): da ferma restano fermi; in corsa le
    // ciocche alternano due disegni, piu' svelte con la velocita' (3-8 cambi al
    // secondo) e con un ritmo un po' irregolare, come una raffica.
    if (player_.speed > 0.5f && player_.maxSpeed() > 0.0f && !playerFlipping_) {
        const f32 v = std::min(1.0f, player_.speed / player_.maxSpeed());
        const f32 fase = tempoGiocoS_ * (3.0f + 5.0f * v) + 0.6f * std::sin(tempoGiocoS_ * 1.7f);
        fx.capelliMossi = ((i32)fase & 1) != 0;
    }
    // In curva l'auto scivola di qualche pixel verso l'esterno sullo schermo
    // (fino a ~5 px, CURVA_DERIVA_SCHERMO unita' * 0.035), poi torna al centro.
    // Derapata (Andrea 08/11): la coda va verso l'esterno e l'auto trema di un
    // pixel sulle gomme che strisciano. Niente rotazione: le pose disegnate da
    // Andrea restano dritte (REGOLE_AUTO_GIOCATORE.md).
    const f32 derivaDerapata = playerFlipping_ ? 0.0f
        : derapata_ * ((f32)latoSgommata_ * DERAPATA_DERIVA_SCHERMO + 30.0f * std::sin(tempoGiocoS_ * 37.0f)) +
          pattinamento_ * 45.0f * std::sin(tempoGiocoS_ * 23.0f); // coda che ondeggia sulle ruote a vuoto
    // V49 personaggi_fumetti: Gianni e Gesu' seguono l'auto sullo schermo
    // (stesso calcolo di drawPlayerCar, senza il tremolio della derapata).
    autoSchermoX_ = 160 + (i32)((player_.x - player_.centroCorsia + forzaCurva * CURVA_DERIVA_SCHERMO) * 0.035f);
    ren_.drawPlayerCar(player_.speed, player_.x - player_.centroCorsia + forzaCurva * CURVA_DERIVA_SCHERMO + derivaDerapata,
                       player_.offroad && !playerFlipping_,
                       rollAngle + scodata, sollevamentoPx, frena, arrivo_ ? arrivoS_ : fumoFlipS, &danni,
                       posaGiocatore, km_ * 1000.0f, &fx);
    if (fondiVariabili_ && fondiGuado_) // V49: spruzzi dalle ruote nel tratto allagato (game/guado.cpp)
        disegnaSpruzziGuado(player_.x - player_.centroCorsia + forzaCurva * CURVA_DERIVA_SCHERMO + derivaDerapata);
    // Paletti abbattuti (MIG1 D1, Andrea 08/11): coordinate mondo, proiettati
    // dal renderer con la stessa proiezione della strada: volano di lato dal
    // fianco dell'auto, atterrano sull'erba e scorrono via con la strada.
    {
        Renderer::DetritoRender dr[12];
        i32 n = 0;
        for (const Detrito& d : detriti_) {
            if (d.t < 0.0f || n >= 12) continue;
            const f32 giro = (f32)road_.totalLength();
            f32 zRel = d.z - road_.playerZ;
            if (giro > 0.0f) { // come drawSprites: wrap sul giro della tappa
                zRel = std::fmod(zRel, giro);
                if (zRel < 0.0f) zRel += giro;
            }
            const f32 k = std::min(d.t / PALO_VOLO_S, 1.0f);
            dr[n].zRel = zRel;
            dr[n].worldX = d.x0 + (d.x1 - d.x0) * k;
            dr[n].k = k;
            dr[n].v = d.v;
            dr[n].lato = d.lato;
            ++n;
        }
        ren_.drawDetriti(dr, n);
    }
    disegnaPremiazioneDavanti(fb_, ren_, premio);
    if (urtoK > 0.0f) {
        const i32 dx = (i32)((urtoTraffico_ ? 4.0f : 2.0f) * urtoK * std::sin(urtoEffettoS_ * 70.0f));
        const i32 dy = urtoTraffico_ ? (i32)(2.0f * urtoK * std::cos(urtoEffettoS_ * 55.0f)) : 0;
        scuotiScena(dx, dy);
    }
    // Show (UFO/personaggio/fumetto): la logica gira (ShowManager, DisegnoShow)
    // ma senza sprite veri non si disegna nulla. I rettangoli pieni rosso,
    // verde e blu usati come segnaposto sembravano errori grafici in gara
    // (Andrea 06/11: "la parte alta e' tutta sbagliata" alla partenza, quando
    // passa l'UFO). Si disegneranno con gli sprite del @grafico.
    // Risultati dell'arrivo: sopra la scena solo la classifica (fasi.cpp).
    if (fasi_.attuale() == FaseId::Risultati) {
        fasi_.disegna(ren_, fb_);
        fasi_.dissolvenza(fb_);
        return;
    }
    // Pannello di info (tappa 1): velocita, marcia, fuoristrada.
    if (ren_.haHud()) {
        HudDati h;
        h.kmh = (i32)(player_.speed / player_.maxSpeed() * VELOCITA_MAX_KMH + 0.5f);
        h.km = km_;
        h.totaleS = (f32)frameGara_ / (f32)frequenzaHz_;
        h.tempoExtra = tempoExtraS_ > 0.0f ? tempoBonusS_ : 0;
        // Contagiri del cambio automatico a tre marce (Andrea 16/11): sale in
        // ogni marcia e a ogni cambiata riparte piu' basso (Player::giri).
        h.giri = player_.giri();
        // Partenza (Andrea 11/11): in griglia il contagiri mostra i giri del
        // gas; con le ruote che pattinano il motore va su anche se l'auto no.
        if (inPartenza()) h.giri = giriGriglia_;
        else if (pattinamento_ > 0.0f) h.giri = std::max(h.giri, 0.5f + 0.5f * pattinamento_);
        h.marciaAlta = player_.gear >= 2;
        // Tacche rosse dal 96% della punta, tutte accese al 98,5%: nelle prove ci
        // si arriva quasi solo sui rettilinei (Andrea 01/01: "pieno rettilineo").
        h.pericolo = std::clamp((player_.speed / player_.maxSpeed() - 0.96f) / 0.025f, 0.0f, 1.0f);
        h.gara = gara_;
        h.tempoS = (i32)(tempoResiduoS_ + 0.5f);
        h.tappa = numeroTappa_;
        h.posizione = state_.posizione;
        h.concorrenti = state_.concorrenti;
        h.sorpasso = sorpassoS_ / SORPASSO_S;
        h.fuoristrada = player_.offroad;
        h.bivio = (road_.bivioAttivo() && latoBivio_ == 0 && player_.z > road_.bivioInizioZ() - 30000.0f && !sceltaChiusa()) ? 1 : 0; // chiusa la scelta le frecce si spengono
        h.arrivo = arrivo_ && premio.tempoS < 0.0f; // da fermo la scritta e' quella della premiazione
        h.tempoScaduto = tempoScaduto_;
        h.frame = clock_.frame;
        ren_.drawHudDati(h);
    } else {
        ren_.drawHud(player_.speed / player_.maxSpeed(), player_.gear, player_.offroad);
        if (gara_) ren_.drawGara(state_.posizione, state_.concorrenti, numeroTappa_, arrivo_, clock_.frame);
    }
    drawMusica();
    // V49 personaggi_fumetti: lo show di Gianni o Gesu' col fumetto; quando
    // c'e' prende il posto del segnale. Chiave spenta: showDisegnato = false.
    ufoDisegnato_ = false;
    // V54 P2: copia schermo solo quando UFO o show stanno per essere disegnati
    // (stesse condizioni di disegnaUfo / disegnaShowPersonaggi), non a ogni frame.
    const bool showBase = personaggiFumetti_ && !pausa_ && !demo_ && scenaStrada() && fasi_.attuale() == FaseId::Gara;
    bool serveFotoShow = false;
    if (showBase) {
        const bool ufoAttivo = ufoVisivo_.dati().attivo && ufoFrame_[0].width > 0;
        const gameplay::ScenaShow& scShow = disegnoShow_.scena();
        const bool showAttivo = scShow.personaggioVisibile
            && !(scShow.origine == gameplay::OrigineShow::Periodico && !periodicoDisegnabile_);
        serveFotoShow = ufoAttivo || showAttivo;
    }
    if (serveFotoShow) fotoPrimaDelloShow(); // Andrea 19/12: auto mai coperte (game/auto_visibili.cpp)
    if (personaggiFumetti_ && !pausa_) disegnaUfo(); // sotto al personaggio e al fumetto
    const bool showDisegnato = personaggiFumetti_ && !pausa_ && disegnaShowPersonaggi();
    personaggioDisegnato_ = showDisegnato;
    if (personaggiFumetti_ && !pausa_) autoSopraLoShow(); // le auto coperte dallo show tornano visibili
    // Segnale dei personaggi da fermo (Andrea 11/11): sovrimpressione a parte.
    // Con i personaggi veri (Andrea 18/12: "Gianni al posto della animazione
    // del quadrato") i cubetti non si disegnano piu': da fermo arriva lo show.
    if (!pausa_ && segnaleK_ > 0.0f && !showDisegnato && !personaggiFumetti_)
        disegnaSegnalePersonaggi(fb_, segnaleT_, segnaleK_);
    // Conto alla rovescia (Andrea 08/11): sovrimpressione a parte, non HUD.
    if (partenzaT_ >= 0.0f && partenzaT_ < PARTENZA_FINE_S) disegnaPartenza(fb_, ren_, partenzaT_);
    if (fasi_.attuale() == FaseId::FineTempo) fasi_.disegna(ren_, fb_); // blocco R2: "TEMPO SCADUTO"
    if (pausa_) { // Andrea 08/11: solo la scritta, niente altro
        if (pausaMenu_) {
            disegnaPausaMenu(ren_, pausaMenuStato_); // V49 V1
        } else {
            ren_.drawLettering(Renderer::Lettering::Pause, 160, 102, 0xFFFFFFFFu, 3); // disegno di Andrea 30/12
        }
    }
    // Scena show (personaggio + fumetto): NON si disegnano rettangoli
    // segnaposto (Andrea 06/11, PR #60: il riquadro attraversava l'HUD).
    // Si disegnera' solo con gli sprite veri; i gate leggono scenaShow().
    if (demo_) disegnaDemo(); // Demo dal menu (Andrea 04/12): PRESS START, non HUD
    fasi_.dissolvenza(fb_); // per ultima, su tutto il frame
}

void Game::aggiornaSegnale(f32 dt) {
    // Solo a gara aperta: niente griglia, arrivo, tempo scaduto o incidente in corso.
    const bool corsa = fasi_.attuale() == FaseId::Gara && !inPartenza() && !arrivo_ && !tempoScaduto_ &&
        !playerFlipping_;
    if (corsa && player_.speed < SEGNALE_FERMO_V) segnaleFermoS_ += dt;
    else segnaleFermoS_ = 0.0f;
    if (segnaleFermoS_ >= SEGNALE_ATTESA_S) {
        if (segnaleK_ <= 0.0f) segnaleT_ = 0.0f; // riparte da capo
        segnaleK_ = std::min(1.0f, segnaleK_ + dt / SEGNALE_ENTRA_S);
    } else {
        segnaleK_ = std::max(0.0f, segnaleK_ - dt / SEGNALE_ESCE_S);
    }
    if (segnaleK_ > 0.0f) segnaleT_ += dt;
    // V49 personaggi_fumetti (Andrea 13/12): "a macchina ferma arriva Gesu'
    // oppure la foglia Gianni". Una volta per sosta, quando parte il segnale.
    if (personaggiFumetti_) {
        if (segnaleFermoS_ >= SEGNALE_ATTESA_S) {
            if (!fermoAvvisato_) { showManager_.fermo(); fermoAvvisato_ = true; }
        } else if (segnaleFermoS_ <= 0.0f) {
            if (fermoAvvisato_) showManager_.ripartito();
            fermoAvvisato_ = false;
        }
    }
}

void Game::impostaPersonaggiFumetti(bool attivi) {
    personaggiFumetti_ = attivi;
    fermoAvvisato_ = false;
    showManager_.impostaCoerente(attivi);
    if (attivi) {
        preparaPersonaggiFumetti();
    } else {
        ShowLayout lay = disegnoShow_.layout();
        const ShowLayout base{};
        lay.bolla = base.bolla; // la metrica di sempre
        lay.gianni = base.gianni;
        lay.gesu = base.gesu;
        disegnoShow_.setLayout(lay);
    }
}

void Game::preparaPersonaggiFumetti() {
    // Fumetto piccolo (Andrea 19/12): font mini 3x5 (celle 4x6), righe da 7 px,
    // come la bolla originale (96x24): 16 lettere = 71x20 px.
    ShowLayout lay = disegnoShow_.layout();
    lay.bolla.carattereLarghezza = FONT_MINI_W;
    lay.bolla.rigaAltezza = 7;
    lay.bolla.paddingX = 4;
    lay.bolla.paddingY = 3;
    lay.bolla.larghezzaMin = 32;
    lay.bolla.sopra = 4;
    // Posto e misura (Andrea 18/12, "troppo grande", "attorno al guidatore in
    // alto"): l'auto e' sempre al centro in basso (cx 160, tetto a ~186 px).
    // Gianni (46x44) salta fuori dal basso accanto al guidatore, a destra,
    // un po' sopra il tetto; Gesu' (32x48) scende dall'alto, al centro e piu'
    // in alto di Gianni, sopra l'auto.
    // Andrea 19/12 (giro 3): Gianni "spunta" nell'angolo in basso a destra,
    // per meta' fuori schermo, e non segue l'auto.
    lay.gianni.x = 268;
    lay.gianni.y = 200;
    lay.gianni.larghezza = 46;
    lay.gianni.altezza = 44;
    lay.gianni.entraDa = gameplay::DirezioneShow::Basso;
    lay.gianni.esceVerso = gameplay::DirezioneShow::Basso;
    // Andrea 19/12: "Gianni trema troppo quando appare": niente sway, solo
    // una leggera fluttuazione lenta.
    lay.gianni.swayAmp = 0;
    lay.gianni.bobAmp = 1;
    lay.gianni.bobPassoS = 0.16f;
    // Animazione (Andrea 19/12, spec v85c): Gianni sta fermo, aspira e poi
    // butta fuori la nuvola (una boccata per show, 0.32 s a posa); Gesu' cade
    // dall'alto e risale piano (v85c 64 e 60 frame a 50 Hz, qui in proporzione
    // allo show di 4.3 s).
    static const u8 SEQ_GIANNI[16] = {0, 1, 2, 3, 0, 1, 2, 3, 4, 5, 4, 5, 6, 7, 7, 3};
    lay.gianni.sequenza = SEQ_GIANNI;
    lay.gianni.sequenzaN = 16;
    lay.gesu.entraS = 1.0f;
    lay.gesu.esceS = 1.0f;
    lay.gesu.x = 160;
    // Andrea 19/12: Gesu' ancora piu' piccolo (24x36), al centro dello
    // schermo, scende dall'alto nel cielo sopra l'orizzonte, illuminato.
    lay.gesu.y = 118;
    lay.gesu.larghezza = 24;
    lay.gesu.altezza = 36;
    // UFO (Andrea 19/12, spec v85c): passa in alto da destra a sinistra e,
    // se arriva Gianni o Gesu', scappa in alto a sinistra (la fuga si vede).
    // E' un UFO "da vedere" a parte (ufoVisivo_): quello di ShowManager resta
    // com'e' (decide quando partono gli show), questo segue solo gli show
    // disegnati. Quando passa lo decide aggiornaSorpresaUfo (Andrea 29/12).
    {
        gameplay::UfoConfig u;
        u.periodo = 0.0f; // nessun calendario
        ufoVisivo_.setConfig(u);
    }
    // Pose disegnate da Andrea (una volta): senza file resta il cubetto.
    if (!posePersonaggiCercate_) {
        char nomeU[96];
        for (i32 k = 0; k < 2; ++k) {
            std::snprintf(nomeU, sizeof nomeU, "motore_nuovo/dati/sprite_raw/personaggi/ufo/frame_%02d.sglraw", (int)k);
            ufoFrame_[k] = caricaSpriteRaw(percorsoDati(nomeU));
        }
        spriteRapito_[0] = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/pubblico/rapito_fuma.sglraw"));
        spriteRapito_[1] = caricaSpriteRaw(percorsoDati("motore_nuovo/dati/sprite_raw/pubblico/rapito_su.sglraw"));
    }
    disegnoShow_.setLayout(lay);
    if (posePersonaggiCercate_) return;
    posePersonaggiCercate_ = true;
    char nome[96];
    for (i32 k = 0; k < 8; ++k) {
        std::snprintf(nome, sizeof nome, "motore_nuovo/dati/sprite_raw/personaggi/gianni/pose_%02d.sglraw", (int)k);
        poseGianni_[k] = caricaSpriteRaw(percorsoDati(nome));
    }
    for (i32 k = 0; k < 4; ++k) {
        std::snprintf(nome, sizeof nome, "motore_nuovo/dati/sprite_raw/personaggi/gesu/pose_%02d.sglraw", (int)k);
        poseGesu_[k] = caricaSpriteRaw(percorsoDati(nome));
    }
}

void Game::aggiornaSorpresaUfo(f32 dt, bool showVisto) {
    // Andrea 29/12: "deve essere un imprevisto accidentale durante la corsa,
    // inaspettato", "alle volte passa senza fare niente, ma molto raramente".
    // Niente orario: ogni volta che sta arrivando un gruppo di pubblico (incroci,
    // arrivo) si tira a sorte, 1 su UFO_CASO_SU. Il sorteggio mescola il seme con
    // la posizione dell'auto: due corse guidate diversamente non hanno l'UFO
    // negli stessi posti, ma con gli stessi tasti la corsa si ripete identica.
    // 1 passaggio su UFO_VUOTO_SU non rapisce nessuno.
    if (demo_ || arrivo_ || ufoFrame_[0].width <= 0) return;
    if (ufoVisivo_.attivo()) { ufoPausaS_ = UFO_PAUSA_S; return; }
    ufoPausaS_ -= dt;
    const bool pubblico = passoGiocatore_ * (f32)frequenzaHz_ >= UFO_V_MIN && pubblicoDavantiUfo();
    const bool nuovo = pubblico && !ufoPubblicoPrima_;
    ufoPubblicoPrima_ = pubblico;
    if (!nuovo || showVisto || (ufoPausaS_ > 0.0f && !ufoChiamato_)) return;
    Rng rnd(seed_ ^ 0x55464F21u ^ (u32)(i32)road_.playerZ * 0x9E3779B1u ^ (u32)(i32)(player_.x * 16.0f) * 0x85EBCA6Bu);
    rnd.next(); rnd.next();
    if (rnd.next(UFO_CASO_SU) != 0 && !ufoChiamato_) return;
    ufoPassaEBasta_ = rnd.next(UFO_VUOTO_SU) == 0;
    ufoChiamato_ = false;
    ufoBersaglio_ = BersaglioUfo{};
    ufoVisivo_.parti(ufoGaraS_);
}

bool Game::puntoBersaglioUfo(i32& gx, i32& gy, f32& scala) const {
    // Piede del gruppo bersaglio a schermo e sua scala (stessa proiezione degli sprite).
    const f32 giro = (f32)road_.totalLength();
    f32 z = ufoBersaglio_.z - road_.playerZ;
    if (giro > 0.0f && (z < 0.0f || z >= giro)) { z = std::fmod(z, giro); if (z < 0.0f) z += giro; }
    f32 sx, sy, proj;
    if (!ren_.puntoATerra(ufoBersaglio_.x, z, sx, sy, proj)) return false;
    gx = (i32)sx;
    gy = (i32)sy;
    scala = ufoBersaglio_.unita * proj;
    return gx >= 8 && gx < Framebuffer::WIDTH - 8 && gy > UFO_Y + 40 && gy < Framebuffer::HEIGHT;
}

bool Game::pubblicoDavantiUfo() const {
    // Un gruppo di pubblico (incroci, arrivo) che alla velocita' di adesso
    // arriva a tiro del raggio poco dopo l'entrata dell'UFO. Prima bastava
    // vederlo fra 25000 e 60000 unita': a tutta velocita' era gia' passato
    // quando l'UFO cominciava a cercare, e il passaggio restava vuoto.
    const f32 giro = (f32)road_.totalLength();
    const f32 v = std::max(1.0f, passoGiocatore_ * (f32)frequenzaHz_);
    auto davanti = [&](const std::vector<SpriteInstance>& gruppi) {
        for (const SpriteInstance& g : gruppi) {
            f32 z = g.worldZ - road_.playerZ;
            if (giro > 0.0f && (z < 0.0f || z >= giro)) { z = std::fmod(z, giro); if (z < 0.0f) z += giro; }
            const f32 fra = (z - UFO_TIRO) / v;
            if (fra > 1.2f && fra < 2.2f) return true;
        }
        return false;
    };
    return (pubblicoIncroci_ && davanti(pubblicoIncrocio_)) || davanti(folla_);
}

bool Game::cercaBersaglioUfo() {
    // Andrea 20/12 ("che prenda gente dal pubblico e non a caso"): fra i gruppi
    // di pubblico davanti (incroci e arrivo) il piu' vicino che resta in vista
    // abbastanza da vedersi bene (entro ~14000 unita').
    const f32 giro = (f32)road_.totalLength();
    const f32 v = std::max(1.0f, passoGiocatore_ * (f32)frequenzaHz_);
    const f32 zMin = std::max(2500.0f, v * 0.3f), zMax = std::max(zMin + 4000.0f, 14000.0f);
    f32 migliore = 1e30f;
    ufoBersaglio_.trovato = false;
    auto prova = [&](const std::vector<SpriteInstance>& gruppi, bool transenna) {
        for (const SpriteInstance& g : gruppi) {
            if (!g.sprite || g.sprite->height <= 0) continue;
            f32 z = g.worldZ - road_.playerZ;
            if (giro > 0.0f && (z < 0.0f || z >= giro)) { z = std::fmod(z, giro); if (z < 0.0f) z += giro; }
            if (z < zMin || z > zMax || z >= migliore) continue;
            f32 sx, sy, proj;
            if (!ren_.puntoATerra(g.worldX, z, sx, sy, proj) || sx < 24.0f || sx > (f32)Framebuffer::WIDTH - 24.0f) continue;
            migliore = z;
            ufoBersaglio_.trovato = true;
            ufoBersaglio_.x = g.worldX;
            ufoBersaglio_.z = g.worldZ;
            ufoBersaglio_.unita = Renderer::SPRITE_WORLD_PX * g.scale;
            ufoBersaglio_.transenna = transenna;
        }
    };
    if (pubblicoIncroci_) prova(pubblicoIncrocio_, false);
    if (!folla_.empty() && (arrivo_ || road_.playerZ > giro - zMax - FOLLA_PRIMA)) prova(folla_, true);
    return ufoBersaglio_.trovato;
}

void Game::disegnaRaggioUfo(i32 ux, i32 uy, i32 w, i32 h, f32 k, i32 gx, i32 gy, f32 scala) {
    // Chiave ufo_rapisce (Andrea 19/12, facoltativa, spenta di serie): a meta'
    // passaggio l'UFO accende un raggio traente e si porta su uno spettatore
    // del bordo strada, stile cartone animato (nessuno si fa male: sale e
    // sparisce nel disco). Solo disegno: la gara non cambia.
    // k = avanzamento del rapimento, 0..1.
    // Andrea 20/12: il raggio scende sul gruppo di pubblico scelto (gx, gy = a
    // terra, scala = pixel di schermo per pixel di sprite), non su un punto fisso.
    const i32 cx = ux + w / 2, top = uy + h - 2, terra = std::max(top + 6, gy);
    if (k < 0.08f || k > 0.92f) return; // il raggio si accende in picchiata
    // Raggio: trapezio a retino che schiarisce verso il verde acqua.
    for (i32 y = top; y < terra; ++y) {
        if (y < 0 || y >= Framebuffer::HEIGHT) continue;
        const i32 mezza = 4 + ((y - top) * 10) / std::max(1, terra - top);
        const i32 cy = cx + ((gx - cx) * (y - top)) / std::max(1, terra - top);
        for (i32 x = cy - mezza; x <= cy + mezza; ++x) {
            if (x < 0 || x >= Framebuffer::WIDTH || ((x + y + (i32)(ufoGaraS_ * 20.0f)) & 1)) continue;
            if (!ren_.cieloVisibile(x, y)) continue; // in galleria come l'UFO
            u32* p = fb_.data() + (size_t)y * Framebuffer::WIDTH + (size_t)x;
            const u32 c = *p;
            const u32 r = (c >> 16) & 0xFF, g = (c >> 8) & 0xFF, b = c & 0xFF;
            *p = 0xFF000000u | ((r + (160 - std::min(r, 160u)) / 2) << 16) |
                 ((g + (255 - g) / 2) << 8) | (b + (230 - std::min(b, 230u)) / 2);
        }
    }
    // Spettatore (Andrea 19/12): uno del pubblico col cappellino a strisce
    // rosso/giallo/verde che si sta fumando una canna; prima sta a terra e
    // fuma, poi zac: il raggio lo tira su e sparisce dallo sportello.
    // Andrea 29/12 ("deve essere compatibile con il pubblico disegnato"): e' uno
    // sprite della stessa mano (pubblico/rapito_fuma e rapito_su, disegnati da
    // disegna_pubblico.py), con i piedi per terra nel gruppo e la sua stessa
    // scala; salendo viene verso di noi e cresce, cosi' si vede chi e'.
    const f32 sale = k < 0.2f ? 0.0f : (k - 0.2f) / 0.8f;
    const Sprite& s = spriteRapito_[sale > 0.0f ? 1 : 0];
    if (s.width <= 0 || s.palette.empty()) return;
    const f32 grande = scala + (std::max(scala, RAPITO_SCALA_SU) - scala) * std::min(1.0f, sale * 3.0f);
    const i32 pw = std::max(1, (i32)((f32)s.width * grande)), ph = std::max(1, (i32)((f32)s.height * grande));
    const i32 posto = gx + (i32)(RAPITO_POSTO_PX * scala); // il posto libero fra gli altri
    const i32 dondola = sale > 0.0f ? ((((i32)(ufoGaraS_ / 0.12f)) & 1) ? 1 : -1) : 0;
    const i32 px = posto + (i32)((f32)(cx - posto) * sale) - pw / 2 + dondola;
    const i32 py = gy - ph - (i32)((f32)(gy - ph - top) * sale);
    // All'arrivo sta dietro la transenna: sotto il corrimano non si vede.
    const i32 yMax = std::min(Framebuffer::HEIGHT, ufoBersaglio_.transenna ? gy - (i32)(TRANSENNA_PX * scala) : gy);
    const auto pixel = [&](i32 x, i32 y) -> u8 {
        if (x < 0 || y < 0 || x >= pw || y >= ph) return 0;
        return s.pixels[(size_t)(y * s.height / ph) * (size_t)s.width + (size_t)(x * s.width / pw)];
    };
    for (i32 y = -1; y < ph; ++y) {
        const i32 yy = py + y;
        if (yy <= top || yy < 0 || yy >= yMax) continue; // dentro il disco non si vede
        for (i32 x = -1; x < pw; ++x) {
            const i32 xx = px + x;
            if (xx < 0 || xx >= Framebuffer::WIDTH) continue;
            const u8 c = pixel(x, y);
            // Filo scuro a sinistra e sopra, come fra le persone del pubblico.
            if (!c && !pixel(x + 1, y) && !pixel(x, y + 1)) continue;
            if (ren_.cieloVisibile(xx, yy))
                fb_.put(xx, yy, c ? s.palette[(size_t)c % s.palette.size()] : 0xFF000034u);
        }
    }
    if (sale == 0.0f) {
        // Fumo che sale dalla canna (3 sbuffi), grigio chiaro della palette comune.
        for (i32 i = 0; i < 3; ++i) {
            const f32 f = std::fmod(ufoGaraS_ * 1.5f + (f32)i / 3.0f, 1.0f);
            const i32 sx = px + (i32)(2.0f * std::sin(f * 6.0f)), sy = py + ph / 3 - (i32)(f * 10.0f);
            if (sx >= 0 && sx < Framebuffer::WIDTH && sy >= 0 && sy < Framebuffer::HEIGHT && ren_.cieloVisibile(sx, sy))
                fb_.put(sx, sy, 0xFFBDC1CAu);
        }
    }
}

void Game::disegnaUfo() {
    // UFO dei personaggi (spec v85c): solo in gara vera, mai una frase. Senza
    // i fotogrammi (sprite_raw/personaggi/ufo/) non si disegna niente.
    const gameplay::DatiUfo& u = ufoVisivo_.dati();
    if (!u.attivo || ufoFrame_[0].width <= 0) return;
    if (demo_ || !scenaStrada() || fasi_.attuale() != FaseId::Gara) return;
    const i32 w = ufoFrame_[0].width;
    const i32 xIn = Framebuffer::WIDTH, xOut = -w; // da appena fuori a destra a appena fuori a sinistra
    i32 ux, uy;
    if (u.fuga) {
        // v85c: arriva uno show -> per 24 frame sale e scappa a sinistra accelerando.
        const f32 t = u.tFugaS;
        ux = xIn + (i32)((f32)(xOut - xIn) * u.progressoFuga0) - (i32)(UFO_FUGA_ACCEL * t * t);
        uy = UFO_Y - (i32)(UFO_FUGA_SALITA * t);
    } else {
        // Andrea 20/12 ("che prenda gente dal pubblico e non a caso"): durante
        // il passaggio l'UFO aspetta un gruppo di pubblico vero davanti
        // (incroci, arrivo); quando lo trova rapisce, con un suo tempo.
        // Nessun pubblico nel passaggio = passaggio normale.
        BersaglioUfo& bu = ufoBersaglio_;
        if (u.progresso < RAPIMENTO_CERCA_DA) bu = BersaglioUfo{}; // nuovo passaggio
        else if (ufoRapisce_ && !ufoPassaEBasta_ && !bu.fatto && !bu.attivo && u.progresso < RAPIMENTO_CERCA_A && cercaBersaglioUfo()) {
            bu.attivo = true;
            bu.t0 = ufoGaraS_;
        }
        ux = xIn + (i32)((f32)(xOut - xIn) * u.progresso);
        uy = UFO_Y + (i32)u.yOffset;
        if (bu.attivo) {
            const f32 k = (ufoGaraS_ - bu.t0) / RAPIMENTO_S;
            if (k >= 1.0f) {
                bu.attivo = false;
                bu.fatto = true;
            } else {
                // Segue il gruppo a schermo finche' si vede (si avvicina e si
                // sposta di lato); quando esce di vista il punto resta fermo.
                // Se sparisce prima della presa, niente rapimento.
                i32 gx, gy;
                f32 sc;
                if (puntoBersaglioUfo(gx, gy, sc)) { bu.presaX = gx; bu.presaY = gy; bu.scala = std::min(sc, RAPITO_SCALA_MAX); bu.preso = true; }
                else if (!bu.preso) { bu.attivo = false; bu.fatto = true; }
                if (bu.attivo) {
                    // Si porta sopra il gruppo, scende in picchiata, poi riprende la rotta.
                    const f32 sv = std::sin(3.1415926f * k);
                    const f32 b = std::min(1.0f, 1.6f * sv);
                    ux += (i32)((f32)(bu.presaX - w / 2 - ux) * b);
                    uy += (i32)(UFO_PICCHIATA_PX * sv * sv + 0.5f);
                }
            }
        }
    }
    const bool rapisce = !u.fuga && ufoBersaglio_.attivo;
    const f32 kRapisce = rapisce ? (ufoGaraS_ - ufoBersaglio_.t0) / RAPIMENTO_S : 0.0f;
    if (rapisce) disegnaRaggioUfo(ux, uy, w, ufoFrame_[0].height, kRapisce, ufoBersaglio_.presaX, ufoBersaglio_.presaY, ufoBersaglio_.scala);
    // 2 fotogrammi alternati ogni 8 frame a 50 Hz (0.16 s); in fuga piu' veloci,
    // e mentre rapisce le luci lampeggiano di corsa.
    const f32 passo = u.fuga ? 0.08f : (rapisce ? 0.05f : 0.16f);
    const i32 k = ufoFrame_[1].width > 0 ? ((i32)(ufoGaraS_ / passo) & 1) : 0;
    const Sprite& s = ufoFrame_[k];
    if (s.palette.empty()) return;
    const size_t palN = s.palette.size();
    for (i32 y = 0; y < s.height; ++y) {
        const i32 py = uy + y;
        if (py < 0 || py >= Framebuffer::HEIGHT) continue;
        const u8* src = s.pixels.data() + (size_t)y * (size_t)s.width;
        for (i32 x = 0; x < s.width; ++x) {
            const i32 pxx = ux + x;
            if (src[x] == 0 || pxx < 0 || pxx >= Framebuffer::WIDTH) continue;
            // Andrea 19/12: in galleria il cielo (e l'UFO) si vede solo dalla bocca d'uscita.
            if (!ren_.cieloVisibile(pxx, py)) continue;
            fb_.put(pxx, py, s.palette[(size_t)src[x] % palN]);
        }
    }
    if (rapisce) {
        // Sportello sotto il disco (Andrea 19/12): mentre rapisce si apre e
        // dentro c'e' luce; lo sportello pende di lato.
        const f32 k = kRapisce;
        if (k >= 0.08f && k <= 0.92f) {
            const i32 hx = ux + s.width / 2 - 4, hy = uy + s.height - 2;
            fb_.fillRect(std::max(0, hx), std::max(0, hy), std::min(Framebuffer::WIDTH - 1, hx + 7),
                         std::min(Framebuffer::HEIGHT - 1, hy + 1), 0xFFE8FFF0u);
            for (i32 i = 0; i < 4; ++i)
                if (hx - 1 - i >= 0 && hx - 1 - i < Framebuffer::WIDTH && hy + 1 + i < Framebuffer::HEIGHT && hy + 1 + i >= 0)
                    fb_.put(hx - 1 - i, hy + 1 + i, 0xFF004824u);
        }
    }
    ufoX_ = ux;
    ufoDisegnato_ = true;
}

bool Game::disegnaShowPersonaggi() {
    // Solo in gara vera (non demo). Gli show periodici (ogni ~4 s) solo con
    // l'escalation almeno a 1, cioe' dopo errori ripetuti.
    const gameplay::ScenaShow& sc = disegnoShow_.scena();
    if (!sc.personaggioVisibile) return false;
    if (sc.origine == gameplay::OrigineShow::Periodico && !periodicoDisegnabile_) return false;
    if (demo_ || !scenaStrada() || fasi_.attuale() != FaseId::Gara) return false;
    const Sprite* posa = nullptr;
    if (sc.personaggio == gameplay::Personaggio::Gesu) {
        if (sc.pose < 4 && poseGesu_[sc.pose].width > 0) posa = &poseGesu_[sc.pose];
    } else if (sc.pose < 8 && poseGianni_[sc.pose].width > 0) {
        posa = &poseGianni_[sc.pose];
    }
    // Accanto all'auto (Andrea 18/12): il layout e' pensato con l'auto al
    // centro (x 160); se l'auto e' spostata, personaggio e fumetto la seguono.
    gameplay::ScenaShow vicino = sc;
    // Gesu' resta al centro (Andrea 19/12).
    // Giro 3: anche Gianni resta fermo nel suo angolo.
    const i32 dx = 0;
    vicino.persX += dx;
    vicino.codaX += dx;
    vicino.bollaX = std::clamp(sc.bollaX + dx, 4, std::max(4, Framebuffer::WIDTH - 4 - sc.bollaW));
    disegnaScenaPersonaggi(ren_, fb_, vicino, posa);
    return true;
}

void Game::aggiornaSalto(f32 dt) {
    // Velocita' verticale della strada sotto l'auto (unita'/s): in cima a un
    // dosso cala di colpo. A terra l'auto la segue; in volo segue la gravita'.
    const f32 quota = road_.quotaAt(road_.playerZ);
    const f32 vStrada = (quota - saltoQuotaPrec_) / dt;
    const bool primoPasso = saltoQuotaPrec_ < -1e8f;
    saltoQuotaPrec_ = quota;
    // Tappa nuova o giro del tracciato: la quota salta, non e' un dosso.
    if (primoPasso || std::abs(vStrada) > SALTO_V_DISCONTINUITA) {
        saltoVStradaPrec_ = 0.0f;
        return;
    }
    const bool puoVolare = !player_.offroad && !playerFlipping_ && !playerBump_ && !arrivo_ &&
        player_.speed >= SALTO_SOGLIA_V * player_.maxSpeed();
    if (saltoAltezza_ <= 0.0f) {
        // Cresta: la strada "cade" piu' in fretta della gravita' -> decollo.
        if (puoVolare && (vStrada - saltoVStradaPrec_) / dt < -SALTO_GRAVITA) {
            saltoVY_ = saltoVStradaPrec_;
            saltoAltezza_ = 0.001f;
        }
    } else {
        saltoVY_ -= SALTO_GRAVITA * dt;
        saltoAltezza_ += (saltoVY_ - vStrada) * dt;
        saltoMaxAltezza_ = std::max(saltoMaxAltezza_, saltoAltezza_);
        if (saltoAltezza_ <= 0.0f || playerFlipping_) { // atterraggio
            saltoAltezza_ = 0.0f;
            if (!playerFlipping_) {
                atterraggioS_ = 0.0f;
                forzaAtterraggio_ = std::min(1.0f, saltoMaxAltezza_ * SALTO_PX_PER_UNITA / SALTO_MAX_PX);
            }
            saltoMaxAltezza_ = 0.0f;
        }
    }
    saltoVStradaPrec_ = vStrada;
}

void Game::caricaSpriteFolla() {
    static const char* NOMI[4] = {"pubblico_a_giu", "pubblico_a_su", "pubblico_b_giu", "pubblico_b_su"};
    for (i32 i = 0; i < 4; ++i)
        spriteFolla_[(size_t)i] = caricaSpriteRaw(percorsoDati(std::string("motore_nuovo/dati/sprite_raw/pubblico/") + NOMI[i] + ".sglraw"));
    if (spriteFolla_[0].width == 0) std::printf("arrivo: raw del pubblico mancanti (png_a_raw.py)\n");
}

void Game::preparaArrivo() {
    // Tappa d'arrivo (senza bivio): linea a scacchi dove il tracciato finisce
    // e pubblico ai due lati, prima e dopo la linea.
    folla_.clear();
    const bool arrivoQui = gara_ && !tappaConBivio(tappaId_);
    ren_.setLineaArrivo(arrivoQui);
    if (!arrivoQui) return;
    if (spriteFolla_[0].width == 0) caricaSpriteFolla();
    if (spriteFolla_[0].width == 0) return;
    const f32 giro = (f32)road_.totalLength();
    const f32 scala = scalaPubblico(spriteFolla_[0]);
    const f32 metaGruppo = 0.5f * (f32)spriteFolla_[0].width * Renderer::SPRITE_WORLD_PX * scala;
    auto fila = [&](f32 da, f32 a) {
        for (f32 z = da; z < a; z += FOLLA_PASSO) {
            const f32 bordo = Road::ROAD_HALF_WORLD * road_.larghezzaAt(z) + 150.0f + metaGruppo;
            for (f32 lato : {-1.0f, 1.0f}) {
                SpriteInstance s;
                s.worldZ = z;
                s.worldX = lato * bordo;
                s.scale = scala;
                s.sprite = &spriteFolla_[0];
                folla_.push_back(s);
            }
        }
    };
    fila(std::max(0.0f, giro - FOLLA_PRIMA), giro);
    fila(0.0f, std::min(FOLLA_DOPO, giro - FOLLA_PRIMA));
    std::sort(folla_.begin(), folla_.end(),
              [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
}

void Game::frenataArrivo(f32 dt) {
    // Dopo il traguardo l'auto frena da sola fino a fermarsi (stop accesi,
    // fumo e scodata in render()); da ferma conta i secondi per i risultati.
    arrivoS_ += dt;
    player_.speed = std::max(0.0f, player_.speed - player_.maxSpeed() / FRENATA_ARRIVO_S * dt);
    if (player_.speed <= 0.0f) fermoS_ = fermoS_ < 0.0f ? 0.0f : fermoS_ + dt;
}

void Game::preparaPartenza() {
    // Partenza cinematografica (Andrea 08/11). Solo se il runner/core l'ha
    // accesa: i gate e le prove partono subito come prima.
    supporto_.clear();
    contoPrec_ = -1;
    partenzaT_ = partenzaAbilitata_ ? 0.0f : -1.0f;
    if (!partenzaAbilitata_) return;
    if (spriteSupporto_[0].width == 0) {
        static const char* NOMI[6] = {"supporto_a_relax", "supporto_a_parla", "supporto_a_esulta",
                                      "supporto_b_relax", "supporto_b_parla", "supporto_b_esulta"};
        for (i32 i = 0; i < 6; ++i)
            spriteSupporto_[(size_t)i] = caricaSpriteRaw(percorsoDati(std::string("motore_nuovo/dati/sprite_raw/pubblico/") + NOMI[i] + ".sglraw"));
        if (spriteSupporto_[0].width == 0) std::printf("partenza: raw dei gruppi di supporto mancanti (png_a_raw.py)\n");
    }
    if (spriteSupporto_[0].width == 0) return;
    const f32 scala = scalaPubblico(spriteSupporto_[0]);
    const f32 metaGruppo = 0.5f * (f32)spriteSupporto_[0].width * Renderer::SPRITE_WORLD_PX * scala;
    Rng rnd(seed_ ^ 0x53555050u);
    i32 n = 0;
    for (f32 z = SUPPORTO_DA_Z; z < SUPPORTO_A_Z; z += SUPPORTO_PASSO) {
        for (f32 lato : {-1.0f, 1.0f}) {
            // Capannelli sparsi: non tutti alla stessa distanza dalla strada,
            // ogni tanto un buco, mai sopra la carreggiata.
            if (rnd.next(5) == 0) continue;
            SpriteInstance s;
            s.worldZ = z + (f32)rnd.next(400);
            s.worldX = lato * (Road::ROAD_HALF_WORLD * road_.larghezzaAt(s.worldZ) + 150.0f + metaGruppo + (f32)rnd.next(350));
            s.scale = scala;
            s.sprite = &spriteSupporto_[(size_t)((n % 2) * 3)];
            supporto_.push_back(s);
            ++n;
        }
    }
    std::sort(supporto_.begin(), supporto_.end(),
              [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; });
}

void Game::avviaLancio(f32 giri) {
    // Spunto del giocatore allo START (Andrea 11/11), dai giri tenuti in griglia.
    lancioS_ = 0.0f;
    pattinamento_ = 0.0f;
    lancioPresa_ = 1.0f;
    if (giri >= GIRI_LIMITATORE) {
        pattinamento_ = 1.0f; // gas a fondo: le ruote girano a vuoto, fumo e stridio
    } else if (giri > GIRI_BUONI_MAX) {
        pattinamento_ = 0.3f + 0.4f * (giri - GIRI_BUONI_MAX) / (GIRI_LIMITATORE - GIRI_BUONI_MAX);
    } else if (giri >= GIRI_BUONI_MIN) {
        // Partenza pulita: perfetta a GIRI_PERFETTI, appena meno ai bordi.
        const f32 scarto = std::abs(giri - GIRI_PERFETTI) / (GIRI_BUONI_MAX - GIRI_PERFETTI);
        lancioPresa_ = 1.0f - 0.2f * std::min(1.0f, scarto);
    } else {
        lancioPresa_ = 0.35f + 0.35f * giri / GIRI_BUONI_MIN; // motore seduto: parte piano
    }
}

void Game::aggiornaPartenza(f32 dt) {
    if (partenzaT_ < 0.0f) return;
    partenzaT_ += dt;
    const i32 conto = contoPartenza(partenzaT_);
    if (conto != contoPrec_ && conto >= 0) {
        mixer_.suonaBip(conto == 0); // 3, 2, 1: bip; START: bip acuto
    }
    contoPrec_ = conto;
    // Finita la festa dello START i gruppi tornano a chiacchierare: il tempo
    // smette di crescere (resta oltre la fine, nessun effetto).
    if (partenzaT_ > PARTENZA_FINE_S + SUPPORTO_ESULTA_S + 1.0f) partenzaT_ = PARTENZA_FINE_S + SUPPORTO_ESULTA_S + 1.0f;
}

f32 Game::passoFonte(i32 fonte) const {
    if (fonte >= 0) return fonte < RIVALI ? rivali_[fonte].passo : 0.0f;
    const i32 k = -1 - fonte;
    return k < TRAFFICO ? traffico_[k].passo : 0.0f;
}

void Game::scansaDaDietro(i32 fonte, f32 worldZ, f32 dx) {
    // Andrea 19/12: chi e' ancora dietro la carrozzeria del giocatore (non a
    // schermo) si sposta di lato fino a non toccare e non lo supera finche'
    // non e' libero. Nessun effetto sul giocatore.
    const f32 lato = dx >= 0.0f ? 1.0f : -1.0f;
    const f32 manca = URTO_LARGHEZZA - std::abs(dx);
    if (manca <= 0.0f) return;
    const f32 f = std::max(0.5f, road_.carreggiate(worldZ, latoBivio_).fattore);
    if (fonte >= 0 && fonte < RIVALI) {
        Rivale& r = rivali_[fonte];
        const f32 xPrimaFrame = r.x;
        r.x += lato * manca / f;
        limitaSaltoLatoRivale(r, xPrimaFrame); // V53 D3: niente teletrasporto laterale
        r.xObiettivo = r.x;
        r.passo = std::min(r.passo, passoGiocatore_ * (f32)frequenzaHz_);
    } else if (fonte < 0 && -1 - fonte < TRAFFICO) {
        Veicolo& v = traffico_[-1 - fonte];
        v.x += lato * manca / f;
    }
}

void Game::urto(i32 fonte, f32 dx, bool tamponamento) {
    // In griglia nessun urto (Andrea 10/11): l'auto resta ferma fino allo START.
    if (inPartenza()) return;
    // Due urti diversi (Andrea 29/10). Traffico (guidatori qualunque): botta
    // forte, l'auto rimbalza di lato, sobbalza e il veicolo suona il clacson.
    // Rivale (pilota): sportellata, si perde poco e l'altro viene spostato.
    const bool traffico = fonte < 0;
    const f32 xRel = player_.x - player_.centroCorsia;
    const f32 lato = dx > 1.0f ? -1.0f : (dx < -1.0f ? 1.0f : (xRel > 0.0f ? -1.0f : 1.0f));
    playerBump_ = true;
    playerBumpTimer_ = bumpDurataS_;
    playerBumpSpintaX_ = lato * (traffico ? URTO_SPINTA_TRAFFICO : URTO_SPINTA_RIVALE);
    const f32 scala = ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST * player_.speed / player_.maxSpeed());
    const f32 vAuto = passoFonte(fonte) / scala; // velocita' dell'altra auto in unita' del giocatore
    const bool nuovo = urtiRivali_ && !traffico; // urti_rivali: velocita', spinta e danni in game/urti_rivali.cpp
    if (nuovo)
        urtoRivale(fonte, lato, tamponamento, scala);
    else if (tamponamento)
        player_.speed = std::min(player_.speed, vAuto * (traffico ? URTO_TRAFFICO_DOPO : URTO_RIVALE_DOPO));
    else
        player_.speed *= traffico ? 0.85f : bumpRallentaFattore_;
    player_.speed = std::max(player_.speed, 0.1f * player_.maxSpeed()); // mai fermi del tutto
    if (traffico) {
        Veicolo& v = traffico_[-1 - fonte];
        v.x = std::clamp(v.x - lato * 260.0f, -RIVALE_X_MAX * 2.5f, RIVALE_X_MAX * 2.5f);
    } else if (!nuovo) {
        Rivale& r = rivali_[fonte];
        // Piu' lo scarto del giocatore e' veloce, piu' il rivale viene spostato (11/11 sera).
        const f32 forza = tamponamento ? 1.0f
            : 1.0f + SPORTELLATA_FORZA_EXTRA * std::min(1.0f, std::abs(player_.vLat) / 1000.0f);
        const f32 xPrimaUrto = r.x;
        r.x = std::clamp(r.x - lato * 160.0f * forza, -RIVALE_X_MAX, RIVALE_X_MAX);
        limitaSaltoLatoRivale(r, xPrimaUrto); // V53 D3: niente teletrasporto laterale
        r.xObiettivo = std::clamp(r.x - lato * 200.0f * forza, -RIVALE_X_MAX, RIVALE_X_MAX);
        r.passo *= tamponamento ? 1.03f : 0.92f; // spinto avanti, o sbandata di fianco
        // MIG1 D2: sportellata efficace - il rivale sbanda e si riprende in ~5 s.
        if (!tamponamento) r.sbandataS = 5.0f;
        // MIG1 D3: il rivale vendicativo, se colpito, cerca il giocatore.
        if (!tamponamento && r.carattere == RIV_CAR_VENDICATIVO) r.vendettaS = 8.0f;
        if (effettiRivali_) segnaScintilleRivale(fonte, tamponamento ? 0 : (i32)lato); // V49: scintille sul rivale
        if (rivaleFuori_ && !tamponamento) provaRivaleFuori(fonte, lato);               // V49: spinto fuori = incidente
    }
    ++urtiGara_;
    danneggiaGiocatore();
    segnaBotta(tamponamento ? 0 : -(i32)lato); // lato e' la spinta: la botta arriva dall'altra parte
    urtoTraffico_ = traffico;
    urtoEffettoDurataS_ = traffico ? URTO_EFFETTO_TRAFFICO_S : URTO_EFFETTO_RIVALE_S;
    urtoEffettoS_ = urtoEffettoDurataS_;
    mixer_.suonaUrto(traffico);
    if (!traffico && !nuovo) {
        // Il rivale si ricorda le botte: un po' piu' lento a ognuna, KO alla 4a.
        Rivale& r = rivali_[fonte];
        ++r.urti;
        if (r.urti < RIVALE_KO_URTI) r.passoMax *= 1.0f - RIVALE_DANNO;
        else if (r.koS <= 0.0f) {
            r.koS = RIVALE_KO_S;
            r.passo *= 0.3f;
            r.xObiettivo = r.x < 0.0f ? -RIVALE_X_MAX : RIVALE_X_MAX; // si fa da parte
        }
        r.segnalinoS = std::max(r.segnalinoS, SEGNALINO_DURATA_S);
    }
    if (!tamponamento) urtoDiFianco();
    // Troppe sportellate di fila: l'auto vola via (Andrea 06/11 sera).
    colpiMemoria_ += traffico ? 1.5f : 1.0f;
    if (colpiMemoria_ >= COLPI_INCIDENTE && player_.speed >= COLPI_V_MIN * player_.maxSpeed() && !arrivo_) {
        colpiMemoria_ = 0.0f;
        playerBump_ = false;
        ribalta();
    }
}

void Game::abbattiPali(f32 zPrima) {
    // Paletti bianchi del bordo (Renderer::drawRoadsideMarkers, uno ogni
    // PALO_PASSO): con l'auto oltre PALO_X dal centro corsia, ogni paletto
    // passato viene abbattuto e vola via di lato. Si perde un poco.
    const f32 z = road_.playerZ + PALO_AUTO_Z; // all'altezza dell'auto
    // V49 uscita_ponte: sulla discesa sopra spiaggia e prato i paletti ci sono
    // (Renderer::drawRoadsideMarkers), tranne dal lato della barriera.
    const i32 iUscita = uscitaPonte_ ? road_.indiceSegmento(z) : -1;
    const bool discesa = iUscita >= 0 && uscitaPonteA(uscitaSeg_, iUscita) == USCITA_TERRA;
    if (playerFlipping_ || arrivo_ || (road_.sospesoAt(z) && !discesa) || road_.galleriaAt(z) ||
        std::fabs(road_.incrocioD(z)) < Road::INCROCIO_ZONA ||
        (road_.bivioAttivo() && z >= road_.bivioInizioZ() && (latoBivio_ == 0 || z < road_.bivioPalettiZ())) ||
        (road_.bivioAttivo() && z >= (f32)road_.totalLength())) return;
    const f32 xRel = player_.x - player_.centroCorsia;
    const bool aperto = bordoAperto(z);
    if (aperto) {
        if (!toccaFilaPaletti(xRel > 0.0f ? 1 : -1)) return; // urti_bordo: dove si vedono, e non da oltre la fila
    } else if (std::abs(xRel) < PALO_X * std::max(1.0f, player_.larghezzaCorsia)) return;
    if (discesa && latoBarrieraUscita(road_, uscitaSeg_, iUscita) == (xRel > 0.0f ? 1 : -1)) return;
    zPrima += PALO_AUTO_Z;
    if (z <= zPrima) return;
    const i32 nPrima = (i32)std::floor(zPrima / PALO_PASSO), nOra = (i32)std::floor(z / PALO_PASSO);
    if (nOra <= nPrima) return;
    // V49 pali_variabili (Andrea 13/12): si abbatte solo un posto che ha il
    // paletto, la stessa regola del disegno (road/paletti_variabili.h).
    // Spenta: il posto nOra come sempre.
    i32 nPalo = nOra;
    if (paliVariabili_) {
        nPalo = nPrima;
        for (i32 n = nOra; n > nPrima && n > nOra - 4; --n)
            if (palettoPresente(road_, n)) { nPalo = n; break; }
        if (nPalo == nPrima) return;
    }
    for (Detrito& d : detriti_) {
        if (d.t >= 0.0f) continue;
        // MIG1 D1: coordinate mondo. Il paletto parte dal bordo carrozzabile
        // dove stava in piedi e atterra sull'erba piu' fuori, z della sua
        // bocchetta (nOra * PALO_PASSO) resta fissa: scorre via con la strada.
        const f32 bordo = Road::ROAD_HALF_WORLD * std::max(1.0f, player_.larghezzaCorsia);
        d.t = 0.0f;
        d.lato = xRel > 0.0f ? 1 : -1;
        d.v = player_.speed / player_.maxSpeed();
        d.z = (f32)nPalo * PALO_PASSO;
        d.x0 = d.lato * (bordo + 40.0f);
        d.x1 = d.lato * (bordo + 480.0f);
        break;
    }
    if (aperto) urtoPaletto(); // frena finche' dura l'urto, non di colpo
    else player_.speed *= 0.97f;
    if (playerFlipping_) return;
    rientroS_ = 0.0f; // piccolo sobbalzo, niente scodata: l'auto resta dritta
    mixer_.scuotiMusica(Mixer::URTO_FORZA_LEGGERO); // la musica reagisce come prima
    mixer_.suonaPaletto(); // solo il palo (Andrea 31/12): la botta tra auto copriva il metallo
}

void Game::segnaBotta(i32 lato) {
    // Ogni botta lascia un segno sull'auto (fino a DanniAuto::DANNI_MAX) e fa
    // partire scintille e lampo dal lato colpito.
    dallUrtoS_ = 0.0f;
    latoUrto_ = lato;
}

void Game::toccaCiglio() {
    ++toccateCiglio_;
    urtoDiFianco();
    const i32 lato = player_.x - player_.centroCorsia > 0.0f ? 1 : -1;
    segnaBotta(lato);
    const bool pali = bordoAperto(road_.playerZ + PALO_AUTO_Z); // urti_bordo: qui si tocca solo un paletto
    if (pali && palettiGraduali_ ? terzoTocco() : ciglioMemoriaS_ > 0.0f && player_.speed >= ciglioCrashVelocita_ * player_.maxSpeed()) {
        // Secondo tocco mentre si ricorda il primo, e si va ancora forte: incidente.
        ciglioMemoriaS_ = 0.0f;
        ribalta();
        return;
    }
    // Primo tocco (o abbastanza piano): botta secca e si perde velocita';
    // nessuna scritta (Andrea 29/10): bastano sobbalzo, scintille e ammaccatura.
    if (!pali) player_.speed *= ciglioRallenta_; // urti_bordo: rallenta urtoPaletto
    // Rimbalzo verso la strada (Andrea 18/11): la ruota sbatte sul cordolo e
    // l'auto torna dentro, con un sobbalzo; non resta a strisciare nell'erba.
    // curve_impegnative (Andrea 30/12): fuori da una curva senza sterzare l'auto
    // non torna dentro da sola, finisce nell'erba.
    const bool fuoriDaSciolto = curveImpegnative_ && sciolto_ > 0.5f && road_.curvaAt(player_.z) * (f32)lato < 0.0f;
    if (!fuoriDaSciolto && !rimbalzoLeggero(lato)) { // urti_bordo: leggero, poi rientra piano
        player_.smorzaLaterale(0.0f);
        player_.vSpinta = -(f32)lato * CIGLIO_RIMBALZO * std::min(1.0f, player_.speed / (0.5f * player_.maxSpeed()));
        player_.vLat = player_.vSterzo + player_.vSpinta;
    }
    rientroS_ = 0.0f;
    centrifuga_ = 0.0f;
    urtoTraffico_ = false;
    // V51 U4a urti_leggibili: il ciglio non e' una botta con un'auto.
    if (!urtiLeggibili_) {
        urtoEffettoDurataS_ = URTO_EFFETTO_RIVALE_S;
        urtoEffettoS_ = urtoEffettoDurataS_;
        mixer_.suonaUrto(false);
    }
    ciglioMemoriaS_ = ciglioMemoriaDurataS_;
}

void Game::liberaRipartenza() {
    // Si riparte da fermi al centro della corsia: chi e' proprio li' davanti
    // (o di fianco) si sposta, cosi' la ripartenza non finisce in un'altra
    // botta appena tocchi il gas (Andrea 29/10: rientro senza errori strani).
    const f32 xRel = player_.x - player_.centroCorsia;
    for (Veicolo& v : traffico_) {
        const f32 dz = v.z - road_.playerZ;
        if (v.attivo && dz > Game::URTO_Z_MIN - 400.0f && dz < Game::URTO_Z_MAX + 3000.0f &&
            std::abs(v.x - player_.x) < URTO_LARGHEZZA + 200.0f)
            v.z = road_.playerZ + Game::URTO_Z_MAX + 4000.0f;
    }
    const f32 mio = progressoTappePrecedenti_ + player_.z;
    const i32 tappaGiocatore = indiceTappa(tappaId_);
    for (Rivale& r : rivali_) {
        // RIV punto 1: solo i rivali che stanno sulla tappa del giocatore.
        if (r.tempoArrivoS >= 0.0f || r.passoPercorso >= r.nPercorso ||
            r.percorso[r.passoPercorso] != tappaGiocatore) continue;
        const f32 dz = biviRealistici_ ? r.progressoTappa - player_.z : r.progresso - mio;
        if (dz > Game::URTO_Z_MIN - 400.0f && dz < Game::URTO_Z_MAX + 1500.0f && std::abs(r.x - xRel) < URTO_LARGHEZZA + 100.0f) {
            if (rivaliAttenti_) {
                // V53 D3: niente teletrasporto, scivola fuori in pochi frame.
                const f32 latoSicuro = (r.x >= xRel) ? 1.0f : -1.0f;
                const f32 destinazione = std::clamp(xRel + latoSicuro * (URTO_LARGHEZZA + 180.0f), -RIVALE_X_MAX, RIVALE_X_MAX);
                r.xObiettivo = destinazione;
                const f32 ddx = destinazione - r.x;
                r.x = r.x + (ddx > 0.0f ? std::min(ddx, 60.0f) : std::max(ddx, -60.0f));
            } else {
                r.x = r.xObiettivo = xRel <= 0.0f ? 450.0f : -450.0f;
            }
        }
    }
}

void Game::ribalta() {
    showManager_.crash();
    playerFlipping_ = true;
    playerFlipFrame_ = 0;
    playerXIncidente_ = player_.x;
    ribaltaVerso_ = player_.x < player_.centroCorsia ? -1.0f : 1.0f;
    player_.speed = 0.0f;
    offroadFrames_ = 0;
    // V49 botto_incidente: ogni incidente ha la sua botta. Prima il cartellone
    // preso forte, il fuori strada lungo e il secondo tocco del ciglio erano
    // muti (solo radio che si ferma), mentre il cartellone preso piano suonava.
    if (bottoIncidente_ && !mixer_.urtoInCorso()) mixer_.suonaUrto(false);
    mixer_.scuotiMusica(Mixer::URTO_FORZA_INCIDENTE); // la radio quasi si ferma (Andrea 07/11)
}

void Game::calcolaClassifica() {
    // Tempo di ognuno sul traguardo. Il giocatore ha il suo cronometro; ogni
    // rivale registra il proprio tempo quando arriva alla fine del suo percorso
    // (RIV punto 1). Chi e' ancora in corsa quando il giocatore arriva entra
    // in classifica con il tempo stimato (Andrea 06/11: prima si vedevano solo
    // quelli davanti): strada che gli manca diviso la sua media fin qui.
    const f32 tempo = tempoTotaleS();
    classifica_.clear();
    classifica_.push_back({"YOU", tempo, true});
    for (i32 i = 0; i < RIVALI; ++i) {
        const Rivale& r = rivali_[i];
        f32 tempoR = r.tempoArrivoS;
        if (tempoR < 0.0f) {
            f32 manca = -r.progressoTappa;
            for (i32 k = std::max(0, r.passoPercorso); k < r.nPercorso; ++k) {
                const i32 idx = r.percorso[k];
                if (idx >= 0 && idx < (i32)lunghezzeTappe_.size()) manca += lunghezzeTappe_[(size_t)idx];
            }
            const f32 media = tempo > 0.0f ? r.progresso / tempo : 0.0f;
            const f32 passo = media > 1.0f ? media : std::max(r.passoMax, 1.0f);
            tempoR = fisicaRivali_ ? corriFinoAlTraguardo(i) : tempo + std::max(manca, 0.0f) / passo;
        }
        classifica_.push_back({NOMI_RIVALI[i], tempoR, false});
    }
    std::stable_sort(classifica_.begin(), classifica_.end(),
                     [](const Classificato& a, const Classificato& b) { return a.tempoS < b.tempoS; });
    for (size_t i = 0; i < classifica_.size(); ++i)
        if (classifica_[i].giocatore) posizioneArrivo_ = (i32)i + 1;
    if (carattereRivali_) stampaContatoriCarattere(); // V49 V2 diagnostica una volta a gara
}

void Game::drawMusica() {
    // Gruppo RADIO al centro dell'HUD (Andrea 07/11): solo lo spettro stile
    // WinAmp, sulla stessa griglia dei gruppi ai lati (hud.json): barre nella
    // fascia dei numeri grandi (y 13..28), linea di base nella riga sottile
    // in fondo (y 31). Niente titolo del brano (Andrea 07/11).
    const InfoMusica& m = mixer_.info();
    if (!m.attiva) return;
    visualizzatore_.disegna(fb_, (Framebuffer::WIDTH - Visualizzatore::LARGHEZZA_TOT) / 2, 28);
}

void Game::scuotiScena(i32 dx, i32 dy) {
    // Sposta l'immagine di qualche pixel (scossa dell'urto); l'HUD si disegna dopo, fermo.
    if (dx == 0 && dy == 0) return;
    const i32 W = Framebuffer::WIDTH, H = Framebuffer::HEIGHT;
    u32* d = fb_.data();
    std::vector<u32>& copia = scossaBuf_;
    copia.assign(d, d + W * H);
    for (i32 y = 0; y < H; ++y) {
        const i32 ys = std::clamp(y - dy, 0, H - 1);
        for (i32 x = 0; x < W; ++x) d[y * W + x] = copia[ys * W + std::clamp(x - dx, 0, W - 1)];
    }
}

void Game::ordinaSpriteFissi() {
    // Incroci a 90 gradi (Andrea 08/11): niente cartelloni ne' oggetti sulla
    // strada perpendicolare, cosi' si vede dove porta.
    if (!road_.incroci().empty()) {
        auto sullIncrocio = [this](const SpriteInstance& s) {
            // Palazzi e cartelli fino all'angolo dell'incrocio, non sulla strada.
            return std::fabs(road_.incrocioD(s.worldZ)) < Road::INCROCIO_MEZZA + Road::INCROCIO_MARCIAPIEDE + 350.0f;
        };
        cartelloni_.erase(std::remove_if(cartelloni_.begin(), cartelloni_.end(), sullIncrocio), cartelloni_.end());
        oggettiStrada_.erase(std::remove_if(oggettiStrada_.begin(), oggettiStrada_.end(), sullIncrocio), oggettiStrada_.end());
        // Cartello di pericolo (11/11): libero il bordo destro intorno, si legge da solo.
        auto sulCartello = [this](const SpriteInstance& s) {
            if (s.worldX <= 0.0f) return false;
            for (const f32 zc : road_.incroci())
                if (std::fabs(s.worldZ - (zc - CARTELLO_INCROCIO_PRIMA)) < 900.0f) return true;
            return false;
        };
        cartelloni_.erase(std::remove_if(cartelloni_.begin(), cartelloni_.end(), sulCartello), cartelloni_.end());
        oggettiStrada_.erase(std::remove_if(oggettiStrada_.begin(), oggettiStrada_.end(), sulCartello), oggettiStrada_.end());
    }
    // Toni di lontananza (render/toni.h, Andrea 29/12): tutto il paesaggio tranne i
    // cartelli delle curve, da leggere presto. Di notte no: spegnerebbero le finestre.
    for (SpriteInstance& o : oggettiStrada_) {
        o.scena = !notte_.attiva;
        for (const i32 k : idxFrecce_)
            if (k >= 0 && o.sprite == ren_.oggettoSprite(k)) o.scena = false;
    }
    auto perZ = [](const SpriteInstance& a, const SpriteInstance& b) { return a.worldZ < b.worldZ; };
    std::stable_sort(cartelloni_.begin(), cartelloni_.end(), perZ);
    std::stable_sort(oggettiStrada_.begin(), oggettiStrada_.end(), perZ);
    preparaPubblicoIncroci(); // V49 pubblico_incroci (game/pubblico_incroci.cpp); chiave spenta = vuoto
    preparaCittaViva();       // V49 citta_viva (game/citta_viva.cpp); chiave spenta = vuoto
    scenaSprites_.reserve(RIVALI + TRAFFICO + AUTO_INCROCIO + 8 + cartelloni_.size() + oggettiStrada_.size()
                          + pubblicoIncrocio_.size() + lampioni_.size() + verdeBivio_.size() + (effettiRivali_ ? RIVALI * 12 : 0)); // zero alloc per frame
}

void Game::aggiungiVisibili(const std::vector<SpriteInstance>& fissi) {
    // fissi e' ordinato per worldZ (ordinaSpriteFissi); finestra visibile
    // [playerZ, playerZ + DRAW_DIST segmenti], con il giro che ricomincia da 0.
    const f32 giro = (f32)road_.totalLength();
    if (fissi.empty() || giro <= 0.0f) return;
    const f32 vista = (f32)((Road::DRAW_DIST + 2) * Road::SEG_LEN);
    auto da = [&fissi](f32 z) {
        return std::lower_bound(fissi.begin(), fissi.end(), z,
                                [](const SpriteInstance& s, f32 v) { return s.worldZ < v; });
    };
    const f32 z0 = road_.playerZ;
    const f32 z1 = z0 + vista;
    scenaSprites_.insert(scenaSprites_.end(), da(z0), z1 <= giro ? da(z1) : fissi.end());
    // Con il bivio la strada oltre la fine porta a un'altra tappa: niente
    // oggetti dell'inizio di questa tappa visti oltre il checkpoint.
    if (z1 > giro && !road_.bivioAttivo()) scenaSprites_.insert(scenaSprites_.end(), fissi.begin(), da(z1 - giro));
}

bool Game::collisioneOggettiVicini() const {
    const f32 giro = (f32)road_.totalLength();
    if (giro <= 0.0f) return false;

    auto collide = [this, giro](const SpriteInstance& oggetto, f32 profondita, f32 larghezza) {
        f32 dz = std::fmod(oggetto.worldZ - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        const f32 dx = oggetto.worldX - player_.x;
        return dz < profondita && std::abs(dx) < larghezza;
    };

    for (const SpriteInstance& oggetto : sprites_)
        if (collide(oggetto, 120.0f, 180.0f)) return true;

    for (const SpriteInstance& oggetto : cartelloni_)
        if (collide(oggetto, 90.0f, 760.0f)) return true;

    return false;
}

bool Game::collisioneRivaleVicino() const {
    const f32 giro = (f32)road_.totalLength();
    if (giro <= 0.0f) return false;
    // sprites_ contiene gli avversari e il traffico (fuori gara, il traffico sintetico).
    // Urto: un'auto dove a schermo c'e' la carrozzeria del giocatore (URTO_Z_MIN..MAX).
    for (size_t k = 0; k < sprites_.size(); ++k) {
        const SpriteInstance& oggetto = sprites_[k];
        if (k < spritesFonte_.size() && rivaleInVolo(spritesFonte_[k])) continue;
        f32 dz = std::fmod(oggetto.worldZ - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        const f32 dx = dxUrto(oggetto);
        if (dz > URTO_Z_MIN && dz < URTO_Z_MAX && std::abs(dx) < larghezzaUrto()) return true;
    }
    return false;
}

bool Game::collisioneCartelloneVicino() const {
    const f32 giro = (f32)road_.totalLength();
    if (giro <= 0.0f) return false;
    auto collide = [this, giro](const SpriteInstance& oggetto, f32 profondita, f32 larghezza) {
        f32 dz = std::fmod(oggetto.worldZ - road_.playerZ, giro);
        if (dz < 0.0f) dz += giro;
        const f32 dx = oggetto.worldX - player_.x;
        return dz < profondita && std::abs(dx) < larghezza;
    };
    for (const SpriteInstance& oggetto : cartelloni_)
        if (collide(oggetto, 90.0f, 760.0f)) return true;
    return false;
}

void Game::spawnTraffic() {
    // Traffico sintetico: auto senza asset, disegnate come sagome dal renderer.
    sprites_.clear();
    spritesFonte_.clear();
    const f32 giro = (f32)road_.totalLength(); // lunghezza reale del tracciato (prima 3000 fisso)
    const f32 zGiro = giro > 0.0f ? std::fmod(road_.playerZ, giro) : 0.0f;
    for (i32 i = 1; i <= 6; ++i) {
        SpriteInstance s;
        s.worldZ = (f32)(i * 500) + zGiro;
        s.worldX = (i % 2 == 0) ? -500.0f : 500.0f;
        s.scale = 1.0f;
        s.sprite = nullptr; // nessun sprite carico ancora: non disegna nulla
        s.paletteBase = 9;
        sprites_.push_back(s);
    }
}

u32 Game::frameHash() const {
    // Hash semplice del framebuffer + stato: identico su esecuzioni con stessi input.
    u32 h = 0x811c9dc5u; // FNV offset
    const u32* d = fb_.data();
    i32 n = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    for (i32 i = 0; i < n; ++i) {
        h ^= d[i];
        h *= 0x01000193u;
    }
    h ^= state_.frame;
    h ^= (u32)state_.playerSpeed;
    // Stato posizionale e RNG: due esecuzioni che divergono in posizione
    // o offroad devono dare hash diverso (determinismo/replay, regola 5b).
    h ^= (u32)state_.playerX;
    h ^= (u32)state_.playerZ;
    h ^= state_.playerOffroad ? 1u : 0u;
    h ^= state_.playerFlipping ? 0x80000000u : 0u;
    h ^= state_.playerFlipFrame * 0x9e3779b9u;
    h ^= rng_.state(); // stato RNG (xorshift32): se diverge, l'hash diverge
    h *= 0x01000193u;
    return h;
}

// ---------------------------------------------------------------------------
// Incroci a 90 gradi (Andrea 08/11): auto che attraversano in citta'.
// ---------------------------------------------------------------------------
namespace {
constexpr f32 INCROCIO_SCALA = Game::INCROCIO_SCALA_AUTO; // 3.6: scala degli sprite di lato (leggibili da lontano)
constexpr f32 INCROCIO_CORSIA_Z = 550.0f;   // corsie della strada perpendicolare dal centro
constexpr f32 INCROCIO_LONTANO = 9000.0f;   // da qui le auto entrano ed escono dalla vista laterale
constexpr f32 INCROCIO_MARGINE_S = 0.35f;   // secondi di margine sulla precedenza
constexpr f32 INCROCIO_PRECEDENZA_MARGINE_Z = 300.0f; // 27/11: oltre la zona d'urto, prima di ripartire dalla linea
// Andrea 19/12: i rivali vedono l'auto di traverso da questa distanza, si
// fermano al piu' a INCROCIO_RIVALE_FERMO_Z dalla sua corsia (passo massimo =
// distanza rimasta x INCROCIO_RIVALE_FRENA al secondo).
constexpr f32 INCROCIO_RIVALE_VEDE_Z = 8000.0f;
constexpr f32 INCROCIO_RIVALE_FERMO_Z = 700.0f;
constexpr f32 INCROCIO_RIVALE_FRENA = 2.5f;
constexpr i32 INCROCIO_RIVALI_INCIDENTE_MAX = 2;
constexpr f32 INCROCIO_PRECEDENZA_V = 0.5f;     // 27/11: sotto meta' punta (dove l'urto e' solo botta) si aspetta il giocatore
} // namespace

f32 Game::zCorsiaIncrocio(i32 verso) const {
    // Chi va a destra usa la corsia vicina, chi va a sinistra quella lontana.
    return verso > 0 ? -INCROCIO_CORSIA_Z : INCROCIO_CORSIA_Z;
}

void Game::aggiornaIncroci(f32 dt) {
    const std::vector<f32>& inc = road_.incroci();
    if (inc.empty() || arrivo_ || ren_.nIncrocioSprites() == 0) { incrocioAttivo_ = -1; return; }
    i32 q = -1;
    for (i32 i = 0; i < (i32)inc.size(); ++i)
        if (inc[(size_t)i] + Road::INCROCIO_ZONA > road_.playerZ) { q = i; break; }
    if (q < 0) { incrocioAttivo_ = -1; return; }
    const f32 zc = inc[(size_t)q];
    const f32 bordo = Road::ROAD_HALF_WORLD * road_.larghezzaAt(zc) + 250.0f;
    const f32 punta = player_.maxSpeed() * ROAD_SCROLL_SCALE * (1.0f + ROAD_SCROLL_SPEED_BOOST);
    auto metaLung = [this](const AutoIncrocio& a) {
        const Sprite* s = ren_.incrocioSprite(a.sprite, a.verso);
        return s ? 0.5f * (f32)s->width * Renderer::SPRITE_WORLD_PX * INCROCIO_SCALA : 300.0f;
    };
    if (q != incrocioAttivo_) {
        // Nuovo incrocio davanti: due auto per verso, gia' in viaggio verso il centro.
        incrocioAttivo_ = q;
        rndIncrocio_.seed(seed_ ^ (0x1C0C10u + (u32)q * 0x9E3779B9u));
        for (i32 k = 0; k < AUTO_INCROCIO; ++k) {
            AutoIncrocio& a = autoIncrocio_[k];
            a.verso = (k & 1) ? -1 : 1;
            a.sprite = (i32)rndIncrocio_.next((u32)ren_.nIncrocioSprites());
            a.passo = punta * (0.30f + 0.02f * (f32)rndIncrocio_.next(6));
            a.x = -(f32)a.verso * (bordo + 800.0f + 6000.0f * (f32)(k / 2) + (f32)rndIncrocio_.next(1500)); // flusso continuo
        }
    }
    // V48 W2 (30/11, Pi 400): `metaLung` dipende solo dallo sprite corrente
    // dell'auto (scelto prima del ciclo o al suo riavvio), non dal confronto fra
    // due auto. Prima veniva richiamato una volta per auto piu' una per ogni coppia
    // nel controllo "in coda" (6 auto x 7 chiamate/frame negli incroci di citta'):
    // ogni chiamata fa una lookup in `incrocioSprites_` e legge la larghezza dello
    // sprite. Lo calcolo una volta per auto e riutilizzo lo stesso float in tutti
    // i punti; quando un'auto esce e cambia sprite aggiorno la sola voce sua,
    // dove il codice originale rileggeva lo sprite. Stessi operandi e stesso
    // ordine in `davanti/dietro` e in `minimo`, stesse auto e stessa resa, replay
    // IDENTICO. Nessuna costante di gameplay toccata; auto del giocatore, pose,
    // REGOLA BLOCCATA e D20 intoccate.
    f32 lunghezzaAuto[AUTO_INCROCIO];
    for (i32 k = 0; k < AUTO_INCROCIO; ++k) lunghezzaAuto[k] = metaLung(autoIncrocio_[k]);
    // Semaforo sempre verde (Andrea 08/11): le auto di lato passano come pazze.
    // Aspettano solo il traffico normale (che non sa schivarle). Giocatore e
    // rivali possono prenderle in pieno; il giocatore sollevato alla punta ci
    // passa sopra.
    const i32 tappaGiocatore = gara_ ? indiceTappa(tappaId_) : -1;
    auto liberaPer = [&](f32 zCorsia, f32 T) {
        for (const Veicolo& v : traffico_) {
            if (!v.attivo) continue;
            const f32 dz = zCorsia - v.z;
            if (dz > -700.0f && 1.2f * v.passo * T >= dz - 700.0f) return false;
        }
        return true;
    };
    for (i32 k = 0; k < AUTO_INCROCIO; ++k) {
        AutoIncrocio& a = autoIncrocio_[k];
        const f32 L = lunghezzaAuto[k];
        const f32 davanti = (f32)a.verso * a.x + L;  // muso, nel verso di marcia
        const f32 dietro = (f32)a.verso * a.x - L;
        f32 nuovaX = a.x + (f32)a.verso * a.passo * dt;
        // Fermo alla linea solo se arriva il traffico normale.
        const bool fuori = davanti < -bordo;
        if (fuori && davanti > -bordo - 900.0f) {
            const f32 attraversa = (2.0f * bordo + 2.0f * L) / a.passo + INCROCIO_MARGINE_S;
            // Andrea 27/11 ("sbatto contro qualcosa che non vedo"): col giocatore
            // lento sull'incrocio (di solito dopo una prima botta) chi partiva
            // dalla linea di stop gli arrivava addosso di lato da fuori schermo:
            // vicino alla telecamera la vista copre poco piu' della strada e
            // l'auto si vedeva solo 0,2-0,3 s prima dell'urto. Ora chi e' alla
            // linea aspetta se il giocatore lento e' nella sua corsia o ci
            // arriva prima che lei abbia finito di attraversare. Alla velocita'
            // di gara non cambia nulla: le auto passano di continuo e quelle
            // gia' in strada (che si vedono) si possono prendere in pieno.
            const f32 dzCorsia = zc + zCorsiaIncrocio(a.verso) - road_.playerZ;
            const f32 vGiocatore = dt > 0.0f ? passoGiocatore_ / dt : 0.0f;
            const f32 mancaZona = dzCorsia - (URTO_Z_MAX + 100.0f); // <= 0: carrozzeria gia' nella corsia
            const bool giocatoreLento = player_.speed < INCROCIO_PRECEDENZA_V * player_.maxSpeed();
            const bool giocatoreInArrivo = dzCorsia > URTO_Z_MIN - 200.0f - INCROCIO_PRECEDENZA_MARGINE_Z &&
                                           (mancaZona <= 0.0f || mancaZona < vGiocatore * attraversa);
            if (!liberaPer(zc + zCorsiaIncrocio(a.verso), attraversa) || (giocatoreLento && giocatoreInArrivo))
                nuovaX = (f32)a.verso * std::min((f32)a.verso * nuovaX, -bordo - 40.0f - L);
        }
        // Il giocatore fermo (quasi) sulla corsia davanti al muso: lo si aspetta.
        {
            const f32 zAuto = road_.playerZ + 0.5f * (URTO_Z_MIN + URTO_Z_MAX);
            const f32 avanti = (f32)a.verso * (player_.x - a.x);
            if (player_.speed < 0.1f * player_.maxSpeed() &&
                std::fabs(zc + zCorsiaIncrocio(a.verso) - zAuto) < 600.0f && avanti > 0.0f && avanti < L + 450.0f)
                nuovaX = a.x;
        }
        // In coda: niente sorpassi fra auto dello stesso verso.
        for (i32 j = 0; j < AUTO_INCROCIO; ++j) {
            const AutoIncrocio& b = autoIncrocio_[j];
            if (j == k || b.verso != a.verso) continue;
            const f32 gap = (f32)a.verso * (b.x - nuovaX);
            const f32 minimo = L + lunghezzaAuto[j] + 250.0f;
            if (gap > 0.0f && gap < minimo && (f32)a.verso * (b.x - a.x) > 0.0f) nuovaX = b.x - (f32)a.verso * minimo;
        }
        // Avanzare solo: un'auto non torna mai indietro.
        if ((f32)a.verso * nuovaX > (f32)a.verso * a.x) a.x = nuovaX;
        (void)dietro;
        // Uscita dall'altra parte: rientra dietro all'ultima del suo verso.
        if ((f32)a.verso * a.x - L > INCROCIO_LONTANO) {
            f32 coda = -(INCROCIO_LONTANO - 1000.0f);
            for (i32 j = 0; j < AUTO_INCROCIO; ++j)
                if (j != k && autoIncrocio_[j].verso == a.verso)
                    coda = std::min(coda, (f32)a.verso * autoIncrocio_[j].x - 2.0f * L - 1200.0f);
            a.sprite = (i32)rndIncrocio_.next((u32)ren_.nIncrocioSprites());
            lunghezzaAuto[k] = metaLung(a); // stesso sprite letto dal codice originale piu' avanti
            a.passo = punta * (0.30f + 0.02f * (f32)rndIncrocio_.next(6));
            a.x = (f32)a.verso * (coda - (f32)rndIncrocio_.next(1800));
            a.colpita = false;
            a.rivaliColpiti = 0;
        }
        // Rivali che arrivano mentre passa: botta, il rivale rallenta molto.
        if (tappaGiocatore >= 0) {
            const f32 zL = zc + zCorsiaIncrocio(a.verso);
            // V48 W2 (30/11, Pi 400): `larghezzaAt(zL)` dipende solo da zL
            // (costante dell'auto nel frame) e dal tracciato (invariante), ma
            // veniva richiamata per ognuno degli 8 rivali nel controllo di
            // collisione: ogni chiamata fa indiceSegmento (divisione intera ed
            // eventuale fmod). La leggo una volta per auto ed riutilizzo lo
            // stesso float con gli STESSI operandi e lo STESSO ordine in
            // `rv.x * larghezzaZ`: stessi confronti, stessi rivali colpiti,
            // resa e replay IDENTICI. Nessuna costante di gameplay toccata;
            // auto del giocatore, pose, REGOLA BLOCCATA e D20 intoccate.
            const f32 larghezzaZ = road_.larghezzaAt(zL);
            for (i32 r = 0; r < RIVALI; ++r) {
                Rivale& rv = rivali_[r];
                if ((a.rivaliColpiti >> r) & 1u) continue;
                if (rv.tempoArrivoS >= 0.0f || rv.passoPercorso >= rv.nPercorso || rv.percorso[rv.passoPercorso] != tappaGiocatore) continue;
                // Andrea 19/12 ("se io mi blocco per un incidente, TUTTI si
                // fermano [...] magari 1 o 2 possono incidentare, come me, ma
                // gli altri non ha senso che stiano ad aspettare"): chi arriva
                // vede l'auto di traverso sulla sua traiettoria, frena e la
                // gira di lato. Uno su tre, distratto (dado fisso per rivale e
                // incrocio), non la vede e ci finisce contro come prima.
                {
                    const f32 manca = zL - rv.progressoTappa;
                    const u32 dado = (seed_ * 2654435761u) ^ ((u32)(r + 1) * 40503u) ^ ((u32)(q + 1) * 2246822519u);
                    const bool distratto = (dado >> 7) % 3u == 0u;
                    const f32 ingombro = L + 0.5f * URTO_LARGHEZZA + 60.0f; // come il contatto qui sotto, con margine
                    if (!distratto && rv.incidenteS <= 0.0f && manca > 350.0f && manca < INCROCIO_RIVALE_VEDE_Z &&
                        std::fabs(a.x - rv.x * larghezzaZ) < ingombro) {
                        // Gira di lato dove c'e' spazio; se non c'e', frena.
                        const f32 w = std::max(0.5f, larghezzaZ);
                        const f32 via = rv.x * larghezzaZ >= a.x ? 1.0f : -1.0f;
                        f32 lato = (a.x + via * ingombro) / w;
                        if (std::fabs(lato) > RIVALE_X_MAX) lato = (a.x - via * ingombro) / w;
                        if (std::fabs(lato) <= RIVALE_X_MAX) rv.xObiettivo = lato;
                        else rv.passo = std::min(rv.passo, std::max(0.0f, manca - INCROCIO_RIVALE_FERMO_Z) * INCROCIO_RIVALE_FRENA);
                    }
                }
                if (std::fabs(zL - rv.progressoTappa) > 350.0f) continue;
                if (std::fabs(a.x - rv.x * larghezzaZ) > L + 0.5f * URTO_LARGHEZZA) continue;
                a.rivaliColpiti |= (u8)(1u << r);
                // Preso in pieno forte: incidente (Andrea 18/11); piano: botta.
                // Andrea 19/12: al massimo due rivali fermi per incidente
                // all'incrocio nello stesso momento; gli altri prendono solo
                // la botta e proseguono.
                i32 giaFermi = 0;
                for (i32 k = 0; k < RIVALI; ++k)
                    if (rivali_[k].incidenteS > 0.0f && rivali_[k].tempoArrivoS < 0.0f) ++giaFermi;
                if (rv.passo >= RIVALE_INCIDENTE_V * punta && rv.incidenteS <= 0.0f && giaFermi < INCROCIO_RIVALI_INCIDENTE_MAX)
                    incidenteRivale(rv);
                rv.passo *= 0.35f;
                rv.segnalinoS = std::max(rv.segnalinoS, SEGNALINO_DURATA_S);
                a.passo *= 0.5f;
            }
        }
        // Urto col giocatore che entra nell'incrocio mentre passa (Andrea 08/11).
        // Sollevato alla punta (Andrea 08/11) ci passa sopra.
        const f32 dz = zc + zCorsiaIncrocio(a.verso) - road_.playerZ;
        if (!a.colpita && !playerFlipping_ && sollevamento_ < 0.5f && dz > URTO_Z_MIN - 200.0f && dz < URTO_Z_MAX + 100.0f &&
            std::fabs(dxUrto(a.x, dz)) < L + 0.5f * larghezzaUrto()) {
            a.colpita = true;
            urtoIncrocio(a);
        }
    }
}

void Game::urtoIncrocio(AutoIncrocio& a) {
    // Preso in pieno di fianco: forte, incidente se si andava oltre meta' punta;
    // piu' piano e' una botta di traffico che spinge nel verso dell'altra auto.
    a.passo *= 0.4f;
    if (player_.speed >= 0.5f * player_.maxSpeed() && !arrivo_) {
        mixer_.suonaUrto(true);
        segnaBotta(0);
        ribalta();
        return;
    }
    const f32 lato = a.verso > 0 ? 1.0f : -1.0f;
    playerBump_ = true;
    playerBumpTimer_ = bumpDurataS_;
    playerBumpSpintaX_ = lato * URTO_SPINTA_TRAFFICO;
    player_.speed = std::max(0.1f * player_.maxSpeed(), player_.speed * 0.5f);
    ++urtiGara_;
    danneggiaGiocatore();
    segnaBotta(-(i32)lato);
    urtoTraffico_ = true;
    urtoEffettoDurataS_ = URTO_EFFETTO_TRAFFICO_S;
    urtoEffettoS_ = urtoEffettoDurataS_;
    mixer_.suonaUrto(true);
    colpiMemoria_ += 1.5f;
    urtoDiFianco();
}

void Game::urtoDiFianco() {
    // V49 personaggi_fumetti (Andrea 19/12): "Gianni esce dopo una serie di
    // urti laterali, a mo' di aiutante o consigliere". Sportellate, botte di
    // fianco e tocchi del ciglio contano 1 e si dimenticano come colpiMemoria_;
    // alla seconda di fila parla Gianni (una volta per serie). Il ribaltamento
    // resta quello di sempre (COLPI_INCIDENTE, ciglio forte): se arriva,
    // l'incidente (Gesu') ha la precedenza.
    serieUrti_ += 1.0f;
    if (personaggiFumetti_ && !demo_ && serieUrti_ >= URTI_CONSIGLIO && !consiglioDato_) {
        consiglioDato_ = true;
        showManager_.urtiLaterali();
    }
}

void Game::aggiungiSpriteIncroci() {
    // Semafori ai quattro angoli di ogni incrocio in vista.
    for (const f32 zc : road_.incroci()) {
        const f32 bordo = Road::ROAD_HALF_WORLD * road_.larghezzaAt(zc) + 260.0f;
        for (const f32 dz : {-1.0f, 1.0f})
            for (const f32 lato : {-1.0f, 1.0f}) {
                const f32 z = zc + dz * (Road::INCROCIO_MEZZA + 0.5f * Road::INCROCIO_MARCIAPIEDE);
                const f32 zRel = z - road_.playerZ;
                if (zRel <= Road::Z_NEAR || zRel > (f32)(Road::DRAW_DIST * Road::SEG_LEN)) continue;
                SpriteInstance s;
                s.worldZ = z;
                s.worldX = lato * bordo;
                s.scale = 3.0f;
                s.sprite = &semaforo_;
                scenaSprites_.push_back(s);
            }
        const f32 zCart = zc - CARTELLO_INCROCIO_PRIMA;
        const f32 zRelCart = zCart - road_.playerZ;
        if (zRelCart > Road::Z_NEAR && zRelCart <= (f32)(Road::DRAW_DIST * Road::SEG_LEN)) {
            SpriteInstance s;
            s.worldZ = zCart;
            s.worldX = Road::ROAD_HALF_WORLD * road_.larghezzaAt(zCart) + 300.0f;
            s.scale = CARTELLO_INCROCIO_SCALA;
            s.sprite = &cartelloIncrocio_;
            scenaSprites_.push_back(s);
        }
    }
    if (incrocioAttivo_ < 0 || incrocioAttivo_ >= (i32)road_.incroci().size()) return;
    const f32 zc = road_.incroci()[(size_t)incrocioAttivo_];
    for (i32 k = 0; k < AUTO_INCROCIO; ++k) {
        const AutoIncrocio& a = autoIncrocio_[k];
        const f32 z = zc + zCorsiaIncrocio(a.verso);
        const f32 zRel = z - road_.playerZ;
        if (zRel <= Road::Z_NEAR || zRel > (f32)(Road::DRAW_DIST * Road::SEG_LEN)) continue;
        if (std::fabs(a.x) > INCROCIO_LONTANO) continue;
        SpriteInstance s;
        s.worldZ = z;
        s.worldX = a.x;
        s.scale = INCROCIO_SCALA;
        s.sprite = ren_.incrocioSprite(a.sprite, a.verso);
        if (!s.sprite) continue;
        scenaSprites_.push_back(s);
    }
}

} // namespace sgl
