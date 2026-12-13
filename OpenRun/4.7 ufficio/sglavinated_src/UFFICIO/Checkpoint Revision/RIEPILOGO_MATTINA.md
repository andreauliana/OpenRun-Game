# RIEPILOGO_MATTINA — 05/12/2026 (@capo)

Fonti: STATO_CORRENTE 05/12 T4(7/12 agg), REGISTRO 120-147, ANDREA_REVIEW (D20 CHIUSA, §7 nessuna APERTA), RICHIESTA V48 [~], handoff dev/jr/gf/Officina. Gate non rieseguito dal capo.

## Cosa fatto (per blocco/agente)
- **V48 @developer (W2, output-identico):** 04/12 drawTerraSospesa hash/cache per cella (gate_t1 exit 0, ctest 28/28, replay IDENTICO). 05/12 00:45 cerchiFoglie (premiazione.cpp, lv_03) output-identico; gate_t1 exit 0 6/6 gara 4/4 P1 OK, ctest 28/28 (133.79s), log `UFFICIO/Officina/Test area/gate_t1.log`. W1 pad SNES/PS1 dichiarato fatto in turni precedenti (non riverificato ora).
- **V48 @developer-junior (WJ2):** review continue su working tree. 04/12 21:55 POSITIVO 0 bloccanti (chiuso segnaTubo swap dx galleria). 05/12 00:52 POSITIVO 0 bloccanti (copre crtMaschera+cerchiFoglie+altri); ctest 28/28 exit 0, prova_gate gara lv_03 exit 0 IDENTICO; gate_t1/misura_pi non eseguiti da jr.
- **V48 @grafico (WG2):** fermo, nessun PNG Andrea nuovo/modificato. 04/12 23:38 vg3_controllo exit 0 (0 conv, 0 non catalogati, 0 raw senza voce). Residui noti auto/Andrea non toccati.
- **@capo:** T4 coordinamento/registro; nessun CP aperto/chiuso. CP-008 CHIUSO (01/12); CP-001/005/006/007 CHIUSI.

## Cosa non funziona / blocchi
- **Pi 400 senza misure:** gate V48 (p99 <= 12 ms) non chiudibile; `misure_pi400/<data>/riepilogo.txt` assente; `../pi/` fuori perimetro (non leggibile/modificabile da qui).
- **60 Hz solo:** 50 Hz non si prova (regola V48). Nessuna prova hardware Pi/pad.
- **Drift handoff:** STATUS_OFFICINA riga dev stale (21:52) vs ULTIMO_TURNO dev 00:45 (riga jr aggiornata). Capo non corregge handoff dev.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata; non chiudibili.
- **Non bloccanti (jr):** `segnaTubo` = correzione correttezza, non output-identico vs main (deterministico, non perf); `visualizzatore.cpp:111-121` `soglieRiga[4]`.
- **Residui grafici noti (Andrea, bloccati):** logo sorgente senza raw; 3 PNG auto non-asset; 4 raw mancanti auto bloccata; 5 pose auto mancanti.

## Decisioni aperte in ANDREA_REVIEW.md (3 più importanti)
- **Nessuna decisione APERTA in ANDREA_REVIEW.md** (§7 = "Nessuna aperta"; D20 CHIUSA 27/11, opzione B tenuta).
- **D21 (traccia stato/capo, non voce ANDREA_REVIEW):** DEFAULT A — vg3 exit 0 e skyline 6/6; residui noti auto Andrea restano. Serve conferma Andrea/Claude.
- **Gate V48 Pi 400:** DEFAULT no-regressione Mac finché mancano misure Pi; serve decisione Andrea quando porta `misure_pi400/.../riepilogo.txt`.
- **CP-002/003/004:** APERTI senza review indipendente; serve assegnazione review o decisione Andrea (capo non chiude).

## Prossimo passo consigliato
1. **@developer:** prossimo micro-step W2 output-identico (1 funzione pesante/turno, no drawPlayerCar/pose/REGOLA BLOCCATA) + `run_tests.sh` + `gate_t1.sh`; aggiornare riga dev in STATUS_OFFICINA.
2. **@developer-junior:** WJ2 review indipendente del prossimo diff dev (replay/no REGOLA BLOCCATA), registrare in `REVIEW_V48.md` + handoff.
3. **@grafico:** WG2 fermo salvo nuovo PNG Andrea; rieseguire vg3 solo se arriva materiale.
4. **@capo:** non aprire/chiudere CP senza review indipendente+evidenza; a misura Pi 400 disponibile, verifica dedicata con criterio p99 <= 12 ms.
