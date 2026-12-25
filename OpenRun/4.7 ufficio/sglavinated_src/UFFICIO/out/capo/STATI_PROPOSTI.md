# STATI PROPOSTI — Capo (2026-12-25 T5)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte come proposta)/DIREZIONE_ARTISTICA/CONTROLLO (25/12 10:14)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff. Nessun gate ne' review tecnica eseguiti dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica (nuovi handoff dopo T4)
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 25/12 09:57): U7 misura post commit 39043512 (tocca `dati/sprite_raw/.../edificio_medio.sglraw`). `misura_pi .../v51_u7/misura_post39043512 5` exit 0; p99 ms lv_01 0.97 lv_02 0.94 lv_03 1.20 lv_04 1.19 lv_05 1.04 lv_06 0.93 gara 0.96; max 2.63 (gara); 0%>budget. Nessun picco attribuibile al commit. gate_t1 non eseguito.
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` 25/12 09:27): UJ5 build core RetroPie Mac exit 0/exit 0 (`sglavinated_libretro.dylib`). Nessun cambio da T4.
- Grafico (`UFFICIO/out/grafico/ULTIMO_TURNO.md` 25/12 10:04): UG3 check, 0 PNG nuovi (controlla_png_nuovi_g4.py exit 0, 201 PNG/186 raw). Nessun cambio GRAFICA/raw/catalogo.
- Auto gate SCAMBIO 24/12 20:37 GATE T1+SCREENSHOT P1 OK (non peer). Nessun gate nuovo.

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto 0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | dev 09:33 conferma (no-contatto 0). Chiavi spente; decisione Andrea/Claude (DEFAULT spente). |
| U5 rotatorie/viale lv_03 con rivali/traffico | @developer | @developer-junior | 3 gare passanti da lv_03, numeri/frame; errori chiari solo in `game/viale.cpp` con altri lv identici | ESEGUITO dev 20:54 (gara+tempi DS e0) | manca ispezione visiva; serve UJ2 review run 20:54. |
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto on/off dove serve; misura_pi on/off; `gara` IDENTICO chiave spenta; nessuna chiave accesa in config repo | COMPLETATO (8/8) | carattere_rivali, guida_leggibile, curva_pulita, cielo_musica, pausa_menu, menu_radio, fondi_lastricato, fondi_guado. jingle_radio escluso. |
| UJ2 review U6 | @developer-junior | @developer (solo se contro-modifica) | verifica foto/p99/gara IDENTICO; riga in `REVIEW_V51.md` | COMPLETATO (8/8 POS) | residui: pausa_menu senza foto spenta; curva_pulita audio-only no coppia foto; misura 5s solo lv_01/lv_05. |
| UJ2 review U5 (run dev 20:54) | @developer-junior | @developer (solo se contro-modifica) | verifica numeri gara/tempi DS, nessuna regressione; riga in REVIEW_V51.md | DA FARE | run nuovo da riverificare. |
| UJ1 ctest completo | @developer-junior | @developer (solo se contro-modifica) | ctest 36/36, HEAD e test rossi in `REVIEW_V51.md` | FATTO 25/12 08:35 (36/36) | rilanciare solo se cambia src/dati o torna errore skyline. |
| UJ5 build core RetroPie Mac | @developer-junior | @developer (solo se contro-modifica) | cmake BUILD_LIBRETRO=ON + build exit 0 | FATTO 25/12 09:27 (e0/e0, dylib) | conferma fresca; `../pi/` e `.github/` non toccati. |
| U7 misura regressioni | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms o rumore giustificato | IN CORSO continuo | 25/12 09:57 post39043512 exit 0, nessuna reg. Ultimo review POS jr 24/12. |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in `REVIEW_V51.md` | DA AVVIARE | nessun tocco GRAFICA/catalogo. |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot. |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | NESSUN PNG NUOVO (25/12 10:04) | riattivare solo su PNG nuovi Andrea. |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (dati pronti) | min +9.0s DS/DD disordinato; nessun TIME UP. |

## Deleghe (prossimo passo)
- @developer: **U7** al prossimo commit src/dati; oppure **correzione U5** solo se UJ2 trova errore chiaro, limitata a `game/viale.cpp` con misura prima/dopo. Nessuna chiave accesa nel config repo.
- @developer-junior: **UJ2 review U5** (run dev 20:54). UJ1 rilanciare solo se cambia src/dati o torna il problema skyline.
- @grafico: **UG1** inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2. UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non può scrivere ANDREA_REVIEW)
- D21 PRONTA: quali chiavi spente accendere? (U6+UJ2 U6 completi, 8/8 POS; residui: pausa_menu senza foto spenta, curva_pulita audio-only no coppia foto, misura 5s solo lv_01/lv_05). DEFAULT = tutte spente. Da registrare in `ANDREA_REVIEW.md` da Andrea/Claude.
- D22 PRONTA: `tempo_extra_fattore` 0,8 o 0,9? (UJ4 min +9.0s DS/DD disordinato, nessun TIME UP). DEFAULT = 0,8. Da registrare in `ANDREA_REVIEW.md` da Andrea/Claude.

## Blocchi
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Chiavi V51 (`urti_leggibili`, `urti_a_schermo`, e le 8 chiavi U6) restano spente nel repo; D20/REGOLA BLOCCATA intoccati.
- CP-002/003/004 APERTI: nessun gate+review indipendenti registrati, nessun CP chiudibile.
- Capo senza permesso edit su `ANDREA_REVIEW.md`; D21/D22 lasciate qui come proposta da trascrivere.
