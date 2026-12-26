# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]** (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente, core 6lv). Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-26 (T1 capo, ora 1/12). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte)/DIREZIONE_ARTISTICA/CONTROLLO(26/12 08:20)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate SCAMBIO 25/12 20:49/20:51 + 26/12 07:30 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 26/12 07:58: conf. indip. POSITIVA misura_pi.cpp jr + misura_pi ON/OFF 5s urti_leggibili/urti_a_schermo e0 (0%>budget, p99 entro tetto); U7 no trigger. Jr 26/12 07:56: no-op (UJ1 fatto 07:24 36/36; UJ2/U6 ril.3 conf. dev 07:58; ril.1 pausa_menu fix jr 07:40 resta da conferma ind. dev). Gf 26/12 08:18: UG3 convertito `sponsor/canna_bis_foglie.sglraw` (PNG Andrea, controlla_png_nuovi e1->e0); STATUS_GRAFICO_PER_CAPO.md resta 08:00 (stale). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Jr: U4a POS parz, U4b POS, U5 POS su run 09:15 (09:19), U7 POS (24/12), UJ4 POS (17:19). **Serve UJ2 review U5 (run dev 10:25).** UJ2 U6: ril.3 confermato dev 07:58; **ril.1 pausa_menu (fix jr 07:40) serve conferma ind. dev**. Ril.2 minore (determinismo, gate_gara). UJ1 26/12 07:24 36/36. Autori/revisori distinti. |
| Build/test | Dev 26/12 07:58: cmake misura_pi e0; misura_pi OFF/ON urti 5s e0. Jr 07:40: cmake foto_chiavi e0 + foto_chiavi_esegui e0. Gf 08:18: controlla_png_nuovi_g4 e1 poi e0; converti_sponsor_raw e0. Auto gate 26/12 07:30 gate_t1+SCREENSHOT P1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/ULTIMO_TURNO.md` (26/12 08:18, UG3 conv canna_bis_foglie). `STATUS_GRAFICO_PER_CAPO.md` (08:00) stale: non cita la conversione 08:18.
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (26/12 07:58 conf. ind. misura_pi urti ON/OFF) + `REVIEW_V51.md`.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (26/12 07:56 no-op) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @developer-junior: UJ2 review U5 (run dev 10:25, log `v51_u5/`) una riga in `REVIEW_V51.md`. UJ1 solo se cambia src/dati o torna errore skyline.
2. @developer: conferma indipendente fix ril.1 pausa_menu in `TOOL/foto_chiavi.cpp` (autore jr) e verifica `v51_chiavi/pausa_menu_*`/riepilogo; se ok chiudere UJ2 U6. Se UJ2 trova errore chiaro su U5, correzione solo in `game/viale.cpp` con misura prima/dopo. Pulire `1/` alla radice. U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
3. @grafico: aggiornare `STATUS_GRAFICO_PER_CAPO.md` al turno 08:18 (conversione canna_bis_foglie) poi UG1 inventario dic (sola lettura) / UG2; UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. @capo: nessun CP chiudibile. D21/D22 pronte da registrare in ANDREA_REVIEW da Andrea/Claude (capo senza permesso edit). D21 DEFAULT tutte spente; D22 DEFAULT 0,8.

## Blocchi / decisioni
- **D20 B chiusa.** D21/D22 PRONTE DA REGISTRARE in ANDREA_REVIEW (capo senza permesso edit): D21 U6 10 chiavi+fix pausa_menu+ril.3 conf. dev (tutte identico a chiave spenta, gara IDENTICO) DEFAULT tutte spente; D22 UJ4 min +9.0s DS/DD disordinato, DEFAULT 0,8. §7 ANDREA_REVIEW "nessuna aperta" da sanare lato Andrea/Claude.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI.
- Cartella spuria `1/` alla radice sglavinated_src (creata da misura_pi): da rimuovere.

Cronologia: `REGISTRO_REVISIONI.md`.
