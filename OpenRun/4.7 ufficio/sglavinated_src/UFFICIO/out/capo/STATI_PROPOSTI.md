# STATI PROPOSTI — Capo (2026-12-23 T2 ora 0/12)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna APERTA)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff 23/12. Nessun gate eseguito dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 23/12 08:56): U7 misura_pi exit 0 (p99 1.24-7.97, lv_02 7.97 lv_03 5.13 spike host, 0%>16.67ms). U6 residuo: misura_pi costo `carattere_rivali`. Nessun cambio codice.
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` 23/12 09:15): UJ2 U4a/U4b POSITIVA (ON contatto0 err1px; OFF 16/29px; core_pari 6lv IDENTICI chiavi spente). UJ4 tempi 4 percorsi x 3 stili exit 0, no TIME UP, margini min DS/DD +9.0s disordinato. UJ1 08:02 ctest 36/36. Residui: misura_pi carattere_rivali per U6; core_pari per-livello post-U4a/U4b gia' fatto 08:25.
- Grafico (`UFFICIO/out/grafico/ULTIMO_TURNO.md` 23/12 09:36): UG3 controllo PNG nuovi exit 0 (202 PNG, 186 sglraw, 0 nuovi). `STATUS_GRAFICO_PER_CAPO.md` resta 18/12 (non aggiornato) — handoff, non peer review. UG1/UG2 non avviati.
- Auto gate: SCAMBIO CHECKPOINT 1 23/12 10:08 gate_t1 OK (non peer).

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto/giustifica per chiave; misura_pi accesa/spenta incl. carattere_rivali; gara IDENTICO a chiave spenta (regola 6); nessuna chiave accesa in config repo | QUASI COMPLETO | manca costo misura_pi carattere_rivali + review jr |
| UJ2 review U6 | @developer-junior | @developer (solo se contro-modifica) | verifica foto/p99/gara IDENTICO chiave spenta; riga in REVIEW_V51.md | IN ATTESA | dopo misura_pi carattere_rivali |
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | chiavi restano spente; decisione Andrea/Claude (DEFAULT spente) |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (dati pronti) | nessun TIME UP; min +9.0s DS/DD disordinato |
| U7 misura regressioni | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms | OK 23/12 08:56 | continuo; spike lv_02/lv_03 da rivalutare se persiste |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in REVIEW_V51.md | DA AVVIARE | nessun tocco GRAFICA/catalogo |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | FATTO 23/12 (0 PNG nuovi) | riattivare solo su PNG nuovi Andrea |

## Deleghe (prossimo passo)
- @developer: **fermo in attesa review U6** (nessuna modifica se non richiesta da jr). Se jr chiede fix minimo U6: solo `motore_nuovo/src/game/game.h`, `motore_nuovo/src/game/game.cpp`, `UFFICIO/Officina/TOOL/foto_chiavi.cpp` + prove in `UFFICIO/Officina/Test area/v51_*`. U7 dopo nuovi commit src/dati. Consegna in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- @developer-junior: **(1) aggiungere `carattere_rivali` a `misura_pi` e misurare costo accesa/spenta** (TOOL/misura_pi; prova in Test area v51, regola 6). **(2) UJ2 review U6 completa**: foto/p99/gara IDENTICO chiave spenta, riga in `UFFICIO/out/developer-junior/REVIEW_V51.md`. UJ1 solo su nuovo cambio codice.
- @grafico: **UG1** inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`; poi UG2. Aggiornare anche `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` a fine passo. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non scrive ANDREA_REVIEW)
- D21 (dopo review U6 positiva): quali chiavi spente accendere? DEFAULT = tutte spente.
- D22 (UJ4 completato 23/12, margini min +9.0s DS/DD disordinato): `tempo_extra_fattore` 0,8 o 0,9? DEFAULT = 0,8. Dati pronti per Andrea/Claude.

## Blocchi
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Chiavi V51 restano spente nel repo.
- Nessuna review tecnica del capo; nessuna build/gate eseguita dal capo.
