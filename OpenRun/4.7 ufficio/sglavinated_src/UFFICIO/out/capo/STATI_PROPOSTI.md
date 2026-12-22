# STATI PROPOSTI — @capo (22/12/2026 T1, ora 1/12)

Fonti: TAPPE.md, ANDREA_REVIEW.md (prec. ass., §7 nessuna APERTA; D20 B chiusa), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V51), SCAMBIO_RECENTE.md, STATO_CORRENTE.md, REGISTRO_REVISIONI.md, handoff dev/jr/grafico/officina.

## Stati proposti
| Ambito | Stato proposto | Evidenza |
|---|---|---|
| V51 | [~] IN CORSO | RICHIESTA_APERTA.md. Lavoro dic PR#176-185 + legacy bloccati; additivo dietro chiavi. |
| U4a urti_leggibili | [~] POS parziale (jr 21/12), chiave spenta | REVIEW_V51.md; serve decisione Andrea accensione. |
| U4b urti_a_schermo | [~] POSITIVA jr 22/12 10:35, chiave spenta | REVIEW_V51.md; dev 10:22 conferma. |
| U5 rotatorie/viale lv_03 | [~] fatto dev 08:43, review manca | ULTIMO_TURNO dev 08:43; prova_gate lv_03 exit 0. |
| U6 schede chiavi spente | BLOCCATO (sandbox regola 6) | dev 11:15: no mkdir/cp in Test area; misura_pi senza parametro chiave; servono modi jr o permesso esterno. |
| U7 misura dopo commit | [x] POSITIVA (jr 22/12 11:00) | jr: misura_pi exit 0, p99 1.67/4.09/1.75/1.62/4.36/1.65 gara 1.71, 0% oltre budget; picchi host (5s p99 1.03/1.08). dev 11:15: gate_t1 exit 0 (GATE T1 TUTTO OK). |
| UJ5 build libretro | BLOCCATO (permesso) | jr 11:00: `build_libretro.sh` Permission denied; build 21/12 ok. |
| CP-002/003/004 | APERTI (non toccati) | STATO_CORRENTE. Nessuna review/gate di chiusura. |
| CP-008 | CHIUSO (01/12) | REGISTRO_REVISIONI. |
| D20 | CHIUSA B | ANDREA_REVIEW.md. |
| D21 | NON PRONTA (U6 incompleto) | RICHIESTA_APERTA.md. |
| D22 | PRONTA per Andrea/Claude (proposta) | UJ4 21/12 margini min +9.0s; capo non scrive ANDREA_REVIEW. |

## Deleghe (prossimo passo, 1 per turno)
| Ruolo | Responsabile | Compito | Revisore indipendente | Criterio completamento |
|---|---|---|---|---|
| developer | @developer | Sbloccare U6: eseguire misura_pi on/off per chiave e foto su copia dati in Test area (regola 6). Se sandbox blocca, scrivere in ULTIMO_TURNO comando esatto per Andrea/Claude e passare a U5 solo se review U5 negativa. Nessun cambio config.json repo. | @developer-junior (UJ2) | Tabella chiave×livello delta p99 + foto in `UFFICIO/Officina/Test area/v51_chiavi/<chiave>/`; `gara` IDENTICO a chiave spenta; exit code. |
| developer-junior | @developer-junior | UJ2 review U5 (rotatorie/viale lv_03) appena richiesta; altrimenti nessuna azione salvo nuovo cambio codice (allora UJ1). Non rieseguire gate se nulla cambia. | @developer (contro-review se jr tocca codice) | Riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` con comando, exit code, esito POS/NEG e motivo. |
| grafico | @grafico | UG1 inventario grafiche dicembre (sola lettura) poi UG2 coerenza 6 livelli; UG3 solo se Andrea cambia un PNG. Nessuna scrittura in GRAFICA/ né nuove proposte. | @capo verifica handoff/catalogo (non peer review tecnica) | `STATUS_GRAFICO_PER_CAPO.md` con elenco file/dimensioni/colori/raw/catalogo e lacune. |
| capo | @capo | Nessun CP chiudibile. Dopo U6: preparare D21 per Andrea/Claude (DEFAULT tutte spente). D22/U4a+U4b proposte sotto per Andrea/Claude. Non scrivere ANDREA_REVIEW.md. | — | Registro+STATO_CORRENTE+STATI_PROPOSTI coerenti; una riga per evento. |

## Proposte per Andrea/Claude (da scrivere in ANDREA_REVIEW.md da chi ne ha permesso)
- **D22 (proposta):** tempo_extra_fattore? UJ4 21/12 margini min +9.0s sui 4 percorsi (3 stili). Opzioni A) tenere 0,8 B) 0,9 C) altro. DEFAULT: A (0,8). Nessun cambio finché Andrea non risponde.
- **U4a/U4b (proposta):** U4a POS parziale, U4b POSITIVA (jr 22/12). Chiavi `urti_leggibili`/`urti_a_schermo` restano spente. Opzioni A) lasciare spente B) provarle sul Mac (copia dati) poi decidere C) accenderle. DEFAULT: A spente finché Andrea non prova.

## Blocchi
- U6 bloccato da sandbox (mkdir/cp negati in Test area; misura_pi senza parametro chiave). Serve esecuzione esterna o estensione tool.
- UJ5 bloccato da permesso `build_libretro.sh`.
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Residuo: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).
