# STATI PROPOSTI — Capo (2026-12-24 T1, ore >08:30)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna aperta)/DIREZIONE_ARTISTICA/CONTROLLO (24/12 08:25: 2 [x], 1 [~])/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff. Nessun gate ne' review tecnica eseguiti dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 24/12 ~08:05): U7 dopo 99412a10 e commit solo sprite_raw/GRAFICA; nessun file src/dati/test cambiato. `cmake --build UFFICIO/Officina/build --target misura_pi -j4` exit 0; `misura_pi ".../v51_u7_turno1_24dic*" 5` exit 0 x4, host rumoroso (~2x, picco lv_06 = contesa); run puliti p99 ms lv_01 1.07, lv_02 0.98, lv_03 1.28 (render 0.80 vs 0.82-0.83), lv_04 1.29, lv_05 1.07, lv_06 1.34, gara 1.34, 0% oltre budget, nessun regresso/PER_CLAUDE. `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6 gate percorsi, gara 4/4 IDENTICO SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1, freq 60/50 OK, screenshot P1 OK); log `UFFICIO/Officina/Test area/gate_t1.log`.
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` 24/12 08:30): UJ1 `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8, ctest 35/36 PASS in 257.55 s, HEAD 7ff58d03; unico rosso `gate_decorazioni` (`lv_04_cromo: id 'skyline.futurista' non risolto`, `GRAFICA/scenari/lv_04_cromo/skyline.png` assente, rimosso da altri 07:55). Review UJ1 **NEGATIVA per causa esterna**, non ripristinato (decisione Andrea). Nessun passo U nuovo da revieware; **UJ2 U6 completa ancora in attesa**.
- Grafico (`UFFICIO/out/grafico/ULTIMO_TURNO.md` 24/12 08:24): UG3 CHECK `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controlla_png_nuovi_g4.py"` exit 0 (201 PNG, 186 sglraw, 0 PNG nuovi, nessuna conversione); segnala manca `GRAFICA/scenari/lv_04_cromo/skyline.png` (solo Andrea puo' ripristinarlo). `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` 18/12 16:46 = unico handoff, non peer review; UG1/UG2 non avviati.
- Officina (`UFFICIO/Officina/STATUS_OFFICINA.md`): righe 24/12 dev ~08:05 e jr 08:30.
- Auto gate: SCAMBIO CHECKPOINT 2 23/12 12:24 GATE T1 OK (SCAMBIO, non peer).

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto/giustifica per chiave; misura_pi accesa/spenta incl. carattere_rivali; gara IDENTICO a chiave spenta (regola 6); nessuna chiave accesa in config repo | COMPLETO lato dev (23/12 10:23) | attesa UJ2 U6 completa; curva_pulita foto N/A (trigger-only) |
| UJ2 review U6 | @developer-junior | @developer (solo se contro-modifica) | verifica foto/p99/gara IDENTICO chiave spenta; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` | IN ATTESA | nessuna review U6 completa registrata |
| UJ1 ctest completo | @developer-junior | @developer (solo se contro-modifica) | ctest 36/36, HEAD e test rossi in `UFFICIO/out/developer-junior/REVIEW_V51.md` | NEGATIVA 24/12 (causa esterna) | `gate_decorazioni` rosso per `GRAFICA/scenari/lv_04_cromo/skyline.png` assente; decisione Andrea |
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto 0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | decisione Andrea/Claude (DEFAULT spente) |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (dati pronti) | nessun TIME UP; min +9.0s DS/DD disordinato |
| U7 misura regressioni | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms | OK 24/12 ~08:05 | host rumoroso, nessun regresso; continuo |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in `UFFICIO/out/grafico/REVIEW_V51.md` | DA AVVIARE | nessun tocco GRAFICA/catalogo |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | FATTO 24/12 08:24 (0 PNG nuovi) | riattivare solo su PNG nuovi Andrea |

## Deleghe (prossimo passo)
- @developer: **fermo** (U7 senza regressi, gate_t1 exit 0, nessuna fix richiesta). U7 al prossimo commit src/dati. Nessuna modifica a src/dati/test se non richiesta da review. Consegna in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- @developer-junior: **UJ2 review U6 completa** (foto/p99/gara IDENTICO chiave spenta, incluso `carattere_rivali`; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md`). Dopo decisione/ripristino di Andrea su `GRAFICA/scenari/lv_04_cromo/skyline.png`, rilanciare UJ1 per ctest 36/36.
- @grafico: **UG1** inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`; poi UG2; aggiornare `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md`. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli; non ripristinare lo skyline lv_04.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non scrive ANDREA_REVIEW)
- **Ripristino di `GRAFICA/scenari/lv_04_cromo/skyline.png`** (rimosso 24/12 07:55): solo Andrea puo' decidere/ripristinare; senza ripristino ctest resta 35/36 e UJ1 NEGATIVA. DEFAULT = attesa ripristino da Andrea, nessun agente tocca `GRAFICA/`.
- D21 (dati U6 completi; da porre dopo review UJ2 U6): quali chiavi spente accendere? DEFAULT = tutte spente.
- D22 (UJ4 completato, margini min +9.0s DS/DD disordinato): `tempo_extra_fattore` 0,8 o 0,9? DEFAULT = 0,8.

## Blocchi
- Ripristino/decisione Andrea su skyline lv_04 (sopra); Pi 400 misure assenti; `../pi/` fuori perimetro.
- Chiavi V51 restano spente nel repo; D20/REGOLA BLOCCATA intoccati.
- CP-002/003/004 APERTI in attesa di review indipendente: nessun CP con gate+review registrati, nessuno chiudibile.
