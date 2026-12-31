// SPDX-License-Identifier: MIT
#include "audio/mixer.h"
#include "xmp.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>

namespace sgl {

namespace {
xmp_context ctx(void* p) { return static_cast<xmp_context>(p); }

// Secondi per far scendere a ~1/e livelli e battito: i canali a lungo, il battito corto.
constexpr f32 DECADIMENTO_CANALE_S = 0.18f;
constexpr f32 DECADIMENTO_BATTITO_S = 0.12f;
constexpr i32 RIGHE_PER_BATTITO = 4; // convenzione tracker: un quarto ogni 4 righe

// Musica che reagisce (Andrea 07/11). Tutto dal vivo sul .xm: il canale si
// spegne col volume di canale di libxmp, tono e filtro sono interpolazioni
// del segnale gia' mixato. Costo: poche moltiplicazioni a campione.
constexpr f32 MUTE_SPEGNI_S = 0.03f;       // dissolvenza in uscita del canale
constexpr f32 MUTE_RIENTRO_S = 0.10f;      // dissolvenza in entrata
constexpr f32 MUTE_LIVELLO_SUONA = 0.15f;  // InfoMusica::livello sopra cui un canale "sta suonando"
constexpr f32 OVATTATO_FC_PIENA = 18000.0f; // Hz: filtro aperto
constexpr f32 OVATTATO_FC_CHIUSA = 650.0f;  // Hz: tutto ovattato
constexpr f32 OVATTATO_TEMPO_S = 0.12f;     // quanto ci mette ad aprirsi/chiudersi
constexpr f32 STRIDIO_VOLUME = 3600.0f;     // stridio pieno: si sente sopra il motore, sotto la musica
constexpr f32 STRIDIO_CAMPIONE_VOLUME = 0.20f; // registrazione dello stridio: sotto il motore
constexpr f32 BOTTA_VOLUME = 0.60f;         // registrazione della botta
constexpr f32 PALETTO_VOLUME = 0.65f;       // registrazione del paletto: sotto la botta tra auto
// Clacson (Andrea 31/12: "troppo alto"): re-fa# (era sol-si, una quarta sopra) e meta' volume.
constexpr f32 CLACSON_NOTA_A = 294.0f, CLACSON_NOTA_B = 370.0f; // Hz
constexpr f32 CLACSON_VOLUME = 1300.0f;
// Conto alla rovescia (Andrea 31/12: "troppo alto di tono"): un'ottava sotto, era 880 e 1760.
constexpr f32 BIP_CONTO_HZ = 440.0f, BIP_VIA_HZ = 880.0f;
constexpr f32 VOCE_STERZO_VOLUME = 0.35f;   // voce dello sterzo: picco ~10000, sopra lo stridio
} // namespace

Mixer::Mixer(u32 sampleRate) : sampleRate_(sampleRate) {}

Mixer::~Mixer() {
    if (!xmp_) return;
    if (suona_) { xmp_end_player(ctx(xmp_)); xmp_release_module(ctx(xmp_)); }
    xmp_free_context(ctx(xmp_));
}

namespace {
// WAV PCM 16 bit o 8 bit (mono o stereo -> mono). Cerca il blocco "fmt " e "data".
// L'8 bit (senza segno, come nei WAV) torna sulla stessa scala del 16 bit.
bool leggiWav(const std::string& path, std::vector<f32>& out, u32& rate) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    std::vector<u8> b;
    u8 buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) b.insert(b.end(), buf, buf + n);
    std::fclose(f);
    auto u32le = [&](size_t i) { return (u32)b[i] | ((u32)b[i + 1] << 8) | ((u32)b[i + 2] << 16) | ((u32)b[i + 3] << 24); };
    if (b.size() < 12 || std::memcmp(b.data(), "RIFF", 4) != 0 || std::memcmp(b.data() + 8, "WAVE", 4) != 0) return false;
    u32 canali = 0, bit = 0;
    for (size_t i = 12; i + 8 <= b.size();) {
        const u32 len = u32le(i + 4);
        const size_t d = i + 8;
        if (d + len > b.size()) break;
        if (std::memcmp(b.data() + i, "fmt ", 4) == 0 && len >= 16) {
            canali = b[d + 2] | (b[d + 3] << 8);
            rate = u32le(d + 4);
            bit = b[d + 14] | (b[d + 15] << 8);
        } else if (std::memcmp(b.data() + i, "data", 4) == 0 && canali > 0 && (bit == 16 || bit == 8)) {
            const u32 byte = bit / 8;
            const size_t campioni = len / (byte * canali);
            out.resize(campioni);
            for (size_t k = 0; k < campioni; ++k) {
                f32 s = 0.0f;
                for (u32 c = 0; c < canali; ++c) {
                    const size_t p = d + (k * canali + c) * byte;
                    s += bit == 16 ? (f32)(i16)(b[p] | (b[p + 1] << 8)) : ((f32)b[p] - 128.0f) * 256.0f;
                }
                out[k] = s / (f32)canali;
            }
            return campioni > 1;
        }
        i = d + len + (len & 1);
    }
    return false;
}

// Lettura con interpolazione lineare; giro = ricomincia dall'inizio.
f32 leggiCampione(const std::vector<f32>& d, f64& pos, f64 passo, bool giro) {
    const size_t n = d.size();
    if (giro) while (pos >= (f64)n) pos -= (f64)n;
    const size_t i0 = (size_t)pos;
    if (i0 >= n) return 0.0f;
    const size_t i1 = (i0 + 1 < n) ? i0 + 1 : (giro ? 0 : i0);
    const f32 fr = (f32)(pos - (f64)i0);
    pos += passo;
    return d[i0] + (d[i1] - d[i0]) * fr;
}
} // namespace

bool Mixer::caricaMotore(const std::string& cartella) {
    Campione a, m, p;
    if (!leggiWav(cartella + "minimo.wav", m.dati, m.rate) || !leggiWav(cartella + "pieno.wav", p.dati, p.rate))
        return false;
    if (!leggiWav(cartella + "accensione.wav", a.dati, a.rate)) a.dati.clear();
    motAcc_ = std::move(a);
    motMin_ = std::move(m);
    motPieno_ = std::move(p);
    return true;
}

// Un campione di motore (Andrea 13/11): al minimo il giro "minimo", spingendo sfuma
// nel giro "pieno"; il tono sale con i giri. Dopo un po' di silenzio, riaccendendo
// suona l'avviamento.
f32 Mixer::motoreCampionato(f32 rpm) {
    const f32 dtC = 1.0f / (f32)sampleRate_;
    // rpm < 0: pausa, motore zitto ma ancora acceso (alla ripresa niente avviamento).
    if (rpm > 1.0f && motSpentoS_ > 1.0f && !motAcc_.dati.empty()) posAcc_ = 0.0;
    if (rpm > 1.0f) motSpentoS_ = 0.0f;
    else if (rpm >= 0.0f) motSpentoS_ += dtC;
    rpm = std::max(0.0f, rpm);
    motRpm_ += (rpm - motRpm_) * (1.0f - std::exp(-dtC / 0.08f));
    const f32 r = std::max(0.0f, std::min(1.2f, motRpm_ / 8000.0f));
    const f32 livVoluto = rpm > 1.0f ? 0.55f + 0.45f * std::min(1.0f, r) : 0.0f;
    motLiv_ += (livVoluto - motLiv_) * (1.0f - std::exp(-dtC / 0.15f));
    f32 s = 0.0f;
    if (motLiv_ > 0.001f) {
        f32 w = (r - 0.12f) / 0.4f; // 0 = minimo, 1 = pieno
        w = std::max(0.0f, std::min(1.0f, w));
        w = w * w * (3.0f - 2.0f * w);
        const f64 kMin = (f64)motMin_.rate / (f64)sampleRate_;
        const f64 kPieno = (f64)motPieno_.rate / (f64)sampleRate_;
        const f32 sm = leggiCampione(motMin_.dati, posMin_, kMin * (0.85 + 0.7 * r), true);
        const f32 sp = leggiCampione(motPieno_.dati, posPieno_, kPieno * (0.7 + 0.75 * r), true);
        s = (sm * (1.0f - w) + sp * w) * motLiv_;
    }
    if (posAcc_ >= 0.0) {
        s += leggiCampione(motAcc_.dati, posAcc_, (f64)motAcc_.rate / (f64)sampleRate_, false);
        if (posAcc_ >= (f64)motAcc_.dati.size()) posAcc_ = -1.0;
    }
    return s * engineVol_ * 0.5f;
}

bool Mixer::caricaVoceSterzo(const std::string& path) {
    Campione v;
    if (!leggiWav(path, v.dati, v.rate) || v.rate == 0) return false;
    voceSterzo_ = std::move(v);
    posVoce_ = -1.0;
    return true;
}

bool Mixer::caricaStridio(const std::string& path) {
    Campione v;
    if (!leggiWav(path, v.dati, v.rate) || v.rate == 0) return false;
    stridioCampione_ = std::move(v);
    posStridio_ = 0.0;
    return true;
}

bool Mixer::caricaPattinata(const std::string& path) {
    Campione v;
    if (!leggiWav(path, v.dati, v.rate) || v.rate == 0) return false;
    pattinataCampione_ = std::move(v);
    posPattinata_ = 0.0;
    return true;
}

bool Mixer::caricaBotta(const std::string& path) {
    Campione v;
    if (!leggiWav(path, v.dati, v.rate) || v.rate == 0) return false;
    bottaCampione_ = std::move(v);
    return true;
}

bool Mixer::caricaPaletto(const std::string& path) {
    Campione v;
    if (!leggiWav(path, v.dati, v.rate) || v.rate == 0) return false;
    palettoCampione_ = std::move(v);
    return true;
}

bool Mixer::aggiungiBrano(const std::string& path, const std::string& titolo) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    Brano b;
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz > 0) {
        b.dati.resize((size_t)sz);
        if (std::fread(b.dati.data(), 1, (size_t)sz, f) != (size_t)sz) b.dati.clear();
    }
    std::fclose(f);
    if (b.dati.empty()) return false;

    if (!xmp_) xmp_ = xmp_create_context();
    if (!xmp_) return false;
    // Prova a leggerlo subito: un file rotto non entra nella radio.
    struct xmp_test_info ti;
    if (xmp_test_module_from_memory(b.dati.data(), (long)b.dati.size(), &ti) != 0) return false;
    b.titolo = titolo.empty() ? std::string(ti.name) : titolo;
    for (char& c : b.titolo) if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A'); // font HUD maiuscolo
    brani_.push_back(std::move(b));
    if (brani_.size() == 1) { curTrack_ = 0; avviaBrano(); }
    return true;
}

const char* Mixer::titoloBrano(i32 i) const {
    return (i >= 0 && i < numTracks()) ? brani_[(size_t)i].titolo.c_str() : "";
}

void Mixer::avviaBrano() {
    if (!xmp_ || brani_.empty()) return;
    if (suona_) { xmp_end_player(ctx(xmp_)); xmp_release_module(ctx(xmp_)); suona_ = false; }
    info_ = InfoMusica{};
    rigaPrec_ = -1;
    sorgente_.clear();
    letturaPos_ = 0.0;
    muteCanale_ = -1;
    muteVol_ = 100.0f;
    muteRientro_ = false;
    const Brano& b = brani_[(size_t)curTrack_];
    if (xmp_load_module_from_memory(ctx(xmp_), b.dati.data(), (long)b.dati.size()) != 0) return;
    if (xmp_start_player(ctx(xmp_), (int)sampleRate_, 0) != 0) { xmp_release_module(ctx(xmp_)); return; }
    xmp_set_player(ctx(xmp_), XMP_PLAYER_INTERP, XMP_INTERP_SPLINE);
    xmp_set_player(ctx(xmp_), XMP_PLAYER_AMP, 2); // default 1: troppo bassa sotto il motore
    suona_ = true;
    struct xmp_module_info mi;
    xmp_get_module_info(ctx(xmp_), &mi);
    info_.attiva = true;
    info_.titolo = b.titolo.c_str();
    info_.canali = std::min(mi.mod->chn, InfoMusica::MAX_CANALI);
}

void Mixer::selezionaBrano(i32 indice) {
    if (indice < 0 || indice >= numTracks()) return;
    curTrack_ = indice;
    avviaBrano();
}

void Mixer::aggiornaInfo(const i16* musica, i32 frames) {
    struct xmp_frame_info fi;
    xmp_get_frame_info(ctx(xmp_), &fi);
    const f32 dt = (f32)frames / (f32)sampleRate_;
    const f32 kCanale = std::exp(-dt / DECADIMENTO_CANALE_S);
    const f32 kBattito = std::exp(-dt / DECADIMENTO_BATTITO_S);

    info_.pattern = fi.pattern;
    info_.riga = fi.row;
    info_.bpm = fi.bpm;
    info_.battito *= kBattito;
    // Una nota tenuta resta accesa a meta' (in proporzione al volume del canale).
    for (i32 c = 0; c < info_.canali; ++c) {
        const struct xmp_channel_info& ci = fi.channel_info[c];
        info_.livello[c] = std::max(info_.livello[c] * kCanale, 0.45f * (f32)ci.volume / 64.0f);
        info_.nota[c] = (ci.volume > 0 && ci.note < XMP_MAX_KEYS) ? (i32)ci.note : -1;
    }

    // Riga nuova: ogni canale che attacca una nota si accende al suo volume.
    if (fi.row != rigaPrec_) {
        rigaPrec_ = fi.row;
        if (fi.row % RIGHE_PER_BATTITO == 0) info_.battito = 1.0f;
        for (i32 c = 0; c < info_.canali; ++c) {
            const struct xmp_channel_info& ci = fi.channel_info[c];
            if (ci.event.note > 0 && ci.event.note <= XMP_MAX_KEYS)
                info_.livello[c] = std::max(info_.livello[c], 0.35f + 0.65f * (f32)ci.volume / 64.0f);
        }
    }

    // Energia: valore medio assoluto del blocco, smorzato.
    f32 somma = 0.0f;
    for (i32 i = 0; i < frames * 2; ++i) somma += std::fabs((f32)musica[i]);
    const f32 e = std::min(1.0f, somma / (f32)(frames * 2) / 8000.0f);
    info_.energia = e > info_.energia ? e : info_.energia * kCanale + e * (1.0f - kCanale);
}

void Mixer::scuotiMusica(f32 forza) {
    if (!suona_) return;
    forza = std::clamp(forza, 0.0f, 1.0f);

    // 1) Calo di tono: un urto piu' forte di quello in corso lo fa ripartire
    //    dalla velocita' attuale del nastro (niente scatti).
    if (tonoT_ < 0.0f || forza >= tonoForza_) {
        tonoR0_ = tonoT_ < 0.0f ? 1.0f : rapportoTono(tonoT_);
        tonoT_ = 0.0f;
        tonoForza_ = forza;
        const f32 f2 = forza * forza;
        tonoDurata_ = (0.05f + 0.40f * f2 * f2) + (0.10f + 0.25f * f2 * f2) + (0.45f + 0.45f * f2);
    }

    // 2) Un canale a caso si spegne. Solo tra quelli che stanno suonando (se
    //    no non si sente) e mai il piu' forte, cosi' il ritmo resta. Se uno e'
    //    gia' spento, resta lui e dura di piu'.
    const f32 durata = 0.9f + 0.9f * forza;
    if (muteCanale_ >= 0 && !muteRientro_) { muteS_ = std::max(muteS_, durata); return; }
    i32 forte = -1;
    for (i32 c = 0; c < info_.canali; ++c)
        if (forte < 0 || info_.livello[c] > info_.livello[forte]) forte = c;
    i32 candidati[InfoMusica::MAX_CANALI];
    i32 n = 0;
    for (i32 c = 0; c < info_.canali; ++c)
        if (c != forte && info_.livello[c] > MUTE_LIVELLO_SUONA) candidati[n++] = c;
    if (n == 0) return;
    caso_ = caso_ * 1664525u + 1013904223u;
    const i32 scelto = candidati[(caso_ >> 16) % (u32)n];
    if (muteCanale_ >= 0 && muteCanale_ != scelto) xmp_channel_vol(ctx(xmp_), muteCanale_, 100);
    if (muteCanale_ != scelto) muteVol_ = 100.0f;
    muteCanale_ = scelto;
    muteS_ = durata;
    muteRientro_ = false;
}

f32 Mixer::rapportoTono(f32 t) const {
    // Nastro schiacciato: rallenta (tono e tempo scendono insieme), resta giu'
    // un attimo e torna con un tremolio. A forza 1 (incidente) e' quasi un
    // "tape stop". Tempi in secondi.
    const f32 f = tonoForza_;
    const f32 f2 = f * f, f4 = f2 * f2;
    const f32 fondo = 1.0f - (0.15f + 0.70f * f2 * f); // 0.45 -> 0.79, 0.7 -> 0.61, 1 -> 0.15
    const f32 attacco = 0.05f + 0.40f * f4;
    const f32 tenuta = 0.10f + 0.25f * f4;
    const f32 rilascio = 0.45f + 0.45f * f2;
    auto morbido = [](f32 x) { return x * x * (3.0f - 2.0f * x); };
    if (t < attacco) return tonoR0_ + (fondo - tonoR0_) * morbido(t / attacco);
    t -= attacco;
    if (t < tenuta) return fondo;
    t -= tenuta;
    if (t < rilascio) {
        const f32 x = t / rilascio;
        const f32 tremolio = 0.025f * f * std::sin(2.0f * PI * 7.0f * t) * (1.0f - x);
        return fondo + (1.0f - fondo) * morbido(x) + tremolio;
    }
    return 1.0f;
}

void Mixer::aggiornaMute(f32 dt) {
    if (muteCanale_ < 0) return;
    if (!muteRientro_) {
        muteVol_ = std::max(0.0f, muteVol_ - 100.0f * dt / MUTE_SPEGNI_S);
        muteS_ -= dt;
        if (muteS_ <= 0.0f && muteRiga_ < 0) muteRiga_ = info_.riga;
        // Torna su a riga nuova del brano, cosi' rientra a tempo.
        if (muteRiga_ >= 0 && info_.riga != muteRiga_) { muteRientro_ = true; muteRiga_ = -1; }
    } else {
        muteVol_ += 100.0f * dt / MUTE_RIENTRO_S;
        if (muteVol_ >= 100.0f) {
            xmp_channel_vol(ctx(xmp_), muteCanale_, 100);
            muteCanale_ = -1;
            muteVol_ = 100.0f;
            muteRientro_ = false;
            return;
        }
    }
    xmp_channel_vol(ctx(xmp_), muteCanale_, (int)muteVol_);
}

void Mixer::renderMusica(i32 frames) {
    bufMusica_.resize((size_t)frames * 2);
    // loop 0: il brano ricomincia da capo all'infinito, come la radio di OutRun.
    if (xmp_play_buffer(ctx(xmp_), bufMusica_.data(), frames * 4, 0) != 0)
        std::fill(bufMusica_.begin(), bufMusica_.end(), (i16)0);
    else
        aggiornaInfo(bufMusica_.data(), frames);
    sorgente_.insert(sorgente_.end(), bufMusica_.begin(), bufMusica_.end());
}

f32 Mixer::sfxUrto() {
    // Botta: la registrazione di botta.wav (carrozzeria e lamiera); senza il
    // file, rumore e tonfo grave. Col traffico segue il clacson (due note).
    const f32 t = (f32)urtoN_ / (f32)sampleRate_;
    const bool campione = !bottaCampione_.dati.empty();
    f32 s;
    if (campione) {
        f64 pos = (f64)urtoN_ * (f64)bottaCampione_.rate / (f64)sampleRate_;
        s = BOTTA_VOLUME * leggiCampione(bottaCampione_.dati, pos, 0.0, false);
    } else {
        rumore_ = rumore_ * 1664525u + 1013904223u;
        const f32 n = (f32)((rumore_ >> 16) & 0xFFFFu) / 32768.0f - 1.0f;
        s = (n * 9000.0f + 7000.0f * std::sin(2.0f * PI * 70.0f * t)) * std::exp(-t / 0.08f);
    }
    if (clacson_) {
        if (t > 0.08f && t < 0.6f) {
            const f32 inv = std::min(1.0f, (t - 0.08f) / 0.01f) * std::min(1.0f, (0.6f - t) / 0.04f);
            const f32 a = std::fmod(t * CLACSON_NOTA_A, 1.0f) < 0.5f ? 1.0f : -1.0f;
            const f32 b = std::fmod(t * CLACSON_NOTA_B, 1.0f) < 0.5f ? 1.0f : -1.0f;
            s += inv * CLACSON_VOLUME * (a + b);
        }
    } else if (!campione) {
        s += 3500.0f * std::sin(2.0f * PI * 880.0f * t) * std::exp(-t / 0.05f);
    }
    if (++urtoN_ > (i32)(0.6f * (f32)sampleRate_)) urtoN_ = -1;
    return s;
}

// Bip della partenza: onda quadra con un attacco breve (niente click) e una
// coda che cala. 3, 2, 1: La (440 Hz) corto; START: ottava sopra, piu' lungo.
f32 Mixer::sfxBip() {
    const f32 t = (f32)bipN_ / (f32)sampleRate_;
    const f32 durata = bipVia_ ? 0.55f : 0.16f;
    const f32 f = bipVia_ ? BIP_VIA_HZ : BIP_CONTO_HZ;
    const f32 onda = std::fmod(t * f, 1.0f) < 0.5f ? 1.0f : -1.0f;
    const f32 inv = std::min(1.0f, t / 0.004f) * std::min(1.0f, (durata - t) / 0.03f) *
                    (bipVia_ ? std::exp(-t / 0.35f) : 1.0f);
    if (++bipN_ > (i32)(durata * (f32)sampleRate_)) bipN_ = -1;
    return 4200.0f * onda * std::max(0.0f, inv);
}

// Checkpoint (Andrea 11/11, effetto nuovo): due note quadre che salgono
// (mi-la), corte e pulite, come il bip della partenza ma piu' allegro.
f32 Mixer::sfxCheckpoint() {
    const f32 t = (f32)checkN_ / (f32)sampleRate_;
    constexpr f32 NOTA = 0.11f, DURATA = 0.34f;
    const f32 f = t < NOTA ? 1318.5f : 1760.0f;
    const f32 tn = t < NOTA ? t : t - NOTA;
    const f32 onda = std::fmod(t * f, 1.0f) < 0.5f ? 1.0f : -1.0f;
    const f32 inv = std::min(1.0f, tn / 0.004f) * (t < NOTA ? 1.0f : std::exp(-tn / 0.12f));
    if (++checkN_ > (i32)(DURATA * (f32)sampleRate_)) checkN_ = -1;
    return 3000.0f * onda * std::max(0.0f, inv);
}

// V49 jingle radio (Andrea 13/12, effetto nuovo): "leggero e dinamico a 8 bit
// mono". 0-0.16 s: sintonia (rumore a 8 bit con frequenza di tenuta che scende,
// piu' un fischio che cala); poi arpeggio a onda quadra al 25% mi-sol#-si-mi
// (accordo di mi maggiore che sale), l'ultima nota si spegne. Ampiezza
// quantizzata a 16 livelli come un DAC a 4 bit. Tutto calcolato al volo: pochi
// conti per campione, nessuna memoria.
f32 Mixer::sfxJingleRadio() {
    const f32 t = (f32)jingleN_ / (f32)sampleRate_;
    if (++jingleN_ > (i32)(JINGLE_DURATA_S * (f32)sampleRate_)) jingleN_ = -1;
    constexpr f32 SINTONIA = 0.16f, NOTA = 0.085f;
    f32 v = 0.0f;
    if (t < SINTONIA) {
        const f32 u = t / SINTONIA;
        // rumore "a scatti": nuovo valore 8000 -> 1500 volte al secondo
        jingleTenuta_ += (8000.0f - 6500.0f * u) / (f32)sampleRate_;
        if (jingleTenuta_ >= 1.0f) {
            jingleTenuta_ -= 1.0f;
            const u16 bit = (u16)(((jingleLfsr_ >> 0) ^ (jingleLfsr_ >> 2) ^ (jingleLfsr_ >> 3) ^ (jingleLfsr_ >> 5)) & 1u);
            jingleLfsr_ = (u16)((jingleLfsr_ >> 1) | (bit << 15));
            jingleRumore_ = (jingleLfsr_ & 1u) ? 1.0f : -1.0f;
        }
        const f32 fischio = std::fmod(t * (1800.0f - 1100.0f * u), 1.0f) < 0.5f ? 1.0f : -1.0f;
        v = (0.55f * jingleRumore_ + 0.25f * fischio) * std::min(1.0f, t / 0.01f) * (1.0f - 0.6f * u);
    } else {
        static constexpr f32 NOTE[4] = {659.3f, 830.6f, 987.8f, 1318.5f};
        const f32 ta = t - SINTONIA;
        const i32 k = std::min(3, (i32)(ta / NOTA));
        const f32 tn = ta - (f32)k * NOTA;
        const f32 onda = std::fmod(ta * NOTE[k], 1.0f) < 0.25f ? 1.0f : -1.0f;
        const f32 inv = std::min(1.0f, tn / 0.003f) *
                        (k < 3 ? (1.0f - 0.35f * tn / NOTA) : std::exp(-tn / 0.12f));
        v = onda * inv;
    }
    v = std::round(v * 7.0f) / 7.0f; // 15 livelli: suono "a 8 bit"
    return 3400.0f * v;
}

f32 Mixer::duckJingle() const {
    // Musica al 35% durante il jingle, risale negli ultimi 0.25 s.
    if (jingleN_ < 0) return 1.0f;
    const f32 t = (f32)jingleN_ / (f32)sampleRate_;
    const f32 r = std::clamp((t - (JINGLE_DURATA_S - 0.25f)) / 0.25f, 0.0f, 1.0f);
    return 0.35f + 0.65f * r;
}

// V49 scia_visibile: soffio d'aria. Rumore bianco (LFSR) in un passa-basso
// che si apre e si richiude (l'aria che arriva e passa), inviluppo morbido,
// volume basso: si sente sotto la musica senza coprirla.
f32 Mixer::sfxScia() {
    const f32 t = (f32)sciaN_ / (f32)sampleRate_;
    if (++sciaN_ > (i32)(SCIA_DURATA_S * (f32)sampleRate_)) sciaN_ = -1;
    const f32 u = t / SCIA_DURATA_S;
    const u16 bit = (u16)(((sciaLfsr_ >> 0) ^ (sciaLfsr_ >> 2) ^ (sciaLfsr_ >> 3) ^ (sciaLfsr_ >> 5)) & 1u);
    sciaLfsr_ = (u16)((sciaLfsr_ >> 1) | (bit << 15));
    const f32 rumore = (f32)(i32)(sciaLfsr_ & 0xFFu) / 127.5f - 1.0f;
    const f32 apertura = std::sin(PI * u);                 // 0 -> 1 -> 0
    const f32 taglio = 0.02f + 0.18f * apertura;           // coefficiente del passa-basso
    sciaFiltro_ += taglio * (rumore - sciaFiltro_);
    const f32 inv = std::sin(PI * std::min(1.0f, u)) * std::min(1.0f, t / 0.02f);
    return 2600.0f * sciaFiltro_ * inv;
}

// V49 fondi_variabili: splash nel tratto allagato. Rumore (LFSR) in un
// passa-basso che parte aperto (scroscio) e si chiude (l'acqua che ricade),
// attacco secco e coda esponenziale. Mono, nessun campione.
f32 Mixer::sfxGuado() {
    const f32 t = (f32)guadoN_ / (f32)sampleRate_;
    if (++guadoN_ > (i32)(GUADO_DURATA_S * (f32)sampleRate_)) guadoN_ = -1;
    const u16 bit = (u16)(((guadoLfsr_ >> 0) ^ (guadoLfsr_ >> 2) ^ (guadoLfsr_ >> 3) ^ (guadoLfsr_ >> 5)) & 1u);
    guadoLfsr_ = (u16)((guadoLfsr_ >> 1) | (bit << 15));
    const f32 rumore = (f32)(i32)(guadoLfsr_ & 0xFFu) / 127.5f - 1.0f;
    const f32 taglio = 0.03f + 0.45f * std::exp(-t * 9.0f);
    guadoFiltro_ += taglio * (rumore - guadoFiltro_);
    const f32 inv = std::min(1.0f, t / 0.004f) * std::exp(-t * 6.0f) * std::max(0.0f, 1.0f - t / GUADO_DURATA_S);
    return 4200.0f * guadoFiltro_ * inv;
}

// V49 curva_pulita: due note morbide che salgono (la -> mi, una quinta),
// mono. Onda sinusoidale con attacco e rilascio brevi: nessun click ai bordi.
f32 Mixer::sfxCurvaPulita() {
    const f32 t = (f32)curvaPulitaN_ / (f32)sampleRate_;
    if (++curvaPulitaN_ > (i32)(CURVA_PULITA_DURATA_S * (f32)sampleRate_)) curvaPulitaN_ = -1;
    constexpr f32 NOTA = 0.10f;
    const i32 k = t < NOTA ? 0 : 1;
    const f32 tn = t - (f32)k * NOTA;
    const f32 durata = k == 0 ? NOTA : CURVA_PULITA_DURATA_S - NOTA;
    const f32 f = k == 0 ? 880.0f : 1318.5f;
    const f32 onda = std::sin(2.0f * PI * f * tn);
    const f32 inv = std::min(1.0f, tn / 0.006f) * std::min(1.0f, (durata - tn) / 0.04f);
    return 1400.0f * onda * std::max(0.0f, inv);
}

// Paletto abbattuto: la registrazione di paletto.wav (palo di metallo); senza
// il file, un colpo di sintesi che scende di tono.
f32 Mixer::sfxPaletto() {
    if (!palettoCampione_.dati.empty()) {
        f64 pos = (f64)palettoN_ * (f64)palettoCampione_.rate / (f64)sampleRate_;
        const f32 s = PALETTO_VOLUME * leggiCampione(palettoCampione_.dati, pos, 0.0, false);
        if (pos >= (f64)palettoCampione_.dati.size()) palettoN_ = -1; else ++palettoN_;
        return s;
    }
    const f32 t = (f32)palettoN_ / (f32)sampleRate_;
    const f32 durata = 0.18f;
    rumore_ = rumore_ * 1664525u + 1013904223u;
    const f32 n = (f32)((rumore_ >> 16) & 0xFFFFu) / 32768.0f - 1.0f;
    const f32 inv = std::min(1.0f, t / 0.004f) * std::min(1.0f, (durata - t) / 0.06f);
    const f32 f = 520.0f - 220.0f * (t / durata); // colpo che scende di tono
    const f32 s = (2200.0f * std::sin(2.0f * PI * f * t) + 1200.0f * n) * std::exp(-t / 0.07f);
    if (++palettoN_ > (i32)(durata * (f32)sampleRate_)) palettoN_ = -1;
    return s * std::max(0.0f, inv);
}

// Stridio delle gomme (Andrea 21/12: quello a due toni acuti era troppo alto e
// finto). Se c'e' la registrazione vera (dati/audio/effetti/stridio.wav) gira
// quella in continuo. Senza il file: fruscio che passa in due risonanze basse
// (circa 620 e 940 Hz), gomma che gratta invece di un fischio.
f32 Mixer::sfxStridio() {
    const f32 sr = (f32)sampleRate_;
    if (!stridioCampione_.dati.empty())
        return STRIDIO_CAMPIONE_VOLUME * stridio_ *
               leggiCampione(stridioCampione_.dati, posStridio_, (f64)stridioCampione_.rate / (f64)sr, true);
    rumore_ = rumore_ * 1664525u + 1013904223u;
    const f32 n = (f32)(i32)(rumore_ >> 8 & 0xFFFF) / 32768.0f - 1.0f;
    stridioDeriva_ += (n * 0.5f - stridioDeriva_) * 0.0004f;
    stridioRumore_ += (n - stridioRumore_) * 0.12f;
    const f32 f0 = 620.0f * (1.0f + 1.5f * stridioDeriva_);
    f32 tono = 0.0f;
    for (i32 k = 0; k < 2; ++k) {
        // Filtro a stato variabile: esce la banda stretta attorno a f0 (e a 1.52 f0).
        const f32 g = 2.0f * std::sin(PI * f0 * (k ? 1.52f : 1.0f) / sr);
        stridioBasso_[k] += g * stridioBanda_[k];
        stridioBanda_[k] += g * (n - stridioBasso_[k] - 0.07f * stridioBanda_[k]);
        tono += (k ? 0.35f : 0.65f) * stridioBanda_[k];
    }
    return STRIDIO_VOLUME * stridio_ * (0.95f * tono + 0.6f * stridioRumore_);
}

void Mixer::mix(i16* out, i32 frames, f32 engineRpm) {
    if (!enabled_) {
        for (i32 i = 0; i < frames * 2; ++i) out[i] = 0;
        return;
    }

    const f32 dt = (f32)frames / (f32)sampleRate_;
    const f32 dtCampione = 1.0f / (f32)sampleRate_;
    const bool musica = suona_ && !musicaFerma_;
    if (musica) {
        aggiornaMute(dt);
        // Il nastro corre al massimo a ~1.03 (tremolio): basta avere davanti
        // frames * 1.05 campioni di musica, piu' due per l'interpolazione.
        const i32 servono = (i32)std::ceil(letturaPos_ + (f64)frames * 1.05) + 2;
        const i32 ci = (i32)(sorgente_.size() / 2);
        if (servono > ci) renderMusica(servono - ci);
    }
    // Filtro "ovattato": si apre e si chiude in modo graduale.
    ovattato_ += (ovattatoVoluto_ - ovattato_) * (1.0f - std::exp(-dt / OVATTATO_TEMPO_S));
    const bool filtra = ovattato_ > 0.002f;
    const f32 fc = OVATTATO_FC_PIENA * std::pow(OVATTATO_FC_CHIUSA / OVATTATO_FC_PIENA, ovattato_);
    const f32 aFiltro = 1.0f - std::exp(-2.0f * PI * fc / (f32)sampleRate_);

    // Suono motore: due oscillatori con fase accumulata (niente click tra frame).
    f32 base = 40.0f + engineRpm * 0.6f; // Hz fondamentale
    f32 amp = 3000.0f * (std::max(0.0f, engineRpm) / 8000.0f);
    if (amp > 12000.0f) amp = 12000.0f;

    f32 phaseInc = base / (f32)sampleRate_;
    const f32 aStridio = 1.0f - std::exp(-1.0f / (0.06f * (f32)sampleRate_)); // ~60 ms per salire o scendere

    for (i32 i = 0; i < frames; ++i) {
        f32 l;
        if (!motMin_.dati.empty()) {
            l = motoreCampionato(engineRpm);
        } else {
            const f32 eng = amp * (std::sin(2.0f * PI * phase_) +
                                   0.4f * std::sin(2.0f * PI * phase_ * 2.0f));
            l = eng * engineVol_;
        }
        f32 r = l;
        if (urtoN_ >= 0) { const f32 u = sfxUrto(); l += u; r += u; }
        stridio_ += (stridioVoluto_ - stridio_) * aStridio;
        if (stridio_ > 0.002f) { const f32 st = sfxStridio(); l += st; r += st; }
        pattinata_ += (pattinataVoluta_ - pattinata_) * aStridio;
        if (pattinata_ > 0.002f && haPattinata()) {
            const f32 pt = STRIDIO_CAMPIONE_VOLUME * pattinata_ *
                leggiCampione(pattinataCampione_.dati, posPattinata_,
                              (f64)pattinataCampione_.rate / (f64)sampleRate_, true);
            l += pt; r += pt;
        }
        if (bipN_ >= 0) { const f32 b = sfxBip(); l += b; r += b; }
        if (checkN_ >= 0) { const f32 c = sfxCheckpoint(); l += c; r += c; }
        if (palettoN_ >= 0) { const f32 pl = sfxPaletto(); l += pl; r += pl; }
        if (posVoce_ >= 0.0) {
            const f32 v = VOCE_STERZO_VOLUME *
                leggiCampione(voceSterzo_.dati, posVoce_, (f64)voceSterzo_.rate / (f64)sampleRate_, false);
            l += v; r += v;
            if (posVoce_ >= (f64)voceSterzo_.dati.size()) posVoce_ = -1.0;
        }
        f32 duck = 1.0f;
        if (jingleN_ >= 0) { duck = duckJingle(); const f32 j = sfxJingleRadio(); l += j; r += j; }
        if (sciaN_ >= 0) { const f32 sc = sfxScia(); l += sc; r += sc; }
        if (guadoN_ >= 0) { const f32 sg = sfxGuado(); l += sg; r += sg; }
        if (curvaPulitaN_ >= 0) { const f32 cp = sfxCurvaPulita(); l += cp; r += cp; }
        if (musica) {
            // Lettura del nastro con interpolazione lineare tra due campioni.
            const f32 passo = tonoT_ >= 0.0f ? rapportoTono(tonoT_) : 1.0f;
            const size_t i0 = (size_t)letturaPos_;
            const f32 fr = (f32)(letturaPos_ - (f64)i0);
            f32 ml = 0.0f, mr = 0.0f;
            if ((i0 + 1) * 2 + 1 < sorgente_.size()) {
                ml = (f32)sorgente_[i0 * 2] + ((f32)sorgente_[i0 * 2 + 2] - (f32)sorgente_[i0 * 2]) * fr;
                mr = (f32)sorgente_[i0 * 2 + 1] + ((f32)sorgente_[i0 * 2 + 3] - (f32)sorgente_[i0 * 2 + 1]) * fr;
            }
            letturaPos_ += (f64)passo;
            if (tonoT_ >= 0.0f) {
                tonoT_ += dtCampione;
                if (tonoT_ >= tonoDurata_) tonoT_ = -1.0f;
            }
            if (filtra) {
                filtro_[0] += aFiltro * (ml - filtro_[0]);
                filtro_[1] += aFiltro * (mr - filtro_[1]);
                filtro_[2] += aFiltro * (filtro_[0] - filtro_[2]);
                filtro_[3] += aFiltro * (filtro_[1] - filtro_[3]);
                ml = filtro_[2]; mr = filtro_[3];
            } else {
                filtro_[0] = filtro_[2] = ml;
                filtro_[1] = filtro_[3] = mr;
            }
            if (duck < 1.0f) { ml *= duck; mr *= duck; } // V49: solo col jingle in corso
            l += ml * musicVol_;
            r += mr * musicVol_;
        }
        out[i * 2]     = (i16)std::max(-32000.0f, std::min(32000.0f, l));
        out[i * 2 + 1] = (i16)std::max(-32000.0f, std::min(32000.0f, r));

        phase_ += phaseInc;
        if (phase_ > 1.0f) phase_ -= 1.0f;
    }

    // Butta la musica gia' letta (tiene il campione corrente per l'interpolazione).
    if (musica) {
        const size_t letti = std::min((size_t)letturaPos_, sorgente_.size() / 2);
        sorgente_.erase(sorgente_.begin(), sorgente_.begin() + (std::ptrdiff_t)(letti * 2));
        letturaPos_ -= (f64)letti;
    }
}

} // namespace sgl
