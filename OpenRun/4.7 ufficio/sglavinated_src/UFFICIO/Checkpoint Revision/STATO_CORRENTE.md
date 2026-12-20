# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-20 (T6 capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Dev 20/12 03:40: registrati in CMake prova_curva_pulita/carattere_rivali, ctest 36/36 exit 0. Jr 20/12 03:40 J1: ctest 36/36 exit 0, diff CMake verificato (solo add_dependencies/EXISTS). CHK6 auto 03:30 gate_t1 exit 0 (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 20/12 03:40: CMakeLists registra curva_pulita+carattere_rivali (ctest 36/36 e0, no codice gioco). Jr 20/12 03:40: J1 ctest 36/36 e0, verifica diff CMake OK; J2/J3/J4 invariati (V1-V8 POS). Gf 18/12 16:46 G6 ciuffo fatto (resta bidone). Nessun passo azionabile nuovo. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr 20/12 verifica diff CMake dev: POS (additivo, 36/36). J2 V1-V8 POS (REVIEW_V49). |
| Build/test | Jr 20/12 03:40: `run_tests.sh` exit 0 ctest 36/36 (HEAD 22cf68c, CMake non committato). CHK6 auto 03:30: GATE T1 OK (SCAMBIO_RECENTE, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (20/12 03:40 CMake/ctest 36/36)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (20/12 03:40 J1) + `REVIEW_V49.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md`

## Prossime azioni
1. @developer: nessun passo V49 residuo; opzionale commit delle modifiche CMake se serve (fuori scope capo).
2. @developer-junior: J1 al prossimo turno/giorno utile se ci sono cambi; nessuna correzione codice.
3. @grafico: G6 bidone se prosegue; G4 solo se Andrea cambia PNG.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **V9 tolto** (Andrea 18/12): non rimettere scenografia.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
- CMakeLists registra 2 test nuovi ma modifica non committata (HEAD 22cf68c) — nota, non blocco.

Cronologia: `REGISTRO_REVISIONI.md`.
