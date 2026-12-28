# Riepilogo mattina (capo, 2026-12-28) — scritto qui (root `RIEPILOGO_MATTINA.md` vietata da AGENTS/istruzioni)

## Fatto per blocco/agente (V51 [~], V49 [x])
- @developer (28/12 03:48, U4a/U4b verifica): build misura_urti e0; misura_urti OFF/ON e0 (U4b err 1px, no-contatto 0, tot>=meta baseline); prova_gate gara OFF 4/4 IDENTICO e0. (22:01 U5 rotatorie/viale lv_03: misura_urti e0, gara 4/4 IDENTICO e0. 21:41 U6 menu_radio: misura+gara ID e0. 22:27 U7 misura_pi e0.)
- @developer-junior (28/12 03:26 no-op; ref UJ1 03:16): run_tests.sh exit 0 36/36. REVIEW_V51: U4a POS (gara ON/OFF 11:34), U4b misura_urti POS ma manca gara ON/OFF, U6 pausa_menu/carattere_rivali/curva_pulita POS, UJ3 core lv03-06 IDENTICI.
- @grafico (28/12 02:42): UG3 no-op, 0 PNG nuovi (inventario coerente).
- @capo/gate: auto gate 28/12 02:26 GATE T1+SCREENSHOT P1 OK (non peer). Nessun CP chiudibile (CP-002/003/004 APERTI, CP-008 CHIUSO).

## Cosa non funziona / evidenze mancanti
- U4b: manca evidenza esplicita gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo` (dev 03:48 ha solo OFF 4/4); chiavi `urti_leggibili`/`urti_a_schermo` restano SPENTE nel repo.
- U5 (rotatorie/viale lv_03): manca p99/frame esplicito e review UJ2.
- U6: manca review UJ2 su menu_radio; schede mancanti guida_leggibile, cielo_musica. Ril.1 pausa_menu conferma indip. dev ancora aperta.
- Misure Pi 400 assenti (limite macOS/headless; `../pi/` fuori perimetro). Gate auto non è peer review.
- Capo senza permesso di editare `ANDREA_REVIEW.md` (non può registrare D21/D22).

## Decisioni aperte (ANDREA_REVIEW: "Nessuna aperta" ma V51 ne richiede 2; le 3 più importanti)
1. **D22 (da aprire, PRONTA)** — `tempo_extra_fattore` dopo UJ4: DEFAULT 0,8. Serve risposta/registrazione Andrea/Claude in ANDREA_REVIEW (capo no perm). Impatta tempi gara.
2. **D21 (da aprire, BLOCCATA da U6 incompleto)** — quali chiavi spente accendere (pausa_menu, carattere_rivali, curva_pulita, guida_leggibile, cielo_musica, menu_radio, fondi_*): DEFAULT tutte spente. Da aprire solo a U6 completo con schede/foto/misure.
3. **U4a/U4b accensione chiavi** — solo dopo evidenza gara ON/OFF completa + review UJ2 POSITIVA: una riga in ANDREA_REVIEW perché Andrea provi sul Mac; fino ad allora chiavi SPENTE (DEFAULT operativo).

## Prossimo passo consigliato (un passo, per ruolo)
- @developer: produrre prova `gara` IDENTICO 4 percorsi ON/OFF `urti_a_schermo` (toggle su copia dati, config repo ripristinata) e riportare p99/frame U5; poi U6 guida_leggibile, poi cielo_musica.
- @developer-junior: UJ2 su U5 e su U6 menu_radio; poi UJ2 su U4b quando arriva evidenza gara ON/OFF.
- @grafico: UG3 solo se Andrea cambia un PNG; altrimenti stop.
- @capo: nessun CP; quando D22 registrata da Andrea/Claude, citarla nel dossier/stato. Nessuna review tecnica/approvazione.