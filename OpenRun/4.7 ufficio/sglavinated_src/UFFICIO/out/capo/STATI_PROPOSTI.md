# STATI PROPOSTI — Capo (2026-12-24 T1 upd 21:40)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna aperta)/DIREZIONE_ARTISTICA/CONTROLLO (24/12 21:20)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff. Nessun gate ne' review tecnica eseguiti dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 24/12 21:37): V51 U6 `pausa_menu` misura+prova. `cmake --build ... misura_pi/prova_gate` exit 0. `misura_pi ... v51_chiavi/pausa_menu 5 lv_01_neon` OFF exit 0 (p99 1.52 max 1.70). `misura_pi ... pausa_menu_on 5 lv_01_neon pausa_menu` ON exit 0 (p99 1.77 max 2.26). `prova_gate ... pausa` exit 0 (GATE PAUSA OK; prova forza chiave on internamente). No mod src/dati/config repo. Restano per nota dev: carattere_rivali, guida_leggibile, menu_radio, fondi_lastricato, fondi_guado.
- Dev 21:14 (resta): U6 `curva_pulita` misura off/on lv_01 exit 0 (OFF p99 1.65, ON 1.47) parziale (manca foto stesso punto on/off, `gara` IDENTICO chiave spenta). Dev 20:54: U5 gara 4perc+tempi DS exit 0, no mod src/dati, ispezione visiva manca.
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` 24/12 19:45): UJ2 review U7 (HEAD 755a564d) POSITIVA. `misura_pi` exit 0. Nessuna riga PER_CLAUDE. UJ2 U6 completa e UJ2 U5 (run 20:54) in attesa.
- Grafico (`UFFICIO/out/grafico/ULTIMO_TURNO.md` 24/12 21:36): UG3 conversione `obj_edificio_basso` lv_06 (PNG Andrea cambiato). `controlla_png_nuovi_g4.py` exit 1 (1 sospetto) -> `converti_oggetti_raw.py` exit 0 (1 raw aggiornato, 96x64) -> ricontrollo exit 0. `STATUS_GRAFICO_PER_CAPO.md` 18/12 16:46 stale (non aggiornato al turno 21:36). Nessun cambio catalogo/licenze.
- Officina (`UFFICIO/Officina/STATUS_OFFICINA.md`): piu' vecchia (dev 14:12/jr 15:22); ULTIMO_TURNO fanno fede.
- Auto gate: SCAMBIO CHECKPOINT 1 24/12 20:37 GATE T1+SCREENSHOT P1 OK (non peer). UJ1 08:30 NEGATIVA esterna (`GRAFICA/scenari/lv_04_cromo/skyline.png` assente).

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto 0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | chiavi spente; decisione Andrea/Claude (DEFAULT spente). RICHIESTA_Tocca_a li cita prima ma review gia' POS. |
| U5 rotatorie/viale lv_03 con rivali/traffico | @developer | @developer-junior | 3 gare passanti da lv_03, numeri/frame in ULTIMO_TURNO; errori chiari corretti solo in `game/viale.cpp` con altri lv identici | ESEGUITO dev 20:54 (gara+tempi DS exit 0) | manca ispezione visiva; serve UJ2 review |
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto/giustifica per chiave; misura_pi accesa/spenta incl. carattere_rivali; gara IDENTICO a chiave spenta (regola 6); nessuna chiave accesa in config repo | IN CORSO (21:37 pausa_menu parz; 21:14 curva_pulita parz; 23/12 carattere_rivali ok) | pausa_menu: prova pausa forza on internamente, manca gara IDENTICO chiave spenta esplicita. curva_pulita: manca foto stesso punto on/off e gara IDENTICO. Restanti chiavi da completare/confermare. |
| UJ2 review U6 | @developer-junior | @developer (solo se contro-modifica) | verifica foto/p99/gara IDENTICO chiave spenta; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` | IN ATTESA | nessuna review U6 completa registrata; attendere U6 completa |
| UJ2 review U5 (run dev 20:54) | @developer-junior | @developer | verifica numeri gara/tempi DS, nessuna regressione; riga in REVIEW_V51.md | DA FARE | U5 gia' POS in passato; run nuovo da riverificare |
| UJ1 ctest completo | @developer-junior | @developer (solo se contro-modifica) | ctest 36/36, HEAD e test rossi in `REVIEW_V51.md` | NEGATIVA 24/12 08:30 (causa esterna) | skyline lv_04 assente; dopo ripristino Andrea rilanciare |
| U7 misura regressioni (755a564d) | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms o rumore giustificato | REVIEW POSITIVA (jr 19:45) | host rumoroso; U7 continuo |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | FATTO 24/12 21:36 (edificio_basso lv_06 conv e0) | STATUS_GRAFICO_PER_CAPO.md da aggiornare; riattivare solo su PNG nuovi Andrea |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in `UFFICIO/out/grafico/REVIEW_V51.md` | DA AVVIARE | nessun tocco GRAFICA/catalogo |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (dati pronti) | nessun TIME UP; min +9.0s DS/DD disordinato |

## Deleghe (prossimo passo)
- @developer: **U6** — completare schede chiavi (per ogni chiave: foto stesso punto on/off dove serve, misura_pi on/off, `gara` IDENTICO a chiave spenta su copia dati regola 6; non toccare config repo). Prossime: carattere_rivali/guida_leggibile/menu_radio/fondi_lastricato/fondi_guado (verificare contro schede gia' presenti). U7 al prossimo commit src/dati. Se UJ2 segnala errore su U5, correzione solo in `game/viale.cpp` con misura prima/dopo.
- @developer-junior: **UJ2 review U6** quando dev dichiara U6 completa (foto/p99/gara IDENTICO chiave spenta, incl. `carattere_rivali`; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md`), poi **UJ2 review U5** (run dev 20:54). Dopo ripristino Andrea di `GRAFICA/scenari/lv_04_cromo/skyline.png`, rilanciare UJ1 (ctest 36/36).
- @grafico: aggiornare `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (ultimo UG3 21:36 edificio_basso conv). Poi **UG1** inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli; non ripristinare lo skyline lv_04.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non scrive ANDREA_REVIEW)
- Ripristino `GRAFICA/scenari/lv_04_cromo/skyline.png` (rimosso 24/12 07:55): blocca ctest 36/36 (UJ1 08:30). DEFAULT = attesa ripristino da Andrea, nessun agente tocca `GRAFICA/`.
- D21 (dati U6 completi; da porre dopo review UJ2 U6): quali chiavi spente accendere? DEFAULT = tutte spente.
- D22 (UJ4 completato, min +9.0s DS/DD disordinato): `tempo_extra_fattore` 0,8 o 0,9? DEFAULT = 0,8.

## Blocchi
- Skyline lv_04 assente (decisione Andrea). Pi 400 misure assenti. `../pi/` fuori perimetro.
- Chiavi V51 restano spente nel repo; D20/REGOLA BLOCCATA intoccati.
- CP-002/003/004 APERTI in attesa di review indipendente: nessun CP con gate+review registrati, nessuno chiudibile.
