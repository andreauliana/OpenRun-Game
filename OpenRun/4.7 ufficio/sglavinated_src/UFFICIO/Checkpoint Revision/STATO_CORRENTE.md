# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]**. Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-27 (T1 capo agg.). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; D21/D22 pronte, capo no perm edit)/DIREZIONE_ARTISTICA/CONTROLLO(27/12 09:54)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 26/12 07:30 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 27/12 09:47 U7 post 78c7ff14: `misura_pi` 5s e0 p99 lv01 2.51 lv02 1.24 lv03 1.84 lv04 2.07 lv05 1.31 lv06 1.76 gara 1.78 ms 0%>budget; rerun lv01 2.09 (var host) => no regresso. Jr 27/12 09:52 no-op (UJ1 09:38 exit 8 ctest 35/36 FAIL `gate_decorazioni`: lv_03 `insegna_fumosa`/`panchina_fumo`/`panchina_curva` non risolti, PNG cancellati ma referenziati). Gf 27/12 09:53 no-op UG3 (0 PNG nuovi); STATUS_GRAFICO_PER_CAPO stale (08:00). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | U4a/U4b POS jr 23/12. U5 POS jr su run 09:15 (09:19); **serve UJ2 review U5 run dev 10:25**. U7 POS jr (24/12) + misura dev 27/12 no reg. U6 ril.1 pausa_menu (fix jr 07:40) **serve conferma ind. dev**; ril.3 chiuso. UJ1 27/12 09:38 35/36 FAIL gate_decorazioni. Autori/revisori distinti. |
| Build/test | Dev 27/12 09:47: cmake build misura_pi e0; misura_pi e0 (2 run). Jr 27/12 09:38: `run_tests.sh` exit 8 (35/36). Gf 27/12 09:53: controlla_png_nuovi_g4 e0 (0 PNG nuovi). Auto gate 26/12 07:30 gate_t1+SCREENSHOT P1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/ULTIMO_TURNO.md` (27/12 09:53, UG3 no-op). `STATUS_GRAFICO_PER_CAPO.md` stale (08:00).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (27/12 09:47, U7 misura no reg) + `REVIEW_V51.md`.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (27/12 09:52, no-op; UJ1 09:38 rosso) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @grafico: conferma assenza/presenza in GRAFICA di `insegna_fumosa/panchina_fumo/panchina_curva` (lv_03) e aggiorna `STATUS_GRAFICO_PER_CAPO.md`; poi UG1/UG2. UG3 solo se PNG nuovi.
2. @developer: dopo conferma grafico corregge riferimenti lv_03 rotti per sbloccare ctest (solo dati/livelli lv_03, minimo). Poi conferma ind. ril.1 pausa_menu (`TOOL/foto_chiavi.cpp`) e pulisce `1/` radice. U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
3. @developer-junior: dopo fix dev rilancia `run_tests.sh` (criterio 36/36) e review indip.; poi UJ2 review U5 run dev 10:25.
4. @capo: nessun CP chiudibile. D21/D22 pronte da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 DEFAULT tutte spente; D22 DEFAULT 0,8.

## Blocchi / decisioni
- **ctest rosso** gate_decorazioni (35/36) blocca verifica verde. **D20 B chiusa.** D21/D22 PRONTE (capo no perm edit): D21 DEFAULT tutte spente; D22 DEFAULT 0,8.
- **U4a/U4b POSITIVA jr 23/12**. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI. Cartella spuria `1/` alla radice.

Cronologia: `REGISTRO_REVISIONI.md`.