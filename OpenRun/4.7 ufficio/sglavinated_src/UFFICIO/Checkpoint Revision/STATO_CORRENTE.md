# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-25 (T5 capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte)/DIREZIONE_ARTISTICA/CONTROLLO(25/12 10:14)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate SCAMBIO 24/12 20:37 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 25/12 09:57: U7 misura_pi post39043512 exit 0 (p99 0.93-1.20ms, max 2.63 gara, 0%>budget, nessun picco attribuibile). Jr 25/12 09:27: UJ5 build libretro Mac e0/e0 (`sglavinated_libretro.dylib`). Gf 25/12 10:04: UG3 0 PNG nuovi (exit 0). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parz, U4b POS, U5 POS (run prec.), U7 POS (24/12), UJ4 POS, UJ5 FATTO (25/12). UJ2 U6 POS su tutte 8 chiavi. **UJ2 U5 run dev 20:54 in attesa**. UJ1 25/12 08:35 36/36. Autori/revisori distinti. |
| Build/test | Dev 09:57: misura_pi exit 0 (U7). Jr 09:27: cmake+build libretro e0/e0. Gf 10:04: controlla_png_nuovi exit 0. Auto gate 24/12 20:37 gate_t1+SCREENSHOT P1 OK (SCAMBIO). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (25/12 08:57) + `ULTIMO_TURNO.md` (25/12 10:04 UG3 0 PNG nuovi).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (25/12 09:57 U7 post39043512, nessuna reg).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (25/12 09:27 UJ5 libretro Mac e0/e0).
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (stale 18/11; fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @developer: U7 al prossimo commit src/dati; se UJ2 U5 trova errore chiaro, correzione solo in `game/viale.cpp` con misura prima/dopo. Nessuna chiave accesa nel config repo.
2. @developer-junior: UJ2 review U5 (run dev 20:54). UJ1 rilanciare solo se cambia src/dati o torna errore skyline.
3. @grafico: UG1 inventario dic (sola lettura) poi UG2; UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. @capo: nessun CP chiudibile. D21/D22 pronte come proposta (capo non può scrivere ANDREA_REVIEW): D21 quali chiavi accendere (DEFAULT tutte spente), D22 tempo_extra_fattore 0,8 o 0,9 (DEFAULT 0,8).

## Blocchi / decisioni
- **D20 B chiusa. §7 ANDREA_REVIEW dice "nessuna aperta" ma D21/D22 sono pronte da registrare da Andrea/Claude** (capo senza permesso edit). D21: U6+UJ2 U6 completi 8/8, DEFAULT tutte spente. D22: UJ4 min +9.0s DS/DD disordinato, DEFAULT 0,8.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude (DEFAULT spente).
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Residui U6 (non bloccanti): pausa_menu foto spenta assente; curva_pulita no coppia foto; misura 5s solo lv_01/lv_05.

Cronologia: `REGISTRO_REVISIONI.md`.
