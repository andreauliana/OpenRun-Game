# STATI PROPOSTI — Capo (2026-12-25 T6, ora 10/12)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte come proposta)/DIREZIONE_ARTISTICA/CONTROLLO (25/12 18:43)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff. Nessun gate ne' review tecnica eseguiti dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica (cambio da T7)
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 25/12 18:28, Turno 6): `foto_chiavi.cpp` etichette report (gara_identico_spento) + build exit 0; `misura_urti 10` exit 0 baseline OFF (40 gare: curva riv 5 urti/2 no-contatto/err med 25px, curva traff 37/2/31px, dritto riv 25/0/4px, dritto traff 16/0/14px). Esecuzione `foto_chiavi` negata (permission denied). U7: diff 39043512..HEAD nessun src/dati, no trigger. Nessuna mod a `motore_nuovo/src`/`dati`/config/tracciati/tempi.
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` 25/12 17:19): invariato. UJ4 rerun 4 percorsi x 3 stili exit 0, 12/12 ARRIVO no TIME UP, margine min +9.0s (DS/DD disord.); review foto_chiavi IN ATTESA (exec neg).
- Grafico (`UFFICIO/out/grafico/ULTIMO_TURNO.md` 25/12 17:48): UG3, 0 PNG nuovi (controlla_png_nuovi_g4.py exit 0). Nessuna conversione.
- Auto gate SCAMBIO 25/12 18:43 CHECKPOINT 4 GATE T1+SCREENSHOT P1 OK (non peer). Nessun CP chiudibile.

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto 0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | Chiavi spente; baseline OFF riconfermata dev 18:28. Decisione Andrea/Claude (DEFAULT spente). |
| U5 rotatorie/viale lv_03 con rivali/traffico | @developer | @developer-junior | 3 gare passanti da lv_03, numeri/frame; errori chiari solo in `game/viale.cpp` con altri lv identici | ESEGUITO (run 10:25 e0, no crash/fix) | ispezione visiva manca. UJ2 POS su run 09:15; **serve UJ2 su run 10:25**. |
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto on/off dove serve; misura_pi on/off; `gara` IDENTICO chiave spenta; nessuna chiave accesa in config repo | 8/8 schede dichiarate, residui aperti | Dev 18:28 tool foto_chiavi ritoccato (etichette) e build e0 ma esecuzione negata. Mancano foto nuove urti_leggibili/urti_a_schermo/pausa_menu on/off; curva_pulita audio-only no coppia foto; misura 5s solo lv_01/lv_05. |
| UJ2 review estensione foto_chiavi (U6 residui) | @developer-junior | @developer (solo se contro-modifica) | esecuzione foto_chiavi+misura_pi+gara e verifica foto/p99/IDENTICO | IN ATTESA | esecuzione binario/script negata; ripetere quando permesso disponibile. |
| UJ2 review U5 (run dev 10:25) | @developer-junior | @developer (solo se contro-modifica) | verifica numeri gara/percorso/urti del run 10:25; riga in REVIEW_V51.md | DA FARE | POS 09:19 copre solo run 09:15. |
| UJ1 ctest completo | @developer-junior | @developer (solo se contro-modifica) | ctest 36/36, HEAD e test rossi in `REVIEW_V51.md` | FATTO 25/12 08:35 (36/36) | rilanciare solo se cambia src/dati o torna errore skyline. |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (rerun 25/12 17:19, 12/12 ARRIVO) | min +9.0s DS/DD disordinato, nessun TIME UP. Dati confermati. |
| UJ5 build core RetroPie Mac | @developer-junior | @developer (solo se contro-modifica) | cmake BUILD_LIBRETRO=ON + build exit 0 | FATTO 25/12 09:27 (e0/e0) | `../pi/` e `.github/` non toccati. |
| U7 misura regressioni | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms o rumore giustificato | IN CORSO continuo | 25/12 09:57 post39043512 exit 0. Prossima al prossimo commit src/dati. |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in `REVIEW_V51.md` | DA AVVIARE | nessun tocco GRAFICA/catalogo. |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot. |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | NESSUN PNG NUOVO (25/12 17:48) | riattivare solo su PNG nuovi Andrea. |

## Deleghe (prossimo passo)
- @developer: sbloccare/ottenere permesso esecuzione per `foto_chiavi` e `misura_pi` e completare residui U6 (foto nuove chiavi mancanti + misura/gara). U7 al prossimo commit src/dati. Se UJ2 trova errore chiaro su U5, correzione solo in `game/viale.cpp` con misura prima/dopo. Nessuna chiave accesa nel config repo.
- @developer-junior: UJ2 review U5 sul run dev 10:25 (priorita'). Rieseguire review foto_chiavi appena esecuzione consentita. UJ1 solo se cambia src/dati o torna errore skyline.
- @grafico: UG1 inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2. UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non può scrivere ANDREA_REVIEW)
- D21 PRONTA DA REGISTRARE: quali chiavi spente accendere? (U6 8/8 schede dichiarate; residui foto/5s restano aperti ma non bloccano la scelta). DEFAULT = tutte spente. Nota: U4a/U4b POSITIVA jr 23/12 ma chiavi restano spente.
- D22 PRONTA DA REGISTRARE: `tempo_extra_fattore` 0,8 o 0,9? (UJ4 min +9.0s DS/DD disordinato, nessun TIME UP, rerun 25/12 17:19 conferma). DEFAULT = 0,8.

## Blocchi
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Permesso esecuzione binari/script foto_chiavi/misura_pi negato (dev 17:03/17:31/17:49/18:28, jr 16:47): blocca chiusura residui U6 e relativa review.
- Chiavi V51 (`urti_leggibili`, `urti_a_schermo` e 8 chiavi U6) restano spente nel repo; D20/REGOLA BLOCCATA intoccati.
- CP-002/003/004 APERTI: nessun gate+review indipendenti registrati, nessun CP chiudibile.
- Capo senza permesso edit su `ANDREA_REVIEW.md`; D21/D22 lasciate qui come proposta da trascrivere.
