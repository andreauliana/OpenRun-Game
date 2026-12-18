# STATI PROPOSTI — capo (T1 5/12, 2026-12-18, V49)
Tappa attiva: **V49 [~]** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz. Gate non rieseguito dal capo.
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
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 13:16): V8 ripresa scene, modo `scene` in `prova_gate` (solo test). `cmake --build ... --target prova_gate` e0; `prova_gate ... scene` e0 per 6 livelli (GATE SCREENSHOT SCENE OK). Punti: lv01 ponte+citta+incrocio+curva15px+bivio_s3628; lv04 ponte+curva55px; lv06 ponte+curva60px; lv02/03/05 citta+incrocio no ponte. Gate non eseguito.
- Dev (STATUS_OFFICINA 18/12 13:12): V6 `cielo_musica` worktree non committato. ctest 33/33 e0; `prova_gate ... cielo` e0 (324px sopra orizzonte,0 sotto,sim IDENTICA); gate_t1 e0 6/6; `misura_pi` 5s off p99 0.91-1.00 / on 0.91-1.22.
- Jr `UFFICIO/out/developer-junior/REVIEW_V49.md` (18/12 13:07): V6 NEG (no commit; manca `misura_pi` ON+confronto prima/dopo). V5 NEG (12:35, no commit/misura_pi ON/numeri pista/prova comportamento). V4/V1 NEG (non committati). V2 PARZIALE (mancano numeri 3 gare/profilo). V8 non revisionato.
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 13:30): G1-G2-G3 fatti (proposte/review, non in GRAFICA). G5 attende foto V8; G4 solo se Andrea cambia PNG.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| Committare V1/V4/V5/V6 + prove mancanti (V4 trigger; V5/V6 misura_pi ON+prima/dopo; V5 numeri/prova comportamento; V2 numeri 3 gare/profilo) | @developer | @developer-junior (J2) | `motore_nuovo/src/**`, `dati/config.json`, CMake, `UFFICIO/out/developer/` | commit; `gara` IDENTICO chiave spenta; ctest verde; misura_pi delta<=0.10ms; prove specifiche registrate |
| J2 re-review V1/V2/V4/V5/V6 e verifica V8 scene | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/` | 1 riga POS/NEG per passo con prove (build/ctest/gara replay/misura_pi ON-OFF, trigger/numeri dove richiesto); V8: punti V8 presenti per livelli |
| G5 disposizione oggetti da foto V8 | @grafico | @capo verifica (non peer review) | `UFFICIO/out/grafico/REVIEW_V49.md`, `UFFICIO/Dipartimento Grafico/proposte_v49/` (se usato) | proposta punto-per-punto senza toccare GRAFICA/auto/sponsor/personaggi |
| G4 conversione solo se Andrea cambia PNG | @grafico | @capo verifica | `GRAFICA/**`, `sprite_raw/`, catalogo | solo su PNG cambiato da Andrea; log conversione |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V1/V4/V5/V6 NEGATIVE (non committati; prove/misure ON mancanti). V2 PARZIALE. **Nessun CP chiudibile.**
- V8 scene prodotte ma non revisionate; G5 può partire dalle foto.
- D21 DEFAULT A / Q-WG1 DEFAULT B non confermati. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.
