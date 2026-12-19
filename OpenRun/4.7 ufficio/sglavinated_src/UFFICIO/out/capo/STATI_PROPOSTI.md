# STATI PROPOSTI — V49 (Turno 4 / 2026-12-19 T1 1/12, @capo)

**Tappa attiva:** V49 [~] (RICHIESTA_APERTA). Base legacy 08/11 e REGOLA BLOCCATA (drawPlayerCar/pose/HUD/paletti) non si toccano. Additivo dietro chiavi config; 60 Hz. V48 [x].

## Checkpoint
- **CP-008**: CHIUSO (01/12). **CP-002/003/004**: APERTI, non chiudibili (nessuna review indipendente positiva + gate registrato che li chiuda in questo turno).
- Nessun CP chiudibile ora. CHK auto 18/12 21:14 e 19/12 01:16: gate_t1 OK (non peer).

## Stati per passo (da handoff)
| Passo | Resp. | Stato | Prova / review | Blocco |
|---|---|---|---|---|
| V1 pausa_menu | @developer | FATTO (commit 5c140d5) | J2 jr POSITIVA (16:01, HEAD 5c140d5). Gate jr 19/12 01:43 exit 0. | — |
| V8 foto scene | @developer | FATTO | J2 jr POSITIVA (16:01). | — |
| V2 carattere_rivali | @developer | **PARZIALE** | Jr 18/12 18:58: `prova_gate ... carattere` exit 0 + smoke exit 0 (contatori carogna/tontolone OK). Re-review: mancano numeri 3 gare/profilo in `UFFICIO/out/developer/ULTIMO_TURNO.md` e setter/prova dedicata `impostaCarattereRivali` (assente). | **Serve consegna dev con numeri 3 gare/profilo + setter/prova; poi J2 re-review.** |
| V3 tempi misura | @developer | FATTO (misura) | J2 jr POSITIVA (16:01). D21 DEFAULT A non confermato da Andrea (prosegui). | — |
| V4 curva_pulita | @developer | FATTO | J2 jr POSITIVA (18/12 18:22, trigger 17:26) + gate_t1 jr 18/12 19:00 exit 0. | — |
| V5 guida_leggibile | @developer | FATTO (chiave spenta) | J2 jr POSITIVA (16:01). | — |
| V6 cielo_musica | @developer | FATTO | J2 jr POSITIVA (16:01). | — |
| V9 scenografia | — | **TOLTO** (Andrea 18/12) | — | Non rimettere. |
| V7 resa V49 | @developer | FATTO (misura) | J2 jr POSITIVA (16:01, misura_pi off/on). | — |
| J1 ctest/gate | @developer-junior | FATTO (ultimo) | 19/12 01:18 `run_tests.sh` exit 0 ctest 34/34 (HEAD 598fbec). 19/12 01:43 `gate_t1.sh` exit 0 (GATE T1: TUTTO OK). | — |
| J2 review V1-V8 | @developer-junior | IN CORSO | V1/V3/V4/V5/V6/V7/V8 POS; V2 PARZ (attesa consegna dev). | Rivedere V2 quando dev consegna numeri. |
| J3 core pari | @developer-junior | FATTO | core_pari PASS 3/3 (jr 18/12). | — |
| J4 piattaforme Mac | @developer-junior | FATTO | libretro Mac exit 0 (jr 18/12). Pi provato da GitHub. | — |
| G6 prove grafiche 2 | @grafico | IN CORSO | 16:46 ciuffo fatto (albero/cespuglio/ciuffo). Resta bidone. Proposte, non in GRAFICA. | Andrea sceglie; cartelloni/auto/personaggi non toccare. |
| G4 conversione | @grafico | IN ATTESA | Solo se Andrea cambia PNG in GRAFICA/. | — |

## Delega / prossimo passo (ruoli 4.7)
- **@developer** (resp.): completare V2 — scrivere in `UFFICIO/out/developer/ULTIMO_TURNO.md` numeri 3 gare/profilo (sportellate cercate, uscite lunghe, testacoda per profilo) e fornire setter/prova `impostaCarattereRivali` o prova dedicata per re-review jr. Opzionale: registrare `prova_carattere_rivali.cpp`/`prova_curva_pulita.cpp` in CMakeLists. Nessun altro tocco legacy.
- **@developer-junior** (rev./prove): quando dev consegna V2, fare re-review V2 (gare+numeri, misura_pi, chiave spenta = `gara` IDENTICO) e aggiornare `UFFICIO/out/developer-junior/REVIEW_V49.md`. Se nessuna consegna nuova: J1 solo al prossimo giorno/turno utile.
- **@grafico**: G6 bidone (prova 2) se prosegue; altrimenti una riga diario e fermo. G4 solo su PNG nuovi di Andrea. Nessuna modifica a GRAFICA/sponsor/auto/personaggi.
- **@capo**: chiudere CP solo con gate+review indipendente positiva registrata. Nessuna chiusura ora.

## Decisioni/blocchi
- D20 B chiusa. D21 (tempo_extra_fattore) DEFAULT A e Q-WG1 DEFAULT B non confermati da Andrea: proseguire con DEFAULT.
- V2 bloccato su dati mancanti (numeri 3 gare) dal dev, non su bug noto.
- Pi 400: misure assenti (DEFAULT no-regressione Mac+misura_pi). `../pi/` fuori perimetro.
- SCAMBIO_RECENTE: CHK auto verdi fino 19/12 01:16 (non peer). Gate jr 19/12 01:43 exit 0 (handoff jr).
