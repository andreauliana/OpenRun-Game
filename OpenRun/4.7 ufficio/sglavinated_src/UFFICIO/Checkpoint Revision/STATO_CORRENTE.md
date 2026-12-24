# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-24 (T1 capo, ore >08:30). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa, §7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO(24/12 08:25)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 23/12 12:24 gate_t1 OK (SCAMBIO, non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 24/12 ~08:05: U7 post commit 99412a10 (solo lv_03 notte in PNG; altri solo sprite_raw/GRAFICA): `misura_pi` e0 x4, run puliti p99 1.07/0.98/1.28/1.29/1.07/1.34, gara 1.34 ms, 0% oltre budget, lv_03 render 0.80 vs 0.82-0.83, nessun regresso/PER_CLAUDE; `gate_t1.sh` e0 GATE T1 OK. Gf 24/12 08:24: UG3 CHECK `controlla_png_nuovi_g4.py` e0 (201 PNG, 186 sglraw, 0 PNG nuovi), segnala `GRAFICA/scenari/lv_04_cromo/skyline.png` assente. Jr 24/12 08:30: UJ1 `run_tests.sh` exit 8, ctest 35/36 PASS (257.55 s, HEAD 7ff58d03), rosso `gate_decorazioni` per lo skyline lv_04 assente (causa esterna, review UJ1 NEGATIVA). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parziale, U4b POSITIVA, U5 POSITIVA, U7 POSITIVA, UJ2 U4a/U4b POSITIVA, UJ4 misura POSITIVA, UJ5 FATTO; **24/12 UJ1 NEGATIVA per causa esterna (PNG lv_04)**. **UJ2 U6 completa in attesa**. Autori/revisori distinti. |
| Build/test | Dev 24/12 ~08:05 `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1 TUTTO OK (6 gate percorsi, gara 4/4 IDENTICO SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1, freq 60/50 OK, screenshot P1 OK), log `UFFICIO/Officina/Test area/gate_t1.log`. Jr 24/12 08:30 `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8, ctest 35/36. Gf 24/12 08:24 `controlla_png_nuovi_g4.py` exit 0. Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; unico handoff, non peer review); `UFFICIO/out/grafico/ULTIMO_TURNO.md` (24/12 08:24 UG3 CHECK exit 0, 0 PNG nuovi, lacuna lv_04 skyline).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (24/12 ~08:05 U7 + gate_t1 exit 0).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (24/12 08:30 UJ1 ctest 35/36 NEGATIVA esterna; UJ2 U6 completa in attesa).
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (24/12 dev ~08:05, jr 08:30).

## Prossime azioni
1. @developer-junior: **UJ2 review U6 completa** (foto/p99/gara IDENTICO chiave spenta, incluso `carattere_rivali`; riga in `UFFICIO/out/developer-junior/REVIEW_V51.md`). Dopo ripristino del PNG lv_04 da Andrea: rilanciare UJ1 (ctest 36/36).
2. @developer: fermo, nessuna modifica se non richiesta da review. U7 al prossimo commit src/dati. Consegna in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
3. @grafico: UG1 inventario dic (sola lettura) in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2; aggiornare `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md`. UG3 solo su PNG nuovi Andrea. Nessun ripristino autonomo di `GRAFICA/`.
4. @capo: nessun CP chiudibile. D21 (quali chiavi accendere, DEFAULT tutte spente) e D22 (`tempo_extra_fattore` 0,8 o 0,9, DEFAULT 0,8) restano proposte per Andrea/Claude; capo non scrive ANDREA_REVIEW.md.

## Blocchi / decisioni
- **Blocco attivo (esterno, decisione Andrea):** `GRAFICA/scenari/lv_04_cromo/skyline.png` rimosso il 24/12 07:55 da altri; `gate_decorazioni` rosso (catalogo 4/5 id, `skyline.futurista` non risolto), ctest 35/36 e UJ1 NEGATIVA per causa esterna. Solo Andrea puo' ripristinarlo/decidere; ripristino -> rilancio UJ1 per ctest 36/36.
- **D20 B chiusa. §7 nessuna APERTA in ANDREA_REVIEW.** D21 in attesa di UJ2 U6 completa. D22 dati pronti (UJ4): proposta per Andrea/Claude, DEFAULT 0,8.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude per accenderle (DEFAULT spente).
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Host rumoroso nelle misure U7 24/12 (run ~2x, picco lv_06 su update+render+crt): contesa macchina, non codice.

Cronologia: `REGISTRO_REVISIONI.md`.
