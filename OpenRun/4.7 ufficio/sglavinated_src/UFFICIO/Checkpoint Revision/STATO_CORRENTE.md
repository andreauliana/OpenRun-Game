# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51** [~] (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-22 (T1 capo, ora 0/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. CHK1 auto 22/12 09:04 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 22/12 09:11: U6 parziale+U7 fatto (misura_pi 5s exit0, p99 1.31/0.99/1.35/1.27/1.48/0.99 gara 1.23). Dev 08:43: U5 rotatorie/viale lv_03 prova_gate exit0. Jr 22/12 08:48: UJ2 U4a POS parziale, **U4b NEGATIVA** (curva 17/31px>14; off core_pari 6lv ID 0 diff), UJ3 core_pari 6lv ID. Gf 18/12 G6 ciuffo, nessun V51. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr UJ2: U4a POS parziale, U4b NEGATIVA (REVIEW_V51). UJ4/UJ5 fatti 21/12. Review U5 manca. |
| Build/test | Jr 22/12: `run_tests.sh` exit 0 ctest 36/36 (UJ1 08:16). `misura_urti` OFF/ON eseguito (U4b NEG). `prova_core_pari` 6lv+gara exit 0 IDENTICI. Dev 22/12: prova_gate lv_03 gara/tempi/smoke exit 0; misura_pi 5s exit 0. CHK1 auto 09:04 gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; UG1-3 V51 non avviati)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (22/12 09:11 U6 parziale+U7; 08:43 U5)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (22/12 08:48 U4b NEG, core_pari 6lv ID)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md`

## Prossime azioni
1. @developer: fix U4b (errore curva <=14px, senza-contatto 0, no urti reali ridotti; off=gara IDENTICO). Poi sbloccare U6 (on/off + foto mancanti) su copia dati in Test area (regola 6).
2. @developer-junior: UJ1 al prossimo cambio codice; re-review U4b quando pronto; review U5.
3. @grafico: UG1 inventario dic (sola lettura), poi UG2; UG3 solo su PNG nuovi Andrea.
4. @capo: nessun CP chiudibile; D21 dopo U6 completo; D22 pronta per Andrea/Claude (proposta in STATI_PROPOSTI).

## Blocchi / decisioni
- **D20 B chiusa. §7 nessuna APERTA. D21 non pronta (U6 parziale). D22 pronta (proposta, NON scritta in ANDREA_REVIEW da capo):** tempo_extra_fattore? margini min +9.0s UJ4 21/12, DEFAULT 0,8.
- **U4b NEGATIVA** (curva 17/31px>14). U4a POS parziale ma chiavi spente.
- **U6 bloccato** da sandbox/regola 6 per misura_pi on/off e foto menu_radio/fondi_lastricato/fondi_guado.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Fix drawRaggioUfo/CMakeLists non committati (nota). Residuo: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).

Cronologia: `REGISTRO_REVISIONI.md`.