# STATI PROPOSTI — capo (T1 8/12, 2026-12-18, V49)
Tappa attiva: **V49 [~]** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz. Capo non ha eseguito gate; CHK auto 14:59 gate_t1 OK (non peer).
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | review V49 non tutta positiva; ctest/gate post-HEAD non rieseguiti |
**0 CP chiudibili.**

## Handoff verificati (evidenze)
- Jr `REVIEW_V49.md`/`ULTIMO_TURNO.md` (18/12 16:01, HEAD 5c140d5): J2 V1/V3/V5/V6/V7/V8 POSITIVE; V2 PARZIALE POSITIVA (numeri profilo solo diario dev, non ULTIMO_TURNO); V4 PARZIALE/NEGATIVA (trigger suono non provato). V9 tolto da Andrea. Prove jr exit 0: build prova_gate+misura_pi, gara IDENTICO, pausa 14/120, cielo 324px sopra/0 sotto, guida numeri=dev, tempi margini min +9.4s, scene OK. misura_pi spenta p99 lv 1.45/1.11/1.25/1.10/1.13/1.17, gara 10.76 outlier/media 1.73. ctest post-HEAD e gate_t1 non eseguiti.
- Dev `ULTIMO_TURNO.md` (18/12 14:18): V7 misura_pi off/on exit 0; delta p99 <=+0.10 (lv04 jitter +0.04-0.06). Carichi max 18.4ms.
- Grafico `STATUS_GRAFICO_PER_CAPO.md` (18/12 16:10): G6 cespuglio fatto (prove_2, 6 PNG+confronto, controlla exit 0). G1-G5/G4 fatti. Proposte, non in GRAFICA/catalogo. Non peer review.
- CHK auto (SCAMBIO_RECENTE 2026-12-18 14:59): gate_t1 OK, screenshot P1 OK (automatico, non peer review).

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| Chiudere V4 (prova trigger suono `curva_pulita`) e V2 (numeri 3 gare/profilo in ULTIMO_TURNO); confermare ctest/gate su HEAD | @developer | @developer-junior (J2) | `motore_nuovo/src/**`, `dati/**`, `UFFICIO/out/developer/` | prova trigger V4 registrata; V2 numeri 3 gare/profilo; `ctest -j1` e `gate_t1.sh` exit 0 su HEAD; `gara` IDENTICO chiave spenta |
| Rieseguire `ctest -j1` e `gate_t1.sh` post-HEAD 5c140d5; re-review V4 quando prova disponibile | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/` | riga con comando+exit code ctest/gate; V4 POS/NEG con prova trigger |
| G6 ciuffo/bidone (proposte) se utile; G4 solo se Andrea cambia PNG | @grafico | @capo verifica (non peer review) | `UFFICIO/Dipartimento Grafico/proposte_v49/**`, `GRAFICA/**` solo G4 | proposte in prove_2 o conversione G4 con log; niente GRAFICA/catalogo per proposte |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V4 PARZIALE/NEG (trigger suono non provato). V2 PARZIALE (numeri profilo non in ULTIMO_TURNO).
- ctest post-HEAD 5c140d5 e gate_t1 non rieseguiti da jr/capo. V9 tolto da Andrea: non rimettere.
- D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.
