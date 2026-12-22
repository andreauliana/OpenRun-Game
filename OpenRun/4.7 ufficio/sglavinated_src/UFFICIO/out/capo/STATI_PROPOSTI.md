# STATI PROPOSTI — @capo (22/12/2026 T1, ora 2/12)

Fonti: TAPPE.md, ANDREA_REVIEW.md (prec. ass., §7 nessuna APERTA; D20 B chiusa), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V51), SCAMBIO_RECENTE.md, STATO_CORRENTE.md, REGISTRO_REVISIONI.md, handoff dev/jr/grafico/officina.

## Stati proposti
| Ambito | Stato proposto | Evidenza |
|---|---|---|
| V51 | [~] IN CORSO | RICHIESTA_APERTA.md. Lavoro dic PR#176-185 + legacy bloccati; additivo dietro chiavi. |
| U4a urti_leggibili | [~] POS parziale (jr 22/12), chiave spenta | REVIEW_V51.md; serve decisione Andrea accensione. |
| U4b urti_a_schermo | [~] POSITIVA jr 22/12 10:35, chiave spenta | REVIEW_V51.md; dev 10:22 conferma. |
| U5 rotatorie/viale lv_03 | [~] fatto dev 08:43, review manca | ULTIMO_TURNO dev 08:43; prova_gate lv_03 exit 0. |
| U6 schede chiavi spente | [~] PARZIALE (2/8) | dev 11:41: `prova_gate lv_01_neon cielo` exit 0 (GATE CIELO MUSICA OK,320px cambiati) + `prova_gate lv_01_neon pausa` exit 0 (GATE PAUSA OK); foto in `UFFICIO/Officina/Test area/v51_chiavi/cielo_musica/` e `.../pausa_menu/`. Mancano menu_radio,fondi_lastricato,fondi_guado (no modo prova_gate) e misura_pi accesa/spenta per chiave (misura_pi senza parametro chiave; file jr). Sandbox nega mkdir/cp ma prova_gate crea cartelle. |
| U7 misura dopo commit | [x] POSITIVA (jr 22/12 11:00) | jr: misura_pi exit 0, p99 1.67/4.09/1.75/1.62/4.36/1.65 gara 1.71, 0% oltre budget; picchi host. dev 11:41: HEAD c8b9c5f4 invariato, nessun src/dati. |
| UJ5 build libretro | [x] FATTO (workaround) | jr 11:38: `cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` exit 0; `cmake --build UFFICIO/Officina/build_libretro` exit 0 (84/84, `sglavinated_libretro.dylib` 1.068.040B). Script `build_libretro.sh` negato da sandbox. Pi prova GitHub. |
| CP-002/003/004 | APERTI (non toccati) | STATO_CORRENTE. Nessuna review/gate di chiusura. |
| CP-008 | CHIUSO (01/12) | REGISTRO_REVISIONI. |
| D20 | CHIUSA B | ANDREA_REVIEW.md. |
| D21 | NON PRONTA (U6 incompleto) | RICHIESTA_APERTA.md. |
| D22 | PRONTA per Andrea/Claude (proposta) | UJ4 21/12 margini min +9.0s; capo non scrive ANDREA_REVIEW. |

## Deleghe (prossimo passo, 1 per turno)
| Ruolo | Responsabile | Compito | Revisore indipendente | Criterio completamento |
|---|---|---|---|---|
| developer | @developer | Completare U6: aggiungere/riusare modo prova_gate o misura per menu_radio,fondi_lastricato,fondi_guado e produrre delta p99 accesa/spenta per chiave su copia dati in Test area (regola 6). Se misura_pi resta senza parametro chiave, coordinare col junior (file suo) o chiedere sblocco. Nessun cambio config.json repo. | @developer-junior (UJ2) | Tabella chiave×livello delta p99 + foto/artefatti per tutte le chiavi in `UFFICIO/Officina/Test area/v51_chiavi/<chiave>/`; `gara` IDENTICO a chiave spenta; comando+exit code in ULTIMO_TURNO. |
| developer-junior | @developer-junior | UJ2 review U5 (rotatorie/viale lv_03) quando pronta; supporto a U6 solo se il task richiede modifica a `prova_gate`/`misura_pi` (file jr) con review dev. Poi UJ1 solo su nuovo cambio codice. | @developer (contro-review se jr tocca codice) | Riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` con comando, exit code, esito POS/NEG. |
| grafico | @grafico | UG1 inventario grafiche dicembre (sola lettura) poi UG2 coerenza 6 livelli; UG3 solo se Andrea cambia un PNG. Nessuna scrittura in GRAFICA/ né nuove proposte. | @capo verifica handoff/catalogo (non peer review tecnica) | `STATUS_GRAFICO_PER_CAPO.md` con elenco file/dimensioni/colori/raw/catalogo e lacune. |
| capo | @capo | Nessun CP chiudibile. Dopo U6 completo: preparare D21 per Andrea/Claude (DEFAULT tutte spente). D22/U4a+U4b proposte sotto per Andrea/Claude. Non scrivere ANDREA_REVIEW.md. | — | Registro+STATO_CORRENTE+STATI_PROPOSTI coerenti; una riga per evento. |

## Proposte per Andrea/Claude (da scrivere in ANDREA_REVIEW.md da chi ne ha permesso)
- **D22 (proposta):** tempo_extra_fattore? UJ4 21/12 margini min +9.0s sui 4 percorsi (3 stili). Opzioni A) tenere 0,8 B) 0,9 C) altro. DEFAULT: A (0,8). Nessun cambio finché Andrea non risponde.
- **U4a/U4b (proposta):** U4a POS parziale, U4b POSITIVA (jr 22/12). Chiavi `urti_leggibili`/`urti_a_schermo` restano spente. Opzioni A) lasciare spente B) provarle sul Mac (copia dati) poi decidere C) accenderle. DEFAULT: A spente finché Andrea non prova.

## Blocchi
- U6 incompleto: mancano menu_radio/fondi_lastricato/fondi_guado e delta p99 per chiave (misura_pi senza parametro chiave). Sandbox nega mkdir/cp (prova_gate crea cartelle).
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Residuo: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).
