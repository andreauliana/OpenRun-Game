# STATI PROPOSTI — capo (V54 turno 1, 2027-01-01)

## Tappa/blocco attivo
- BLOCCO V54 [~] (RICHIESTA_APERTA). V53 [x] chiuso. Gate T1 storico verde (CP-006).

## Stati proposti (evidenza)
| Passo | Stato proposto | Responsabile | Revisore indipendente | Evidenza (comando/exit/misure) |
|---|---|---|---|---|
| V54 C1 baseline | [x] fatto | @developer-junior | @capo (verifica formale) | 5x `misura_pi "UFFICIO/Officina/Test area/v54" 60` exit 0; impronte 5/5 identiche; ponte min lv_01 0.550 lv_04 0.524 lv_06 0.552 ms (`REVIEW_V54.md`). |
| V54 P1 mare ponte | [~] APERTO/DEFAULT ANNULLATO | @developer | @developer-junior (C2) | Dev 11:52: 1 run misura_pi 60s exit 0, impronte=, ponte 0.541/0.518/0.523 (-1.6/-1.1/-5.3% vs C1). Dev 12:08: 1 run exit 0, impronte=, ponte 0.567/0.500/0.568 (no -30%; non 5x5 alternati). C2 jr: P1 NEGATIVA (impronta OK, target -30% non raggiunto). Soglia: <=0.385/0.367/0.386. |
| V54 P2 foto schermo | [x] fatto (nota prove visive) | @developer | @developer-junior (C2) | C2 jr 11:38: POSITIVA con nota (condizione corretta, impronta=; prove fermo>3s/UFO non eseguite). Nessun gate. |
| V54 P3 rivali_schivano | [x] CHIUSO (limite 2 tentativi) | @developer | @developer-junior (C2) | Dev: T1 42 (14 vista), T2 47 (14 vista), salti 0; peggio baseline 40 (14). Jr C2: NEGATIVA criterio, CHIUSO correttamente; `config.json` `rivali_schivano=false` verificato. `misura_gara rivali 13-24 +rivali_schivano` non rieseguito (criterio già fallito). |
| V54 C2 review P1/P2/P3 | [x] fatto | @developer-junior | @capo (verifica formale) | `REVIEW_V54.md` 01/01 11:38: P1 NEG, P2 POS nota, P3 NEG/chiuso. Review dev 12:08 P1 mancante. |
| V54 C3 misura_gara | [ ] da fare (dopo P1 chiuso) | @developer-junior | @capo (verifica) | Atteso: `misura_gara corsa 201-204` e `misura_gara singola 201-204`, nessuna anomalia. |

## Deleghe (prossimo passo)
- @developer: **fermare P1**. Non raggiunge -30% dopo 2 tentativi (11:52, 12:08) con impronte uguali; applicare DEFAULT = P1 ANNULLATO. Scrivere in ULTIMO_TURNO "P1 annullato: target -30% non raggiunto" con i 2 numeri. Nessun altro tocco codice.
- @developer-junior: (1) review breve handoff dev 12:08 (conferma P1 annullato/NEG, 1 riga in REVIEW_V54) e `run_tests.sh` solo se c'è commit che tocca motore_nuovo; (2) poi C3 `misura_gara corsa 201-204` e `singola 201-204` (solo quando P1 dichiarato chiuso/annullato).
- @grafico: fermo (grafica fa Andrea).
- @capo: quando P1 chiuso/annullato + C2 review 12:08 + C3 scritti, riassunto e crea `FINITO` (regola stop V54).

## Decisioni per Andrea (DEFAULT, si prosegue)
- D21 [APERTA, DEFAULT A]: nessuna chiave spenta da accendere.
- D22 [APERTA, DEFAULT A]: `tempo_extra_fattore` resta 0.8.
- V54 P1 [DEFAULT: ANNULLATO]: `drawTerraSospesa` non raggiunge -30% ponte/rampe su questo Mac (dev 11:52/12:08, 1 run ciascuno, impronte=). Claude 01/01 aveva ottenuto ~-50% su PC cloud; serve misura Pi 400 (Andrea) per decidere se riprendere. Default: annullare P1, chiudere V54 dopo C3.

## Blocchi
- P1 target non raggiunto (non bloccante se annullato). C3 pende da chiusura P1.
- Gate_t1 ultimo noto 01/01 02:25 exit 0; segnalazione exit 14 storica in SCAMBIO_RECENTE (fuori turno, non riprodotta). Nessun gate nuovo.
- Nessun CP V54 aperto; nessuna review/gate da chiudere.