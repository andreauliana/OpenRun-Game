# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Corretti bidone/cespuglio lv_05, run.sh in strumenti/, link installer pi/. `ctest -j1` 30/30.
> **Verifica Claude 13/12:** ctest 28/28, 37.800 frame identici al 01/12, drawPlayerCar/HUD intatti. Paletti micro-ottimizzati 02-03/12 identici: area chiusa.
> Aggiornato: 2026-12-18 (T1 4/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). Base legacy 08/11/vocabolario NON si toccano. Additivo dietro chiavi config. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI (no review indipendente). Nessun CP chiudibile. |
| Stato attività | Dev 18/12 11:43 V4 `curva_pulita` (worktree non committato): ctest 32/32 exit 0, `prova_gate ... gara` replay IDENTICO chiave spenta/accesa exit 0, gate_t1 exit 0, `misura_pi` 5s off p99 0.93-1.13 / on 0.89-1.07 (entro +0.10). V1 fix ancora pendente; V8 09:15 incompleto (solo P1 PPM). Jr 18/12 11:57 J2 V4 NEGATIVA (no commit, no prova trigger suono, no misura_pi prima/dopo); V2 PARZIALE (codice ok, mancano numeri 3 gare/profili in ULTIMO_TURNO dev); V1 NEGATIVA (fix worktree non committato). Gf 17/12 08:31 WG2 fermo vg3 exit 1. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. V1 NEG (fix non committato, J2 18/12 11:34). V2 PARZIALE: codice fixato ma manca prova 3 gare/profilo (Fine V2) e re-review completa jr. V4 NEG (jr 18/12 11:57: non committato/misura_pi/trigger). V8 non revisionato. |
| Build/test | Dev 18/12 11:43 (dichiarato): ctest 32/32 exit 0; prova_gate gara replay IDENTICO off/on exit 0; gate_t1 exit 0; misura_pi 5s off/on exit 0 (p99 0.93-1.13 / 0.89-1.07). Jr 18/12 11:57: prova_gate gara SS/SD/DS/DD IDENTICO chiave spenta exit 0 (review V4). Gate_t1 non rieseguito dal capo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31, WG2 fermo; vg3 exit 1 residui decisione Andrea)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 11:43 V4 curva_pulita; V1 fix pendente; V8 09:15 incompleto)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V49.md` (18/12 11:57 J2 V4 NEG; V2 PARZIALE; V1 NEG)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (aggiornata a dev 11:43; jr riga ferma a 11:15, ma ULTIMO_TURNO jr e' 11:57)

## Prossime azioni
1. @developer: committare/finalizzare V1 fix + prova scriptata pausa->MENU<=2s; aggiungere numeri 3 gare/profilo V2 in ULTIMO_TURNO; committare V4 e fornire prova trigger + misura_pi prima/dopo; poi V3/V5. V8 completare punti richiesti (ponte/bivi/incroci/citta', PNG nome segmento).
2. @developer-junior: J2 re-review V1/V2/V4 quando committati e con prove mancanti; review V8; aggiornare REVIEW_V49.md per passo.
3. @grafico: G1 inventario V49 (sola lettura) poi G2.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V1 J2 NEGATIVA** (fix worktree non committato) — prova scriptata ok in worktree, serve commit + re-review.
- **V2 PARZIALE** (codice fixato) — mancano numeri 3 gare/profilo e re-review jr completa.
- **V4 NEGATIVA** (worktree non committato) — manca commit, prova trigger suono, `misura_pi` prima/dopo.
- **V8 incompleto**: solo P1 auto PPM, mancano punti/nomi richiesti da V8.
- **D20 B (chiusa 27/11):** drawPlayerCar/pose REGOLA BLOCCATA.
- **D21 DEFAULT A / Q-WG1 DEFAULT B (non confermati):** si prosegue. Capo non edita ANDREA_REVIEW.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.** 
Cronologia: `REGISTRO_REVISIONI.md`.