# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-18 (T1 8/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. CHK auto 14:59: gate_t1 OK (non peer). Gate V49/ctest post-HEAD non rieseguiti dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Jr 16:01 J2 su HEAD 5c140d5: V1/V3/V5/V6/V7/V8 POSITIVE; V2 PARZIALE (numeri profilo solo diario dev, non ULTIMO_TURNO); V4 PARZIALE/NEG (trigger suono non provato); V9 tolto da Andrea (chiave assente). ctest J1 30/30 09:10 ma non rieseguito post-HEAD; gate_t1 non eseguito da jr. Dev ultimo 14:18 V7 (misura_pi off/on e0, lv04 jitter +0.04-0.06). Gf 16:10 G6 cespuglio (proposta prove_2); G4 fatto 15:30. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr J2 16:01: V1/V3/V5/V6/V7/V8 POS; V2 PARZ; V4 PARZ/NEG (trigger). V9 tolto. Prove jr: build/gara/cielo/guida/tempi/scene exit 0; misura_pi spenta exit 0 (gara p99 10.76 outlier). ctest post-HEAD/gate_t1 non rieseguiti da jr. |
| Build/test | Jr dich. 16:01: build prova_gate+misura_pi e0; gara/pausa/cielo/guida/tempi/scene e0. CHK auto 14:59 gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:10 G6 cespuglio)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 14:18 V7) + STATUS_OFFICINA (13:58 V9)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V49.md` (18/12 16:01 J2 HEAD 5c140d5)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md`

## Prossime azioni
1. @developer: chiudere V4 (prova trigger suono curva_pulita o chiarire prova) e V2 (riportare numeri 3 gare/profilo in ULTIMO_TURNO); confermare ctest/gate su HEAD corrente. Poi V3 follow-up solo se serve.
2. @developer-junior: rieseguire `ctest -j1` e `gate_t1.sh` su HEAD 5c140d5 (mancano post-commit); re-review V4 quando prova trigger disponibile.
3. @grafico: G6 ciuffo/bidone se prosegue; G4 solo se Andrea cambia PNG.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V4 PARZIALE/NEGATIVA** (trigger suono non provato indipendentemente). V2 PARZIALE (numeri profilo non in ULTIMO_TURNO).
- **ctest post-HEAD 5c140d5 e gate_t1** non rieseguiti da jr/capo in questo ciclo.
- **V9 tolto** da Andrea (18/12): non rimettere scenografia.
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
Cronologia: `REGISTRO_REVISIONI.md`.
