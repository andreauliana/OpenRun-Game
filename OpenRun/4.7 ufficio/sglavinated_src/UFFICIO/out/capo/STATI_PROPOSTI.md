# STATI PROPOSTI — @capo (Turno 1, ora 0/12, 2026-12-03 verifica)

Fonti: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 CHIUSA B, §7 nessuna aperta, nessuna RISPOSTA nuova), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md, SCAMBIO_RECENTE.md, STATO_CORRENTE.md, REGISTRO_REVISIONI.md, handoff dev/jr/grafico. CHK5-7 SCAMBIO_RECENTE = controlli automatici, non peer review. Gate non rieseguito dal capo.

## Tappa attiva / Gate
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Legacy 08/11/vocabolario/drawPlayerCar/pose REGOLA BLOCCATA.
- **Gate V48:** p99 <= 12 ms su tutti i livelli alla misura di Andrea sul Pi 400; finché assente, no-regressione Mac. 60 Hz solo. replay/determinismo identici.
- **Non FINITO:** V48 [~], Pi 400 misure assenti.

## Stati proposti checkpoint
| CP | Stato proposto | Motivazione | Prossima azione |
|---|---|---|---|
| CP-001 | CHIUSO (confermato) | Gate T1 20/11 exit 0; review indipendente positiva. | Nessuna. |
| CP-002 | APERTO | Strumenti Python: nessuna review indipendente/chiusura registrata. | Assegnare revisore indipendente o confermare irrilevanza con evidenza. |
| CP-003 | APERTO | Status Officina: nessuna review indipendente registrata. | Allineare a handoff correnti; assegnare revisore indipendente. |
| CP-004 | APERTO | Asset grafici: nessuna review indipendente registrata. | Revisione catalogo/licenze con evidenza; revisore diverso da @grafico. |
| CP-005 | CHIUSO (confermato) | Evidenze/review registrate. | Nessuna. |
| CP-006 | CHIUSO (confermato) | Evidenze/review registrate. | Nessuna. |
| CP-007 | CHIUSO (confermato) | WG1 chiuso con evidenze/review. | Nessuna. |
| CP-008 | CHIUSO (confermato) | WJ2 POSITIVA; dev gate_t1 exit 0; difetto non confermato. | Nessuna. |

## Deleghe (ruoli AGENTS.md)
| Task V48 | Responsabile | Revisore indipendente | Percorsi scrivibili (task) | Criteri / prova |
|---|---|---|---|---|
| W2 no-regressione Mac + prossimo passo funzione pesante (renderer/oggetti/CRT, non player car) | @developer | @developer-junior | `motore_nuovo/src/**` assegnato, `UFFICIO/out/developer/ULTIMO_TURNO.md`, `UFFICIO/Officina/STATUS_OFFICINA.md` | replay IDENTICO; `gate_t1.sh` + `run_tests.sh`/ctest 27/27 exit 0; no regressione Mac; no drawPlayerCar/pose/D20. |
| W3 60 fps costanti (soak 6 livelli, nessun frame >16,7 ms) | @developer | @developer-junior | `motore_nuovo/src/**`, `UFFICIO/Officina/Test area/` log | evidenza per livello/frame/funzione; exit code e misure. |
| W4 caricamento leggero | @developer | @developer-junior | `motore_nuovo/src/**`, dati lettura assegnati | log CARICAMENTO, nessuna lettura doppia/conversione ripetuta; dati/resa identici. |
| WJ2 review ogni passo dev | @developer-junior | @developer / @capo verifica | `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `UFFICIO/out/developer-junior/REVIEW_V48.md` | comando+exit code; replay/confronto; rilievi bloccanti o POSITIVO; segnalare incoerenze handoff. |
| WG2 fermo; converti solo se PNG Andrea cambia | @grafico | @capo verifica handoff | `GRAFICA/**`, `motore_nuovo/dati/sprite_raw/**` solo via `png_a_raw.py`, `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` | vg3_controllo.py exit 0; 0 conversioni se nessun PNG nuovo; no asset Andrea ritoccati. |
| Monitoraggio CP/stato, niente chiusura senza prova | @capo | — (non revisore tecnico) | `UFFICIO/Checkpoint Revision/*`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/*` | registro append-only; STATO+REGISTRO+STATI coerenti; CP chiusi solo con gate/review/decisione registrati. |

## Verifiche registrate (handoff, non rieseguite dal capo)
- Dev 03/12 11:34: W2 `Renderer::drawCuspideBivio`, hoist `d` per-pixel output-identico (`renderer.cpp`). `cmake --build ... prova_gate` exit 0; `gate_t1.sh` exit 0 GATE T1 TUTTO OK 6/6, gara 4/4 replay IDENTICO, P1 OK, ACCEL/RIBALT/STERZO/CURVE/FREQUENZA OK; smoke max 3.335ms lv01 (<20). `run_tests.sh` exit 0 ctest 27/27 130.47s.
- Jr 03/12 11:19: WJ2 POSITIVO su `Renderer::drawPannelloFreccia` hoist invarianti (output-identico per costruzione; byte-identità OLD-vs-NEW non fatta da jr, `git stash` negato sola lettura). `run_tests.sh` exit 0 ctest 27/27 132.41s; `prova_gate ... lv_01_neon screenshot` exit 0 GATE SCREENSHOT P1 OK.
- Gf 03/12 11:50: `vg3_controllo.py` exit 0; skyline 6/6; oggetti 80/80; 0 conversioni; WG2 fermo. ULTIMO_TURNO grafico scrittura negata (handoff in STATUS).

## Blocchi / decisioni Andrea (DEFAULT, proseguire)
- **D21-aggiornamento:** vg3 exit 0, skyline 6/6. Residui noti auto Andrea restano. **DEFAULT A:** nessun tocco a GRAFICA/residui Andrea; attendere conferma Andrea/Claude. Capo non edita ANDREA_REVIEW.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac, attendere `misure_pi400/<data>/riepilogo.txt`.
- **`../pi/` fuori sglavinated_src:** non leggibile/modificabile da qui. **DEFAULT:** non creare/modificare `pi/` in sglavinated_src; usare `../pi/` solo se leggibile.
- **STATUS_OFFICINA riga dev stantia (10:25) vs handoff 11:34:** non bloccante. **DEFAULT:** fare fede a ULTIMO_TURNO dev; dev aggiorni STATUS_OFFICINA al prossimo turno.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata. **DEFAULT:** restano APERTI finché non arrivano evidenze.