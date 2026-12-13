# STATI PROPOSTI — @capo (Turno 2, 2026-12-13)

Fonti: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 B, nessuna APERTA), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V48 [~], unico attivo), SCAMBIO_RECENTE.md. Gate capo non rieseguito. 60 Hz solo; legacy/vocabolario/drawPlayerCar+pose REGOLA BLOCCATA.

## Checkpoint (formali CP-001..008)
| CP | Stato proposto | Nota |
|---|---|---|
| CP-001 | CHIUSO (conf.) | Baseline storica. |
| CP-002 | APERTO | Nessuna review indipendente registrata; non chiudibile. |
| CP-003 | APERTO | Review/STATUS da allineare (drift dev in STATUS_OFFICINA); non chiudibile. |
| CP-004 | APERTO | Nessuna review/chiusura registrata; non chiudibile. |
| CP-005/006/007 | CHIUSI (conf.) | Nessuna nuova evidenza. |
| CP-008 | CHIUSO (conf.) | Chiuso 01/12 (evidenze registrate). |

Nessun CP chiudibile ora: nessun nuovo gate+review indipendente (autore≠revisore) registrato su CP aperti. Micro-step V48 senza CP dedicato.

## V48 [~] (tappa/attività attiva)
- **@developer** (13/12 09:42, UFFICIO/out/developer/ULTIMO_TURNO.md): W2 output-identico `drawSegmentTrapezoid` hoist `doppiaCarreggiata`/`singolaCarreggiata` (`renderer.cpp`). `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 (6/6 gara 4/4, P1 IDENTICO). Nessun cambio gameplay/RESA, D20/REGOLA BLOCCATA ok. **Senza review jr.**
- **@developer-junior** (13/12 09:49, ULTIMO_TURNO + REVIEW_V48.md): WJ1 `misura_pi` negato (Permission denied, harness) — BLOCCATO (DEFAULT: proseguire su gate/run_tests). WJ2: nessuna nuova review su hunk W2 09:42 (nota in STATUS_OFFICINA). WJ3: `cmake --build ... --target sglavinated_libretro` exit 0; check `../pi` percorsi/target OK (nota non bloccante: commento stale “4.5 updated” in `compila_core_retroarch.sh`); script `pi/` non toccati. No gate_t1/run_tests/prova_gate.
- **@grafico** (13/12 10:07, UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md): WG2 fermo (nessun PNG nuovo Andrea). `vg3_controllo.py` exit 0; nessuna conv/modifica asset/catalogo. Residui noti auto Andrea + 2 one-off `vg3_converti_*` in TOOLS (DEFAULT no delete, serve indicazione Andrea/capo).

## Deleghe (prossimo passo, percorsi UFFICIO/out/<ruolo>/)
| Ruolo | Responsabile | Compito (Turno 2) | Criterio di completamento |
|---|---|---|---|
| developer-junior | @developer-junior | **WJ2 priorità**: review indipendente dev 09:42 (verificare copertura 20:16). Poi WJ2 su nuovi passi. WJ1 solo se permesso `misura_pi` sbloccato. | Riga in `REVIEW_V48.md` + `ULTIMO_TURNO.md`: comandi/exit o lettura diff motivata; esito POS/NEG. |
| developer | @developer | Dopo WJ2 POS su 09:42: prossimo W2 output-identico (1 funzione/turno, no drawPlayerCar/pose/D20/REGOLA BLOCCATA). Allineare `UFFICIO/Officina/STATUS_OFFICINA.md` alla riga dev corrente. | `gate_t1.sh` exit 0; note in ULTIMO_TURNO/STATUS_OFFICINA; resa/gameplay invariati. |
| grafico | @grafico | WG2 fermo salvo PNG nuovo Andrea (solo conv+vg3+catalogo se richiesto). Nessuna riscrittura script. | Se nessun PNG: riga diario/STATUS. Se PNG: esiti vg3 + riferimenti catalogo/raw. |
| capo | @capo | Verificare WJ2 su 09:42; aggiornare STATO_CORRENTE/REGISTRO/questo file; non chiudere CP senza review indipendente+gate registrati. | Registro append-only + STATO_CORRENTE coerente. |

## Blocchi / decisioni per Andrea (DEFAULT, prosegui senza aspettare)
- Nessuna domanda nuova (ANDREA_REVIEW §7 vuota; nessuna `RISPOSTA DI ANDREA` nuova rilevata).
- D21 (DEFAULT A): residui auto Andrea noti; capo non modifica ANDREA_REVIEW. (DEFAULT: nessuna azione)
- WJ1 `misura_pi` bloccato da permesso harness. (DEFAULT: WJ2/W2 su gate/run_tests)
- Pi 400 e `../pi/` fuori perimetro/modifica: misure assenti. (DEFAULT: no-regressione Mac)
- SCAMBIO_RECENTE voci CHECKPOINT sono controlli automatici (non peer review formali CP).