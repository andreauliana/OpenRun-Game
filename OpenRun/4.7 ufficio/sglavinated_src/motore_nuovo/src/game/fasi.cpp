// SPDX-License-Identifier: MIT
#include "game/fasi.h"
#include "game/game.h"
#include "game/salvataggi.h" // blocco ARC1: nome del giocatore salvato in salvataggi/giocatore.json
#include "core/json_mini.h"
#include "render/renderer.h"
#include "render/menu_decorato.h" // finestraPiena
#include "render/premiazione.h" // PREMIAZIONE_S: festa a tema prima della classifica
#include "render/framebuffer.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <algorithm>
#include <vector>
#include <utility>

namespace sgl {

namespace {
// Durate in secondi (frequenza indipendente, decisione Andrea 19 ott).
constexpr f32 SPLASH_DURATA_S = 3.0f;   // logo e copyright, poi menu da solo o con un tasto
// Dissolvenza a scatti: i 21 passi di colore del Mega Drive (7 per canale, tre
// canali in fila). Andrea 30/12: a 0.35 s era brusca e "troppo moderna", ora
// ogni passaggio dura circa 2 s; la gara si apre in PARTENZA_FADE_S.
constexpr i32 DISSOLVENZA_PASSI = 21;
constexpr f32 SPEGNE_S = 1.05f;             // dall'arrivo alla classifica e da li' alla gara
constexpr f32 SPEGNE_VERSO_MENU_S = 0.7f;   // solo al nero, poi il menu a stacco netto
constexpr f32 ACCENDE_CLASSIFICA_S = 1.05f;
constexpr f32 FINE_TEMPO_DURATA_S = 4.0f; // "TEMPO SCADUTO" visibile prima dei risultati
// Arrivo (Andrea 29/10): l'auto frena e si ferma sulla strada, poi la
// classifica compare sopra la scena. Tetto di sicurezza alla frenata.
// Andrea 07/11: da ferma parte la premiazione a tema (render/premiazione.*);
// la classifica arriva alla fine, o prima con START/A dopo un secondo.
constexpr f32 FERMO_PRIMA_DEI_RISULTATI_S = PREMIAZIONE_S;
constexpr f32 PREMIAZIONE_SALTA_DOPO_S = 1.0f;
constexpr f32 ARRIVO_MAX_S = 10.0f;
constexpr f32 RIGA_CLASSIFICA_S = 0.06f; // le righe della classifica entrano una alla volta (09/11: piu' svelte)
// Consulto finale: i tempi girano prima del verdetto (Andrea 08/11). Andrea
// 09/11: breve, la premiazione non deve aspettare (prima 1.6 s).
constexpr f32 CONSULTO_S = 0.5f;

// Score: distanza + bonus tempo residuo + bonus checkpoint (dati/punteggio.json).
constexpr i32 PUNTI_PER_KM_DEFAULT = 10;
constexpr i32 BONUS_TEMPO_RESIDUO_DEFAULT = 2;
constexpr i32 BONUS_CHECKPOINT_DEFAULT = 300;

// Legge un file dati (vuoto se manca): solo all'entrata di una fase, mai nel ciclo di gioco.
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

i32 jsonNumero(const JsonObject& o, const char* chiave, i32 def) {
    JsonValue v;
    return jsonGet(o, chiave, v) && jsonIsNumber(v) ? (i32)jsonAsNumber(v) : def;
}

// Vero se il nome (fino a 6 caratteri, spazi = posto libero) e' vuoto.
bool nomeVuoto(const char nome[7]) {
    for (i32 i = 0; i < 6; ++i)
        if (nome[i] != ' ') return false;
    return true;
}

// Nome da visualizzare: caratteri fino al primo spazio.
std::string nomeVisibile(const char nome[7]) {
    std::string out;
    for (i32 i = 0; i < 6; ++i) {
        if (nome[i] == ' ') break;
        out.push_back(nome[i]);
    }
    return out;
}

// Tempo M'SS"CC (come il TOTALE dell'HUD).
void formattaTempo(char* buf, size_t n, f32 secondi) {
    const i32 cs = (i32)(secondi * 100.0f + 0.5f);
    std::snprintf(buf, n, "%d'%02d\"%02d", cs / 6000, (cs / 100) % 60, cs % 100);
}
} // namespace

// ---------------------------------------------------------------------------
// Fase: Splash (logo, PRESS START e copyright, poi menu)
// ---------------------------------------------------------------------------

namespace {
// Scritte di menu e classifiche senza ombra (Andrea 29/12): stanno su un fondo
// pieno e si leggono da sole. L'HUD in gara tiene la sua.
constexpr u32 BIANCO = 0xFFFFFFFFu;
void scriviTesto(Renderer& ren, i32 x, i32 y, const char* t, u32 colore, i32 scala = 1) {
    ren.drawTesto(x, y, t, colore, scala, false);
}
void scriviTitolo(Renderer& ren, i32 x, i32 y, const char* t, u32 colore, i32 scala = 1) {
    // Il grassetto ha una colonna vuota a sinistra: cosi' il centro e' quello vero.
    ren.drawTitolo(x - scala, y, t, colore, scala, false);
}
// Testo piccolo centrato, a passo proporzionale (Andrea 29/12: dopo i due
// punti restava un buco, le lettere dell'HUD sono a passo fisso).
void testoCentrato(Renderer& ren, i32 y, const char* testo, u32 colore) {
    ren.drawTestoStretto(160 - Renderer::larghezzaTestoStretto(testo) / 2, y, testo, colore);
}
// Riga dei diritti, sempre in basso a destra (Andrea 29/12): 8 px dai bordi.
// Sopra la route niente riquadro (Andrea 29/12: "togli box"): la scritta e'
// scura sui fondi chiari e bianca su quelli scuri. \xA9 = la C cerchiata.
void copyright(Renderer& ren, const Framebuffer& fb, bool suRoute) {
    const char* t = "\xA9 2026 AU DESIGN";
    const i32 larg = Renderer::larghezzaTestoStretto(t), x = Framebuffer::WIDTH - 8 - larg;
    u32 colore = TONO_TESTO;
    if (suRoute) {
        i32 somma = 0; // chiarezza media dei pixel dietro la scritta (pesi 2:5:1)
        for (i32 r = 207; r < 216; ++r)
            for (i32 k = x; k < x + larg; ++k) {
                const u32 c = fb.get(k, r);
                somma += (i32)(2u * (c >> 16 & 255u) + 5u * (c >> 8 & 255u) + (c & 255u)) / 8;
            }
        colore = somma > 118 * 9 * larg ? TONO_SCURO : BIANCO;
    }
    ren.drawTestoStretto(x, 207, t, colore);
}

// Logo di Andrea (GRAFICA/ui/logo/converti_logo.py) o, senza, la scritta.
void logoOTitolo(Renderer& ren, i32 yLogo, i32 yTitolo) {
    if (ren.haLogo()) { ren.drawLogo(160, yLogo); return; }
    const char* titolo = "OPEN RUN";
    scriviTitolo(ren, 160 - ren.larghezzaTitolo(titolo, 2) / 2, yTitolo, titolo, BIANCO, 2);
}
} // namespace

// Prima schermata del gioco: niente LOADING finto (tolto da Andrea il 29/12,
// quando compare il logo il gioco e' gia' caricato).
class SplashFase : public Fase {
public:
    SplashFase() : timerS_(0.0f), finita_(false) {}
    void entra(Game&) override { timerS_ = 0.0f; finita_ = false; }
    void aggiorna(Game& gioco, f32 dt) override {
        timerS_ += dt;
        if (gioco.input().pressed != 0ull || timerS_ >= SPLASH_DURATA_S) finita_ = true;
    }
    void disegna(Renderer& ren, Framebuffer& fb) const override {
        if (ren.haLogo()) ren.drawLogo(160, 28, true); // grande e centrato con PRESS START (Andrea 29/12)
        else logoOTitolo(ren, 0, 98);
        // Lampeggio secco come nella demo (scelto da Andrea 29/12).
        if (std::fmod(timerS_, 1.0f) < 0.6f) testoCentrato(ren, 180, "PRESS START", BIANCO);
        copyright(ren, fb, false);
    }
    void esci(Game&) override {}
    FaseId prossima() const override { return FaseId::Menu; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Splash"; }
private:
    f32 timerS_;
    bool finita_;
};

// ---------------------------------------------------------------------------
// Fase: Menu (scelta corsa singola / gara a tappe, conferma Start)
// ---------------------------------------------------------------------------

namespace {
// Livello della corsa singola scelto nel menu (Andrea 11/11): resta fino
// alla chiusura del gioco, cosi' "SINGLE RACE" a fine gara rifa' lo stesso.
// Vuoto = la partenza solita dell'albero (il tragitto iniziale, per pratica).
std::string g_tappaSingola;

// Le due partenze del menu, usate anche dalla scelta a fine gara.
void avviaSerie(Game& gioco) {
    if (!gioco.avviaGara()) gioco.init("lv_01_neon"); // senza percorso: giro libero
}
void avviaSingola(Game& gioco) {
    if (!gioco.avviaGara("motore_nuovo/dati/percorso_gara.json", true, g_tappaSingola)) gioco.init("lv_01_neon");
}
} // namespace

class MenuFase : public Fase {
public:
    MenuFase() : sel_(0), finita_(false), prossima_(FaseId::Gara) {}
    void entra(Game& gioco) override {
        sel_ = 0; finita_ = false; prossima_ = FaseId::Gara;
        livelli_ = gioco.elencoTappe();
        liv_ = 0;
        for (size_t i = 0; i < livelli_.size(); ++i) if (livelli_[i] == g_tappaSingola) liv_ = (i32)i;
        radio_ = gioco.menuRadio(); // V49 menu_radio: voce OPENRUN RADIO in piu'
        titoloRadio_ = radio_ ? gioco.titoloRadioMenu() : nullptr;
        gioco.impostaRouteMenu(-1); // V49 menu_decorato: fondo semplice finche' non si va su SINGLE RACE
    }
    void aggiorna(Game& gioco, f32 dt) override {
        (void)dt;
        const Pad& p = gioco.input();
        // Demo dal menu (Andrea 04/12): menu fermo per Game::DEMO_ATTESA_S
        // (nessun tasto, stick a riposo) -> parte la demo.
        const bool tocco = p.pressed != 0ull || p.held != 0ull ||
                           std::abs(p.axisLX) > 0.5f || std::abs(p.axisLY) > 0.5f;
        fermoS_ = tocco ? 0.0f : fermoS_ + dt;
        if (fermoS_ >= Game::DEMO_ATTESA_S) {
            gioco.avviaDemo();
            finita_ = true;
            return;
        }
        if (radio_) {
            titoloRadio_ = gioco.titoloRadioMenu();
            // V49: quattro voci, OPENRUN RADIO fra SINGLE RACE ed EXIT.
            if (p.pressed & Pad::Up)   sel_ = (sel_ + 3) % 4;
            if (p.pressed & Pad::Down) sel_ = (sel_ + 1) % 4;
            if (sel_ == VOCE_RADIO) {
                if (p.pressed & Pad::Left)  gioco.radioMenuPasso(-1);
                if (p.pressed & Pad::Right) gioco.radioMenuPasso(1);
            }
        } else {
            if (p.pressed & Pad::Up)   sel_ = (sel_ + 2) % 3;
            if (p.pressed & Pad::Down) sel_ = (sel_ + 1) % 3;
        }
        // Corsa singola: SINISTRA/DESTRA sceglie il livello.
        const i32 n = (i32)livelli_.size();
        if (sel_ == 1 && n > 0) {
            if (p.pressed & Pad::Left)  liv_ = (liv_ + n - 1) % n;
            if (p.pressed & Pad::Right) liv_ = (liv_ + 1) % n;
        }
        // V49 menu_decorato (Andrea 14/12): fondo semplice di default; lo
        // sfondo del livello si vede solo su SINGLE RACE, come anteprima
        // della route scelta.
        gioco.impostaRouteMenu(sel_ == 1 ? liv_ : -1);
        // V49 menu_radio: Start sulla radio non avvia nulla; EXIT e' la quarta voce.
        if (radio_ && sel_ == VOCE_RADIO) return;
        if (p.pressed & (Pad::Start | Pad::A)) {
            if (radio_ && sel_ == VOCE_RADIO + 1) { gioco.richiediUscita(); prossima_ = FaseId::Menu; finita_ = true; return; }
            switch (sel_) {
                case 0: avviaSerie(gioco); break; // gara a tappe con bivi (Andrea 11/11: voce principale)
                case 1: // corsa singola: una tappa a scelta, stessi rivali e tempo, poi arrivo
                    g_tappaSingola = n > 0 ? livelli_[(size_t)liv_] : std::string();
                    avviaSingola(gioco);
                    break;
                case 2: gioco.richiediUscita(); prossima_ = FaseId::Menu; break; // il runner chiude
            }
            finita_ = true;
        }
    }
    void disegna(Renderer& ren, Framebuffer& fb) const override {
        // Logo da y=12 a y=107 con 12 px d'aria sopra e sotto, poi le voci. Con la radio (V49 menu_radio) le
        // voci sono quattro e un po' piu' strette. Il riquadro dietro, quando
        // si vede la route, lo disegna Game::render (SfondoMenu).
        logoOTitolo(ren, radio_ ? 4 : 12, 50);
        static const char* VOCI[4] = { "START RACE", "SINGLE RACE", "OPENRUN RADIO", "EXIT" };
        static constexpr i32 Y3[3] = { 127, 141, 165 }, Y4[4] = { 110, 124, 148, 172 };
        const i32 n = radio_ ? 4 : 3;
        for (i32 i = 0; i < n; ++i) {
            const char* voce = VOCI[!radio_ && i == 2 ? 3 : i];
            const i32 y = radio_ ? Y4[i] : Y3[i];
            // Voci col font grassetto (Andrea 09/11), il testo d'aiuto resta piccolo.
            const i32 x = 160 - ren.larghezzaTitolo(voce, 1) / 2;
            scriviTitolo(ren, x, y, voce, i == sel_ ? BIANCO : TONO_TESTO);
            if (i == sel_) scriviTitolo(ren, x - 12, y, ">", BIANCO);
        }
        constexpr u32 LIME = TONO_LIME, SPENTO = TONO_CHIARO;
        char buf[48];
        if (!livelli_.empty()) {
            // Solo "ROUTE n" (Andrea 11/11 sera): i nomi interni dei livelli
            // restano segreti per chi gioca.
            std::snprintf(buf, sizeof(buf), sel_ == 1 ? "< ROUTE %d >" : "ROUTE %d", liv_ + 1);
            testoCentrato(ren, radio_ ? 137 : 154, buf, sel_ == 1 ? LIME : SPENTO);
        }
        const bool suRadio = radio_ && sel_ == VOCE_RADIO;
        if (radio_) {
            std::snprintf(buf, sizeof(buf), suRadio ? "< %s >" : "%s", titoloRadio_ ? titoloRadio_ : "");
            testoCentrato(ren, 161, buf, suRadio ? LIME : SPENTO);
        }
        testoCentrato(ren, radio_ ? 188 : 181,
                      sel_ == 1 ? "LEFT/RIGHT: ROUTE   START: OK"
                      : suRadio ? "LEFT/RIGHT: CHANGE STATION"
                                : "UP/DOWN: CHOOSE   START: OK", TONO_TESTO);
        copyright(ren, fb, sel_ == 1);
    }
    void esci(Game&) override {}
    FaseId prossima() const override { return prossima_; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Menu"; }
private:
    static constexpr i32 VOCE_RADIO = 2; // V49 menu_radio
    i32 sel_;
    bool finita_;
    FaseId prossima_;
    std::vector<std::string> livelli_;
    i32 liv_ = 0;
    f32 fermoS_ = 0.0f; // Demo (Andrea 04/12): secondi senza input nel menu
    bool radio_ = false;
    const char* titoloRadio_ = nullptr; // nome del brano (dal mixer, aggiornato in aggiorna)
};

// ---------------------------------------------------------------------------
// Fase: Gara (guida delegata a Game; FineTempo gestito da Game su tempo scaduto/arrivo)
// ---------------------------------------------------------------------------

class GaraFase : public Fase {
public:
    GaraFase() : finita_(false) {}
    void entra(Game&) override { finita_ = false; } // Game ha gi avviato la corsa
    void aggiorna(Game&, f32) override {}            // la guida e' in Game::aggiornaGuida
    void disegna(Renderer&, Framebuffer&) const override {} // Game disegna la strada
    void esci(Game&) override {}
    FaseId prossima() const override { return FaseId::FineTempo; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Gara"; }
private:
    bool finita_;
};

// ---------------------------------------------------------------------------
// Fase: FineTempo ("TEMPO SCADUTO", poi risultati)
// ---------------------------------------------------------------------------

class FineTempoFase : public Fase {
public:
    FineTempoFase() : timerS_(0.0f), finita_(false) {}
    void entra(Game& gioco) override { timerS_ = 0.0f; finita_ = false; arrivo_ = gioco.arrivato(); }
    void aggiorna(Game& gioco, f32 dt) override {
        timerS_ += dt;
        // Arrivo: si aspetta che l'auto si fermi in mezzo al pubblico.
        if (arrivo_) {
            const f32 fermo = gioco.fermoDopoArrivoS();
            const bool salta = fermo >= PREMIAZIONE_SALTA_DOPO_S && (gioco.input().pressed & (Pad::Start | Pad::A));
            finita_ = fermo >= FERMO_PRIMA_DEI_RISULTATI_S || salta || timerS_ >= ARRIVO_MAX_S;
        }
        else if (timerS_ >= FINE_TEMPO_DURATA_S) finita_ = true;
    }
    void disegna(Renderer& ren, Framebuffer&) const override {
        if (arrivo_) return; // la scena d'arrivo e' la strada (scacchi, pubblico, frenata)
        const char* testo = "TIME UP";
        const i32 w = ren.larghezzaTitolo(testo, 2);
        // Sta sulla strada: un filo scuro sotto, di un tono della palette.
        scriviTitolo(ren, 161 - w / 2, 97, testo, TONO_SCURO, 2);
        scriviTitolo(ren, 160 - w / 2, 96, testo, 0xFFFF0000u, 2);
    }
    void esci(Game&) override {}
    FaseId prossima() const override { return FaseId::Risultati; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "FineTempo"; }
private:
    f32 timerS_;
    bool finita_;
    bool arrivo_ = false;
};

// ---------------------------------------------------------------------------
// Fase: Risultati (fine gara uguale per tutti, Andrea 11/11)
// ---------------------------------------------------------------------------
// Stessi tre passi dopo l'arrivo e dopo il tempo scaduto:
//   1. RANKING (solo all'arrivo): la classifica del 09/11, invariata; passa
//      da sola dopo il verdetto, o con START/A;
//   2. NOME: fino a sei lettere da sala giochi (A-Z e '.'), una alla volta;
//   3. HIGH SCORES + scelta: rigiocare la stessa corsa, l'altra, o il menu.
// Il nome si salva in salvataggi/giocatore.json con la classifica Top-10.
// Se il file manca o e' vuoto la tabella si riempie con dati/classifica_finta.json.

struct PunteggioEntry {
    std::string nome;
    i32 punti;
    bool nostro = false; // la riga appena fatta (evidenziata)
};

namespace {
constexpr i32 NOME_LETTERE = 6;             // come i nomi dei rivali (Andrea 11/11 sera: 3 erano poche)
constexpr const char* LETTERE = "ABCDEFGHIJKLMNOPQRSTUVWXYZ. "; // poche lettere, tutte nel font; spazio = casella vuota
constexpr i32 LETTERE_N = 28;
constexpr f32 RANKING_DOPO_VERDETTO_S = 3.0f; // poi il nome arriva da solo
constexpr f32 ATTESA_MAX_S = 30.0f;           // fermo senza tasti: conferma / menu
constexpr i32 RIGHE_TABELLA = 10;

i32 indiceLettera(char c) {
    for (i32 i = 0; i < LETTERE_N; ++i) if (LETTERE[i] == c) return i;
    return 0;
}

// Pannello di classifiche e nome: la stessa finestra piena del menu (Andrea
// 29/12: niente trasparenza, linee nette). Largo 224 px, da x=48 a x=271; il
// contenuto sta fra x=56 e x=263, con almeno 9 px d'aria sopra e sotto.
constexpr i32 PAN_SU = 4, PAN_GIU = 172;       // classifica d'arrivo: sotto resta l'auto in festa
constexpr i32 NOME_SU = 14, NOME_GIU = 138;    // nome: basso, 12 px d'aria
constexpr i32 TITOLO_Y = 14;                   // il grassetto ha una riga vuota in testa
void pannello(Framebuffer& fb, i32 y0, i32 y1) { finestraPiena(fb, 48, y0, 271, y1); }

// Riga o casella in evidenza: un tono pieno (Andrea 29/12: niente trasparenze).
void evidenza(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1) { fb.fillRect(x0, y0, x1, y1, TONO_MEDIO); }

// Colore d'accento della UI (Andrea 11/11 sera): un solo colore
// riconoscibile, verde lime al posto del giallo; il resto bianco e grigi.
constexpr u32 ACCENTO = TONO_LIME;

// Titolo col grassetto e le lettere un po' piu' larghe (aria fra una e l'altra).
void titoloSpaziato(Renderer& ren, i32 cx, i32 y, const char* t, u32 col, i32 scala, i32 aria) {
    i32 w = 0, n = 0;
    for (const char* c = t; *c; ++c, ++n) { const char l[2] = {*c, 0}; w += Renderer::larghezzaTitolo(l, scala) + scala; }
    w += aria * (n - 1) - scala;
    i32 x = cx - w / 2;
    for (const char* c = t; *c; ++c) {
        const char l[2] = {*c, 0};
        scriviTitolo(ren, x, y, l, col, scala);
        x += Renderer::larghezzaTitolo(l, scala) + scala + aria;
    }
}

// Freccina piena di 5 px di base, punta in su o in giu'.
void freccia(Framebuffer& fb, i32 cx, i32 y, bool su, u32 c) {
    for (i32 r = 0; r < 3; ++r) {
        const i32 yy = su ? y + r : y + 2 - r;
        fb.fillRect(cx - r, yy, cx + r, yy, c);
    }
}
} // namespace

class RisultatiFase : public Fase {
public:
    enum class Passo { Ranking, Nome, Scelta };

    RisultatiFase() { std::strcpy(nome_, "PLAYER"); }
    void entra(Game& gioco) override {
        timerS_ = 0.0f; passoS_ = 0.0f; fermoS_ = 0.0f; finita_ = false;
        nomePos_ = 0;
        singola_ = gioco.corsaSingola();
        sel_ = singola_ ? 1 : 0; // la corsa appena fatta gia' scelta
        // Nome di partenza: quello salvato l'ultima volta; al primo giro
        // "PLAYER" (Andrea 11/11 sera: chi non vuole scriverlo preme START
        // e prosegue col nome generico).
        GiocatoreDati salvato = SalvataggiGiocatore::carica();
        std::strcpy(nome_, "PLAYER");
        if (!nomeVuoto(salvato.nome)) {
            for (i32 i = 0; i < NOME_LETTERE; ++i) {
                const char c = salvato.nome[i];
                nome_[i] = (c >= 'A' && c <= 'Z') || c == '.' || c == ' ' ? c : '.';
            }
            nome_[NOME_LETTERE] = '\0';
        }
        nomeVis_ = nomeScritto();
        // Formula punteggio (dati/punteggio.json, valori default se manca il file).
        i32 puntiPerKm = PUNTI_PER_KM_DEFAULT;
        i32 bonusTempo = BONUS_TEMPO_RESIDUO_DEFAULT;
        i32 bonusCheckpoint = BONUS_CHECKPOINT_DEFAULT;
        std::vector<i32> bonusPosizione; // dal primo in giu' (vuoto = nessun bonus)
        JsonReader punteggio(leggiFileTesto("motore_nuovo/dati/punteggio.json"));
        if (punteggio.parse() && jsonIsObject(punteggio.valore())) {
            const JsonObject& o = jsonAsObject(punteggio.valore());
            puntiPerKm = jsonNumero(o, "punti_per_km", PUNTI_PER_KM_DEFAULT);
            bonusTempo = jsonNumero(o, "bonus_tempo_residuo_per_secondo", BONUS_TEMPO_RESIDUO_DEFAULT);
            bonusCheckpoint = jsonNumero(o, "bonus_checkpoint", BONUS_CHECKPOINT_DEFAULT);
            JsonValue bv;
            if (jsonGet(o, "bonus_posizione", bv) && jsonIsArray(bv))
                for (const JsonValue& v : jsonAsArray(bv)) bonusPosizione.push_back(jsonIsNumber(v) ? (i32)jsonAsNumber(v) : 0);
        }
        const f32 km = gioco.distanzaKm();
        const i32 tappeCompletate = gioco.numeroTappa() - 1;
        punteggio_ = (i32)(km * puntiPerKm) + (i32)(gioco.tempoResiduoS() * bonusTempo)
            + tappeCompletate * bonusCheckpoint;
        // Arrivo: classifica della gara sul tempo di ognuno (Andrea 29/10).
        arrivo_.clear();
        if (gioco.arrivato())
            for (const Game::Classificato& c : gioco.classificaArrivo()) arrivo_.push_back(c);
        // Bonus per la posizione d'arrivo (Andrea 11/11 sera: i punti devono
        // avere senso nel gioco): dati/punteggio.json "bonus_posizione",
        // dal primo in giu'. Senza arrivo (tempo scaduto) niente bonus.
        if (!arrivo_.empty()) {
            size_t pos = 0;
            for (size_t i = 0; i < arrivo_.size(); ++i) if (arrivo_[i].giocatore) pos = i;
            if (pos < bonusPosizione.size()) punteggio_ += bonusPosizione[pos];
        }
        if (punteggio_ < 0) punteggio_ = 0;
        passo_ = arrivo_.empty() ? Passo::Nome : Passo::Ranking;
    }
    void aggiorna(Game& gioco, f32 dt) override {
        timerS_ += dt;
        passoS_ += dt;
        const Pad& p = gioco.input();
        fermoS_ = p.pressed ? 0.0f : fermoS_ + dt;
        switch (passo_) {
            case Passo::Ranking: {
                // Il verdetto compare dopo il consulto e le righe; poi si va
                // avanti da soli (niente scritta "PRESS START", Andrea 09/11).
                const f32 verdetto = CONSULTO_S + (f32)arrivo_.size() * RIGA_CLASSIFICA_S;
                const bool tasto = (p.pressed & (Pad::Start | Pad::A)) && timerS_ >= verdetto;
                if (tasto || timerS_ >= verdetto + RANKING_DOPO_VERDETTO_S) vaiA(Passo::Nome);
                break;
            }
            case Passo::Nome: {
                // Sala giochi: SU/GIU' cambia la lettera, A (o DESTRA) la
                // conferma e passa alla prossima, B (o SINISTRA) torna
                // indietro. Dopo la terza lettera, o con START, il nome e' fatto.
                char& c = nome_[nomePos_];
                if (p.pressed & Pad::Up)   c = LETTERE[(indiceLettera(c) + 1) % LETTERE_N];
                if (p.pressed & Pad::Down) c = LETTERE[(indiceLettera(c) + LETTERE_N - 1) % LETTERE_N];
                bool fatto = (p.pressed & Pad::Start) != 0;
                if (p.pressed & (Pad::A | Pad::Right)) {
                    if (nomePos_ + 1 < NOME_LETTERE) ++nomePos_;
                    else if (p.pressed & Pad::A) fatto = true;
                }
                if ((p.pressed & (Pad::B | Pad::Left)) && nomePos_ > 0) --nomePos_;
                nomeVis_ = nomeScritto();
                if (fatto || fermoS_ >= ATTESA_MAX_S) { salva(); vaiA(Passo::Scelta); }
                break;
            }
            case Passo::Scelta: {
                if (passoS_ < 0.3f) break; // il tasto del nome non sceglie anche qui
                if (p.pressed & Pad::Up)   sel_ = (sel_ + 2) % 3;
                if (p.pressed & Pad::Down) sel_ = (sel_ + 1) % 3;
                if (p.pressed & (Pad::Start | Pad::A)) {
                    // Stesse voci e stesse partenze del menu principale.
                    if (sel_ == 0) avviaSerie(gioco);
                    else if (sel_ == 1) avviaSingola(gioco);
                    finita_ = true; // sel 2: menu (prossima()); 0/1: la gara ha gia' chiesto il cambio
                }
                if (fermoS_ >= ATTESA_MAX_S) { sel_ = 2; finita_ = true; }
                break;
            }
        }
    }
    void disegna(Renderer& ren, Framebuffer& fb) const override {
        switch (passo_) {
            case Passo::Ranking: disegnaArrivo(ren, fb); break;
            case Passo::Nome:    disegnaNome(ren, fb); break;
            case Passo::Scelta:  disegnaScelta(ren, fb); break;
        }
    }
    Passo passo() const { return passo_; }

private:
    void vaiA(Passo p) { passo_ = p; passoS_ = 0.0f; fermoS_ = 0.0f; }

    // Il nome come si legge e si salva: senza caselle vuote; tutto vuoto = "PLAYER".
    std::string nomeScritto() const {
        std::string n;
        for (i32 i = 0; i < NOME_LETTERE; ++i) if (nome_[i] != ' ') n.push_back(nome_[i]);
        return n.empty() ? std::string("PLAYER") : n;
    }

    // Salva le iniziali e il punteggio (temp + rename, salvataggi.cpp) e
    // prepara la tabella: i record salvati; se non ce ne sono abbastanza,
    // quelli di dati/classifica_finta.json riempiono i posti vuoti.
    void salva() {
        GiocatoreDati g = SalvataggiGiocatore::carica();
        for (i32 i = 0; i < 6; ++i) g.nome[i] = i < (i32)nomeVis_.size() ? nomeVis_[(size_t)i] : ' ';
        g.nome[6] = '\0';
        ClassificaEntry e;
        e.nome = nomeVis_; e.punti = punteggio_; e.data = "0000-00-00"; // core senza orologio di sistema
        // Due tabelle (Andrea 11/11 sera): gara a tappe e corsa singola
        // hanno punti di taglia diversa e non si confrontano.
        std::vector<ClassificaEntry>& lista = singola_ ? g.classificaSingola : g.classifica;
        lista.push_back(e);
        std::stable_sort(lista.begin(), lista.end(),
                         [](const ClassificaEntry& a, const ClassificaEntry& b) { return a.punti > b.punti; });
        if (lista.size() > 10) lista.resize(10);
        SalvataggiGiocatore::salva(g); // se non si puo' scrivere (sola lettura) si gioca lo stesso

        tabella_.clear();
        bool messo = false;
        auto aggiungi = [&](std::string n, i32 punti) {
            while (!n.empty() && n.back() == ' ') n.pop_back();
            for (const PunteggioEntry& t : tabella_) if (t.nome == n && t.punti == punti) return; // gia' presente
            const bool nostro = !messo && n == nomeVis_ && punti == punteggio_;
            messo = messo || nostro;
            tabella_.push_back({n, punti, nostro});
        };
        for (const ClassificaEntry& r : lista) aggiungi(r.nome, r.punti);
        // Versione browser (Andrea 15/11): la pagina scrive qui la classifica online del
        // sito; si unisce a quella locale. Senza file (desktop, sito irraggiungibile)
        // resta solo la locale.
        {
            JsonReader online(leggiFileTesto("salvataggi/classifica_online.json"));
            JsonValue elencoV;
            if (online.parse() && jsonIsObject(online.valore())
                && jsonGet(jsonAsObject(online.valore()), singola_ ? "singola" : "serie", elencoV) && jsonIsArray(elencoV))
                for (const JsonValue& v : jsonAsArray(elencoV)) {
                    if (!jsonIsObject(v)) continue;
                    JsonValue nv;
                    if (!jsonGet(jsonAsObject(v), "nome", nv) || !jsonIsString(nv)) continue;
                    aggiungi(jsonAsString(nv), jsonNumero(jsonAsObject(v), "punti", 0));
                }
        }
        if (tabella_.size() < (size_t)RIGHE_TABELLA) {
            JsonReader finta(leggiFileTesto("motore_nuovo/dati/classifica_finta.json"));
            if (finta.parse() && jsonIsObject(finta.valore())) {
                JsonValue elencoV;
                if (jsonGet(jsonAsObject(finta.valore()), singola_ ? "giocatori_singola" : "giocatori", elencoV) && jsonIsArray(elencoV))
                    for (const JsonValue& v : jsonAsArray(elencoV)) {
                        if (!jsonIsObject(v)) continue;
                        const JsonObject& o = jsonAsObject(v);
                        JsonValue nv;
                        if (!jsonGet(o, "nome", nv) || !jsonIsString(nv)) continue;
                        tabella_.push_back({jsonAsString(nv), jsonNumero(o, "punti", 0), false});
                    }
            }
        }
        // Il nostro punteggio c'e' sempre, anche se non entra nei dieci.
        if (!messo) tabella_.push_back({nomeVis_, punteggio_, true});
        std::stable_sort(tabella_.begin(), tabella_.end(),
                         [](const PunteggioEntry& a, const PunteggioEntry& b) {
                             return a.punti != b.punti ? a.punti > b.punti : a.nostro && !b.nostro; });
        posizione_ = 1;
        for (size_t i = 0; i < tabella_.size(); ++i) if (tabella_[i].nostro) posizione_ = (i32)i + 1;
        if (tabella_.size() > (size_t)RIGHE_TABELLA) {
            tabella_.resize(RIGHE_TABELLA);
            if (posizione_ > RIGHE_TABELLA) tabella_.back() = {nomeVis_, punteggio_, true};
        }
    }

    // Passo 2: sei caselle col font dei titoli; quella in uso
    // lampeggia, con le freccine su/giu' (la lettera cambia con SU/GIU').
    void disegnaNome(Renderer& ren, Framebuffer& fb) const {
        pannello(fb, NOME_SU, NOME_GIU);
        const char* titolo = "Enter your name"; // frase: minuscole col grassetto (Andrea 11/11 sera)
        titoloSpaziato(ren, 160, 27, titolo, BIANCO, 1, 1);
        constexpr i32 CASELLA = 26, PASSO = 30, Y = 59;
        const i32 x0 = 160 - (PASSO * (NOME_LETTERE - 1) + CASELLA) / 2;
        const bool acceso = std::fmod(passoS_, 0.5f) < 0.3f;
        for (i32 i = 0; i < NOME_LETTERE; ++i) {
            const i32 x = x0 + i * PASSO;
            const bool qui = i == nomePos_;
            // Tono medio sulla casella in uso, scuro sulle altre.
            if (qui) evidenza(fb, x, Y, x + CASELLA - 1, Y + CASELLA - 1);
            else fb.fillRect(x, Y, x + CASELLA - 1, Y + CASELLA - 1, TONO_SCURO);
            fb.fillRect(x, Y + CASELLA, x + CASELLA - 1, Y + CASELLA, qui ? BIANCO : TONO_CHIARO);
            const char l[2] = { nome_[i], '\0' };
            const u32 col = qui ? (acceso ? ACCENTO : BIANCO) : BIANCO;
            scriviTitolo(ren, x + CASELLA / 2 - ren.larghezzaTitolo(l, 2) / 2, Y + 1, l, col, 2);
            if (qui) {
                freccia(fb, x + CASELLA / 2, Y - 7, true, BIANCO);
                freccia(fb, x + CASELLA / 2, Y + CASELLA + 5, false, BIANCO);
            }
        }
        testoCentrato(ren, 106, "UP/DOWN: LETTER   START: OK", TONO_TESTO);
        testoCentrato(ren, 117, "A: NEXT   B: BACK", TONO_TESTO);
    }

    // Passo 3: tabella HIGH SCORES (la nostra riga evidenziata) e sotto le
    // stesse voci del menu principale, la corsa appena fatta gia' scelta.
    void disegnaScelta(Renderer& ren, Framebuffer& fb) const {
        pannello(fb, PAN_SU, 211);
        const char* titolo = "HIGH SCORES";
        titoloSpaziato(ren, 160, TITOLO_Y, titolo, BIANCO, 1, 2);
        const char* quale = singola_ ? "SINGLE RACE" : "MAIN RACE";
        scriviTesto(ren, 160 - ren.larghezzaTesto(quale, 0) / 2, 31, quale, TONO_TESTO, 0);
        char buf[32];
        for (size_t i = 0; i < tabella_.size(); ++i) {
            const PunteggioEntry& e = tabella_[i];
            const i32 y = 42 + (i32)i * 11;
            const i32 pos = e.nostro ? posizione_ : (i32)i + 1;
            if (e.nostro) evidenza(fb, 56, y - 1, 263, y + 9);
            const u32 col = e.nostro ? (std::fmod(passoS_, 0.5f) < 0.3f ? ACCENTO : BIANCO) : TONO_TESTO;
            std::snprintf(buf, sizeof(buf), "%d", pos);
            scriviTesto(ren, 80 - ren.larghezzaTesto(buf, 1), y, buf, pos == 1 ? ACCENTO : col);
            scriviTesto(ren, 104, y, e.nome.c_str(), col);
            std::snprintf(buf, sizeof(buf), "%d", e.punti);
            const i32 xPunti = 252 - ren.larghezzaTesto(buf, 1);
            // Puntini fra nome e punti (Andrea 12/11: troppo vuoto in mezzo),
            // uno ogni 3 px sulla riga di base, grigi come i separatori.
            for (i32 x = 104 + ren.larghezzaTesto(e.nome.c_str(), 1) + 4; x < xPunti - 4; x += 3)
                fb.fillRect(x, y + 6, x, y + 6, e.nostro ? BIANCO : TONO_CHIARO); // come le linee della classifica
            scriviTesto(ren, xPunti, y, buf, col);
        }
        fb.fillRect(56, 155, 263, 155, TONO_CHIARO);
        static const char* voci[3] = { "START RACE", "SINGLE RACE", "MAIN MENU" };
        for (i32 i = 0; i < 3; ++i) {
            const i32 wi = ren.larghezzaTitolo(voci[i], 1);
            const u32 colore = (i == sel_) ? BIANCO : TONO_TESTO;
            scriviTitolo(ren, 160 - wi / 2, 162 + i * 14, voci[i], colore);
            if (i == sel_) scriviTitolo(ren, 160 - wi / 2 - 12, 162 + i * 14, ">", BIANCO);
        }
    }
public:
    // Classifica d'arrivo sopra la scena della strada (auto ferma, pubblico):
    // posizione, nome, tempo e distacco; il giocatore
    // evidenziato, podio in oro, argento e bronzo.
    // Consulto finale (Andrea 08/11): prima i tempi "girano" mentre si
    // confrontano (chi ha preso altre strade arriva da altre parti), poi le
    // righe si fermano una alla volta e sotto compare il verdetto: trofeo al
    // vincitore, altrimenti la posizione.
    void disegnaArrivo(Renderer& ren, Framebuffer& fb) const {
        // Pannello basso (Andrea 09/11): sotto si vede la premiazione intorno
        // all'auto. Righe ogni 12 px: 7 di testo, 2 d'aria sopra e sotto, 1 di linea.
        pannello(fb, PAN_SU, PAN_GIU);
        const bool consulto = timerS_ < CONSULTO_S;
        // Andrea 11/11 sera: "TOURNAMENT RESULTS" (corsa singola: "RACE RESULTS").
        const char* titolo = consulto ? "FINAL CHECK" : (singola_ ? "RACE RESULTS" : "TOURNAMENT RESULTS");
        if (!consulto || std::fmod(timerS_, 0.5f) < 0.35f)
            titoloSpaziato(ren, 160, TITOLO_Y, titolo, BIANCO, 1, 1); // 11/11 sera: piu' piccolo, con aria
        scriviTesto(ren, 64, 33, "POS", TONO_TESTO, 0);
        scriviTesto(ren, 97, 33, "DRIVER", TONO_TESTO, 0);
        scriviTesto(ren, 171, 33, "TIME", TONO_TESTO, 0);
        scriviTesto(ren, 260 - ren.larghezzaTesto("GAP", 0), 33, "GAP", TONO_TESTO, 0);
        char buf[32], tempo[24];
        // Durante il consulto tutte le righe ci sono, coi tempi che girano;
        // poi si fermano una alla volta dall'alto.
        const size_t ferme = consulto ? 0 : std::min(arrivo_.size(), (size_t)((timerS_ - CONSULTO_S) / RIGA_CLASSIFICA_S) + 1);
        for (size_t i = 0; i < arrivo_.size(); ++i) {
            const Game::Classificato& c = arrivo_[i];
            const bool ferma = i < ferme;
            const i32 y = 41 + (i32)i * 12;
            if (c.giocatore && ferma) evidenza(fb, 56, y - 1, 263, y + 9);
            const u32 col = c.giocatore ? BIANCO : TONO_TESTO;
            if (ferma) {
                std::snprintf(buf, sizeof(buf), "%d", (i32)i + 1);
                scriviTesto(ren, 66, y, buf, i == 0 ? ACCENTO : col);
            } else {
                scriviTesto(ren, 66, y, "-", TONO_CHIARO);
            }
            // Il nostro nome in grande, gli altri piu' piccoli (Andrea 09/11):
            // il nostro risultato si trova subito.
            // Andrea 11/11: le nostre iniziali al posto di "YOU" (le ultime salvate).
            // Nome e tempo nostri col font principale: il grassetto, che non
            // ha una misura piu' piccola, qui era troppo grande (Andrea 11/11 sera).
            if (c.giocatore) scriviTesto(ren, 96, y, nomeVis_.c_str(), ferma ? col : TONO_CHIARO);
            else scriviTesto(ren, 97, y + 2, c.nome, ferma ? col : TONO_CHIARO, 0);
            // Linea chiara di 1 px fra un pilota e l'altro.
            if (i + 1 < arrivo_.size()) fb.fillRect(56, y + 10, 263, y + 10, TONO_CHIARO);
            if (ferma) {
                formattaTempo(tempo, sizeof(tempo), c.tempoS);
                scriviTesto(ren, 170, y, tempo, col);
                if (i > 0) {
                    std::snprintf(buf, sizeof(buf), "+%.2f", c.tempoS - arrivo_[0].tempoS);
                    scriviTesto(ren, 260 - ren.larghezzaTesto(buf, 1), y, buf, col); // distacchi allineati a destra
                }
            } else {
                // Cronometri che girano: cifre a caso dal tempo e dalla riga.
                const u32 h = ((u32)(timerS_ * 30.0f) * 2654435761u) ^ (u32)(i * 40503u);
                std::snprintf(tempo, sizeof(tempo), "%d'%02d\"%02d", (i32)(h % 3) + 1, (i32)((h >> 4) % 60), (i32)((h >> 10) % 100));
                scriviTesto(ren, 170, y, tempo, TONO_CHIARO);
            }
        }
        if (consulto) {
            const char* attesa = "HOLD ON..."; // Andrea 09/11
            scriviTesto(ren, 160 - ren.larghezzaTesto(attesa, 1) / 2, 147, attesa, TONO_TESTO);
            return;
        }
        if (ferme < arrivo_.size()) return;
        // Verdetto: il vincitore ha il trofeo (la scritta lampeggia oro/bianco),
        // gli altri la loro posizione.
        i32 pos = 0;
        for (size_t i = 0; i < arrivo_.size(); ++i) if (arrivo_[i].giocatore) pos = (i32)i + 1;
        const f32 dalVerdetto = timerS_ - CONSULTO_S - (f32)arrivo_.size() * RIGA_CLASSIFICA_S;
        if (pos == 1) {
            // Born2bSporty anche qui (Andrea 11/11 sera); lampeggia lime/bianco.
            const char* v = "WINNER!";
            const i32 w = ren.larghezzaTitolo(v, 2);
            const u32 c = std::fmod(dalVerdetto, 0.4f) < 0.2f ? ACCENTO : BIANCO;
            // Fra l'ultima riga e il bordo restano 9 px sopra e 9 sotto la scritta.
            scriviTitolo(ren, 160 - w / 2, 140, v, c, 2);
            trofeo(fb, 160 - w / 2 - 18, 146);
            trofeo(fb, 160 + w / 2 + 8, 146);
        } else if (pos > 0) {
            static const char* SUFF[4] = {"th", "st", "nd", "rd"};
            const char* suff = (pos % 100 >= 11 && pos % 100 <= 13) || pos % 10 > 3 ? SUFF[0] : SUFF[pos % 10];
            std::snprintf(buf, sizeof(buf), "You finished %d%s", pos, suff);
            scriviTitolo(ren, 160 - ren.larghezzaTitolo(buf, 1) / 2, 146, buf, pos <= 3 ? ACCENTO : BIANCO);
        }
        // Niente POINTS (Andrea 11/11 sera: non si riferiscono a niente).
        // URTI / CIGLIO tolti dalla classifica (Andrea 06/11).
    }
    // Trofeo pixel 10x12: coppa oro con manici, gambo e base scura.
    static void trofeo(Framebuffer& fb, i32 x, i32 y) {
        const u32 oro = ACCENTO, ombra = 0xFF749034u, base = TONO_CHIARO; // coppa nel colore d'accento
        fb.fillRect(x + 1, y, x + 8, y + 5, oro);
        fb.fillRect(x + 2, y + 6, x + 7, y + 6, oro);
        fb.fillRect(x + 6, y + 1, x + 7, y + 5, ombra);
        fb.fillRect(x, y + 1, x, y + 3, oro);         // manico sinistro
        fb.fillRect(x + 9, y + 1, x + 9, y + 3, oro); // manico destro
        fb.fillRect(x + 4, y + 7, x + 5, y + 9, ombra);
        fb.fillRect(x + 2, y + 10, x + 7, y + 11, base);
        fb.fillRect(x + 3, y + 1, x + 3, y + 3, BIANCO); // riflesso
    }
    void esci(Game&) override {}
    FaseId prossima() const override { return FaseId::Menu; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Risultati"; }
private:
    f32 timerS_ = 0.0f;  // dall'entrata (consulto e righe della classifica)
    f32 passoS_ = 0.0f;  // dall'inizio del passo corrente (lampeggi)
    f32 fermoS_ = 0.0f;  // senza tasti premuti
    i32 punteggio_ = 0;
    i32 posizione_ = 1;  // posizione nella tabella HIGH SCORES
    bool finita_ = false;
    Passo passo_ = Passo::Nome;
    char nome_[NOME_LETTERE + 1]; // le sei caselle (spazio = vuota)
    std::string nomeVis_ = "PLAYER"; // il nome scritto (salvato in salvataggi/giocatore.json)
    i32 nomePos_ = 0;    // lettera in uso 0..5
    bool singola_ = false; // corsa singola (titolo della classifica)
    i32 sel_ = 0;        // scelta finale: serie, singola, menu
    std::vector<PunteggioEntry> tabella_;
    std::vector<Game::Classificato> arrivo_; // classifica sul tempo, solo dopo l'arrivo
};

// ---------------------------------------------------------------------------
// GestoreFasi
// ---------------------------------------------------------------------------

GestoreFasi::GestoreFasi() {
    // L'entrata vera avviene in cambia() con il Game già costruito
    // (chiamato dal costruttore di Game).
    fase_ = crea(attuale_);
}

GestoreFasi::~GestoreFasi() = default;

std::unique_ptr<Fase> GestoreFasi::crea(FaseId id) {
    switch (id) {
        case FaseId::Splash:    return std::make_unique<SplashFase>();
        case FaseId::Menu:      return std::make_unique<MenuFase>();
        case FaseId::Gara:      return std::make_unique<GaraFase>();
        case FaseId::FineTempo: return std::make_unique<FineTempoFase>();
        case FaseId::Risultati: return std::make_unique<RisultatiFase>();
    }
    return std::make_unique<MenuFase>();
}

void GestoreFasi::cambia(FaseId id, Game& gioco) {
    if (inAggiorna_) {
        // Il cambio avviene alla fine di aggiorna(): la fase corrente sta ancora girando.
        cambioRimandato_ = true;
        fasePendente_ = id;
        return;
    }
    // Dissolvenza (Andrea 29/12, vedi dissolvenza()) all'inizio della gara e
    // verso la classifica. Nella prima meta' la fase vecchia resta (e attuale()
    // non cambia, cosi' Game disegna ancora la sua scena) e si spegne; poi si
    // cambia fase e la nuova si accende. In corsa mai: Gara -> FineTempo e'
    // la stessa strada e resta un cambio secco.
    // Logo e menu non sfumano mai (Andrea 29/12: "l'occhio fa un po' un
    // effetto strano"): fra loro lo stacco e' netto, dal menu la gara si
    // rivela subito dal nero, e verso il menu la strada va al nero e basta.
    const bool sfuma =
        (attuale_ == FaseId::FineTempo && id == FaseId::Risultati) ||
        (attuale_ == FaseId::Risultati && (id == FaseId::Menu || id == FaseId::Gara)) || // menu o rigioca (11/11)
        (attuale_ == FaseId::Gara && id == FaseId::Menu) || // V49 V1 pausa_menu
        (gioco.inDemo() && id == FaseId::Menu);             // uscita dalla demo (Andrea 04/12)
    if (fadeSt_ == FadeState::Out) {
        faseProssimaFade_ = id; // cambio chiesto mentre si spegne: vince l'ultimo
        return;
    }
    if (sfuma) {
        // Se si stava ancora accendendo si spegne dalla luce raggiunta, senza salti.
        const f32 spento = fadeSt_ == FadeState::In ? std::max(0.0f, 1.0f - fadeT_ / durataDissolvenza()) : 0.0f;
        fadeSt_ = FadeState::Out;
        faseProssimaFade_ = id;
        fadeT_ = spento * durataDissolvenza();
        return;
    }
    fadeSt_ = attuale_ == FaseId::Menu && id == FaseId::Gara ? FadeState::In : FadeState::None;
    fadeT_ = 0.0f;
    if (fase_) fase_->esci(gioco);
    fase_ = crea(id);
    attuale_ = id;
    if (fase_) fase_->entra(gioco);
}

// Secondi della dissolvenza in corso.
f32 GestoreFasi::durataDissolvenza() const {
    if (fadeSt_ == FadeState::Out) return faseProssimaFade_ == FaseId::Menu ? SPEGNE_VERSO_MENU_S : SPEGNE_S;
    return attuale_ == FaseId::Risultati ? ACCENDE_CLASSIFICA_S : PARTENZA_FADE_S;
}

void GestoreFasi::aggiorna(Game& gioco, f32 dt) {
    if (fadeSt_ == FadeState::Out) {
        fadeT_ += dt;
        if (fadeT_ >= durataDissolvenza()) {
            fadeSt_ = faseProssimaFade_ == FaseId::Menu ? FadeState::None : FadeState::In;
            fadeT_ = 0.0f;
            if (fase_) fase_->esci(gioco);
            fase_ = crea(faseProssimaFade_);
            attuale_ = faseProssimaFade_;
            if (fase_) fase_->entra(gioco);
        }
        return;
    }
    if (fadeSt_ == FadeState::In) {
        fadeT_ += dt;
        if (fadeT_ >= durataDissolvenza()) {
            fadeSt_ = FadeState::None;
            fadeT_ = 0.0f;
        }
        // La gara gira gia' mentre schiarisce; la classifica aspetta la fine,
        // se no le righe entrerebbero al buio.
        if (attuale_ == FaseId::Risultati) return;
    }
    if (!fase_) return;
    inAggiorna_ = true;
    cambioRimandato_ = false;
    fase_->aggiorna(gioco, dt);
    inAggiorna_ = false;
    // Un cambio chiesto durante aggiorna() (es. menu che avvia la gara) vince
    // su prossima(): una sola transizione per tick.
    if (cambioRimandato_) {
        cambioRimandato_ = false;
        cambia(fasePendente_, gioco);
    } else if (fase_->finita()) {
        cambia(fase_->prossima(), gioco);
    }
}

// Dissolvenza come su Mega Drive (Andrea 29/12, video di Bofner). L'occhio
// pesa i colori in modo diverso (Y = 0.21 R + 0.72 G + 0.07 B): accendendo un
// canale alla volta, blu poi verde poi rosso, i passaggi sono il triplo e la
// luce sale piano. L'immagine emerge dal blu. In uscita si spegne prima il
// rosso, poi il verde, poi il blu. Solo somme e confronti, niente tabelle.
// Provato anche il ritmo sulla chiarezza L* (Color FAQ di Poynton): Andrea
// preferisce questo, come Sonic (29/12).
void GestoreFasi::dissolvenza(Framebuffer& fb) const {
    if (fadeSt_ == FadeState::None) return;
    constexpr i32 PIENO = 255 * 3; // i tre canali in fila
    // Avanza a scatti, non in modo continuo: ogni passo resta fermo alcuni
    // fotogrammi (6 all'inizio della gara), come una palette riscritta.
    const i32 scatto = (i32)(std::clamp(fadeT_ / durataDissolvenza(), 0.0f, 1.0f) * (f32)DISSOLVENZA_PASSI + 0.01f);
    const i32 passo = scatto * PIENO / DISSOLVENZA_PASSI;
    u32* d = fb.data();
    constexpr i32 N = Framebuffer::WIDTH * Framebuffer::HEIGHT;
    if (fadeSt_ == FadeState::In) {
        for (i32 i = 0; i < N; ++i) {
            const i32 r = (i32)((d[i] >> 16) & 0xFFu), g = (i32)((d[i] >> 8) & 0xFFu), b = (i32)(d[i] & 0xFFu);
            const i32 b1 = std::min(b, passo);
            const i32 g1 = std::min(g, passo - b1);
            const i32 r1 = std::min(r, passo - b1 - g1);
            d[i] = 0xFF000000u | ((u32)r1 << 16) | ((u32)g1 << 8) | (u32)b1;
        }
    } else if (faseProssimaFade_ == FaseId::Menu) {
        const u32 luce = (u32)(PIENO - passo) * 256u / (u32)PIENO; // al nero, i tre canali insieme
        for (i32 i = 0; i < N; ++i)
            d[i] = 0xFF000000u | ((((d[i] >> 16) & 0xFFu) * luce >> 8) << 16) |
                   ((((d[i] >> 8) & 0xFFu) * luce >> 8) << 8) | ((d[i] & 0xFFu) * luce >> 8);
    } else {
        for (i32 i = 0; i < N; ++i) {
            const i32 r = (i32)((d[i] >> 16) & 0xFFu), g = (i32)((d[i] >> 8) & 0xFFu), b = (i32)(d[i] & 0xFFu);
            const i32 r1 = std::min(r, passo); // quanto si toglie a ogni canale
            const i32 g1 = std::min(g, passo - r1);
            const i32 b1 = std::min(b, passo - r1 - g1);
            d[i] = 0xFF000000u | ((u32)(r - r1) << 16) | ((u32)(g - g1) << 8) | (u32)(b - b1);
        }
    }
}

void GestoreFasi::disegna(Renderer& ren, Framebuffer& fb) const {
    if (fase_) fase_->disegna(ren, fb);
}


} // namespace sgl
