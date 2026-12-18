# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Blocco attivo **V49** (RICHIESTA_APERTA). Base legacy 08/11, vocabolario, drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Additivo dietro chiavi config.
> Aggiornato: 2026-12-18 (T2 3/12 coord, @capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V49/SCAMBIO_RECENTE+handoff. Jr J2 18:58 contatori V2: prova_gate carattere exit 0+smoke exit 0. Gate jr 18:12 exit 0 (log: 6/6 PERCORSO+GARA OK+FREQ 60/50 OK). CHK auto 17:50 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V49 [~] — pausa/menu, rivali con carattere, gioco, tempi, resa** (V48 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Jr 18:58 J2 V2 contatori: `prova_gate` modo `carattere` exit 0 (carogna +1 affiancata/cooldown; tontolone uscite+testacoda; regolare 0) + smoke exit 0; V2 resta PARZ (mancano 3 gare numeri in ULTIMO_TURNO dev + setter `impostaCarattereRivali` in game.h). J1 17:33 ctest 34/34 exit 0. J2 18:22: V1/V3/V4/V5/V6/V7/V8 POS, V2 PARZ, V9 tolto. Dev 14:18 V7 invariato. Gf 16:46 G6 ciuffo invariato (resta bidone). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. J2: V1/V3/V4/V5/V6/V7/V8 POS; V2 PARZ (contatori meccanici OK 18:58, mancano numeri 3 gare/profilo + setter prova). V4 trigger provato 17:26, gate jr 18:12 exit 0. J1 ctest 34/34 exit 0. |
| Build/test | Jr 18:58: `prova_gate ... carattere` exit 0, `prova_gate ... smoke` exit 0. Jr 18:12: `gate_t1.sh` exit 0 (6/6 PERCORSO, GARA OK, FREQ 60/50 OK). Jr J1 17:33: `run_tests.sh` exit 0, ctest 34/34. CHK auto 17:50: gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (18/12 14:18 V7) + STATUS_OFFICINA (13:58 V9)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (18/12 18:58 J2 V2 contatori) + `REVIEW_V49.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md`

## Prossime azioni
1. @developer: V2 completare con numeri 3 gare/profilo in ULTIMO_TURNO e (se serve prova jr) esporre setter/chiave `impostaCarattereRivali` o via test dedicato; opzionale registrare `prova_carattere_rivali.cpp`/`prova_curva_pulita.cpp` in CMakeLists.
2. @developer-junior: quando dev consegna numeri V2, re-review V2 (gare + numeri); nessun altro passo azionabile ora.
3. @grafico: G6 bidone se prosegue; G4 solo se Andrea cambia PNG.
4. @capo: nessun CP chiudibile; chiudere solo con gate+review indipendente positiva registrata.

## Blocchi / decisioni
- **V2 PARZIALE**: contatori meccanici verificati da jr 18:58 (prova_gate carattere exit 0), ma mancano numeri 3 gare/profilo in ULTIMO_TURNO dev e setter prova (`impostaCarattereRivali` assente).
- **`prova_curva_pulita.cpp` / `prova_carattere_rivali.cpp` non registrati in CMakeLists** (nota jr 18:22); registrazione spetta a @developer.
- **V9 tolto** da Andrea (18/12): non rimettere scenografia.
- **D20 B chiusa. D21 DEFAULT A / Q-WG1 DEFAULT B non confermati** (si prosegue). §7 nessuna APERTA.
- **Pi 400 misure assenti:** DEFAULT no-regressione Mac+misura_pi.
- **CP-002/003/004 APERTI.**
Cronologia: `REGISTRO_REVISIONI.md`.
