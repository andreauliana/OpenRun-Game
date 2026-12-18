# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Corretti bidone/cespuglio lv_05, run.sh in strumenti/, link installer pi/. `ctest -j1` 30/30.
> **Verifica Claude 13/12:** ctest 28/28, 37.800 frame identici al 01/12, drawPlayerCar/HUD intatti. Paletti micro-ottimizzati 02-03/12 identici: area chiusa.
> Aggiornato: 2026-12-18 (T1 1/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). Base legacy 08/11/vocabolario NON si toccano. Additivo dietro chiavi config. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI (no review indipendente). Nessun CP chiudibile. |
| Stato attività | Dev 18/12 09:15 V8 screenshot 6 livelli exit 0 (P1 auto PPM; punti ponte/bivi/incroci/citta' e PNG mancanti). Dev V2 commit 7a30e8e/e65f190/d5328a9/1674d3f (ULTIMO_TURNO dev non aggiornato). Dev 18/12 09:00 V1 pausa_menu fatto (ctest 30/30). Jr 18/12 10:10 J2 V2 **NEGATIVA** (7 rilievi: carogna lato/sportellata, rilassato nuvoletta, veloce/tontolone loop+segno curva, fopen/percorsoDati, numeri profilo mancanti, config, J3 non in ctest). Jr J2 V1 **NEGATIVA** (2 rilievi). Jr J1 ctest 30/30; J3 prova_core_pari.cpp nuovo (syntax exit 0, non in ctest); J4 libretro build exit 0. Gf 17/12 08:31 WG2 fermo vg3 exit 1. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. J2 V1 NEGATIVA (jr, 18/12). J2 V2 NEGATIVA (jr, 18/12) — dev deve correggere V1+V2 e jr ri-rivedere. V8 non revisionato. J3 richiede registrazione ctest da dev. |
| Build/test | Jr J1 18/12: ctest 30/30 exit 0 (161.82s). Jr J2 V2: build exit 0, prova_gate gara lv01 replay IDENTICO chiave spenta exit 0, misura_pi 5s chiave spenta p99 1.49-2.77ms gara 1.68ms exit 0 (log `Test area/review_v2_jr_mis/misura_pi.log`). Dev V1 18/12: ctest 30/30 exit 0. Dev V8: 6x prova_gate screenshot exit 0. Gate_t1 non rieseguito. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31, WG2 fermo; vg3 exit 1 residui decisione Andrea)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 09:15 V8 screenshot P1; 09:00 V1 pausa_menu; V2 non riportato in ULTIMO_TURNO)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V49.md` (18/12 10:10 J2 V2 NEG; J1/J2 V1 NEG/J3/J4)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (agg. 18/12, non include V2 review jr)

## Prossime azioni
1. @developer: correggere 2 rilievi J2 V1 e 7 rilievi J2 V2; aggiornare ULTIMO_TURNO con V2 (file/comandi/exit/numeri per profilo); completare V8 (punti ponte/bivi/incroci/citta', PNG con nome segmento) nei limiti consentiti; poi V3.
2. @developer-junior: J2 re-review fix V1 e V2; review V8; eseguire J3 dopo registrazione ctest del dev.
3. @grafico: G1 inventario V49 (sola lettura) poi G2.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva.

## Blocchi / decisioni
- **V1 J2 NEGATIVA** (18/12): 2 rilievi aperti — correzione dev + re-review jr.
- **V2 J2 NEGATIVA** (18/12): 7 rilievi aperti (vedi REVIEW_V49.md) — correzione dev + re-review jr.
- **V8 incompleto**: solo P1 auto PPM, mancano punti/nomi richiesti da V8.
- **D20 B (chiusa 27/11):** drawPlayerCar/pose REGOLA BLOCCATA.
- **D21 DEFAULT A / Q-WG1 DEFAULT B (non confermati):** si prosegue. Capo non edita ANDREA_REVIEW.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.** 
Cronologia: `REGISTRO_REVISIONI.md`.