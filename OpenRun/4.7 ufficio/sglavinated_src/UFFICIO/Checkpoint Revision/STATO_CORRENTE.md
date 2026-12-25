# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-24 (T1 capo, upd 21:40). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa, §7 nessuna aperta)/DIREZIONE_ARTISTICA/CONTROLLO(24/12 21:20)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate SCAMBIO 24/12 20:37 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 24/12 21:37: U6 pausa_menu misura OFF/ON lv_01 5s exit 0 (OFF p99 1.52 max 1.70, ON p99 1.77 max 2.26) + `prova_gate ... pausa` exit 0 (GATE PAUSA OK; prova forza chiave on internamente). Parz: no gara IDENTICO chiave spenta esplicita, config repo invariato. Dev 21:14 curva_pulita parz e 20:54 U5 restano. Jr 24/12 19:45: UJ2 review U7 POSITIVA. Gf 24/12 21:36: UG3 conv `obj_edificio_basso` lv_06 (check e1 -> convert e0 -> richeck e0, raw aggiornato). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parz, U4b POS, U5 POS (run precedente), U7 POS (19:45), UJ2 U4a/U4b POS, UJ4 POS, UJ5 FATTO; UJ1 08:30 NEGATIVA esterna (skyline lv_04). **UJ2 U6 completa e UJ2 U5 (run dev 20:54) in attesa**. Autori/revisori distinti. |
| Build/test | Dev 21:37 `cmake --build misura_pi/prova_gate` e0; misura_pi OFF/ON pausa_menu lv_01 5s e0; `prova_gate ... pausa` e0. Dev 21:14 misura_pi curva_pulita e0. Dev 20:54 gara+tempi DS e0. Gf 21:36 controlla/converti/ricontrolla e1/e0/e0. Auto gate 24/12 20:37 gate_t1+SCREENSHOT P1 OK (SCAMBIO). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; **stale**, non aggiornato al turno 21:36). `UFFICIO/out/grafico/ULTIMO_TURNO.md` (24/12 21:36 UG3 conv edificio_basso lv_06 e0).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (24/12 21:37 U6 pausa_menu misura+gate pausa e0 parz; 20:54 U5 gara+tempi DS e0).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (24/12 19:45 UJ2 U7 POSITIVA; UJ2 U6 completa e UJ2 U5 run 20:54 in attesa).
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (piu' vecchia: dev 14:12, jr 15:22; ULTIMO_TURNO fanno fede).

## Prossime azioni
1. @developer: completare schede U6 (foto stesso punto on/off dove serve, `gara` IDENTICO a chiave spenta su copia dati regola 6). Restano per nota dev: carattere_rivali, guida_leggibile, menu_radio, fondi_lastricato, fondi_guado (verificare coerenza con schede gia' fatte). U7 al prossimo commit src/dati. Priorita' RICHIESTA: U4a/U4b gia' POS/review ma chiavi spente; se non serve nuovo lavoro, proseguire U5/U6/U7.
2. @developer-junior: UJ2 review U6 quando dev dichiara U6 completa (foto/p99/gara IDENTICO chiave spenta; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md`), poi UJ2 U5 (run dev 20:54). Dopo ripristino Andrea di `GRAFICA/scenari/lv_04_cromo/skyline.png`, rilanciare UJ1 (ctest 36/36).
3. @grafico: aggiornare `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` al turno UG3 21:36; UG1 inventario dic (sola lettura) poi UG2. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. @capo: nessun CP chiudibile. D21/D22 restano proposte per Andrea/Claude (capo non scrive ANDREA_REVIEW). D21 dopo review UJ2 U6; D22 dati pronti (UJ4).

## Blocchi / decisioni
- **Blocco esterno (Andrea):** `GRAFICA/scenari/lv_04_cromo/skyline.png` rimosso 24/12 07:55; UJ1 08:30 ctest 35/36 NEGATIVA causa esterna. Solo Andrea puo' ripristinare/decidere.
- **D20 B chiusa. §7 nessuna APERTA in ANDREA_REVIEW.** D21 in attesa di UJ2 U6 completa. D22 dati pronti (UJ4): proposta per Andrea/Claude, DEFAULT 0,8.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude (DEFAULT spente).
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.

Cronologia: `REGISTRO_REVISIONI.md`.
