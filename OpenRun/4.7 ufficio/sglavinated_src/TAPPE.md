# Tappe del progetto (una alla volta, ognuna con il suo controllo)

Regola: si lavora solo sulla tappa del percorso di gara. Una tappa si chiude quando passa il suo **gate**; poi review, poi interventi di Andrea, poi la tappa dopo.

| # | Tappa | Gate (quando è chiusa) | Debug |
|---|---|---|---|
| **1** | **Il gioco parte, si visualizza il payer che si muove, si pilota** | strada che scorre, auto che accelera (A), frena (B), sterza (sinistra/destra) | build pulita, nessun crash in 5 minuti |
| 2 | Input completi | pad e tastiera rispondono a tutti i tasti; Start mette in pausa | test di ogni tasto |
| 3 | Menu e interfaccia | logo → splash → menu (Start, Opzioni) → gara; HUD con velocità e tempo | navigazione avanti e indietro senza blocchi |
| 4 | Auto e strada pseudo-3D | sprite dell'auto con 3 pose (dritta, sinistra, destra); curve e salite | fps stabili, nessun sprite che sparisce |
| 5 | Gara con altri veicoli | traffico da sorpassare e 2-3 rivali che corrono la gara; collisioni; oggetti a bordo strada | collisioni, esperienza di corsa automobilistica |
| 6 | Contenuti | statistiche giocatore, foglia "Gianni" con fumetti, radio | Ganja, testi e tempi di comparsa |
| 7 | Rifinitura | grafica di Andrea (`ANDREA/`), musica, bilanciamento | test completo su Pi 400 e architettura multipiattaforma |

**v4.6 CHIUSA l'08/11 sera (Andrea: "circa 80-90% del motore e del gioco").** Tutto quello che c'e' oggi e' la base legacy: elenco in `LEGACY.md`, non si tocca. La tabella qui sopra e' storica.

## v4.7 — piccole aggiunte e rifinitura (dal 09/11)
| Chi | Cosa |
|---|---|
| Agenti (BLOCCO MIG1) | paletti che atterrano sull'erba, sportellate efficaci, rivali con carattere, nomi dei rivali, cartelloni leggibili, audio solo in aggiunta |
| Andrea (a mano) | sfondi dei livelli, logo, controllo e ridisegno degli oggetti dei livelli (`UFFICIO/Dipartimento Grafico/OGGETTI_LIVELLI.md`), menu piu' ricco (logo, tipografia, sfondo/texture retro-PC) |
| **Milestone 30/12 (Andrea)** | **legacy 4.7 del 30/12**, commit `706be67c` del main (tag `legacy-4.7-30dic`, lo crea Andrea): tutto quello che c'e' nel gioco e' finito e non si tocca. Elenco in `LEGACY.md` |
| Agenti, dal 30/12 (BLOCCO V53) | circa una settimana da soli: percorso e modalita' di gara in tutti i casi, botta di fianco, difetti dei concorrenti, motore piu' leggero |
| Andrea, dal 30/12 | grafica e percorsi (editor) |
| Da decidere con Andrea | D21 e D22 in `ANDREA_REVIEW.md`, sezione 7 |
| Sempre | inglese a schermo, 60 Hz, Pi 400 <= 12 ms/frame, solo C++17 + SDL2 + libxmp-lite + PNG, progetto sotto 20-25 MB, tutto dentro `UFFICIO/` e `motore_nuovo/` |

Dopo ogni gate:
1. Review (@developer-junior o Claude, breve).
2. Andrea prova e corregge a mano, se serve.
3. Si passa alla tappa successiva in `RICHIESTA.md`.

## Cosa c'e' nel gioco
Elenco completo, con dove si vede, chiave e PR: `LEGACY.md` (dal 30/12 sostituisce la vecchia tabella delle funzioni, ferma a ottobre).

Regola: una funzione nasce nel C++ quando Andrea la chiede ed entra nella legacy quando Andrea unisce la PR.
