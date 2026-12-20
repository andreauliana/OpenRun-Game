# STATI PROPOSTI — V49 (Turno 6 / 2026-12-20 T6, @capo)

**Tappa attiva:** V49 [~] (RICHIESTA_APERTA). Base legacy 08/11 e REGOLA BLOCCATA (drawPlayerCar/pose/HUD/paletti) non si toccano. Additivo dietro chiavi config; 60 Hz. V48 [x].

## Checkpoint
- **CP-008**: CHIUSO (01/12). **CP-002/003/004**: APERTI, non chiudibili (nessun gate+review indipendente che li chiuda ora).
- Nessun CP chiudibile ora. CHK6 auto 03:30 gate_t1 exit 0 (SCAMBIO_RECENTE, non peer). Jr 20/12 ctest 36/36 exit 0 (handoff jr).

## Stati per passo (da handoff)
| Passo | Resp. | Stato | Prova / review | Blocco |
|---|---|---|---|---|
| V1 pausa_menu | @developer | FATTO | J2 jr POSITIVA. | — |
| V8 foto scene | @developer | FATTO | J2 jr POSITIVA. | — |
| V2 carattere_rivali | @developer | FATTO | J2 jr POSITIVA (carattere_gara 3 gare, REVIEW_V49). | — |
| V3 tempi misura | @developer | FATTO | J2 jr POSITIVA. D21 DEFAULT A non confermato. | — |
| V4 curva_pulita | @developer | FATTO | J2 jr POSITIVA + gate jr. | — |
| V5 guida_leggibile | @developer | FATTO | J2 jr POSITIVA. | — |
| V6 cielo_musica | @developer | FATTO | J2 jr POSITIVA. | — |
| V9 scenografia | — | **TOLTO** (Andrea 18/12) | — | Non rimettere. |
| V7 resa V49 | @developer | FATTO | J2 jr POSITIVA. | — |
| Reg. test CMake | @developer | FATTO (20/12) | `run_tests.sh` exit 0 ctest 36/36 (dev). Jr J1 20/12 ctest 36/36 + diff CMake verificato POS. | Modifica CMake non committata (nota). |
| J1 ctest/gate | @developer-junior | FATTO (20/12) | 20/12 03:40 `run_tests.sh` exit 0 ctest 36/36; gate_t1 non eseguito da jr (CHK6 auto 03:30 gate e0). | — |
| J2 review V1-V8 | @developer-junior | FATTO | V1-V8 POSITIVE (REVIEW_V49). | — |
| J3 core pari | @developer-junior | FATTO | core_pari PASS (ctest 36/36 include). | — |
| J4 piattaforme Mac | @developer-junior | FATTO | libretro Mac exit 0 (18/12). Pi: provato da GitHub. | — |
| G6 prove grafiche 2 | @grafico | IN CORSO | 18/12 16:46 ciuffo fatto; resta bidone. Proposte in `UFFICIO/Dipartimento Grafico/proposte_v49/`. | Andrea sceglie; no sponsor/auto/personaggi. |
| G4 conversione | @grafico | IN ATTESA | Solo se Andrea cambia PNG in `GRAFICA/`. | — |

## Delega / prossimo passo (ruoli 4.7)
- **@developer** (`UFFICIO/out/developer/`): nessun passo V49 residuo. Opzionale: committare CMakeLists se appropriato (decisione fuori capo). Nessun tocco legacy/pose/HUD.
- **@developer-junior** (`UFFICIO/out/developer-junior/`): J1 al prossimo turno/giorno utile se ci sono cambi. Nessuna correzione codice.
- **@grafico** (`UFFICIO/out/grafico/`): G6 bidone (prova 2) se prosegue; altrimenti una riga diario e fermo. G4 solo su PNG nuovi di Andrea. Non toccare GRAFICA/sponsor/auto/personaggi.
- **@capo**: chiudere CP solo con gate+review indipendente positiva registrata. Nessuna chiusura ora.

## Decisioni/blocchi
- D20 B chiusa. D21 (tempo_extra_fattore) DEFAULT A e Q-WG1 DEFAULT B non confermati: proseguire con DEFAULT.
- V9 tolto (Andrea 18/12): non rimettere scenografia.
- Pi 400: misure assenti (DEFAULT no-regressione Mac+misura_pi). `../pi/` fuori perimetro.
- SCAMBIO_RECENTE: CHK6 auto gate_t1 OK 03:30 (non peer). Nessuna domanda nuova per Andrea.
