# STATI PROPOSTI — capo (T1 0/12, 2026-12-18, V49)
Tappa attiva: **V49 [~] rivali con carattere, pausa/menu, gioco, tempi, resa** (RICHIESTA_APERTA). Gate V49: `misura_pi` prima/dopo per passo (p99 +0,10 ms/livello+gara), chiave spenta = `gara` IDENTICO, `ctest -j1` verde, nessuna alloc ciclo. 60 Hz solo. Gate non rieseguito dal capo.
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 B). Sponsor solo Andrea.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | handoff presente, manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | nessun gate+review indipendente positiva nuova |
**0 CP chiudibili.** V1 pausa_menu: J2 NEGATIVA (2 rilievi) -> non chiudibile.

## Handoff verificati
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 09:15): V49 V8 screenshot 6 livelli exit 0 (PPM P1 auto: curva/sponsor/personaggio; no punti ponte/bivio/incrocio/citta', no PNG/rinomina). V1 09:00 fatto (ctest 30/30, misura_pi riportata). Nessun gate_t1.
- Jr `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`+`REVIEW_V49.md` (18/12 09:35): J1 ctest 30/30 exit 0; J2 V1 NEGATIVA (Start conferma riapre pausa / prova scriptata manca; misura_pi non verificata da jr). J3 prova_core_pari.cpp nuovo (syntax exit 0, non in ctest). J4 libretro build exit 0. Browser/Pi da GitHub.
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31, V48): WG2 fermo, vg3 exit 1 (0 conv), residui decisione Andrea. Nessun handoff V49.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| V1 fix 2 rilievi J2 (startSolo_ + prova scriptata) | @developer | @developer-junior (J2) | `motore_nuovo/src/game/pausa_menu.*`, `game.cpp/fasi.cpp` (hook minimi), `UFFICIO/out/developer/` | rilievi J2 chiusi; prova scriptata pausa->MENU<=2s; chiave spenta `gara` IDENTICO; ctest verde |
| V8 completare punti richiesti (ponte/bivi/incroci/citta', PNG+nome segmento) | @developer | @developer-junior | `UFFICIO/Officina/Test area/v49_scene/`, eventuale prova_gate se autorizzato | screenshot nominati per punto/livello come da V8; nessun codice gameplay toccato |
| J2 re-review V1 fix + review V8 | @developer-junior | @developer / @capo verifica prove | `UFFICIO/out/developer-junior/REVIEW_V49.md`, `motore_nuovo/test/*.cpp` | 1 riga per passo POS/NEG con prova; ctest/misura_pi verificati |
| J3 registrare in ctest (CMakeLists) | @developer | @developer-junior | `motore_nuovo/test/CMakeLists.txt`, `test/prova_core_pari.cpp` | test in ctest, esecuzione verde o differenze elencate |
| G1 inventario V49 | @grafico | @capo verifica (non peer review) | `GRAFICA/scenari/**`, `UFFICIO/out/grafico/REVIEW_V49.md` | tabella livello x oggetto; sola lettura; no rinomine/spostamenti |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V1 J2 NEGATIVA: dev corregge, poi J2 re-review. (blocco di qualità, non di Andrea)
- V8 incompleto vs richiesta (solo P1 auto, PPM). Dev completa nei limiti consentiti.
- D21 residui vg3: DEFAULT A (non confermato). Q-V48-WG1: DEFAULT B. §7 nessuna APERTA.
- ../run.sh: corretto da Claude 17/12 in strumenti/ (nota STATO_CORRENTE); CHK auto vecchi restano storici.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
Domande nuove per Andrea: nessuna. | FINITO no.