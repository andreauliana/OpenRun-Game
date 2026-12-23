# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-23 (T2 capo, ora 0/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass.,§7 nessuna aperta;D20 B)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. CHK auto 23/12 10:08 gate_t1 OK (SCAMBIO, non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 23/12 08:56: U7 misura_pi exit 0 (p99 1.24-7.97, lv_02/lv_03 spike host-noise, 0%>16.67ms); U6 residuo misura_pi carattere_rivali. Jr 23/12 09:15: UJ2 U4a/U4b POSITIVA (baseline OFF confermata), UJ4 tempi 4 percorsi 3 stili exit 0 no TIME UP min +9.0s DS/DD. Gf 23/12 09:36: UG3 nessun PNG nuovo (controlla_png_nuovi_g4.py exit 0, 0 nuovi); UG1/UG2 non avviati. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parziale, U4b POSITIVA, U5 POSITIVA, U7 POSITIVA, UJ2 U4a/U4b POSITIVA 23/12. UJ4 dati pronti. U6 in attesa review junior (residuo misura_pi carattere). UJ5 FATTO. Autori/revisori distinti. |
| Build/test | Dev 23/12 08:56: misura_pi exit 0 (v51_u7_misura). Jr 23/12 08:58/09:15: prova_gate tempi 4 percorsi exit 0; misura_urti OFF baseline exit 0. Gf 23/12 09:36: controlla_png_nuovi_g4.py exit 0. Auto gate 23/12 10:08: gate_t1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (18/12 16:46 G6 ciuffo; UG3 23/12 09:36 no PNG nuovi in ULTIMO_TURNO; UG1-UG2 non avviati)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (23/12 08:56 U7 misura_pi exit 0; residuo U6 misura_pi carattere_rivali)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V51.md` (23/12 09:15 UJ2 U4a/U4b POSITIVA; UJ4 margini min +9.0s)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (jr 23/12 08:58; dev 23/12 08:38)

## Prossime azioni
1. @developer-junior: aggiungere `carattere_rivali` a `misura_pi` e misurare costo accesa/spenta (setter disponibile); poi UJ2 review U6 completa (foto+p99+gara IDENTICO chiave spenta, regola 6). Rilanciare core_pari per-livello post-U4a/U4b se mancante. UJ1 solo su nuovo cambio codice.
2. @developer: fermo in attesa review U6 (fix minimo solo se richiesto da jr). U7 sempre disponibile su commit nuovi src/dati.
3. @grafico: UG1 inventario dic (sola lettura) in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2; UG3 solo su PNG nuovi Andrea.
4. @capo: nessun CP chiudibile. D21 dopo U6 review positiva (proposta per Andrea/Claude: quali chiavi accendere, DEFAULT tutte spente). D22 pronta: proporre ad Andrea/Claude `tempo_extra_fattore` 0,8 o 0,9? margini min +9.0s DS/DD disordinato (UJ4), DEFAULT 0,8 (capo non scrive ANDREA_REVIEW).

## Blocchi / decisioni
- **D20 B chiusa. §7 nessuna APERTA in ANDREA_REVIEW.** D21 non pronta (review U6 incompleta). D22 dati pronti (UJ4): proposta per Andrea/Claude, DEFAULT 0,8; capo non scrive ANDREA_REVIEW.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude per accenderle (DEFAULT spente).
- **U6 residuo**: misura_pi costo `carattere_rivali` mancante; curva_pulita foto N/A (trigger-only).
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Residui noti: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).

Cronologia: `REGISTRO_REVISIONI.md`.
