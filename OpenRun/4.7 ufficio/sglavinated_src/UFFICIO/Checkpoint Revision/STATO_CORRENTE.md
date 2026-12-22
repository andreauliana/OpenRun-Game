# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51** [~] (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-22 (T1 capo, ora 2/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. CHK1 auto 22/12 09:04 gate_t1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 22/12 11:41: U6 parziale 2/8 (`prova_gate lv_01_neon cielo` exit 0 GATE CIELO MUSICA OK; `... pausa` exit 0 GATE PAUSA OK; foto in `Test area/v51_chiavi/`). Mancano menu_radio/fondi_lastricato/fondi_guado e delta p99 per chiave (misura_pi senza parametro chiave). U7 nessuna novita' (HEAD c8b9c5f4). Jr 22/12 11:38: **UJ5 FATTO** (cmake configure+build libretro exit 0, 84/84, `sglavinated_libretro.dylib` 1.068.040B; script build_libretro.sh negato). Gf 18/12 G6 ciuffo, nessun V51. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr UJ2: U4a POS parziale, U4b POSITIVA (22/12 10:35), U7 POSITIVA (22/12 11:00). UJ5 fatto 11:38 (workaround cmake diretto). Review U5 manca. |
| Build/test | Jr 22/12 11:38: cmake libretro configure+build exit 0. Dev 22/12 11:41: prova_gate cielo/pausa exit 0 (nessun gate_t1). Dev 22/12 11:15: gate_t1 exit 0 (GATE T1 TUTTO OK 6/6+gara ID). Jr 22/12 11:00: misura_pi exit 0. CHK1 auto 09:04 gate_t1 OK (non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; UG1-3 V51 non avviati)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (22/12 11:41 U6 parziale 2/8, U7 invariato)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (22/12 11:38 UJ5 FATTO; 11:00 U7 POSITIVA; 10:35 U4b POSITIVA)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (jr 11:38 UJ5 FATTO; riga dev da aggiornare a 11:41 da Officina)

## Prossime azioni
1. @developer: completare U6 (menu_radio,fondi_lastricato,fondi_guado + delta p99 per chiave, copia dati Test area regola 6). Se misura_pi/prova_gate non coprono, coordinare con @developer-junior (suoi file) o chiedere sblocco/estensione. Nessun cambio config.json repo.
2. @developer-junior: UJ2 su U5 quando pronta; supporto a U6 solo se serve toccare prova_gate/misura_pi (con review dev). UJ1 solo su nuovo cambio codice.
3. @grafico: UG1 inventario dic (sola lettura), poi UG2; UG3 solo su PNG nuovi Andrea.
4. @capo: nessun CP chiudibile. D21 dopo U6 completo. D22/U4a+U4b: proposta pronta per Andrea/Claude (capo non scrive ANDREA_REVIEW).

## Blocchi / decisioni
- **D20 B chiusa. §7 nessuna APERTA.** D21 non pronta (U6 incompleto). D22 proposta per Andrea/Claude: tempo_extra_fattore? margini min +9.0s UJ4 21/12, DEFAULT 0,8.
- **U4b POSITIVA, U4a POS parziale** (jr 22/12); chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude per accenderle (DEFAULT spente).
- **U6 incompleto**: foto/misura mancanti per 6 chiavi; misura_pi senza parametro chiave. Sandbox nega mkdir/cp ma prova_gate crea cartelle.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Residui noti: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).

Cronologia: `REGISTRO_REVISIONI.md`.