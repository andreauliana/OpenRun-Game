# STATI PROPOSTI — capo (T1 1/12, 2026-12-18, V49)
Tappa attiva: **V49 [~] pausa/menu, rivali con carattere, gioco, tempi, resa** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo per passo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz solo. Gate non rieseguito dal capo.
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | handoff presente, manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | nessun gate+review indipendente positiva nuova |
**0 CP chiudibili.** V1 J2 NEGATIVA (2 rilievi). V2 J2 NEGATIVA (7 rilievi).

## Handoff verificati
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 09:15): V8 screenshot 6 livelli exit 0 (PPM P1 auto: curva/sponsor/personaggio; no punti ponte/bivio/incrocio/citta', no PNG/rinomina). V1 09:00 fatto (ctest 30/30). V2 commit 7a30e8e/e65f190/d5328a9/1674d3f esistono (review jr) ma ULTIMO_TURNO dev non aggiornato a V2. Nessun gate_t1.
- Jr `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`+`REVIEW_V49.md` (18/12 10:10): J1 ctest 30/30 exit 0. J2 V1 NEGATIVA (Start riapre pausa; prova scriptata manca). J2 V2 NEGATIVA (carogna segno/x opposto+no sportellata; rilassato senza nuvoletta; veloce_pulito/tontolone scavalcano loop/segno curva perso; fopen senza percorsoDati; numeri per profilo mancanti; config worktree non committata; J3 non in CMakeLists). Prove jr V2: build exit 0, `prova_gate ... gara` exit 0 replay IDENTICO chiave spenta, `misura_pi` exit 0 p99 1.49-2.77ms gara 1.68ms. J3 prova_core_pari.cpp syntax exit 0, non in ctest. J4 libretro build exit 0.
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31, V48): WG2 fermo, vg3 exit 1 (0 conv), residui decisione Andrea. Nessun handoff V49.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| V1 fix 2 rilievi J2 (startSolo_ + prova scriptata) | @developer | @developer-junior (J2) | `motore_nuovo/src/game/pausa_menu.*`, `game.cpp/fasi.cpp` (hook minimi), `UFFICIO/out/developer/` | rilievi chiusi; prova scriptata pausa->MENU<=2s; chiave spenta `gara` IDENTICO; ctest verde |
| V2 fix 7 rilievi J2 (carogna lato/sportellata, nuvoletta rilassato, veloce_pulito/tontolone passo+segno curva, percorsoDati, numeri per profilo, config) | @developer | @developer-junior (J2) | `motore_nuovo/src/game/carattere_rivali.*`, `game.cpp` (hook minimi), `motore_nuovo/dati/rivali_carattere.json`, `motore_nuovo/dati/config.json`, `UFFICIO/out/developer/` | rilievi J2 chiusi; chiave spenta `gara` IDENTICO; numeri per profilo in ULTIMO_TURNO; ctest verde |
| V8 completare punti richiesti (ponte/bivi/incroci/citta', PNG+nome segmento) | @developer | @developer-junior | `UFFICIO/Officina/Test area/v49_scene/`, eventuale prova_gate se autorizzato | screenshot nominati per punto/livello come da V8; nessun codice gameplay toccato |
| J2 re-review V1/V2 fix + review V8 | @developer-junior | @developer / @capo verifica prove | `UFFICIO/out/developer-junior/REVIEW_V49.md`, `motore_nuovo/test/*.cpp` | 1 riga per passo POS/NEG con prova; ctest/misura_pi verificati |
| J3 registrare in ctest (CMakeLists) | @developer | @developer-junior | `motore_nuovo/test/CMakeLists.txt`, `test/prova_core_pari.cpp` | test in ctest, esecuzione verde o differenze elencate |
| G1 inventario V49 | @grafico | @capo verifica (non peer review) | `GRAFICA/scenari/**`, `UFFICIO/out/grafico/REVIEW_V49.md` | tabella livello x oggetto; sola lettura; no rinomine/spostamenti |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V1 J2 NEGATIVA (2 rilievi) e V2 J2 NEGATIVA (7 rilievi): dev corregge, poi J2 re-review. (blocco qualità)
- V8 incompleto vs richiesta (solo P1 auto, PPM). Dev completa nei limiti consentiti.
- Dev ULTIMO_TURNO non aggiornato a V2: dev deve registrare V2 (file/comandi/exit/numeri profilo).
- D21 residui vg3: DEFAULT A (non confermato). Q-V48-WG1: DEFAULT B. §7 nessuna APERTA.
- ../run.sh: corretto da Claude 17/12 in strumenti/ (nota STATO_CORRENTE); CHK auto vecchi restano storici.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
Domande nuove per Andrea: nessuna. | FINITO no.