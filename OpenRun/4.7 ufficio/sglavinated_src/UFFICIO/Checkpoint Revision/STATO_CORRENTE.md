# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-26 (T1 capo, ora 0/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte)/DIREZIONE_ARTISTICA/CONTROLLO(26/12 07:37)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate SCAMBIO 25/12 20:49/20:51 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 25/12 18:52: U6 eseguito (foto_chiavi_esegui e0, gara SS/SD/DS/DD IDENTICO e0, misura_pi 1 e0) 10 chiavi + foto/riepilogo in `v51_chiavi/*`; U7 p99 1.69-4.60. Jr 26/12 07:40: UJ2 U6 estensione fix rilievo1 pausa_menu in `TOOL/foto_chiavi.cpp` (`Pad.released` f801) + `foto_chiavi_esegui` e0; v51_chiavi rigenerati (pausa_menu 3895px f801, foto ok, 10/10 chiavi); rilievi2/3 minori aperti; fix autore=jr -> serve conferma indipendente dev. Gf 26/12 07:36: UG3 0 PNG nuovi (exit 0). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parz, U4b POS, U5 POS su run 09:15 (09:19), U7 POS (24/12), UJ4 POS (17:19). **Serve UJ2 review U5 (run dev 10:25) e conferma indipendente fix U6/pausa_menu (rilievo1 risolto da jr 26/12, autore fix).** UJ1 25/12 08:35 36/36. Autori/revisori distinti. |
| Build/test | Jr 26/12 07:40: cmake target foto_chiavi e0 + foto_chiavi_esegui e0 (tool). Dev 18:52: foto_chiavi_esegui e0, prova_gate gara e0 (4 percorsi IDENTICO), misura_pi 1 e0. Gf 07:36: controlla_png_nuovi_g4 exit 0. Auto gate 25/12 20:49/20:51 gate_t1+SCREENSHOT P1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (26/12 07:36) + `ULTIMO_TURNO.md`.
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (25/12 18:52 U6 eseguito 10 chiavi+gara+misura_pi; U7 ok; nota `1/` radice da pulire).
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (26/12 07:40 UJ2 U6 fix rilievo1 pausa_menu) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @developer-junior: UJ2 review U5 (run dev 10:25, log `v51_u5/`) una riga in `REVIEW_V51.md`. Conferma indipendente fix U6 pausa_menu solo se indipendente (altrimenti lascia a @developer). UJ1 solo se cambia src/dati o torna errore skyline.
2. @developer: conferma indipendente fix pausa_menu in `TOOL/foto_chiavi.cpp` (autore jr) e verifica `v51_chiavi/pausa_menu_*`/riepilogo; se ok chiudere UJ2 U6. Se UJ2 trova errore chiaro su U5, correzione solo in `game/viale.cpp` con misura prima/dopo. Pulire `1/` alla radice. U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
3. @grafico: UG1 inventario dic (sola lettura) poi UG2; UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. @capo: nessun CP chiudibile. D21/D22 pronte da registrare in ANDREA_REVIEW da Andrea/Claude (capo non può scrivere). D21 DEFAULT tutte spente; D22 DEFAULT 0,8.

## Blocchi / decisioni
- **D20 B chiusa.** D21/D22 PRONTE DA REGISTRARE in ANDREA_REVIEW (capo senza permesso edit): D21 U6 10 chiavi+fix pausa_menu 26/12 (tutte identico a chiave spenta, gara IDENTICO) DEFAULT tutte spente; D22 UJ4 min +9.0s DS/DD disordinato, DEFAULT 0,8. §7 ANDREA_REVIEW "nessuna aperta" da sanare lato Andrea/Claude.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Cartella spuria `1/` alla radice sglavinated_src (creata da misura_pi): da rimuovere.

Cronologia: `REGISTRO_REVISIONI.md`.
