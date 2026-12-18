# STATI PROPOSTI — capo (T2 3/12, 2026-12-18, V49)
Tappa attiva: **V49 [~]** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz. Capo non ha eseguito gate.
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | V2 PARZ (numeri 3 gare mancanti + setter prova); nessun gate+review completo per nuovo CP |
**0 CP chiudibili.**

## Handoff verificati (evidenze)
- Jr `ULTIMO_TURNO.md` 18/12 18:58 (J2 V2 contatori): mod `motore_nuovo/test/prova_gate.cpp`. `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `prova_gate ... lv_01_neon carattere` exit 0 (GATE CARATTERE RIVALI OK: carogna +1 affiancata, cooldown 0.8s no doppio poi +1; tontolone uscite+testacoda con dado multiplo 1500; regolare 0); `prova_gate ... smoke` exit 0 (0.607ms medio, replay IDENTICO). V2 PARZ: mancano numeri 3 gare/profilo in ULTIMO_TURNO dev; nessun setter `impostaCarattereRivali` in game.h.
- Jr `REVIEW_V49.md` 18:22 (HEAD 8bc5923): V1/V3/V4/V5/V6/V7/V8 POS; V2 PARZ; V4 trigger provato 17:26, gate jr 18:12 exit 0 (6/6 PERCORSO+GARA+FREQ 60/50). J1 17:33 ctest 34/34 exit 0. Nota: `prova_curva_pulita.cpp`/`prova_carattere_rivali.cpp` non in CMakeLists.
- Dev `ULTIMO_TURNO.md` 18/12 14:18: V7 misura_pi off/on exit 0; delta p99 <=+0.10 (lv04 jitter). Carichi max 18.4ms.
- Grafico `STATUS_GRAFICO_PER_CAPO.md` 18/12 16:46: G6 ciuffo fatto (prove_2, 6 PNG+confronto, exit 0); resta bidone. G4 fatto 15:30. Proposte, non in GRAFICA/catalogo. Non peer review.
- CHK auto (SCAMBIO_RECENTE 2026-12-18 17:50): gate_t1 OK (automatico, non peer review).

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| Chiudere V2: numeri 3 gare/profilo in `ULTIMO_TURNO.md`; esporre modo/setter per prova carattere se serve; opzionale registrare test standalone in CMakeLists | @developer | @developer-junior (J2 re-review V2) | `motore_nuovo/src/**`, `motore_nuovo/CMakeLists.txt`, `motore_nuovo/dati/**`, `UFFICIO/out/developer/` | numeri 3 gare/profilo presenti; prova jr ripetibile; `ctest -j1` e `gate_t1.sh` exit 0; `gara` IDENTICO chiave spenta |
| Re-review V2 quando dev consegna numeri/prova ripetibile; confermare contatori+gare | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/`, `motore_nuovo/test/` | riga V2 POS/NEG con comando+exit code e numeri 3 gare verificati |
| G6 bidone (proposta prove_2) se utile; G4 solo se Andrea cambia PNG | @grafico | @capo verifica (non peer review) | `UFFICIO/Dipartimento Grafico/proposte_v49/**`, `GRAFICA/**` solo G4 | proposta bidone in prove_2 o conversione G4 con log; niente GRAFICA/catalogo per proposte |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V2 PARZIALE: contatori meccanici OK (jr 18:58, prova_gate exit 0) ma mancano numeri 3 gare/profilo in ULTIMO_TURNO dev e setter `impostaCarattereRivali` per prova.
- `prova_curva_pulita.cpp`/`prova_carattere_rivali.cpp` non registrati in CMakeLists; registrazione spetta a @developer.
- V9 tolto da Andrea (18/12): non rimettere.
- D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.
