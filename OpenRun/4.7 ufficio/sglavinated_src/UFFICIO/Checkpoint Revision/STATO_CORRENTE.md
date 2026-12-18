# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-18 (T1 7/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. CHK auto 14:59: gate_t1 OK (non peer). Gate V49 non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 18/12 13:58 V9 `scenografia` (worktree): ctest 34/34 e0, gate_t1 e0 6/6, gate_scenografia; manca riempimento dati G5+misura_pi ON+ screenshot prima/dopo. Dev 14:18 V7 `misura_pi` off/on e0 (p99 delta<=0.10, lv04 jitter ripetuto +0.04-0.06); carichi max 18.4ms. Dev V6/V8 precedenti. Jr 13:58 J2 V9 NEG (no commit/misura_pi on/screenshot/dati G5). Jr V1/V4/V5/V6 NEG, V2 NEG (numeri 3 gare/profilo). Gf 15:30 G4 fatto (2 sponsor raw riallineati: canna_bis_neon, green_box_neon; converti_sponsor_raw.py exit 0; GRAFICA/catalogo invariati). G5/G1-G3 fatti. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. V9 NEG (jr 13:58). V1/V4/V5/V6 NEG. V2 NEG/PARZIALE (numeri 3 gare/profilo). V7 misura eseguita da dev, review indipendente mancante. V8 non revisionato. G4/G5 output grafico, non peer review codice. |
| Build/test | Dev dich.: V9 ctest 34/34 e0 + gate_t1 e0 6/6 (18/12 13:58). V7 misura_pi off/on e0 (18/12 14:18). CHK auto 14:59 gate_t1 OK. Gate V49 non rieseguito dal capo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` + `ULTIMO_TURNO.md` (18/12 15:30, G4)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 14:18 V7) + STATUS_OFFICINA (13:58 V9)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V49.md` (18/12 13:58 J2 V9 NEG)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (dev 13:58 V9; jr 12:35 V5 NEG)

## Prossime azioni
1. @developer: committare V1/V2/V4/V5/V6/V9 con prove mancanti (V9 dati G5+misura_pi ON+screenshot prima/dopo; V5/V6 misura_pi ON+prima/dopo; V4 trigger; V2 numeri 3 gare/profilo; V1 commit). Poi V3. V7 ha misure ma serve consegna reviewabile.
2. @developer-junior: J2 re-review V9/V7 e passi precedenti quando committati/con prove; verificare V8 scene vs criteri V8.
3. @grafico: G4 resta attivo solo se Andrea cambia PNG; nessuna altra azione senza richiesta.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V1/V4/V5/V6/V9 NEGATIVE** (non committati/prove incomplete; V9 manca dati G5, misura_pi ON, screenshot prima/dopo).
- **V2 NEG/PARZIALE** (mancano numeri 3 gare/profilo).
- **V7** misure dichiarate dal dev, nessuna review indipendente.
- **V8** scene prodotte ma non revisionate.
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
Cronologia: `REGISTRO_REVISIONI.md`.
