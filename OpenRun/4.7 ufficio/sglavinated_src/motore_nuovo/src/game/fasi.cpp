// SPDX-License-Identifier: MIT
#include "game/fasi.h"
#include "game/game.h"
#include "game/salvataggi.h" // blocco ARC1: nome del giocatore salvato in salvataggi/giocatore.json
#include "core/json_mini.h"
#include "render/renderer.h"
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
constexpr f32 SPLASH_DURATA_S = 2.0f;   // logo, poi menu da solo o con un tasto
// Una meta' della dissolvenza (spegnersi o accendersi): 21 fotogrammi a 60 Hz,
// uno per passo di colore del Mega Drive (7 per canale, tre canali in fila).
constexpr f32 DISSOLVENZA_S = PARTENZA_FADE_S;
constexpr f32 CARICAMENTO_S = 1.2f;     // V49 schermata_caricamento: la barra si riempie in questo tempo
constexpr i32 CARICAMENTO_LARGA = 96;   // barra sottile sotto LOADING, dove poi va PRESS START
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

// Scurisce un rettangolo del framebuffer (pannello sopra la scena di gioco).
void scurisci(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1, u32 percento) {
    u32* d = fb.data();
    for (i32 y = std::max(0, y0); y <= std::min(Framebuffer::HEIGHT - 1, y1); ++y)
        for (i32 x = std::max(0, x0); x <= std::min(Framebuffer::WIDTH - 1, x1); ++x) {
            const u32 c = d[y * Framebuffer::WIDTH + x];
            d[y * Framebuffer::WIDTH + x] = 0xFF000000u | ((((c >> 16) & 0xFFu) * percento / 100) << 16) |
                                            ((((c >> 8) & 0xFFu) * percento / 100) << 8) | ((c & 0xFFu) * percento / 100);
        }
}

// Tempo M'SS"CC (come il TOTALE dell'HUD).
void formattaTempo(char* buf, size_t n, f32 secondi) {
    const i32 cs = (i32)(secondi * 100.0f + 0.5f);
    std::snprintf(buf, n, "%d'%02d\"%02d", cs / 6000, (cs / 100) % 60, cs % 100);
}
} // namespace

// ---------------------------------------------------------------------------
// Fase: Splash (logo e caricamento, poi menu)
// ---------------------------------------------------------------------------

class SplashFase : public Fase {
public:
    SplashFase() : timerS_(0.0f), finita_(false) {}
    void entra(Game& gioco) override {
        timerS_ = 0.0f; finita_ = false;
        caricaS_ = gioco.iniziaCaricamento() ? 0.0f : -1.0f; // V49 schermata_caricamento
    }
    void aggiorna(Game& gioco, f32 dt) override {
        const Pad& p = gioco.input();
        if (caricaS_ >= 0.0f) {
            // V49 schermata_caricamento: prima LOADING, poi logo e PRESS START
            // (che restano i loro 2 s). Un tasto fa come sullo splash: menu.
            caricaS_ += dt;
            if (p.pressed != 0ull) { gioco.fineCaricamento(); finita_ = true; return; }
            if (caricaS_ >= CARICAMENTO_S) { caricaS_ = -1.0f; gioco.fineCaricamento(); }
            return;
        }
        timerS_ += dt;
        if (p.pressed != 0ull || timerS_ >= SPLASH_DURATA_S) finita_ = true;
    }
    void disegna(Renderer& ren, Framebuffer& fb) const override {
        if (caricaS_ >= 0.0f) {
            // V49 schermata_caricamento (Andrea 14/12: "semplificherei al
            // massimo, lime green come colore principale, il logo sopra"):
            // logo dove sta nello splash, LOADING e una barra sottile lime.
            constexpr u32 LIME = 0xFFB4F02Cu;   // l'accento del menu
            constexpr u32 TRACCIA = 0xFF34461Au; // la stessa barra, spenta
            if (ren.haLogo()) ren.drawLogo(160, 46);
            const char* testo = "LOADING";
            ren.drawTesto(160 - ren.larghezzaTesto(testo, 1) / 2, 134, testo, LIME, 1, true);
            const i32 x0 = 160 - CARICAMENTO_LARGA / 2, x1 = x0 + CARICAMENTO_LARGA - 1;
            fb.fillRect(x0, 147, x1, 148, TRACCIA);
            const i32 pieni = std::min(CARICAMENTO_LARGA, (i32)(caricaS_ / CARICAMENTO_S * (f32)CARICAMENTO_LARGA));
            if (pieni > 0) fb.fillRect(x0, 147, x0 + pieni - 1, 148, LIME);
            return;
        }
        // Logo ufficiale di Andrea (04/12) anche qui, al posto della scritta
        // segnaposto: centrato sopra PRESS START. Senza logo resta la scritta.
        if (ren.haLogo()) {
            ren.drawLogo(160, 46);
            const char* premi = "PRESS START";
            ren.drawTesto(160 - ren.larghezzaTesto(premi, 1) / 2, 136, premi, 0xFFA0A0A0u, 1, true);
            return;
        }
        // Placeholder del titolo: @grafico consegna lo schermo di splash (D15/D16).
        const char* titolo = "OPEN RUN";
        const i32 w = ren.larghezzaTitolo(titolo, 2);
        fb.fillRect(160 - w / 2 - 8, 76, 160 + w / 2 + 8, 116, 0xFF6060A0u);
        ren.drawTitolo(160 - w / 2, 83, titolo, 0xFFFFFFFFu, 2, true); // font grassetto (Andrea 09/11)
        const char* premi = "PRESS START";
        ren.drawTesto(160 - ren.larghezzaTesto(premi, 1) / 2, 136, premi, 0xFFA0A0A0u, 1, true);
    }
    void esci(Game& gioco) override { gioco.fineCaricamento(); }
    FaseId prossima() const override { return FaseId::Menu; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Splash"; }
private:
    f32 timerS_;
    bool finita_;
    f32 caricaS_ = -1.0f; // V49 schermata_caricamento: secondi di LOADING (-1 = niente)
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
        if (radio_) { disegnaConRadio(ren); return; }
        // Logo segnaposto OPEN RUN (Andrea 08/11): solo la scritta, nient'altro.
        // Il PNG e' in GRAFICA/ui/logo/logo_openrun.png.
        // Logo ufficiale di Andrea (04/12): alto 78 px, da y=12 a y=90,
        // sopra le voci (98). Lo ricava GRAFICA/ui/logo/converti_logo.py.
        if (ren.haLogo()) ren.drawLogo(160, 12);
        else {
            const char* titolo = "OPEN RUN";
            const i32 w = ren.larghezzaTitolo(titolo, 2);
            ren.drawTitolo(160 - w / 2, 52, titolo, 0xFFFFFFFFu, 2, true);
        }
        static const char* voci[3] = { "RACE SERIES", "SINGLE RACE", "EXIT" };
        // La riga del livello sta sotto SINGLE RACE: EXIT scende di 10 px.
        static constexpr i32 Y[3] = { 98, 114, 140 };
        for (i32 i = 0; i < 3; ++i) {
            // Voci col font grassetto (Andrea 09/11), il testo d'aiuto resta piccolo.
            i32 wi = ren.larghezzaTitolo(voci[i], 1);
            u32 colore = (i == sel_) ? 0xFFFFFFFFu : 0xFFA0A0A0u;
            ren.drawTitolo(160 - wi / 2, Y[i], voci[i], colore, 1, true);
            if (i == sel_) ren.drawTitolo(160 - wi / 2 - 12, Y[i], ">", 0xFFFFFFFFu, 1, true);
        }
        if (!livelli_.empty()) {
            char buf[40];
            // Solo "ROUTE n" (Andrea 11/11 sera): i nomi interni dei livelli
            // restano segreti per chi gioca.
            if (sel_ == 1) std::snprintf(buf, sizeof(buf), "< ROUTE %d >", liv_ + 1);
            else std::snprintf(buf, sizeof(buf), "ROUTE %d", liv_ + 1);
            ren.drawTesto(160 - ren.larghezzaTesto(buf, 1) / 2, 129, buf, sel_ == 1 ? 0xFFB4F02Cu /* = ACCENTO */ : 0xFF808080u, 1, true);
        }
        (void)fb;
        const char* aiuto = sel_ == 1 ? "LEFT/RIGHT: ROUTE  START: OK" : "UP/DOWN: CHOOSE  START: OK";
        ren.drawTesto(160 - ren.larghezzaTesto(aiuto, 1) / 2, 166, aiuto, 0xFFA0A0A0u, 1, true);
    }
    void esci(Game&) override {}
    FaseId prossima() const override { return prossima_; }
    bool finita() const override { return finita_; }
    const char* nome() const override { return "Menu"; }
private:
    // V49 menu_radio: stesse voci, stessi colori e font, piu' OPENRUN RADIO
    // col nome del brano sotto (come ROUTE sotto SINGLE RACE).
    static constexpr i32 VOCE_RADIO = 2;
    void disegnaConRadio(Renderer& ren) const {
        if (ren.haLogo()) ren.drawLogo(160, 10);
        else {
            const char* titolo = "OPEN RUN";
            const i32 w = ren.larghezzaTitolo(titolo, 2);
            ren.drawTitolo(160 - w / 2, 48, titolo, 0xFFFFFFFFu, 2, true);
        }
        static const char* voci[4] = { "RACE SERIES", "SINGLE RACE", "OPENRUN RADIO", "EXIT" };
        static constexpr i32 Y[4] = { 94, 109, 135, 161 };
        for (i32 i = 0; i < 4; ++i) {
            const i32 wi = ren.larghezzaTitolo(voci[i], 1);
            const u32 colore = (i == sel_) ? 0xFFFFFFFFu : 0xFFA0A0A0u;
            ren.drawTitolo(160 - wi / 2, Y[i], voci[i], colore, 1, true);
            if (i == sel_) ren.drawTitolo(160 - wi / 2 - 12, Y[i], ">", 0xFFFFFFFFu, 1, true);
        }
        char buf[48];
        if (!livelli_.empty()) {
            if (sel_ == 1) std::snprintf(buf, sizeof(buf), "< ROUTE %d >", liv_ + 1);
            else std::snprintf(buf, sizeof(buf), "ROUTE %d", liv_ + 1);
            ren.drawTesto(160 - ren.larghezzaTesto(buf, 1) / 2, 124, buf, sel_ == 1 ? 0xFFB4F02Cu : 0xFF808080u, 1, true);
        }
        const char* brano = titoloRadio_ ? titoloRadio_ : "";
        if (sel_ == VOCE_RADIO) std::snprintf(buf, sizeof(buf), "< %s >", brano);
        else std::snprintf(buf, sizeof(buf), "%s", brano);
        ren.drawTesto(160 - ren.larghezzaTesto(buf, 1) / 2, 150, buf, sel_ == VOCE_RADIO ? 0xFFB4F02Cu : 0xFF808080u, 1, true);
        const char* aiuto = sel_ == 1 ? "LEFT/RIGHT: ROUTE  START: OK"
                          : sel_ == VOCE_RADIO ? "LEFT/RIGHT: CHANGE STATION"
                          : "UP/DOWN: CHOOSE  START: OK";
        ren.drawTesto(160 - ren.larghezzaTesto(aiuto, 1) / 2, 180, aiuto, 0xFFA0A0A0u, 1, true);
    }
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
        ren.drawTitolo(160 - w / 2, 96, testo, 0xFFFF0000u, 2, true);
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

// Pannello scuro con bordo di 1 px (stesso stile della classifica del 09/11).
void pannello(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1) {
    scurisci(fb, x0, y0, x1, y1, 30);
    fb.fillRect(x0, y0, x1, y0, 0xFF909090u);
    fb.fillRect(x0, y1, x1, y1, 0xFF909090u);
    fb.fillRect(x0, y0, x0, y1, 0xFF909090u);
    fb.fillRect(x1, y0, x1, y1, 0xFF909090u);
}

// Velo bianco trasparente (Andrea 11/11 sera: evidenza in bianco e nero,
// niente colore): schiarisce il fondo di un quarto. Solo interi.
void velo(Framebuffer& fb, i32 x0, i32 y0, i32 x1, i32 y1) {
    u32* d = fb.data();
    for (i32 y = std::max(0, y0); y <= std::min(Framebuffer::HEIGHT - 1, y1); ++y)
        for (i32 x = std::max(0, x0); x <= std::min(Framebuffer::WIDTH - 1, x1); ++x) {
            const u32 c = d[y * Framebuffer::WIDTH + x];
            const u32 r = (c >> 16) & 0xFFu, g = (c >> 8) & 0xFFu, b = c & 0xFFu;
            d[y * Framebuffer::WIDTH + x] = 0xFF000000u | ((r + (255 - r) / 4) << 16) |
                                            ((g + (255 - g) / 4) << 8) | (b + (255 - b) / 4);
        }
}

// Colore d'accento della UI (Andrea 11/11 sera): un solo colore
// riconoscibile, verde lime al posto del giallo; il resto bianco e grigi.
constexpr u32 ACCENTO = 0xFFB4F02Cu;

// Titolo col grassetto e le lettere un po' piu' larghe (aria fra una e l'altra).
void titoloSpaziato(Renderer& ren, i32 cx, i32 y, const char* t, u32 col, i32 scala, i32 aria) {
    i32 w = 0, n = 0;
    for (const char* c = t; *c; ++c, ++n) { const char l[2] = {*c, 0}; w += Renderer::larghezzaTitolo(l, scala) + scala; }
    w += aria * (n - 1) - scala;
    i32 x = cx - w / 2;
    for (const char* c = t; *c; ++c) {
        const char l[2] = {*c, 0};
        ren.drawTitolo(x, y, l, col, scala, true);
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
        constexpr i32 SU = 4, GIU = 156;
        pannello(fb, 48, SU, 271, GIU);
        const char* titolo = "Enter your name"; // frase: minuscole col grassetto (Andrea 11/11 sera)
        titoloSpaziato(ren, 160, 16, titolo, 0xFFFFFFFFu, 1, 1);
        constexpr i32 CASELLA = 26, PASSO = 30, Y = 66;
        const i32 x0 = 160 - (PASSO * (NOME_LETTERE - 1) + CASELLA) / 2;
        const bool acceso = std::fmod(passoS_, 0.5f) < 0.3f;
        for (i32 i = 0; i < NOME_LETTERE; ++i) {
            const i32 x = x0 + i * PASSO;
            const bool qui = i == nomePos_;
            // Bianco e nero: velo chiaro sulla casella in uso, scuro sulle altre.
            if (qui) velo(fb, x, Y, x + CASELLA - 1, Y + CASELLA - 1);
            else scurisci(fb, x, Y, x + CASELLA - 1, Y + CASELLA - 1, 55);
            fb.fillRect(x, Y + CASELLA, x + CASELLA - 1, Y + CASELLA, qui ? 0xFFFFFFFFu : 0xFF707070u);
            const char l[2] = { nome_[i], '\0' };
            const u32 col = qui ? (acceso ? ACCENTO : 0xFFFFFFFFu) : 0xFFFFFFFFu;
            ren.drawTitolo(x + CASELLA / 2 - ren.larghezzaTitolo(l, 2) / 2, Y, l, col, 2, true);
            if (qui) {
                freccia(fb, x + CASELLA / 2, Y - 7, true, 0xFFFFFFFFu);
                freccia(fb, x + CASELLA / 2, Y + CASELLA + 5, false, 0xFFFFFFFFu);
            }
        }
        ren.drawTesto(160 - ren.larghezzaTesto("UP/DOWN  LETTER", 1) / 2, 122, "UP/DOWN  LETTER", 0xFFA0A0A0u, 1, true);
        ren.drawTesto(160 - ren.larghezzaTesto("A  NEXT    B  BACK", 1) / 2, 133, "A  NEXT    B  BACK", 0xFFA0A0A0u, 1, true);
        ren.drawTesto(160 - ren.larghezzaTesto("START  OK", 1) / 2, 144, "START  OK", 0xFFA0A0A0u, 1, true);
    }

    // Passo 3: tabella HIGH SCORES (la nostra riga evidenziata) e sotto le
    // stesse voci del menu principale, la corsa appena fatta gia' scelta.
    void disegnaScelta(Renderer& ren, Framebuffer& fb) const {
        pannello(fb, 48, 4, 271, 214);
        const char* titolo = "HIGH SCORES";
        titoloSpaziato(ren, 160, 6, titolo, 0xFFFFFFFFu, 1, 2);
        const char* quale = singola_ ? "SINGLE RACE" : "RACE SERIES";
        ren.drawTesto(160 - ren.larghezzaTesto(quale, 0) / 2, 21, quale, 0xFFA0A0A0u, 0, true);
        char buf[32];
        for (size_t i = 0; i < tabella_.size(); ++i) {
            const PunteggioEntry& e = tabella_[i];
            const i32 y = 28 + (i32)i * 11;
            const i32 pos = e.nostro ? posizione_ : (i32)i + 1;
            if (e.nostro) velo(fb, 56, y - 2, 263, y + 8);
            const u32 col = e.nostro ? (std::fmod(passoS_, 0.5f) < 0.3f ? ACCENTO : 0xFFFFFFFFu) : 0xFFB0B0B0u;
            std::snprintf(buf, sizeof(buf), "%d", pos);
            ren.drawTesto(80 - ren.larghezzaTesto(buf, 1), y, buf, pos == 1 ? ACCENTO : col, 1, true);
            ren.drawTesto(104, y, e.nome.c_str(), col, 1, true);
            std::snprintf(buf, sizeof(buf), "%d", e.punti);
            const i32 xPunti = 240 - ren.larghezzaTesto(buf, 1);
            // Puntini fra nome e punti (Andrea 12/11: troppo vuoto in mezzo),
            // uno ogni 3 px sulla riga di base, grigi come i separatori.
            for (i32 x = 104 + ren.larghezzaTesto(e.nome.c_str(), 1) + 4; x < xPunti - 4; x += 3)
                fb.fillRect(x, y + 6, x, y + 6, e.nostro ? 0xFFFFFFFFu : 0xFF9898B0u); // come le linee della classifica
            ren.drawTesto(xPunti, y, buf, col, 1, true);
        }
        fb.fillRect(56, 145, 263, 145, 0xFF9898B0u);
        static const char* voci[3] = { "RACE SERIES", "SINGLE RACE", "MAIN MENU" };
        for (i32 i = 0; i < 3; ++i) {
            const i32 wi = ren.larghezzaTitolo(voci[i], 1);
            const u32 colore = (i == sel_) ? 0xFFFFFFFFu : 0xFFA0A0A0u;
            ren.drawTitolo(160 - wi / 2, 152 + i * 20, voci[i], colore, 1, true);
            if (i == sel_) ren.drawTitolo(160 - wi / 2 - 12, 152 + i * 20, ">", 0xFFFFFFFFu, 1, true);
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
        // Pannello basso (Andrea 09/11): finisce a y 156, cosi' sotto si vede
        // la premiazione intorno all'auto.
        constexpr i32 SU = 4, GIU = 156;
        scurisci(fb, 48, SU, 271, GIU, 30);
        fb.fillRect(48, SU, 271, SU, 0xFF909090u);
        fb.fillRect(48, GIU, 271, GIU, 0xFF909090u);
        fb.fillRect(48, SU, 48, GIU, 0xFF909090u);
        fb.fillRect(271, SU, 271, GIU, 0xFF909090u);
        const bool consulto = timerS_ < CONSULTO_S;
        // Andrea 11/11 sera: "TOURNAMENT RESULTS" (corsa singola: "RACE RESULTS").
        const char* titolo = consulto ? "FINAL CHECK" : (singola_ ? "RACE RESULTS" : "TOURNAMENT RESULTS");
        if (!consulto || std::fmod(timerS_, 0.5f) < 0.35f)
            titoloSpaziato(ren, 160, 10, titolo, 0xFFFFFFFFu, 1, 1); // 11/11 sera: piu' piccolo, con aria
        ren.drawTesto(64, 29, "POS", 0xFFA0A0A0u, 0, true);
        ren.drawTesto(96, 29, "DRIVER", 0xFFA0A0A0u, 0, true);
        ren.drawTesto(170, 29, "TIME", 0xFFA0A0A0u, 0, true);
        ren.drawTesto(226, 29, "GAP", 0xFFA0A0A0u, 0, true);
        char buf[32], tempo[24];
        // Durante il consulto tutte le righe ci sono, coi tempi che girano;
        // poi si fermano una alla volta dall'alto.
        const size_t ferme = consulto ? 0 : std::min(arrivo_.size(), (size_t)((timerS_ - CONSULTO_S) / RIGA_CLASSIFICA_S) + 1);
        for (size_t i = 0; i < arrivo_.size(); ++i) {
            const Game::Classificato& c = arrivo_[i];
            const bool ferma = i < ferme;
            const i32 y = 38 + (i32)i * 11;
            if (c.giocatore && ferma) velo(fb, 56, y - 2, 266, y + 8);
            const u32 col = c.giocatore ? 0xFFFFFFFFu : 0xFFB0B0B0u;
            if (ferma) {
                std::snprintf(buf, sizeof(buf), "%d", (i32)i + 1);
                ren.drawTesto(66, y, buf, i == 0 ? ACCENTO : col, 1, true);
            } else {
                ren.drawTesto(66, y, "-", 0xFF707070u, 1, true);
            }
            // Il nostro nome in grande, gli altri piu' piccoli (Andrea 09/11):
            // il nostro risultato si trova subito.
            // Andrea 11/11: le nostre iniziali al posto di "YOU" (le ultime salvate).
            // Nome e tempo nostri col font principale: il grassetto, che non
            // ha una misura piu' piccola, qui era troppo grande (Andrea 11/11 sera).
            if (c.giocatore) ren.drawTesto(96, y, nomeVis_.c_str(), ferma ? col : 0xFF808080u, 1, true);
            else ren.drawTesto(96, y + 2, c.nome, ferma ? col : 0xFF808080u, 0, true);
            // Linea chiara di 1 px fra un pilota e l'altro.
            if (i + 1 < arrivo_.size()) fb.fillRect(56, y + 9, 263, y + 9, 0xFF9898B0u);
            if (ferma) {
                formattaTempo(tempo, sizeof(tempo), c.tempoS);
                ren.drawTesto(170, y, tempo, col, 1, true);
                if (i > 0) {
                    std::snprintf(buf, sizeof(buf), "+%.2f", c.tempoS - arrivo_[0].tempoS);
                    ren.drawTesto(226, y, buf, col, 1, true);
                }
            } else {
                // Cronometri che girano: cifre a caso dal tempo e dalla riga.
                const u32 h = ((u32)(timerS_ * 30.0f) * 2654435761u) ^ (u32)(i * 40503u);
                std::snprintf(tempo, sizeof(tempo), "%d'%02d\"%02d", (i32)(h % 3) + 1, (i32)((h >> 4) % 60), (i32)((h >> 10) % 100));
                ren.drawTesto(170, y, tempo, 0xFF808080u, 1, true);
            }
        }
        if (consulto) {
            const char* attesa = "HOLD ON..."; // Andrea 09/11
            ren.drawTesto(160 - ren.larghezzaTesto(attesa, 1) / 2, 132, attesa, 0xFFA0A0A0u, 1, true);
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
            const u32 c = std::fmod(dalVerdetto, 0.4f) < 0.2f ? ACCENTO : 0xFFFFFFFFu;
            ren.drawTitolo(160 - w / 2, 126, v, c, 2, true);
            trofeo(fb, 160 - w / 2 - 18, 132);
            trofeo(fb, 160 + w / 2 + 8, 132);
        } else if (pos > 0) {
            static const char* SUFF[4] = {"th", "st", "nd", "rd"};
            const char* suff = (pos % 100 >= 11 && pos % 100 <= 13) || pos % 10 > 3 ? SUFF[0] : SUFF[pos % 10];
            std::snprintf(buf, sizeof(buf), "You finished %d%s", pos, suff);
            ren.drawTitolo(160 - ren.larghezzaTitolo(buf, 1) / 2, 132, buf, pos <= 3 ? ACCENTO : 0xFFFFFFFFu, 1, true);
        }
        // Niente POINTS (Andrea 11/11 sera: non si riferiscono a niente).
        // URTI / CIGLIO tolti dalla classifica (Andrea 06/11).
    }
    // Trofeo pixel 10x12: coppa oro con manici, gambo e base scura.
    static void trofeo(Framebuffer& fb, i32 x, i32 y) {
        const u32 oro = ACCENTO, ombra = 0xFF6E9A18u, base = 0xFF404040u; // coppa nel colore d'accento
        fb.fillRect(x + 1, y, x + 8, y + 5, oro);
        fb.fillRect(x + 2, y + 6, x + 7, y + 6, oro);
        fb.fillRect(x + 6, y + 1, x + 7, y + 5, ombra);
        fb.fillRect(x, y + 1, x, y + 3, oro);         // manico sinistro
        fb.fillRect(x + 9, y + 1, x + 9, y + 3, oro); // manico destro
        fb.fillRect(x + 4, y + 7, x + 5, y + 9, ombra);
        fb.fillRect(x + 2, y + 10, x + 7, y + 11, base);
        fb.fillRect(x + 3, y + 1, x + 3, y + 3, 0xFFFFFFFFu); // riflesso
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
        fadeT_ = fadeSt_ == FadeState::In ? std::max(0.0f, DISSOLVENZA_S - fadeT_) : 0.0f;
        fadeSt_ = FadeState::Out;
        faseProssimaFade_ = id;
        return;
    }
    fadeSt_ = attuale_ == FaseId::Menu && id == FaseId::Gara ? FadeState::In : FadeState::None;
    fadeT_ = 0.0f;
    if (fase_) fase_->esci(gioco);
    fase_ = crea(id);
    attuale_ = id;
    if (fase_) fase_->entra(gioco);
}

void GestoreFasi::aggiorna(Game& gioco, f32 dt) {
    if (fadeSt_ == FadeState::Out) {
        fadeT_ += dt;
        if (fadeT_ >= DISSOLVENZA_S) {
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
        if (fadeT_ >= DISSOLVENZA_S) {
            fadeSt_ = FadeState::None;
            fadeT_ = 0.0f;
        }
        // la fase nuova gira gia' mentre schiarisce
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
    const i32 passo = (i32)(std::clamp(fadeT_ / DISSOLVENZA_S, 0.0f, 1.0f) * (f32)PIENO + 0.5f);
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
