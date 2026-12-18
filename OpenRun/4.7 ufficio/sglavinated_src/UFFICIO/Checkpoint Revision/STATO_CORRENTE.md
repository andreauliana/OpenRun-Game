# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-18 (T1 5/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 18/12 13:12 V6 `cielo_musica` (worktree non committato): ctest 33/33 e0, `prova_gate cielo` e0 (324px sopra orizzonte,0 sotto,sim IDENTICA), gate_t1 e0 6/6, `misura_pi` 5s off p99 0.91-1.00 / on 0.91-1.22. Dev 13:16 V8 ripresa scene 6/6 e0 (ponte/curva/citta'/incrocio/bivio per livello; lv02/03/05 no ponte). Jr 13:07 J2 V6 NEG (no commit/misura_pi ON); 12:35 V5 NEG; V4/V1 NEG; V2 PARZIALE. Gf 18/12 13:30 G1-G3 fatti, G5 attende V8/G5 props, G4 su richiesta. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. V1/V4/V5/V6 NEG (non committati/misura_pi ON o prove mancanti). V2 PARZIALE (mancano numeri 3 gare/profilo). V8 non revisionato. G3/G1-G2 output grafico, non peer review codice. |
| Build/test | Dev dich.: ctest 33/33 e0, gate_t1 e0 18/12 13:07, prova_gate cielo e0, scene 6/6 e0, misura_pi V6 off/on e0. Jr: prova_gate cielo/gara + misura_pi off e0 (V6 review), prova_gate gara/curve+misura_pi off e0 (V5). Gate_t1 non rieseguito dal capo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 13:30, G1-G3 fatti; G5/G4 restano)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 13:16 V8 scene ripresa; V6 13:12 in STATUS_OFFICINA)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V49.md` (18/12 13:07 J2 V6 NEG)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (dev 13:12 V6; jr 12:35 V5 NEG)

## Prossime azioni
1. @developer: committare V1/V4/V5/V6 con prove mancanti (trigger V4, numeri V2 3 gare/profilo, misura_pi ON+prima/dopo V5/V6, comportamento V5); poi V3. V8 scene prodotto: jr può verificare completezza punti.
2. @developer-junior: J2 re-review V1/V2/V4/V5/V6 quando committati/con prove; verificare V8 scene vs criteri V8.
3. @grafico: G5 (disposizione oggetti) usando foto V8 in `UFFICIO/Officina/Test area/v49_scene/`; G4 solo su richiesta Andrea.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V1/V4/V5/V6 NEGATIVE** (worktree non committato; V5/V6 manca misura_pi ON/prima-dopo; V4 manca trigger; V1 prova ok ma non committato).
- **V2 PARZIALE** (mancano numeri 3 gare/profilo).
- **V8** scene prodotte (6/6) ma non revisionate vs criteri completi V8.
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
Cronologia: `REGISTRO_REVISIONI.md`.
