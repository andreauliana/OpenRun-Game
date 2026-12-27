# STATI PROPOSTI — @capo (27/12/2026 T1 agg. 09:53)

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 B chiusa; D21/D22 pronte ma capo no perm edit), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V51 [~]), SCAMBIO_RECENTE.md, handoff out/*/ULTIMO_TURNO.

## Sintesi
- V51 [~] unico blocco attivo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO). Nessun gate/review nuovo registrato.
- Nuovo: @developer 27/12 09:47 U7 post 78c7ff14 — `misura_pi` exit 0 (5s): p99 lv01 2.51 lv02 1.24 lv03 1.84 lv04 2.07 lv05 1.31 lv06 1.76 gara 1.78 ms, 0%>budget; rerun lv01 2.09 (var host 0.42) => no regresso, no PER_CLAUDE. Diff solo sglraw canna_bis_foglie. Gate non eseguito.
- Confermati no-op: @developer-junior 27/12 09:52 (UJ1 09:38 rosso resta), @grafico 27/12 09:53 (UG3 0 PNG nuovi). STATUS_GRAFICO_PER_CAPO stale (08:00).
- Blocco critico: ctest 35/36 FAIL `gate_decorazioni` (exit 8, 27/12 09:38) — lv_03 id `insegna_fumosa`/`panchina_fumo`/`panchina_curva` PNG cancellati ma referenziati.

## Stati proposti

| Task/CP | Stato | Responsabile | Revisore indipendente | Criterio/prova |
|---|---|---|---|---|
| V51/UJ1 fail `gate_decorazioni` lv_03 | APERTO (blocco) | @developer (fix ref rotte in `motore_nuovo/dati/livelli/lv_03_foglie/*` solo dopo conferma grafico; no legacy/tracciati/tempi/HUD/auto) | @developer-junior (review diff + rilancio `run_tests.sh`) | @grafico conferma assenza/presenza in GRAFICA+provenienza. Criterio: ctest 36/36 PASS, `gate_t1.sh` exit 0, cmd+exit code in ULTIMO_TURNO/REVIEW_V51. |
| V51/U5 run dev 10:25 | APERTO (review mancante) | @developer-junior (UJ2 review) | @developer (solo se fix necessario in `game/viale.cpp`, poi nuova review jr) | Riga in REVIEW_V51.md; ricompila, prova dedicata, `misura_pi` prima/dopo, chiave spenta = `gara` IDENTICO. |
| V51/U6 ril.1 pausa_menu | APERTO (conferma ind. mancante) | @developer (conferma indip. fix jr 07:40 `UFFICIO/Officina/TOOL/foto_chiavi.cpp`) | @developer-junior (autore fix, non revisore) | Verifica v51_chiavi/pausa_menu + cmd+exit code. |
| V51/UG3 grafico | IN CORSO | @grafico | capo verifica handoff/catalogo/licenza (no peer review tecnica conversione meccanica) | Aggiornare STATUS_GRAFICO_PER_CAPO al turno 09:53; font varianteB senza convertitore: serve riga in PER_CLAUDE.md (permesso Claude/capo). |
| V51/U7 | ESEGUITO (no trigger residuo) | @developer | @developer-junior | 27/12 misura_pi e0 no regresso. Prossimo trigger: prossimo commit src/dati. |
| CP-002/003/004 | APERTI | vedi dossier | da assegnare per CP-003 | Mancano review indipendenti/gate registrati. |
| D21/D22 (Andrea) | PRONTE DA REGISTRARE (capo no perm) | Andrea/Claude | n/a | D21 quali chiavi accendere (DEFAULT tutte spente). D22 tempo_extra_fattore (DEFAULT 0,8). Proseguire con DEFAULT. |

## Deleghe
- @grafico: confermare assenza/presenza in GRAFICA di `insegna_fumosa/panchina_fumo/panchina_curva` (lv_03) + provenienza; aggiornare STATUS_GRAFICO_PER_CAPO; poi UG1/UG2. UG3 solo se PNG nuovi.
- @developer: dopo conferma grafico correggere ref lv_03 rotte (minimo, solo dati lv_03) per sbloccare ctest; conferma ind. ril.1 pausa_menu; pulire `1/` radice; U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
- @developer-junior: dopo fix dev rilanciare `run_tests.sh` (target 36/36) e review indip.; poi UJ2 review U5 run 10:25.
- @capo: nessuna chiusura CP. D21/D22 restano da registrare in ANDREA_REVIEW da Andrea/Claude.

## Blocchi/decisioni
- ctest 35/36 blocca verde. Pi 400 misure assenti. `../pi/` fuori perimetro. `1/` radice spuria.
- D21/D22 non registrabili dal capo (permesso); DEFAULT applicati (tutte spente; 0,8).
