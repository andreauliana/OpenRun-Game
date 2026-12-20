# STATI PROPOSTI — V49 (Turno 1 ora 0/12, 2026-12-20, @capo)

**Tappa attiva:** V49 [~] (RICHIESTA_APERTA). Base legacy 08/11 e REGOLA BLOCCATA (drawPlayerCar/pose/HUD/paletti) intoccabili. Additivo dietro chiavi config; 60 Hz. V48 [x].

## Checkpoint
- **CP-008**: CHIUSO (01/12). **CP-002/003/004**: APERTI, non chiudibili (manca review indipendente/gate registrati nel dossier).
- Nessun CP chiudibile ora. CHK7 auto 04:01 gate_t1 exit 0 (SCAMBIO_RECENTE, non peer). Dev gate 08:58 exit 0 + ctest 36/36 (non peer dossier).

## Stati per passo (da handoff)
| Passo | Resp. | Stato | Prova / review | Blocco |
|---|---|---|---|---|
| V1 pausa_menu | @developer | FATTO | J2 jr POSITIVA. | — |
| V8 foto scene | @developer | FATTO | J2 jr POSITIVA. | — |
| V2 carattere_rivali | @developer | FATTO | J2 jr POSITIVA (3 gare, REVIEW_V49). | — |
| V3 tempi misura | @developer | FATTO | J2 jr POSITIVA. D21 DEFAULT A non confermato. | — |
| V4 curva_pulita | @developer | FATTO | J2 jr POSITIVA. | — |
| V5 guida_leggibile | @developer | FATTO | J2 jr POSITIVA. | — |
| V6 cielo_musica | @developer | FATTO | J2 jr POSITIVA. | — |
| V9 scenografia | — | **TOLTO** (Andrea 18/12) | — | Non rimettere. |
| V7 resa V49 | @developer | FATTO | J2 jr POSITIVA. | — |
| Reg. test CMake | @developer | FATTO | ctest 36/36 exit 0 (dev 20/12). Jr verifica diff POS. | CMake non committato (nota). |
| Fix build drawRaggioUfo (HEAD 220703c) | @developer | FATTO | Dev 08:58: `cmake --build` exit 0, `gate_t1.sh` exit 0 (6/6, replay IDENTICO), `run_tests.sh` exit 0 (36/36). Jr 09:10: J1 ctest 36/36 exit 0, review fix POSITIVA (solo game.cpp:4023-4031). | game.cpp fix non committato. |
| J1 ctest/gate | @developer-junior | FATTO (20/12) | 09:10 ctest 36/36 exit 0 (HEAD 220703c+fix). Gate dev 08:58 exit 0. | — |
| J2 review V1-V8 | @developer-junior | FATTO | V1-V8 POSITIVE (REVIEW_V49). | — |
| J3 core pari | @developer-junior | FATTO | core_pari PASS. | — |
| J4 piattaforme Mac | @developer-junior | FATTO | libretro Mac exit 0. Pi: provato da GitHub. | — |
| G6 prove grafiche 2 | @grafico | IN CORSO | 18/12 16:46 ciuffo fatto; resta bidone. Proposte in `UFFICIO/Dipartimento Grafico/proposte_v49/`. | Andrea sceglie; no sponsor/auto/personaggi. |
| G4 conversione | @grafico | IN ATTESA | Solo se Andrea cambia PNG in `GRAFICA/`. | — |

## Delega / prossimo passo (ruoli 4.7)
- **@developer** (`UFFICIO/out/developer/`): nessun passo V49 residuo. Opzionale: committare fix game.cpp/CMakeLists se appropriato (decisione fuori capo). Nessun tocco legacy/pose/HUD.
- **@developer-junior** (`UFFICIO/out/developer-junior/`): J1 al prossimo turno/giorno utile se ci sono cambi; nessuna correzione codice.
- **@grafico** (`UFFICIO/out/grafico/`): G6 bidone (prova 2) se prosegue; altrimenti una riga diario e fermo. G4 solo su PNG nuovi di Andrea. Non toccare GRAFICA/sponsor/auto/personaggi.
- **@capo**: chiudere CP solo con gate+review indipendente positiva registrata nel dossier. Nessuna chiusura ora.

## Decisioni/blocchi
- D20 B chiusa. D21 (tempo_extra_fattore) DEFAULT A e Q-WG1 DEFAULT B non confermati: proseguire con DEFAULT.
- V9 tolto (Andrea 18/12): non rimettere scenografia.
- Pi 400: misure assenti (DEFAULT no-regressione Mac+misura_pi). `../pi/` fuori perimetro.
- Residuo (segnalato jr): `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato in git status; solo Andrea decide (GRAFICA è sua). Non toccare.
- Nessuna domanda nuova per Andrea.