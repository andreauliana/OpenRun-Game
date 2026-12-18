# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-18 (T2 2/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Jr gate_t1 18:12 exit 0 (log: 6/6 PERCORSO+GARA OK+FREQ 60/50 OK). CHK auto 17:50 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Jr 18:32 turno vuoto (attesa dev V2); J2 REVIEW_V49 18:22: V1/V3/V4/V5/V6/V7/V8 POS, V2 PARZ (numeri non in ULTIMO_TURNO), V9 tolto. J1 17:33 ctest 34/34 exit 0. Jr gate_t1 18:12 exit 0 (log componenti OK) dopo mod prova_gate.cpp 17:26. Dev 14:18 V7 invariato. Gf 16:46 G6 ciuffo invariato (resta bidone). CHK auto 17:50 gate_t1 OK (non peer). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. J2: V1/V3/V4/V5/V6/V7/V8 POS; V2 PARZ (numeri profilo mancanti). V4 trigger provato 17:26 (gate curva_pulita OK) ma `prova_curva_pulita.cpp` non registrato in CMakeLists. J1 ctest 34/34 exit 0. |
| Build/test | Jr 18:12: `gate_t1.sh` exit 0 (log: 6/6 GATE PERCORSO OK, GATE GARA OK, GATE FREQUENZA 60/50 Hz OK). Jr J1 17:33: `run_tests.sh` exit 0, ctest 34/34 (169.84s). CHK auto 17:50: gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 14:18 V7) + STATUS_OFFICINA (13:58 V9)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (18/12 18:32 turno vuoto) + `REVIEW_V49.md` (18:22, J1 17:33, gate 18:12)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md`

## Prossime azioni
1. @developer: registrare `prova_curva_pulita.cpp` in `motore_nuovo/CMakeLists.txt`; chiudere V2 (numeri 3 gare/profilo in ULTIMO_TURNO); opzionale registrare anche `prova_carattere_rivali.cpp`.
2. @developer-junior: quando dev consegna V2 numeri, re-review V2; nessun altro passo azionabile ora.
3. @grafico: G6 bidone se prosegue; G4 solo se Andrea cambia PNG.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V2 PARZIALE** (numeri per profilo non in ULTIMO_TURNO dev; J2 dice "manca solo la consegna dei numeri").
- **`prova_curva_pulita.cpp` non registrato in CMakeLists** (test standalone; registrazione spetta a @developer). V4 J2 POSITIVA su trigger/comportamento.
- **V9 tolto** da Andrea (18/12): non rimettere scenografia.
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
Cronologia: `REGISTRO_REVISIONI.md`.
