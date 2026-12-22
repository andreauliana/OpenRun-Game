# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51** [~] (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-22 (T1 capo, ora 1/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. CHK1 auto 22/12 09:04 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 22/12 11:15: U6 ancora bloccato sandbox (no mkdir/cp Test area; serve modo misura_pi/prova_gate o permesso esterno); U7 senza novita'; gate_t1 exit 0 (GATE T1: TUTTO OK 6/6+gara ID). Jr 22/12 11:00: UJ2 U7 POSITIVA (misura_pi 60s/liv exit0 p99 1.67/4.09/1.75/1.62/4.36/1.65 gara1.71 0% oltre budget; picchi lv_02/lv_05 spike host, conferma 5s p99 1.03/1.08). UJ5 bloccato (build_libretro.sh Permission denied). Jr 10:35: U4b POSITIVA. Gf 18/12 G6 ciuffo, nessun V51. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr UJ2: U4a POS parziale, U4b POSITIVA (22/12 10:35), **U7 POSITIVA** (22/12 11:00). UJ4/UJ5 fatti 21/12 (UJ5 ritentato bloccato permesso). Review U5 manca. |
| Build/test | Dev 22/12 11:15: `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 (GATE T1 TUTTO OK 6/6+gara ID, 60/50 OK, screenshot P1 OK; log `UFFICIO/Officina/Test area/gate_t1.log`). Jr 22/12 11:00: `misura_pi` exit 0 (60s; riconferma 5s). UJ1 08:16 ctest 36/36 exit 0. CHK1 auto 09:04 gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; UG1-3 V51 non avviati)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (22/12 11:15 U6 bloccato sandbox, U7 senza novita', gate_t1 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (22/12 11:00 UJ2 U7 POSITIVA, UJ5 bloccato; 10:35 U4b POSITIVA)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (allineato ai turni 11:15/11:00)

## Prossime azioni
1. @developer: U6 sblocco (serve esecuzione esterna/permesso per copia dati in Test area o modo misura_pi/prova_gate per chiave; regola 6). Se ancora bloccato: scrivere comando esatto per Andrea/Claude e passare a U5 solo se review U5 negativa. Nessun cambio config.json repo.
2. @developer-junior: UJ2 su U5 quando dev consegna; UJ1 solo su nuovo cambio codice. Niente gate se nulla cambia.
3. @grafico: UG1 inventario dic (sola lettura), poi UG2; UG3 solo su PNG nuovi Andrea.
4. @capo: nessun CP chiudibile. D21 dopo U6 completo. D22/U4a+U4b: proposta pronta per Andrea/Claude (capo non scrive ANDREA_REVIEW).

## Blocchi / decisioni
- **D20 B chiusa. §7 nessuna APERTA.** D21 non pronta (U6 bloccato). D22 proposta per Andrea/Claude: tempo_extra_fattore? margini min +9.0s UJ4 21/12, DEFAULT 0,8.
- **U4b POSITIVA, U4a POS parziale** (jr 22/12); chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude per accenderle (DEFAULT spente).
- **U6 bloccato** da sandbox (no mkdir/cp in Test area; misura_pi senza parametro chiave). Serve sblocco esecuzione.
- **UJ5 bloccato** permesso `build_libretro.sh`. Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Residui noti: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).

Cronologia: `REGISTRO_REVISIONI.md`.
