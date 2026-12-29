# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]**. Base legacy 08/11 + lavoro di PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-29 (T5 capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; D22 pronta, D21 quando U6 completo; capo no perm edit)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 29/12 00:12 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 29/12 02:35 U6 pausa_menu: scheda parziale in `Test area/v51_u6_pausa_menu/` (misura_pi off/on 5s exit 0, p99 delta rumore 0%>budget; screenshot off exit 0). Mancano foto ON stesso punto e prova gara ON/OFF (spec U6). Dev 29/12 02:09 U7 r5/r6: regresso p99 confermato vs b6cbccc5 +0.11..+0.46ms su 7/7 (sotto 16.7ms, sopra +0.10). Jr 29/12 02:02 UJ1 36/36 exit 0 HEAD f3dde2e6. Gf 29/12 02:33 UG3 no-op (0 PNG). U4b manca gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo`. U5 manca p99 esplicito. U6 incompleto: pausa_menu/carattere_rivali/curva_pulita UJ2 POS ma schede U6 non complete per spec (foto on/off+garaON); menu_radio manca UJ2; mancano guida_leggibile,cielo_musica; urti_leg/urti_schermo manca foto+garaON. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | U4a: UJ2 POS + gara ON/OFF dev. U4b: UJ2 misura_urti POS ma manca gara IDENTICO 4 percorsi ON/OFF urti_a_schermo. U5: review UJ2 mancante. U6 pausa_menu/carattere_rivali/curva_pulita: UJ2 POS (schede incomplete). U6 menu_radio: review UJ2 mancante. U7: UJ2 POS (28/12) su misura 22:27; misura 02:09 conferma regresso (serve azione dev). |
| Build/test | Dev 02:35: misura_pi off/on e0, prova_gate screenshot e0. Dev 02:09: misura_pi r5/r6 e0 regresso confermato. Jr 02:02: run_tests.sh exit 0 36/36. Auto gate 29/12 00:12 gate_t1+P1 OK (non peer). |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/ULTIMO_TURNO.md` (29/12 02:33, UG3 no-op) + STATUS_GRAFICO_PER_CAPO 28/12 02:42 (stale).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (29/12 02:35, U6 pausa_menu scheda parziale) + RIASSUNTO.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (29/12 02:02, UJ1 36/36 HEAD f3dde2e6) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (puo' essere stale vs ultimo dev).

## Prossime azioni
1. @developer: (P0) fix/attribuzione regresso U7 p99 su cb410a8c (+0.11..+0.46ms 7/7) con misura prima/dopo stessa macchina; poi U4b gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo` (copia dati); poi completare U6 per spec (foto on/off stesso punto + gara ON/OFF o evidenza equivalente, su copia dati) per pausa_menu poi altre chiavi (guida_leggibile,cielo_musica mancanti). Non accendere chiavi repo.
2. @developer-junior: UJ2 su U5 (p99/frame esplicito) e U6 menu_radio; poi UJ2 U4b quando arriva gara ON/OFF; poi UJ2 fix U7. UJ1 fatto oggi.
3. @grafico: UG3 solo se Andrea cambia un PNG; altrimenti 1 riga diario e stop.
4. @capo: nessun CP chiudibile. D22 pronta da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 quando U6 completo. DEFAULT: D22 0,8; D21 tutte spente.

## Blocchi / decisioni
- **D20 B chiusa.** D21 non pronta (U6 incompleto). D22 PRONTA: DEFAULT 0,8 (capo non puo' editare ANDREA_REVIEW; serve Andrea/Claude).
- **U7 cb410a8c**: regresso p99 confermato (+0.11..+0.46ms, 7/7) sotto 16.7ms ma sopra soglia +0.10. Serve fix/attribuzione.
- **U4b**: manca gara ON/OFF urti_a_schermo. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- **U6**: dev 02:35 ha prodotto scheda pausa_menu parziale (manca foto ON + gara ON/OFF). Altre chiavi incomplete.
- **Pi 400** misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI. Gate auto non peer.

Cronologia: `REGISTRO_REVISIONI.md`.
