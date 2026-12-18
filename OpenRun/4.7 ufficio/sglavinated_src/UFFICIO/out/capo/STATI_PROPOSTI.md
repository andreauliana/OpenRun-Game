# STATI PROPOSTI — capo (T1 7/12, 2026-12-18, V49)
Tappa attiva: **V49 [~]** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz. Gate non rieseguito dal capo (CHK auto 14:59: gate_t1 OK, non peer).
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | nessun gate+review indipendente positiva nuova |
**0 CP chiudibili.**

## Handoff verificati (evidenze)
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 14:18): V7 misura_pi 5s spenta/accesa exit 0; p99 spenta->accesa lv01 0.93->0.98, lv02 0.91->0.92, lv03 0.94->0.96, lv04 1.00->1.23, lv05 0.95->0.96, lv06 0.91->1.00, gara 1.05->1.00; lv04 ripetuto +0.04-0.06 (jitter). Carichi max 18.4ms. Gate non eseguito.
- Dev `UFFICIO/Officina/STATUS_OFFICINA.md` (18/12 13:58): V9 `scenografia` worktree. `ctest 34/34` exit 0; `gate_t1.sh` exit 0 (6/6, ms/frame 0.607-0.664). Mancano dati G5 in livello.json + misura_pi ON+ screenshot prima/dopo.
- Jr `UFFICIO/out/developer-junior/REVIEW_V49.md` (18/12 13:58): V9 NEG (no commit, no misura_pi prima/dopo, no screenshot prima/dopo, no dati G5). V1/V4/V5/V6 NEG; V2 NEG (mancano numeri 3 gare/profilo).
- Grafico `UFFICIO/out/grafico/ULTIMO_TURNO.md` + `STATUS_GRAFICO_PER_CAPO.md` (18/12 15:30): G4 fatto (2 sponsor raw riallineati: canna_bis_neon, green_box_neon; `converti_sponsor_raw.py` exit 0; scenari convertiti exit 0; `GRAFICA/` e catalogo invariati). G5/G1-G3 fatti. Non peer review.
- CHK auto (SCAMBIO_RECENTE 2026-12-18 14:59): gate_t1 OK, gate screenshot P1 OK (automatico, non peer review).

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| Committare V1/V2/V4/V5/V6/V9 + prove mancanti (V9 dati G5+misura_pi ON+screenshot; V5/V6 misura_pi ON+prima/dopo; V4 trigger; V2 numeri 3 gare/profilo; V1 commit) | @developer | @developer-junior (J2) | `motore_nuovo/src/**`, `dati/**`, CMake, `UFFICIO/out/developer/` | commit; `gara` IDENTICO chiave spenta; ctest verde; misura_pi delta<=0.10ms; prove specifiche registrate |
| Consegnare V7/V3 reviewabili (V7 evidenze commit/misura; V3 numeri tempi + proposta chiave senza cambiarla) | @developer | @developer-junior (J2) | `motore_nuovo/src/**`, `dati/tracciati/**` (solo se necessario), `UFFICIO/out/developer/` | V7: prove/misure ripetibili + review; V3: tabella margini 3 stili/tutte tappe + proposta `tempo_extra_fattore` con DEFAULT, nessun cambio valore |
| J2 re-review V9/V7 e precedenti V1/V2/V4/V5/V6 quando consegnati | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/` | 1 riga POS/NEG per passo con build/ctest/gara replay/misura_pi ON-OFF e prove specifiche; V8 verificato vs criteri |
| G4 conversione solo se Andrea cambia PNG | @grafico | @capo verifica (non peer review) | `GRAFICA/**`, `sprite_raw/`, catalogo | solo su PNG cambiato da Andrea; log conversione |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V1/V4/V5/V6/V9 NEGATIVE non consegnati/misure incomplete. V2 NEG (numeri 3 gare/profilo). V7 misura fatta ma senza review indipendente. V8 non revisionato.
- D21 DEFAULT A / Q-WG1 DEFAULT B non confermati. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.
