# STATI PROPOSTI — @capo (Turno 4, ora 6/12, 2026-12-02)

Fonti: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 CHIUSA B, nessuna RISPOSTA nuova), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md, SCAMBIO_RECENTE.md, STATO_CORRENTE.md, REGISTRO_REVISIONI.md, handoff dev/jr/grafico 02/12. CHK SCAMBIO_RECENTE = controlli automatici, non peer review. Gate non rieseguito dal capo.

## Tappa attiva / Gate
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta.
- **Gate V48:** p99 <= 12 ms su tutti i livelli alla misura di Andrea sul Pi 400; finché assente, no-regressione Mac. 60 Hz solo. replay/determinismo identici. drawPlayerCar/pose/REGOLA BLOCCATA/D20 intoccati.
- **Non FINITO:** V48 [~], Pi 400 misure assenti.

## Stati proposti checkpoint
| CP | Stato proposto | Motivazione | Prossima azione |
|---|---|---|---|
| CP-001 | CHIUSO (confermato) | Gate T1 20/11 exit 0 registrato; review indipendente positiva. | Nessuna. |
| CP-002 | APERTO | Strumenti Python: nessuna review indipendente/chiusura registrata. | Assegnare revisore indipendente o confermare irrilevanza con evidenza. |
| CP-003 | APERTO | Status Officina: nessuna review indipendente registrata. | Allineare a handoff correnti, assegnare revisore indipendente. |
| CP-004 | APERTO | Asset grafici: nessuna review indipendente registrata. | Revisione catalogo/licenze con evidenza; revisore diverso da @grafico. |
| CP-005 | CHIUSO (confermato) | W1+WJ2/WJ3 chiusi con evidenze e review registrate. | Nessuna. |
| CP-006 | CHIUSO (confermato) | Correzione mappa pad confermata da review WJ2. | Nessuna. |
| CP-007 | CHIUSO (confermato) | WG1 chiuso con evidenze/review. | Nessuna. |
| CP-008 | CHIUSO (confermato) | Jr 01/12 WJ2 POSITIVA; dev 09:49 gate_t1 exit 0; difetto non confermato. | Nessuna. |

## Deleghe (ruoli AGENTS.md)
| Task V48 | Responsabile | Revisore indipendente | Percorsi | Criteri / prova |
|---|---|---|---|---|
| W2 no-regressione Mac + prep Pi 400 (prossima funzione pesante solo con evidenza p99) | @developer | @developer-junior | `motore_nuovo/src/**` assegnato; handoff `UFFICIO/out/developer/ULTIMO_TURNO.md`, `UFFICIO/Officina/STATUS_OFFICINA.md` | replay IDENTICO; run_tests/ctest 27/27 o prova_gate dedicata con exit 0; nessuna regressione Mac; no drawPlayerCar/pose/D20. |
| W3 60 fps costanti (soak 6 livelli, nessun frame >16,7 ms) | @developer | @developer-junior | `motore_nuovo/src/**`, `UFFICIO/Officina/Test area/` log | evidenza per livello/frame/funzione; exit code e misure. |
| W4 caricamento leggero | @developer | @developer-junior | `motore_nuovo/src/**`, dati lettura assegnati | log CARICAMENTO, nessuna lettura doppia/conversione ripetuta; dati/resa identici. |
| WJ2 review ogni passo dev | @developer-junior | @developer / @capo verifica | `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md` | comando+exit code; replay/confronto; rilievi bloccanti o POSITIVO. |
| WG2 fermo; converti solo se PNG Andrea cambia | @grafico | @capo verifica handoff | `GRAFICA/**`, `motore_nuovo/dati/sprite_raw/**` solo via `png_a_raw.py`, `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` | vg3_controllo.py exit 0; 0 conversioni se nessun PNG nuovo; no asset Andrea ritoccati. |
| Monitoraggio CP/stato, niente chiusura senza prova | @capo | — (non revisore tecnico) | `UFFICIO/Checkpoint Revision/*`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/*` | registro append-only; STATO+REGISTRO+STATI coerenti; CP chiusi solo con gate/review/decisione registrati. |

## Verifiche registrate (handoff, non rieseguite dal capo)
- Dev 02/12 13:05: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `prova_gate ... lv_02_atomico smoke` exit 0 GATE OK replay 2x IDENTICO; `prova_gate ... lv_01_neon screenshot` exit 0. W2 output-identico.
- Jr 02/12 13:11: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 129.58s; `prova_gate ... lv_02_atomico smoke` exit 0 GATE OK replay 2x IDENTICO. Review WJ2 POSITIVA.
- Gf 02/12 12:55: `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` exit 0; skyline 6/6; oggetti 80/80; 0 conversioni.

## Blocchi / decisioni Andrea (DEFAULT, proseguire)
- **D21-aggiornamento:** grafico conferma vg3 exit 0 e skyline 6/6. Residui noti auto Andrea restano. **DEFAULT A:** nessun tocco a GRAFICA/residui Andrea; attendere conferma Andrea/Claude. Capo non edita ANDREA_REVIEW.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac, attendere `misure_pi400/<data>/riepilogo.txt`.
- **`../pi/` fuori sglavinated_src:** non leggibile/modificabile da qui. **DEFAULT:** non creare/modificare `pi/` in sglavinated_src; usare `../pi/` solo se leggibile.