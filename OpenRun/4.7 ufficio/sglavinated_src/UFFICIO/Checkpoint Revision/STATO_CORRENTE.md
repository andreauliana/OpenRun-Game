# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]**. Base legacy 08/11 + lavoro di PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-29 (T2(2/12) capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; D22 pronta, D21 quando U6 completo; capo no perm edit)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 29/12 00:12 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 29/12 00:12 U7: misura_pi 5s exit 0 (HEAD commit dati 5a520d0) p99 1.06/1.53/1.82/1.87/1.55/1.62/gara 3.38 ms, 0%>budget, no regresso evidente (spike host). Dev 28/12 23:47 U6 parz: misura 5s urti_leggibili/urti_a_schermo ON/OFF e0 (no costo sist.) ma mancano foto on/off e gara ON (prova_gate no arg chiave). U4b: manca gara IDENTICO 4 percorsi ON/OFF urti_a_schermo (dev 03:48 solo OFF 4/4). U5: gara 4/4 ID e0 ma manca p99 esplicito. Jr 29/12 00:04 UJ1 rerun 36/36 exit 0 HEAD 05f06aff. Gf 29/12 00:16 UG3 no-op (0 PNG). UJ2 POS: U7, U4a/U4b misura_urti, U6 pausa_menu/carattere_rivali/curva_pulita. UJ3 core lv03-06 IDENTICI. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | U4a: UJ2 POS + gara ON/OFF dev 11:34. U4b: UJ2 misura_urti POS ma manca evidenza esplicita gara IDENTICO 4 percorsi ON/OFF urti_a_schermo. U5 dev 22:01: review UJ2 mancante. U6 pausa_menu/carattere_rivali/curva_pulita: UJ2 POS. U6 menu_radio: review UJ2 mancante. U7: UJ2 POS (28/12). Ril.1 pausa_menu conferma ind. dev ancora aperta. |
| Build/test | Jr 29/12 00:04: run_tests.sh exit 0 36/36 HEAD 05f06aff. Dev 29/12 00:12: misura_pi 5s exit 0 (U7) 0%>budget. Dev 28/12 23:47: misura_pi 5s OFF/ON urti_leggibili/urti_a_schermo e0. Dev 28/12 03:48: build misura_urti e0; misura_urti 3 OFF/ON e0; prova_gate gara OFF e0 4/4 ID. Auto gate 29/12 00:12 gate_t1+P1 OK (non peer). |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/ULTIMO_TURNO.md` (29/12 00:16, UG3 no-op, 0 PNG nuovi) + STATUS_GRAFICO_PER_CAPO 28/12 02:42.
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (29/12 00:12, U7 misura_pi 5s exit 0, no regresso evidente).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (29/12 00:04, UJ1 36/36 HEAD 05f06aff) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (parziale/stale; fare fede a ULTIMO_TURNO/REVIEW_V51).

## Prossime azioni
1. @developer: chiudere U4b evidenza mancante (gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo`, toggle su copia dati, config repo resta spenta); poi U6 completare schede (foto on/off + gara IDENTICO off per chiave) per urti_leggibili/urti_a_schermo e restanti guida_leggibile,cielo_musica (e altre mancanti foto). U7 al prossimo commit src/dati. Non accendere chiavi nel config repo.
2. @developer-junior: UJ2 su U5 e su U6 menu_radio; poi UJ2 su U4b quando arriva evidenza gara ON/OFF; poi UJ2 sulle prossime schede U6. UJ1 fatto oggi (36/36) — prossimo primo turno giornata.
3. @grafico: UG3 solo se Andrea cambia un PNG; altrimenti 1 riga diario e stop.
4. @capo: nessun CP chiudibile. D22 pronta da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 quando U6 completo. DEFAULT: D22 0,8; D21 tutte spente.

## Blocchi / decisioni
- **D20 B chiusa.** D21 non pronta (U6 incompleto). D22 PRONTA: DEFAULT 0,8 (capo non puo' editare ANDREA_REVIEW; serve Andrea/Claude).
- **U4b**: manca evidenza gara ON/OFF urti_a_schermo esplicita (dev 03:48 solo OFF 4/4). Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- **U5**: dev run ok ma senza p99/frame esplicito e senza review UJ2.
- **U6**: dev 23:47 ha misura 5s per urti_leg/urti_schermo ma mancano foto e gara ON; schede incomplete.
- **U7 regresso p99**: regresso 6/7 vs a0ec0628 segnalato ma assoluti entro budget (max 5.04ms 60s). Nessun fix. Attenzione su Pi.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.

Cronologia: `REGISTRO_REVISIONI.md`.
