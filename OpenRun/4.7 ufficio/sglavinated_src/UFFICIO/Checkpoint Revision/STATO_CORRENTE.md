# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-25 (T6 capo, ora 10/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte)/DIREZIONE_ARTISTICA/CONTROLLO(25/12 18:43)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate SCAMBIO 25/12 18:43 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 25/12 18:28: foto_chiavi etichette (gara_identico_spento) build exit 0, esecuzione negata (permission denied); `misura_urti 10` exit 0 baseline OFF (curva riv 5urti/2no-cont/err25px, curva traff 37/2/31px, dritto 25/0/4px, 16/0/14px). U7 no trigger (39043512..HEAD no diff src/dati). No mod src/dati/config. Jr 25/12 17:19: UJ4 rerun 4 percorsi x 3 stili exit 0, 12/12 ARRIVO no TIME UP, margine min +9.0s (DS/DD disord.); UJ2 foto_chiavi resta IN ATTESA (exec neg). Gf 25/12 17:48: UG3 0 PNG nuovi (exit 0). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parz, U4b POS, U5 POS su run 09:15 (09:19), U7 POS (24/12), UJ4 POS (rerun 17:19), UJ5 FATTO (25/12). UJ2 U6 POS su 8/8 schede dichiarate. **UJ2 U5 run dev 10:25 da rivedere.** **UJ2 estensione foto_chiavi (dev 16:32/17:31/17:49/18:28) IN ATTESA/non positiva (exec neg).** UJ1 25/12 08:35 36/36. Autori/revisori distinti. |
| Build/test | Dev 18:28: cmake build foto_chiavi exit 0; misura_urti 10 exit 0 (OFF baseline). Esecuzione foto_chiavi negata. Jr 17:19: prova_gate tempi 4 percorsi x 3 stili exit 0 (v51_uj4_tempi). Gf 17:48: controlla_png_nuovi exit 0. Auto gate 25/12 18:43 gate_t1+SCREENSHOT P1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. Permessi esecuzione binari/script foto_chiavi+misura_pi negati in turni dev/jr 25/12. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (25/12 08:57) + `ULTIMO_TURNO.md` (25/12 17:48 UG3 0 PNG nuovi).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (25/12 18:28 foto_chiavi label+build e0, misura_urti OFF e0, exec foto_chiavi neg; U7 no trigger).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (25/12 17:19 UJ4 tempi rerun 4perc) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @developer: sbloccare esecuzione U6 (`foto_chiavi` + `misura_pi` + `gara` su copia dati) quando permesso disponibile; altrimenti segnalare blocco preciso. U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
2. @developer-junior: UJ2 review U5 sul run dev 10:25. Rieseguire review foto_chiavi appena esecuzione consentita. UJ1 solo se cambia src/dati o torna errore skyline.
3. @grafico: UG1 inventario dic (sola lettura) poi UG2; UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. @capo: nessun CP chiudibile. D21/D22 restano proposte (capo non può scrivere ANDREA_REVIEW). D21 DEFAULT tutte spente; D22 DEFAULT 0,8.

## Blocchi / decisioni
- **D20 B chiusa. §7 ANDREA_REVIEW dice "nessuna aperta" ma D21/D22 pronte da registrare da Andrea/Claude** (capo senza permesso edit). D21: U6 8/8 schede dichiarate ma residui/gap foto restano (pausa_menu foto spenta assente; urti_leggibili/urti_a_schermo foto mancanti; curva_pulita audio-only no coppia foto; misura 5s solo lv_01/lv_05). DEFAULT tutte spente. D22: UJ4 min +9.0s DS/DD disordinato, DEFAULT 0,8.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo. Serve decisione Andrea/Claude (DEFAULT spente).
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Permesso esecuzione binari/script (foto_chiavi, misura_pi) negato a dev/jr il 25/12: blocca chiusura U6 residui.

Cronologia: `REGISTRO_REVISIONI.md`.
