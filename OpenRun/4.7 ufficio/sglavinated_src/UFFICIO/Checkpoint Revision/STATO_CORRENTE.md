# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]**. Base legacy 08/11 + lavoro di PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-28 (T4/8 capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; D22 pronta, D21 quando U6 completo; capo no perm edit)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 28/12 02:26 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 28/12 03:48 U4a/U4b verifica: misura_urti OFF/ON e0 (U4b err 1px no-contatto0, tot>=meta baseline) + prova_gate gara OFF 4/4 IDENTICO e0; manca gara ON/OFF urti_a_schermo esplicita. Dev 22:01 U5 rotatorie/viale lv_03: misura_urti e0 + gara 4/4 IDENTICO e0; manca p99/frame esplicito; serve UJ2. Dev 21:41 U6 menu_radio misura+gara ID e0. Jr 28/12 03:26 no-op (UJ1 ref 03:16 36/36). Gf 28/12 02:42 UG3 no-op (0 PNG). UJ2 POS: U4a/U4b misura_urti, U6 pausa_menu/carattere_rivali/curva_pulita. UJ3 core lv03-06 IDENTICI. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | U4a: UJ2 POS + gara ON/OFF dev 11:34. U4b: UJ2 misura_urti POS ma manca evidenza esplicita gara IDENTICO 4 percorsi ON/OFF urti_a_schermo (dev 03:48 ha solo OFF 4/4). U5 dev 22:01: review UJ2 mancante. U6 pausa_menu/carattere_rivali/curva_pulita: UJ2 POS. U6 menu_radio: review UJ2 mancante. UJ3 POS. UJ5 build non peer code. Ril.1 pausa_menu conferma ind. dev ancora aperta. |
| Build/test | Dev 28/12 03:48: build misura_urti e0; misura_urti 3 OFF e0, ON e0; prova_gate v51_u4_check gara e0 (4/4 IDENTICO). Dev 27/12 22:27: misura_pi e0 (p99 0.95/0.95/1.29/1.30/1.05/1.02/0.98). Dev 22:01: build misura_urti e0, misura_urti 1 e0, build prova_gate e0, prova_gate gara e0 (4/4 IDENTICO). Jr 28/12 03:16: run_tests.sh exit 0 36/36. Auto gate 28/12 02:26 gate_t1+P1 OK (non peer). |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (28/12 02:42, UG3 no-op) + ULTIMO_TURNO.
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (28/12 03:48, U4a/U4b verifica; manca gara ON/OFF urti_a_schermo).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (28/12 03:26, no-op; UJ1 ref 03:16 36/36) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (parziale; fare fede ai singoli ULTIMO_TURNO/REVIEW_V51).

## Prossime azioni
1. @developer: chiudere evidenza U4b mancante (gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo`, toggle su copia dati, config repo ripristinata spenta); poi U6 schede restanti: guida_leggibile, cielo_musica (ordine RICHIESTA V51). Riportare p99/frame per U5 se disponibili. U7 al prossimo commit src/dati. Non accendere chiavi nel config repo.
2. @developer-junior: UJ2 su U5 e su U6 menu_radio; poi UJ2 su U4b quando arriva evidenza gara ON/OFF; poi prossime schede U6. UJ1 al prossimo primo turno giornata.
3. @grafico: UG3 solo se Andrea cambia un PNG; altrimenti 1 riga diario e stop.
4. @capo: nessun CP chiudibile. D22 pronta da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 quando U6 completo. DEFAULT: D22 0,8; D21 tutte spente.

## Blocchi / decisioni
- **D20 B chiusa.** D21 non pronta (U6 incompleto: mancano guida_leggibile,cielo_musica). D22 PRONTA: DEFAULT 0,8. Capo non puo' editare ANDREA_REVIEW.
- **U4b**: manca evidenza gara ON/OFF urti_a_schermo esplicita (dev 03:48 ha solo OFF 4/4). Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- **U5**: dev run ok ma senza p99/frame esplicito e senza review UJ2.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.

Cronologia: `REGISTRO_REVISIONI.md`.