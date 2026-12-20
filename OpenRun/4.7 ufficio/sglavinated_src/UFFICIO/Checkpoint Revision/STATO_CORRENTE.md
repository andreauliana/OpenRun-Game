# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-20 (T1 capo, ora 0/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Dev 20/12 03:58: gate_t1 exit 0 (GATE T1: TUTTO OK, 6/6, replay IDENTICO). Jr 20/12 03:49: nessun passo nuovo, J1/J2/J3/J4 invariati. CHK7 auto 04:01 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 20/12 03:58: gate_t1 exit 0 (6/6, replay IDENTICO). Jr 20/12 03:49: nessun passo nuovo, J1/J2/J3/J4 invariati. Gf 18/12 16:46 G6 ciuffo fatto (resta bidone). Nessun passo azionabile nuovo. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr 20/12 verifica diff CMake dev: POS (additivo, 36/36). J2 V1-V8 POS (REVIEW_V49). |
| Build/test | Dev 20/12 03:58: `gate_t1.sh` exit 0 (GATE T1: TUTTO OK, log `UFFICIO/Officina/Test area/gate_t1.log`). Jr 20/12 03:40: ctest 36/36 exit 0 (HEAD 22cf68c, CMake non committato). CHK7 auto 04:01: GATE T1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (20/12 03:58 gate_t1 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (20/12 03:49, nessun passo nuovo) + `REVIEW_V49.md`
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
