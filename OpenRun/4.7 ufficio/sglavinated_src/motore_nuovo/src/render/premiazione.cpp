// SPDX-License-Identifier: MIT
// Premiazione all'arrivo (Andrea 07/11): festa intorno all'auto ferma sul
// traguardo, diversa per tema e per posizione. Vedi premiazione.h.
#include "render/premiazione.h"
#include "render/dissolvenza.h"
#include "render/framebuffer.h"
#include "render/renderer.h"
#include "render/toni.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace sgl {

namespace {

constexpr f32 PI = 3.14159265f;

// Colori per tema: solo voci di GRAFICA/scenari/<livello>/palette.json (Andrea
// 27/12: niente valori nuovi). 0 principale, 1 secondo, 2 accento, 3 luce, 4 scuro,
// 5 puntini del nastro dietro la scritta.
struct ColoriPremio { u32 c[6]; };
constexpr ColoriPremio COLORI[6] = {
    {{0xFFCE34ACu, 0xFF34CEFFu, 0xFFFFCE57u, 0xFFF4F1FFu, 0xFF000034u, 0xFF343474u}}, // neon: magenta, ciano, giallo, bianco, notte, indaco
    {{0xFF86D6C0u, 0xFFF0647Cu, 0xFFF79A52u, 0xFFFBE8B0u, 0xFF2E1C28u, 0xFF5E4040u}}, // atomico: menta, corallo, arancio, crema, prugna, marrone
    {{0xFFB2E85Cu, 0xFFF79A52u, 0xFF8E5CC4u, 0xFFF4F1FFu, 0xFF0F0A19u, 0xFF2B1840u}}, // foglie: lime, arancio, viola, bianco, fondo, viola notte
    {{0xFFB3B4DEu, 0xFF34CEFFu, 0xFF7457FFu, 0xFFF4F1FFu, 0xFF000034u, 0xFF343474u}}, // cromo: lavanda, ciano, viola luce, bianco, notte, indaco
    {{0xFF3474CEu, 0xFFFFCE57u, 0xFFCE3434u, 0xFFF4F1FFu, 0xFF2B2B33u, 0xFF575774u}}, // spray: blu, giallo, rosso, bianco, antracite, grigio nebbia
    {{0xFFFF3490u, 0xFF90FF57u, 0xFF3490FFu, 0xFFF4F1FFu, 0xFF003434u, 0xFF007457u}}, // desktop: rosa, lime, azzurro, bianco, inchiostro, verde scuro
};
// Trofeo, medaglie, bandiera, finestra: palette comune (arancio da lv_02/lv_03).
constexpr u32 ORO = 0xFFFFCE57u, ORO_LUCE = 0xFFFBE8B0u, BRONZO = 0xFFF79A52u, MATTONE = 0xFF93503Au;
constexpr u32 GRIGIO = 0xFFBDC1CAu, GRIGIO_OMBRA = 0xFF7F8490u, BLU_CIELO = 0xFF0074CEu, BIANCO = 0xFFF4F1FFu, NOTTE = 0xFF000034u;

// Ritmo dei tre finali del percorso (Andrea 29/12: gli effetti sembravano messi
// a caso). Un'idea sola per tema, tutto simmetrico rispetto all'auto e a
// battute di mezzo secondo: prima l'effetto, poi il premio, poi il giro fisso.
//   Cromo: un anello di luce scansiona l'auto, i fari si incrociano sul premio.
//   Spray: la bomboletta scrive la posizione, la vernice cade a coppie.
//   Desktop: una finestra carica, il mouse preme OK, escono premio e cartelle.
constexpr f32 BATTUTA_S = 0.5f;
constexpr f32 premioDa(TemaPremio t) {
    return t == TemaPremio::Cromo ? 1.0f : t == TemaPremio::Spray ? 1.5f : t == TemaPremio::Desktop ? 1.5f : 0.45f;
}
constexpr f32 scrittaDa(TemaPremio t) { return t == TemaPremio::Desktop ? 1.5f : 0.5f; }

// Trama Bayer 4x4: soglia fissa per pixel (0..15).
constexpr u8 BAYER[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
inline bool trama(i32 x, i32 y, f32 k) { return k * 16.0f > (f32)BAYER[((y & 3) << 2) | (x & 3)]; }

inline u32 hash(u32 x) {
    x ^= x >> 16; x *= 0x7FEB352Du; x ^= x >> 15; x *= 0x846CA68Bu; x ^= x >> 16;
    return x;
}
inline f32 caso(u32 i, u32 sale) { return (f32)(hash(i * 2654435761u + sale) & 0xFFFFu) / 65535.0f; }
inline f32 fraz(f32 v) { return v - std::floor(v); }

// Misure dell'auto a schermo: le stesse costanti del renderer (bloccate,
// REGOLE_AUTO_GIOCATORE.md), cosi' se cambia la grandezza la festa segue.
struct Auto {
    i32 cx, terra, w, h, alto;
};
Auto misure(const DatiPremiazione& d) {
    Auto a;
    a.cx = d.autoX;
    a.terra = AUTO_GIOCATORE_TERRA_Y;
    a.w = AUTO_GIOCATORE_LARGHEZZA;
    a.h = a.w * 3 / 5;
    a.alto = a.terra - a.h;
    return a;
}
// 2 = primo, 1 = podio, 0 = gli altri.
inline i32 livello(const DatiPremiazione& d) { return d.posizione <= 1 ? 2 : (d.posizione <= 3 ? 1 : 0); }

void blocco(Framebuffer& fb, i32 x, i32 y, i32 s, u32 c) { fb.fillRect(x, y, x + s - 1, y + s - 1, c); }

void linea(Framebuffer& fb, f32 x0, f32 y0, f32 x1, f32 y1, u32 c, f32 kFine = 1.0f) {
    const i32 n = (i32)std::max(std::abs(x1 - x0), std::abs(y1 - y0)) + 1;
    for (i32 i = 0; i <= n; ++i) {
        const f32 k = (f32)i / (f32)n;
        const i32 x = (i32)(x0 + (x1 - x0) * k), y = (i32)(y0 + (y1 - y0) * k);
        if (kFine < 1.0f && !trama(x, y, 1.0f - k * (1.0f - kFine))) continue; // la punta sfuma a trama
        fb.put(x, y, c);
    }
}

// Alone ellittico a trama: pieno al centro, puntinato verso il bordo.
void alone(Framebuffer& fb, i32 cx, i32 cy, i32 rx, i32 ry, f32 forza, u32 c) {
    if (rx <= 0 || ry <= 0) return;
    // V48 W2 (05/12, Pi 400) output-identico: `(f32)rx`/`(f32)ry` sono invarianti
    // della chiamata e `dy = (f32)(y - cy)/(f32)ry` dipende SOLO dalla riga y:
    // prima veniva rifatto per ogni pixel della bounding box (fino a ~2000
    // divisioni per alone, piu' chiamate per tema, foglie compreso). Cast e
    // divisione restano gli STESSI, con gli STESSI operandi e lo STESSO ordine:
    // stesso float per dx/dy, stesso r, stessa trama, stessi pixel, resa e replay
    // IDENTICI. Nessuna costante di gameplay; drawPlayerCar/pose e REGOLA
    // BLOCCATA/D20 intoccate.
    const f32 rxF = (f32)rx, ryF = (f32)ry;
    for (i32 y = cy - ry; y <= cy + ry; ++y) {
        const f32 dy = (f32)(y - cy) / ryF;
        for (i32 x = cx - rx; x <= cx + rx; ++x) {
            const f32 dx = (f32)(x - cx) / rxF;
            const f32 r = dx * dx + dy * dy;
            if (r < 1.0f && trama(x, y, (1.0f - r) * forza)) fb.put(x, y, c);
        }
    }
}

// Anello su un'ellisse: parte dietro (sin < 0) o davanti all'auto.
void anello(Framebuffer& fb, f32 cx, f32 cy, f32 rx, f32 ry, bool davanti, u32 c, u32 luce, f32 forza) {
    const i32 n = std::max(24, (i32)(rx * 3.0f));
    for (i32 i = 0; i < n; ++i) {
        const f32 a = 2.0f * PI * (f32)i / (f32)n;
        const f32 s = std::sin(a);
        if ((s >= 0.0f) != davanti) continue;
        // cos(a) e' puro e `a` e' fisso per l'iterazione: chiamato due volte
        // (x + test riflesso davanti); hoistato in cosA. Stessi operandi/stesso
        // ordine -> stesso float, stessi pixel, resa e replay IDENTICI.
        const f32 cosA = std::cos(a);
        const i32 x = (i32)(cx + rx * cosA), y = (i32)(cy + ry * s);
        if (!trama(x, y, forza)) continue;
        const u32 col = (davanti && std::abs(cosA) < 0.35f) ? luce : c; // riflesso davanti
        fb.put(x, y, col);
        fb.put(x, y + 1, col);
    }
}

// --- Icone sopra l'auto (pixel a mano, 11x12) ---------------------------
// '.' vuoto, 'o' oro/metallo, 's' ombra, 'l' luce, 'r' nastro, 'k' nero, 'w' bianco
const char* const TROFEO[12] = {
    "o.ooooooo.o",
    "o.olllooo.o",
    "o.olooooo.o",
    "oooloooosoo",
    "..ooooooss.",
    "...ooooss..",
    "....ooss...",
    ".....os....",
    ".....os....",
    "...ooooss..",
    "..ooooooss.",
    "..sssssss..",
};
const char* const MEDAGLIA[12] = {
    "rr.......rr",
    ".rr.....rr.",
    "..rr...rr..",
    "...rrrrr...",
    "...ooooo...",
    "..olloooo..",
    ".ollooooos.",
    ".olooooooss",
    ".ooooooooss",
    ".ooooooooss",
    "..ooooooss.",
    "...osssss..",
};
const char* const BANDIERA[12] = {
    "skwkwkwkw..",
    "swkwkwkwk..",
    "skwkwkwkw..",
    "swkwkwkwk..",
    "skwkwkwkw..",
    "s..........",
    "s..........",
    "s..........",
    "s..........",
    "s..........",
    "s..........",
    "s..........",
};

void icona(Framebuffer& fb, const char* const righe[12], i32 x0, i32 y0, i32 s, u32 oro, u32 ombra, u32 luce, u32 nastro) {
    for (i32 r = 0; r < 12; ++r)
        for (i32 k = 0; k < 11 && righe[r][k]; ++k) {
            u32 c = 0;
            switch (righe[r][k]) {
                case 'o': c = oro; break;
                case 's': c = ombra; break;
                case 'l': c = luce; break;
                case 'r': c = nastro; break;
                case 'k': c = NOTTE; break;
                case 'w': c = BIANCO; break;
                default: continue;
            }
            blocco(fb, x0 + k * s, y0 + r * s, s, c);
        }
}

// --- Effetti per tema ---------------------------------------------------

// Neon: raggi laser a ventaglio da dietro l'auto, che oscillano.
void laserNeon(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t) {
    if (t < 0.15f) return;
    const i32 n = 2 + 2 * lv;
    const f32 lungo = std::min(1.0f, (t - 0.15f) / 0.35f) * 260.0f;
    const f32 x0 = (f32)a.cx, y0 = (f32)(a.alto + a.h / 3);
    for (i32 i = 0; i < n; ++i) {
        const f32 ang = ((f32)i - (f32)(n - 1) * 0.5f) * 0.30f + 0.22f * std::sin(t * 1.8f + (f32)i * 1.3f);
        const f32 x1 = x0 + std::sin(ang) * lungo, y1 = y0 - std::cos(ang) * lungo;
        const u32 col = (i & 1) ? p.c[1] : p.c[0];
        linea(fb, x0 - 1, y0, x1 - 1, y1, col, 0.25f);
        linea(fb, x0 + 1, y0, x1 + 1, y1, col, 0.25f);
        linea(fb, x0, y0, x1, y1, p.c[3], 0.25f);
    }
}

// Neon: scintille che cadono e lampeggiano.
void scintilleNeon(Framebuffer& fb, const ColoriPremio& p, i32 lv, f32 t) {
    if (t < 0.3f) return;
    const i32 n = 12 + 12 * lv;
    for (i32 i = 0; i < n; ++i) {
        const f32 v = 0.25f + 0.35f * caso((u32)i, 1);
        const f32 q = fraz((t - 0.3f) * v + caso((u32)i, 2));
        const i32 x = 20 + (i32)(caso((u32)i, 3) * 280.0f) + (i32)(std::sin(t * 2.0f + (f32)i) * 4.0f);
        const i32 y = 24 + (i32)(q * 170.0f);
        if (((i32)(t * 12.0f) + i) % 5 == 0) continue; // lampeggio
        const u32 col = p.c[i % 3 == 0 ? 3 : (i & 1)];
        fb.put(x, y, col);
        if (i % 4 == 0) { fb.put(x - 1, y, col); fb.put(x + 1, y, col); fb.put(x, y - 1, col); fb.put(x, y + 1, col); }
    }
}

// Atomico: orbite di elettroni intorno all'auto; davanti o dietro.
void orbiteAtomico(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t, bool davanti) {
    if (t < 0.2f) return;
    const i32 n = 1 + lv;
    const f32 cx = (f32)a.cx, cy = (f32)(a.terra - a.h * 70 / 100);
    const f32 rx = (f32)a.w * 0.95f, ry = (f32)a.h * 0.55f;
    const f32 crescita = std::min(1.0f, (t - 0.2f) / 0.4f);
    for (i32 j = 0; j < n; ++j) {
        const f32 th = (f32)j * PI / 3.0f - 0.35f;
        const f32 ct = std::cos(th), st = std::sin(th);
        // percorso puntinato
        for (i32 i = 0; i < 64; i += 2) {
            const f32 ang = 2.0f * PI * (f32)i / 64.0f;
            // sin/cos(ang) sono puri e `ang` e' fisso per l'iterazione: sin veniva
            // chiamato due volte (test `davanti` + `ey`); hoistati in sinAng/cosAng.
            // Stessi operandi, stesso ordine -> stesso float, stessi pixel, replay IDENTICO.
            const f32 sinAng = std::sin(ang), cosAng = std::cos(ang);
            if ((sinAng >= 0.0f) != davanti) continue;
            const f32 ex = rx * crescita * cosAng, ey = ry * crescita * sinAng;
            fb.put((i32)(cx + ex * ct - ey * st), (i32)(cy + ex * st + ey * ct), p.c[j % 2 ? 1 : 0]);
        }
        // elettrone con scia
        // rx*crescita/ry*crescita invarianti nel loop; sin/cos(ang) puri con
        // `ang` fisso per l'iterazione: sin veniva chiamato DUE volte (test
        // `davanti` + `ey`), cos una. Hoistati rxc/ryc/sinAng/cosAng; stessi
        // operandi, stesso ordine -> stesso float, stessi pixel, replay IDENTICO.
        const f32 rxc = rx * crescita, ryc = ry * crescita;
        for (i32 s = 4; s >= 0; --s) {
            const f32 ang = t * 4.2f + (f32)j * 2.1f - (f32)s * 0.12f;
            const f32 sinAng = std::sin(ang), cosAng = std::cos(ang);
            if ((sinAng >= 0.0f) != davanti) continue;
            const f32 ex = rxc * cosAng, ey = ryc * sinAng;
            const i32 x = (i32)(cx + ex * ct - ey * st), y = (i32)(cy + ex * st + ey * ct);
            if (s == 0) { fb.fillRect(x - 1, y - 1, x + 1, y + 1, p.c[2]); fb.put(x, y, BIANCO); }
            else fb.put(x, y, p.c[1]);
        }
    }
}

// Atomico: razzo di latta che parte da dietro l'auto e scoppia in stelle pastello.
void razzoAtomico(Framebuffer& fb, const Auto& a, const ColoriPremio& p, f32 t) {
    if (t < 0.5f) return;
    const f32 q = std::fmod(t - 0.5f, 2.6f) / 1.3f;
    const i32 xb = a.cx + a.w / 3;
    if (q < 1.0f) {
        const i32 x = xb + (i32)(std::sin(q * 3.0f) * 6.0f);
        const i32 y = a.alto - (i32)(q * q * 120.0f);
        fb.fillRect(x - 1, y - 6, x + 1, y + 2, GRIGIO);          // corpo di latta
        fb.fillRect(x, y - 6, x + 1, y + 1, BIANCO);               // riflesso
        fb.fillRect(x - 1, y - 8, x + 1, y - 7, p.c[1]);           // punta corallo
        fb.put(x, y - 9, p.c[1]);
        fb.fillRect(x - 3, y + 1, x - 2, y + 3, p.c[1]);           // alette
        fb.fillRect(x + 2, y + 1, x + 3, y + 3, p.c[1]);
        const i32 fiamma = 2 + (((i32)(t * 30.0f)) & 3);
        fb.fillRect(x - 1, y + 3, x + 1, y + 3 + fiamma, p.c[2]);
        fb.put(x, y + 4 + fiamma, BIANCO);
        for (i32 s = 0; s < 6; ++s) // fumo puntinato
            if (trama(x, y + 8 + s * 3, 0.6f - 0.1f * (f32)s)) fb.put(x + (s & 1), y + 8 + s * 3, p.c[1]);
    } else if (q < 2.0f) {
        const f32 k = q - 1.0f;
        const i32 x = xb + (i32)(std::sin(3.0f) * 6.0f), y = a.alto - 120;
        for (i32 i = 0; i < 14; ++i) {
            const f32 ang = 2.0f * PI * (f32)i / 14.0f;
            const i32 px = x + (i32)(std::cos(ang) * k * 42.0f);
            const i32 py = y + (i32)(std::sin(ang) * k * 42.0f + k * k * 14.0f);
            if (!trama(px, py, 1.0f - k * 0.9f)) continue;
            const u32 col = p.c[i % 3];
            fb.put(px, py, col); fb.put(px - 1, py, col); fb.put(px + 1, py, col); fb.put(px, py - 1, col); fb.put(px, py + 1, col);
        }
    }
}

// Foglie: vortice di foglie che sale intorno all'auto (davanti/dietro).
void vorticeFoglie(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t, bool davanti) {
    if (t < 0.15f) return;
    const i32 n = 10 + 8 * lv;
    for (i32 k = 0; k < n; ++k) {
        const f32 sal = fraz(t * 0.32f + (f32)k / (f32)n);
        const f32 ang = t * 2.6f + (f32)k * 2.0f * PI / (f32)n * 3.0f;
        // sin/cos(ang) sono puri e `ang` e' fisso per l'iterazione: sin veniva
        // chiamato due volte (test `davanti` + `y`); hoistati in sinAng/cosAng.
        // Stessi operandi, stesso ordine -> stesso float, stessi pixel, replay IDENTICO.
        const f32 sinAng = std::sin(ang), cosAng = std::cos(ang);
        if ((sinAng >= 0.0f) != davanti) continue;
        const f32 r = (f32)a.w * (0.55f + 0.45f * sal);
        const i32 x = a.cx + (i32)(r * cosAng);
        const i32 y = a.terra - 6 - (i32)(sal * (f32)a.h * 2.8f) + (i32)(sinAng * r * 0.22f);
        if (!trama(x, y, 1.6f - sal * 1.6f)) continue; // in alto si diradano
        const u32 col = p.c[k % 4];
        if (((i32)(t * 8.0f) + k) & 1) fb.fillRect(x, y, x + 2, y + 1, col); // foglia che gira
        else fb.fillRect(x, y, x + 1, y + 2, col);
        fb.put(x + 1, y + 1, p.c[4]); // nervatura
    }
}

// Foglie: cerchi psichedelici che si allargano dietro l'auto, colori che girano.
void cerchiFoglie(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t) {
    if (t < 0.1f) return;
    const i32 n = 2 + lv;
    // Invarianti per iterazione e sottoespressioni duplicate: `t*0.45f`, `(i32)(t*3.0f)`,
    // `(f32)n`, `(f32)a.cx`, `(f32)(a.terra - a.h / 2)` sono puri e costanti nel loop;
    // `rx*0.55f` veniva calcolato due volte per `anello`, `1.0f - q` due volte.
    // Hoisting con stessi operandi/stesso ordine -> stesso float, stessi pixel, replay IDENTICO.
    const f32 nf = (f32)n;
    const f32 t045 = t * 0.45f;
    const i32 t3 = (i32)(t * 3.0f);
    const f32 cx = (f32)a.cx, cy = (f32)(a.terra - a.h / 2);
    for (i32 i = 0; i < n; ++i) {
        const f32 q = fraz(t045 + (f32)i / nf);
        const f32 rx = (f32)a.w * (0.4f + 1.6f * q);
        const f32 ry = rx * 0.55f;
        const u32 col = p.c[(t3 + i) % 4];
        const f32 umq = 1.0f - q;
        anello(fb, cx, cy, rx, ry, false, col, col, umq);
        anello(fb, cx, cy, rx, ry, true, col, col, umq * 0.5f);
    }
}

// Cromo: un anello di luce alla volta sale dalle ruote fin sopra il tetto. Il
// primo (0.1 - 1.0 s) e' la scansione che fa comparire il premio, poi uno ogni
// due battute.
void anelloCromo(Framebuffer& fb, const Auto& a, const ColoriPremio& p, f32 t, bool davanti) {
    if (t < 0.1f) return;
    const f32 q = t < 1.0f ? (t - 0.1f) / 0.9f : fraz((t - 1.0f) / (2.0f * BATTUTA_S));
    const f32 y = (f32)a.terra - 3.0f - q * (f32)(a.h + 30);
    const f32 rx = (f32)a.w * 0.68f;
    anello(fb, (f32)a.cx, y, rx, rx * 0.2f, davanti, p.c[1], p.c[3], 1.0f);
    anello(fb, (f32)a.cx, y + 4.0f, rx, rx * 0.2f, davanti, p.c[2], p.c[2], 0.5f); // scia
}

// Cromo: due fari dai bordi della strada, speculari, che si incrociano sopra il
// premio e si riaprono, sempre insieme.
void fariCromo(Framebuffer& fb, const Auto& a, const ColoriPremio& p, f32 t) {
    if (t < 1.0f) return;
    const f32 apre = std::min(1.0f, (t - 1.0f) / BATTUTA_S);
    const f32 mira = 56.0f * std::cos((t - 1.0f) * PI / (4.0f * BATTUTA_S)); // 0 = incrociati sull'auto
    const i32 yBase = a.terra - 24, lungo = (i32)(apre * (f32)(yBase - 34));
    for (i32 lato = -1; lato <= 1; lato += 2) {
        const f32 xBase = (f32)a.cx + (f32)lato * 118.0f, xCima = (f32)a.cx - (f32)lato * (40.0f + mira);
        for (i32 r = 0; r < lungo; ++r) {
            const f32 k = (f32)r / (f32)(yBase - 34);
            const i32 xc = (i32)(xBase + (xCima - xBase) * k), m = 1 + (i32)(k * 13.0f), y = yBase - r;
            for (i32 x = xc - m; x <= xc + m; ++x)
                if (trama(x, y, 0.42f - 0.2f * k)) fb.put(x, y, lato < 0 ? p.c[1] : p.c[2]);
        }
    }
}

// Cromo: quattro stelle attorno al premio, si accendono una dopo l'altra in senso orario.
void stelleCromo(Framebuffer& fb, const Auto& a, const ColoriPremio& p, f32 t) {
    const f32 t0 = premioDa(TemaPremio::Cromo) + BATTUTA_S;
    if (t < t0) return;
    static constexpr i32 POSTI[4][2] = {{0, -20}, {24, 0}, {0, 18}, {-24, 0}};
    const f32 passo = (t - t0) / (BATTUTA_S * 0.5f);
    const i32 i = (i32)passo & 3, r = 1 + (i32)(std::sin(fraz(passo) * PI) * 4.0f);
    const i32 x = a.cx + POSTI[i][0], y = a.alto - 18 + POSTI[i][1];
    for (i32 k = 1; k <= r; ++k) { fb.put(x - k, y, p.c[1]); fb.put(x + k, y, p.c[1]); fb.put(x, y - k, p.c[1]); fb.put(x, y + k, p.c[1]); }
    blocco(fb, x, y, 1, p.c[3]);
}

// Spray: secchiate di vernice a coppie speculari, una coppia per battuta, dalla
// piu' vicina all'auto alla piu' lontana: rosso, giallo, blu. Restano a terra.
void schizziSpray(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t) {
    static constexpr i32 ORDINE[3] = {2, 1, 0};
    for (i32 j = 0; j < 1 + lv; ++j) {
        const f32 t0 = premioDa(TemaPremio::Spray) + BATTUTA_S * (f32)j;
        if (t < t0) continue;
        const f32 k = (t - t0) / 0.35f;
        const u32 col = p.c[ORDINE[j]];
        const i32 dx = 48 + 32 * j, ly = a.terra - 8 - 9 * j; // in fila verso l'orizzonte
        const i32 r = 16 - 3 * j;
        for (i32 lato = -1; lato <= 1; lato += 2) {
            if (k < 1.0f) {
                const i32 x = a.cx + (i32)((f32)(lato * dx) * k);
                const i32 y = (i32)((f32)a.alto + (f32)(ly - a.alto) * k - std::sin(PI * k) * 34.0f);
                fb.fillRect(x - 1, y - 1, x + 1, y + 1, col);
                continue;
            }
            // macchia vista di sbieco, bordo a onde regolari, si allarga toccando terra
            const f32 cresce = std::min(1.0f, 0.4f + (k - 1.0f) * 3.0f);
            const i32 cx = a.cx + lato * dx;
            for (i32 y = -r; y <= r; ++y) {
                const f32 yy = (f32)y * 2.0f;
                for (i32 x = -r - 2; x <= r + 2; ++x) {
                    const f32 bordo = (f32)r * cresce * (0.9f + 0.1f * std::cos(7.0f * std::atan2(yy, (f32)(x * lato))));
                    if ((f32)(x * x) + yy * yy <= bordo * bordo) fb.put(cx + x, ly + y, col);
                }
            }
            if (cresce >= 1.0f) fb.fillRect(cx - r / 2, ly - r / 4, cx - r / 2 + 3, ly - r / 4, p.c[3]); // riflesso bagnato
        }
    }
}

// Spray: la bomboletta (9x17) col getto verso il basso a sinistra; x, y = ugello.
void bomboletta(Framebuffer& fb, const ColoriPremio& p, i32 x, i32 y, u32 vernice, f32 t) {
    fb.fillRect(x + 1, y - 1, x + 4, y + 1, p.c[3]);         // tappo
    fb.fillRect(x, y + 2, x + 6, y + 3, GRIGIO_OMBRA);       // collo
    fb.fillRect(x - 1, y + 4, x + 7, y + 16, GRIGIO);        // corpo
    fb.fillRect(x - 1, y + 7, x + 7, y + 12, vernice);       // etichetta del colore
    fb.fillRect(x, y + 4, x + 1, y + 16, p.c[3]);            // riflesso
    fb.fillRect(x + 7, y + 4, x + 7, y + 16, GRIGIO_OMBRA);
    for (i32 k = 1; k < 13; ++k)                             // getto a trama
        for (i32 v = -k / 2; v <= k / 2; ++v)
            if (trama(x - k + (i32)(t * 40.0f), y + v, 0.6f - 0.03f * (f32)k)) fb.put(x - k, y + v, vernice);
}

// Desktop: finestrina anni '90 con barra del titolo, testo e tasto OK.
void finestra(Framebuffer& fb, Renderer& ren, const ColoriPremio& p, i32 x, i32 y, i32 w, i32 h,
              f32 apertura, const char* titolo, const char* testo, bool premuto) {
    const i32 hv = std::max(3, (i32)((f32)h * std::min(1.0f, apertura)));
    const i32 y0 = y + (h - hv) / 2;
    fb.fillRect(x + 2, y0 + 2, x + w + 1, y0 + hv + 1, p.c[4]);   // ombra
    fb.fillRect(x, y0, x + w - 1, y0 + hv - 1, GRIGIO);
    fb.fillRect(x, y0, x + w - 1, y0, p.c[3]);                     // bordo in rilievo
    fb.fillRect(x, y0, x, y0 + hv - 1, p.c[3]);
    fb.fillRect(x, y0 + hv - 1, x + w - 1, y0 + hv - 1, GRIGIO_OMBRA);
    fb.fillRect(x + w - 1, y0, x + w - 1, y0 + hv - 1, GRIGIO_OMBRA);
    if (apertura < 1.0f) return;
    fb.fillRect(x + 2, y + 2, x + w - 3, y + 9, BLU_CIELO);              // barra del titolo
    ren.drawTesto(x + 4, y + 4, titolo, p.c[3], 0, false);
    fb.fillRect(x + w - 10, y + 3, x + w - 4, y + 8, GRIGIO);       // tasto chiudi
    ren.drawTesto(x + w - 9, y + 4, "X", p.c[4], 0, false);
    ren.drawTesto(x + w / 2 - Renderer::larghezzaTesto(testo, 1) / 2, y + 14, testo, p.c[4], 1, false);
    const i32 bx = x + w / 2 - 12, by = y + h - 13;
    fb.fillRect(bx, by, bx + 23, by + 9, GRIGIO);
    fb.fillRect(bx, by, bx + 23, by, premuto ? GRIGIO_OMBRA : p.c[3]);
    fb.fillRect(bx, by, bx, by + 9, premuto ? GRIGIO_OMBRA : p.c[3]);
    fb.fillRect(bx, by + 9, bx + 23, by + 9, premuto ? p.c[3] : p.c[4]);
    fb.fillRect(bx + 23, by, bx + 23, by + 9, premuto ? p.c[3] : p.c[4]);
    ren.drawTesto(bx + 8 + (premuto ? 1 : 0), by + 3 + (premuto ? 1 : 0), "OK", p.c[4], 0, false);
}

// Freccia del mouse (7x11), punta in (x, y).
void cursore(Framebuffer& fb, i32 x, i32 y) {
    static const char* const F[11] = {
        "k......", "kk.....", "kwk....", "kwwk...", "kwwwk..", "kwwwwk.",
        "kwwwwwk", "kwwwkkk", "kwkwk..", "kk.kwk.", "....kk.",
    };
    for (i32 r = 0; r < 11; ++r)
        for (i32 k = 0; k < 7; ++k)
            if (F[r][k] != '.') fb.put(x + k, y + r, F[r][k] == 'k' ? NOTTE : BIANCO);
}

// Desktop: una finestra sola, al centro sopra l'auto. Si apre, la barra si
// riempie, il mouse arriva e preme OK, la finestra si chiude ed esce il premio.
void finestraDesktop(Framebuffer& fb, const Auto& a, const ColoriPremio& p, Renderer& ren, f32 t) {
    constexpr f32 APRE = 0.15f, CARICA = 0.35f, PIENA = 1.0f, PREME = 1.15f, CHIUDE = 1.35f;
    if (t < APRE || t >= premioDa(TemaPremio::Desktop)) return;
    constexpr i32 W = 104, H = 50;
    const i32 x = a.cx - W / 2, y = a.alto - H - 6;
    const f32 apertura = t < CHIUDE ? (t - APRE) / 0.15f : 0.99f - (t - CHIUDE) / 0.15f;
    const bool premuto = t >= PREME && t < CHIUDE;
    finestra(fb, ren, p, x, y, W, H, apertura, "FINISH.EXE", t < PIENA ? "LOADING" : "DONE", premuto);
    if (apertura < 1.0f) return;
    // barra a blocchi, come quelle anni '90
    fb.fillRect(x + 11, y + 25, x + W - 12, y + 32, GRIGIO_OMBRA);
    fb.fillRect(x + 12, y + 26, x + W - 12, y + 32, p.c[3]);
    const i32 pieni = std::clamp((i32)((t - CARICA) / (PIENA - CARICA) * 10.0f), 0, 10);
    for (i32 i = 0; i < pieni; ++i) fb.fillRect(x + 13 + i * 8, y + 27, x + 18 + i * 8, y + 31, p.c[0]);
    const f32 k = std::clamp((t - 0.5f) / 0.55f, 0.0f, 1.0f), e = k * k * (3.0f - 2.0f * k);
    const i32 okX = a.cx + 4, okY = y + H - 8;
    cursore(fb, okX + (i32)(90.0f * (1.0f - e)), okY + (i32)(30.0f * (1.0f - e)));
}

// Desktop: cartelle che escono a coppie ai lati del premio e saltellano a onda.
void cartelleDesktop(Framebuffer& fb, const Auto& a, const ColoriPremio& p, i32 lv, f32 t) {
    for (i32 j = 0; j < lv; ++j) {
        const f32 t0 = premioDa(TemaPremio::Desktop) + BATTUTA_S * (f32)(j + 1);
        if (t < t0) continue;
        const f32 k = std::min(1.0f, (t - t0) / 0.25f);
        const i32 salto = (i32)(std::max(0.0f, std::sin((t - t0) * PI / BATTUTA_S - (f32)j)) * 4.0f);
        for (i32 lato = -1; lato <= 1; lato += 2) {
            const i32 x = a.cx + lato * (i32)((f32)(40 + 28 * j) * k) - 8, y = a.alto - 22 + 8 * j - salto;
            const u32 col = p.c[j == 0 ? 2 : 0];
            fb.fillRect(x, y, x + 6, y + 2, col);                 // linguetta
            fb.fillRect(x, y + 2, x + 15, y + 12, col);
            fb.fillRect(x + 1, y + 4, x + 14, y + 4, p.c[3]);     // foglio che spunta
            fb.fillRect(x, y + 13, x + 15, y + 13, p.c[4]);
            fb.fillRect(x + 16, y + 3, x + 16, y + 13, p.c[4]);
        }
    }
}

// Coriandoli (primo posto, tutti i temi tranne neon che ha le scintille): due
// cannoni ai lati della strada sparano insieme, ad arco, quando esce il premio.
void coriandoli(Framebuffer& fb, const Auto& a, const ColoriPremio& p, f32 t, f32 da) {
    constexpr f32 GIRO = 4.0f * BATTUTA_S;
    if (t < da) return;
    const f32 q = std::fmod(t - da, GIRO);
    for (i32 i = 0; i < 16; ++i) {
        const f32 vx = 30.0f + 60.0f * caso((u32)i, 21), vy = 150.0f + 90.0f * caso((u32)i, 22);
        const i32 dx = 140 - (i32)(vx * q);
        const i32 y = a.terra - 30 - (i32)(vy * q - 0.5f * 170.0f * q * q);
        if (y >= a.terra || q > GIRO - 0.3f + 0.3f * caso((u32)i, 23)) continue; // a terra spariscono
        const bool piatto = ((i32)(t * 10.0f) + i) & 1;
        for (i32 lato = -1; lato <= 1; lato += 2) {
            const i32 x = a.cx + lato * dx;
            fb.fillRect(x, y, x + (piatto ? 2 : 1), y + (piatto ? 1 : 2), p.c[i % 4]);
        }
    }
}

// Scritta della posizione, senza sottotitolo (Andrea 29/12). Si accende tutta
// insieme con la dissolvenza del gioco (render/dissolvenza.h), dal fondo del
// nastro al suo colore: blu, verde, rosso, a 21 scatti; niente lettere che
// cadono (Andrea 30/12). Per lo spray la scrive la bomboletta. Chi vince legge
// WINNER nel corsivo di Andrea (lettering.cpp) al posto di "1ST PLACE".
constexpr f32 SCRITTA_FADE_S = 1.05f;
constexpr i32 SCRITTA_PASSI = 21;     // 7 per canale, come le palette Mega Drive
constexpr f32 TRAMA_NASTRO = 0.8f;    // parte piena del nastro, il resto lascia vedere lo sfondo
inline u32 luce(u32 c) { return ((c >> 16) & 255u) * 54u + ((c >> 8) & 255u) * 183u + (c & 255u) * 19u; }

void scritta(Framebuffer& fb, Renderer& ren, TemaPremio tema, const ColoriPremio& p, i32 lv, i32 pos, f32 t) {
    const f32 da = scrittaDa(tema);
    if (t < da) return;
    const bool spray = tema == TemaPremio::Spray;
    static const char* const SUF[4] = {"TH", "ST", "ND", "RD"};
    char riga1[24];
    std::snprintf(riga1, sizeof(riga1), "%d%s PLACE", pos, SUF[(pos >= 1 && pos <= 3) ? pos : 0]);
    const bool vince = pos == 1;
    constexpr auto WINNER = Renderer::Lettering::Winner;
    constexpr i32 SCALA_WINNER = 3;
    const i32 scala = 2;
    const i32 n = vince ? Renderer::lettereLettering(WINNER) : (i32)std::strlen(riga1);
    const i32 larg = vince ? Renderer::larghezzaLettering(WINNER, SCALA_WINNER) : n * 6 * scala;
    const i32 passo = larg / n;
    const i32 x0 = 159 - larg / 2, y0 = 70; // sotto il riquadro dell'HUD
    // Nastro scuro: i puntini della trama lasciano vedere lo sfondo (Andrea
    // 30/12); dove dietro e' piu' scuro resta p.c[5], cosi' la trama non si buca.
    const u32 bordo = p.c[lv == 2 ? 1 : 0];
    const i32 mezza = larg / 2 + 18;
    const i32 ySu = y0 - 6, yGiu = y0 + (vince ? 24 : 23); // lettere da y0+2 a y0+15 (WINNER y0+16): 7 px d'aria
    for (i32 y = ySu; y <= yGiu; ++y)
        for (i32 x = 160 - mezza; x <= 160 + mezza; ++x) {
            if (y == ySu || y == yGiu) { fb.put(x, y, bordo); continue; }
            if (trama(x, y, TRAMA_NASTRO)) { fb.put(x, y, p.c[4]); continue; }
            if (luce(fb.get(x, y)) < luce(p.c[5])) fb.put(x, y, p.c[5]);
        }
    const f32 perLettera = 0.1f, inizia = da + 0.15f;
    const f32 fine = t - inizia - (spray ? perLettera * (f32)n : SCRITTA_FADE_S);
    // Su WINNER, a scritta accesa, passa un'onda semplice ogni 2 s: resta piena
    // la lettera di turno, le altre scendono al primo gradino d'ombra (toni.h).
    const i32 accesa = vince && fine >= 0.0f ? (i32)(std::fmod(fine, 2.0f) / 0.1f) : n;
    const i32 scatto = (i32)std::clamp((t - inizia) / SCRITTA_FADE_S * (f32)SCRITTA_PASSI, 0.0f, (f32)SCRITTA_PASSI);
    const u32 colore = p.c[spray ? 1 : 3];
    const u32 pieno = spray ? colore : coloreACanali(p.c[4], colore, (f32)scatto / (f32)SCRITTA_PASSI);
    for (i32 i = 0; i < n; ++i) {
        if (spray && t < inizia + perLettera * (f32)i) break;
        const u32 col = accesa < n && accesa != i ? tonoOmbra(pieno, 1) : pieno;
        const char c[2] = {riga1[i], 0};
        if (vince) ren.drawLettering(WINNER, 160, y0 + 2, col, SCALA_WINNER, i);
        else ren.drawTesto(x0 + i * passo, y0, c, col, scala, true);
    }
    if (spray) {
        const i32 xb = x0 + (i32)((t - inizia) / perLettera * (f32)passo) + 10;
        if (t >= inizia && xb < 330) bomboletta(fb, p, xb, y0 + 5, p.c[1], t);
    }
}

} // namespace

TemaPremio temaPremioDaLivello(const std::string& id) {
    static const char* const NOMI[6] = {"neon", "atomico", "foglie", "cromo", "spray", "desktop"};
    for (i32 i = 0; i < 6; ++i)
        if (id.find(NOMI[i]) != std::string::npos) return (TemaPremio)i;
    return TemaPremio::Neon;
}

void disegnaPremiazioneDietro(Framebuffer& fb, const DatiPremiazione& d) {
    const f32 t = d.tempoS;
    if (t < 0.0f) return;
    const Auto a = misure(d);
    const ColoriPremio& p = COLORI[(i32)d.tema];
    const i32 lv = livello(d);
    // alone dietro l'auto che pulsa
    const f32 accende = std::min(1.0f, t / 0.3f);
    const f32 forza = accende * (0.3f + 0.1f * (f32)lv) * (0.85f + 0.15f * std::sin(t * 6.0f));
    alone(fb, a.cx, a.terra - a.h / 2, a.w * (65 + 15 * lv) / 100, a.h * (9 + 2 * lv) / 10, forza, p.c[0]);
    // onda d'urto sulla strada appena l'auto si ferma
    if (t < 0.7f) {
        const f32 k = t / 0.7f;
        const f32 rx = (f32)a.w * (0.6f + 1.8f * k);
        anello(fb, (f32)a.cx, (f32)a.terra - 2.0f, rx, rx * 0.22f, false, p.c[1], p.c[3], 1.0f - k);
        anello(fb, (f32)a.cx, (f32)a.terra - 2.0f, rx, rx * 0.22f, true, p.c[1], p.c[3], 1.0f - k);
    }
    switch (d.tema) {
        case TemaPremio::Neon:    laserNeon(fb, a, p, lv, t); break;
        case TemaPremio::Atomico: orbiteAtomico(fb, a, p, lv, t, false); break;
        case TemaPremio::Foglie:  cerchiFoglie(fb, a, p, lv, t); vorticeFoglie(fb, a, p, lv, t, false); break;
        case TemaPremio::Cromo:   if (lv >= 1) fariCromo(fb, a, p, t); anelloCromo(fb, a, p, t, false); break;
        case TemaPremio::Spray:   break;
        case TemaPremio::Desktop: break;
    }
}

void disegnaPremiazioneDavanti(Framebuffer& fb, Renderer& ren, const DatiPremiazione& d) {
    const f32 t = d.tempoS;
    if (t < 0.0f) return;
    const Auto a = misure(d);
    const ColoriPremio& p = COLORI[(i32)d.tema];
    const i32 lv = livello(d);
    switch (d.tema) {
        case TemaPremio::Neon:    scintilleNeon(fb, p, lv, t); break;
        case TemaPremio::Atomico: orbiteAtomico(fb, a, p, lv, t, true); if (lv == 2) razzoAtomico(fb, a, p, t); break;
        case TemaPremio::Foglie:  vorticeFoglie(fb, a, p, lv, t, true); break;
        case TemaPremio::Cromo:   anelloCromo(fb, a, p, t, true); break;
        case TemaPremio::Spray:   schizziSpray(fb, a, p, lv, t); break;
        case TemaPremio::Desktop: cartelleDesktop(fb, a, p, lv, t); if (!d.soloAmbiente) finestraDesktop(fb, a, p, ren, t); break;
    }
    if (lv == 2 && d.tema != TemaPremio::Neon) coriandoli(fb, a, p, t, premioDa(d.tema));
    if (d.soloAmbiente) return;
    // icona sopra l'auto: trofeo, medaglia d'argento/bronzo o bandiera a scacchi
    if (t >= premioDa(d.tema)) {
        const f32 k = t - premioDa(d.tema);
        const i32 s = k < 0.1f ? 3 : 2;                       // scatto quando compare
        const i32 bob = (i32)(std::sin(t * 3.2f) * 2.0f);
        const i32 x0 = a.cx - 11 * s / 2, y0 = a.alto - 12 * s - 6 + bob;
        if (lv == 2) {
            alone(fb, a.cx, y0 + 5 * s, 18, 14, 0.5f + 0.2f * std::sin(t * 8.0f), p.c[2]);
            icona(fb, TROFEO, x0, y0, s, ORO, MATTONE, ORO_LUCE, p.c[0]);
        } else if (lv == 1) {
            const bool argento = d.posizione == 2;
            const u32 ombra = argento ? GRIGIO_OMBRA : MATTONE;
            alone(fb, a.cx, y0 + 7 * s, 15, 12, 0.35f + 0.15f * std::sin(t * 6.0f), p.c[1]);
            icona(fb, MEDAGLIA, x0, y0, s, argento ? GRIGIO : BRONZO, ombra, BIANCO, p.c[0]);
            const char cifra[2] = {(char)('0' + d.posizione), 0};
            ren.drawTesto(a.cx - 3 * s / 2 - 1, y0 + 5 * s + 1, cifra, ombra, s / 2, false);
        } else {
            icona(fb, BANDIERA, x0 + s * 2, y0 + (((i32)(t * 6.0f)) & 1), s, 0, GRIGIO, 0, 0);
        }
        if (d.tema == TemaPremio::Cromo && lv == 2) stelleCromo(fb, a, p, t);
    }
    scritta(fb, ren, d.tema, p, lv, d.posizione, t);
}

} // namespace sgl
