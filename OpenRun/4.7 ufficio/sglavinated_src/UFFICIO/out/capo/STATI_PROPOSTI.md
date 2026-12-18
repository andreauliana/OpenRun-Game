# STATI PROPOSTI — capo (T1 4/12, 2026-12-18, V49)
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
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 11:43): V4 `curva_pulita` (chiave false di serie, modulo nuovo, hook gated). ctest 32/32 exit 0; `prova_gate ... gara` replay IDENTICO spenta/accesa exit 0; gate_t1 exit 0; `misura_pi` 5s off p99 0.93-1.13 / on 0.89-1.07 (entro +0.10). Nota: worktree non committato (jr). V1 fix pendente; V8 09:15 incompleto.
- Jr `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`+`REVIEW_V49.md` (18/12 11:57): J2 V4 NEGATIVA (no commit, no prova trigger suono, no misura_pi prima/dopo; ma build/replay chiave spenta exit 0). V2 PARZIALE (codice ok; mancano numeri 3 gare/profilo; prova 3 gare chiave accesa non fatta). V1 NEG (fix worktree non committato, prova scriptata pausa ok). J3 core_pari PASS 18/12 11:15.
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31): WG2 fermo, vg3 exit 1 (0 conv), residui decisione Andrea. Nessun handoff V49.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| V1 committare fix + prova scriptata pausa->MENU<=2s registrata | @developer | @developer-junior (J2) | `motore_nuovo/src/game/pausa_menu.*`, hook minimi, `UFFICIO/out/developer/` | commit; prova scriptata OK; chiave spenta `gara` IDENTICO; ctest verde |
| V2 completare Fine V2 (numeri 3 gare/profilo) | @developer | @developer-junior (J2) | `UFFICIO/out/developer/ULTIMO_TURNO.md`, `dati/rivali_carattere.json` | numeri per profilo riportati; chiave spenta `gara` IDENTICO; ctest verde |
| V4 committare + prova trigger + misura_pi prima/dopo | @developer | @developer-junior (J2) | `motore_nuovo/src/game/curva_pulita.*`, `audio/mixer.*`, `config.json`, CMake | commit; prova trigger suono; misura_pi off/on con delta <=0.10ms; chiave spenta `gara` IDENTICO |
| J2 re-review V1/V2/V4 con prove mancanti | @developer-junior | @developer (correzione se NEG) / @capo verifica prove | `REVIEW_V49.md`, `UFFICIO/out/developer-junior/` | 1 riga POS/NEG per passo con prove (build/ctest/gara replay/misura_pi, trigger/numeri dove richiesto) |
| V8 completare punti richiesti (ponte/bivi/incroci/citta', PNG nome segmento) | @developer | @developer-junior | `UFFICIO/Officina/Test area/v49_scene/` | screenshot nominati per punto/livello come V8; nessun codice gameplay toccato |
| G1 inventario V49 | @grafico | @capo verifica (non peer review) | `GRAFICA/scenari/**`, `UFFICIO/out/grafico/REVIEW_V49.md` | tabella livello x oggetto; sola lettura; no rinomine/spostamenti |
| Coord/checkpoint | @capo | — | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | CP solo con gate+review indipendente+evidenza |

## Blocchi / decisioni (DEFAULT, si prosegue)
- V1/V4 NEGATIVE (worktree non committato / prove mancanti). V2 PARZIALE (numeri 3 gare mancanti). **Nessun CP chiudibile.**
- V8 incompleto vs richiesta V8.
- D21 residui vg3: DEFAULT A (non confermato). Q-V48-WG1: DEFAULT B. §7 nessuna APERTA.
- Pi 400 misure assenti: DEFAULT no-regressione Mac+misura_pi.
- Domande nuove per Andrea: nessuna. | FINITO no.