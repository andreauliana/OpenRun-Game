# STATI PROPOSTI — capo (T2 2/12, 2026-12-18, V49)
Tappa attiva: **V49 [~]** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz. Capo non ha eseguito gate.
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | V2 PARZ (numeri mancanti); nessun gate+review completo per nuovo CP |
**0 CP chiudibili.**

## Handoff verificati (evidenze)
- Jr `REVIEW_V49.md` 18:22 (HEAD 8bc5923): J2 V1/V3/V4/V5/V6/V7/V8 POSITIVA; V2 PARZIALE (numeri per profilo non in ULTIMO_TURNO). V4 trigger provato 17:26 (`curva_pulita` OK, 0->1 suono, no ripete, si riarma; gara IDENTICA chiave on/off). Gate jr 18:12: `gate_t1.sh` exit 0 (log: 6/6 GATE PERCORSO OK, GATE GARA OK, GATE FREQUENZA 60/50 Hz OK) dopo mod `prova_gate.cpp` 17:26. J1 17:33: `run_tests.sh` exit 0, ctest 34/34 (169.84s). Limite: `prova_curva_pulita.cpp` e `prova_carattere_rivali.cpp` non registrati in CMakeLists (spetta a @developer).
- Jr `ULTIMO_TURNO.md` 18/12 18:32: turno vuoto, attesa dev V2; git HEAD 8bc5923.
- Dev `ULTIMO_TURNO.md` 18/12 14:18: V7 misura_pi off/on exit 0; delta p99 <=+0.10 (lv04 jitter +0.04-0.06). Carichi max 18.4ms.
- Grafico `STATUS_GRAFICO_PER_CAPO.md` 18/12 16:46: G6 ciuffo fatto (prove_2, 6 PNG+confronto, controlla exit 0); albero/cespuglio/ciuffo fatti, resta bidone. G4 fatto 15:30. Proposte, non in GRAFICA/catalogo. Non peer review.
- CHK auto (SCAMBIO_RECENTE 2026-12-18 17:50): gate_t1 OK (automatico, non peer review).

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| Chiudere V2: riportare numeri 3 gare/profilo in `ULTIMO_TURNO.md`; opzionale registrare `prova_carattere_rivali.cpp`/`prova_curva_pulita.cpp` in CMakeLists | @developer | @developer-junior (J2 re-review V2) | `motore_nuovo/src/**`, `motore_nuovo/CMakeLists.txt`, `motore_nuovo/dati/**`, `UFFICIO/out/developer/` | V2 numeri 3 gare/profilo presenti; se registrati test, ctest li include; `ctest -j1` e `gate_t1.sh` exit 0; `gara` IDENTICO chiave spenta |
| Re-review V2 quando dev consegna numeri; confermare test standalone registrati se dev li aggiunge | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/` | riga V2 POS/NEG con comando+exit code e numeri verificati |
| G6 bidone (proposta prove_2) se utile; G4 solo se Andrea cambia PNG | @grafico | @capo verifica (non peer review) | `UFFICIO/Dipartimento Grafico/proposte_v49/**`, `GRAFICA/**` solo G4 | proposta bidone in prove_2 o conversione G4 con log; niente GRAFICA/catalogo per proposte |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V2 PARZIALE: numeri per profilo non in ULTIMO_TURNO dev (J2 POS su codice/gara/trigger; manca solo consegna numeri).
- `prova_curva_pulita.cpp` / `prova_carattere_rivali.cpp` non registrati in CMakeLists (nota jr 18:22); registrazione spetta a @developer.
- V9 tolto da Andrea (18/12): non rimettere.
- D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.
