# STATI PROPOSTI — @capo (27/12/2026 T2)
T2 (ora 2/12): nuovi handoff dev 11:07 (U4b misura_urti) e grafico 11:05 (UG3 check). Nessun gate nuovo di codice, nessun CP chiudibile.

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 B chiusa; D21/D22 pronte ma capo no perm edit), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V51 [~]), SCAMBIO_RECENTE.md (CHK auto 27/12 11:23 gate_t1+P1 OK, non peer), handoff ULTIMO_TURNO dev/jr/gf.

## Sintesi
- V51 [~] unico blocco attivo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO). Nessun gate+review indipendente registrato.
- Nuovo: @developer 27/12 11:07 U4b prova misura_urti (no mod src/config/dati). Build misura_urti exit 0. OFF (10,0,0,0) 40 gare: rivale curva 5 urti 2 senza contatto err med 25px; traffico curva 37/2 err 31px; dritto 0/4-14px. ON (10,0,0,1) 40 gare: rivale curva 16 urti 0 senza contatto err med 1px; traffico curva 61/0 err 1px; dritto 0/0-1px. Criterio U4b (senza contatto=0, err curva<=14px) OK a chiave accesa. Mancano: gara IDENTICO 4 percorsi on/off e misura_urti con urti_leggibili=ON. gate non eseguito.
- @developer-junior 27/12 10:22 UJ1: `run_tests.sh` exit 8, ctest 35/36 PASS HEAD afe26dae. 1 FAIL `gate_decorazioni` lv_03 (insegna_fumosa/panchina_fumo/panchina_curva PNG assenti).
- @grafico 27/12 11:05 UG3: controlla_png_nuovi_g4.py exit 0 (197 PNG, 183 sglraw, 0 nuovi). Nessuna conversione. STATUS_GRAFICO_PER_CAPO stale (08:00). Lacuna: font varianteB senza convertitore.
- Blocco critico invariato: ctest rosso gate_decorazioni (ref rotte lv_03 a PNG mancanti in GRAFICA).

## Stati proposti

| Task/CP | Stato | Responsabile | Revisore indipendente | Criterio/prova |
|---|---|---|---|---|
| V51/U4b misura_urti (prova) | IN CORSO (evidenza parziale) | @developer | @developer-junior (UJ2 U4b) | Mancano gara IDENTICO 4 percorsi on/off e misura_urti con urti_leggibili=ON; poi review jr con cmd+exit+misure. Chiave `urti_a_schermo` resta spenta nel repo. |
| V51/UJ1 fail `gate_decorazioni` lv_03 | APERTO (blocco) | @developer (fix ref rotte in `motore_nuovo/dati/livelli/lv_03_foglie/*` solo dopo conferma grafico; no legacy/tracciati/tempi/HUD/auto) | @developer-junior (review diff + rilancio `run_tests.sh`) | @grafico conferma assenza/presenza in GRAFICA+provenienza. Criterio: ctest 36/36 PASS, `gate_t1.sh` exit 0. |
| V51/U5 run dev 10:25 | APERTO (review mancante) | @developer-junior (UJ2 review) | @developer (solo se fix necessario in `game/viale.cpp`, poi nuova review jr) | Riga in REVIEW_V51.md; ricompila, prova dedicata, `misura_pi` prima/dopo, chiave spenta = `gara` IDENTICO. |
| V51/U6 ril.1 pausa_menu | APERTO (conferma ind. mancante) | @developer (conferma indip. fix jr 07:40 `UFFICIO/Officina/TOOL/foto_chiavi.cpp`) | @developer-junior (autore fix, non revisore) | Verifica v51_chiavi/pausa_menu + cmd+exit code. |
| V51/U6 schede chiavi | IN CORSO (parziale) | @developer | @developer-junior (UJ2 review a completamento) | Per ogni chiave: foto on/off stesso punto, `misura_pi` on/off, `gara` IDENTICO chiave spenta. Nessuna chiave accesa nel config repo. |
| V51/UG3 grafico | IN CORSO (nessun PNG nuovo) | @grafico | capo verifica handoff/catalogo/licenza | Aggiornare STATUS_GRAFICO_PER_CAPO; font varianteB senza convertitore: serve riga in PER_CLAUDE.md (permesso Claude/capo). |
| V51/U7 | ESEGUITO (no trigger residuo) | @developer | @developer-junior | 27/12 misura_pi e0 no regresso. Prossimo trigger: prossimo commit src/dati. |
| CP-002/003/004 | APERTI | vedi dossier | da assegnare per CP-003 | Mancano review indipendenti/gate registrati. |
| D21/D22 (Andrea) | PRONTE DA REGISTRARE (capo no perm) | Andrea/Claude | n/a | D21 quali chiavi accendere (DEFAULT tutte spente). D22 tempo_extra_fattore (DEFAULT 0,8). Proseguire con DEFAULT. |

## Deleghe
- @grafico: confermare assenza/presenza in GRAFICA di `insegna_fumosa/panchina_fumo/panchina_curva` (lv_03) + provenienza; aggiornare STATUS_GRAFICO_PER_CAPO; poi UG1/UG2. UG3 solo se PNG nuovi.
- @developer: priorità 1) completare U4b (gara IDENTICO 4 percorsi on/off + misura_urti con urti_leggibili=ON, chiavi repo spente) e riportare numeri; 2) dopo conferma grafico correggere ref lv_03 rotte (minimo, solo dati lv_03) per sbloccare ctest; 3) conferma ind. ril.1 pausa_menu; 4) completare U6 (foto+gara IDENTICO+riga consolidata, copia dati). Pulire `1/` radice. U7 al prossimo commit src/dati.
- @developer-junior: UJ2 su U4b quando dev riporta prove complete (misura_urti+gara IDENTICO on/off, core_pari 6lv); dopo fix dev rilanciare `run_tests.sh` (target 36/36) e review indip.; poi UJ2 U5 run 10:25 e U6 quando completo.
- @capo: nessuna chiusura CP. D21/D22 restano da registrare in ANDREA_REVIEW da Andrea/Claude.

## Blocchi/decisioni
- ctest 35/36 blocca verde. Pi 400 misure assenti. `../pi/` fuori perimetro. `1/` radice spuria.
- D21/D22 non registrabili dal capo (permesso); DEFAULT applicati (tutte spente; 0,8).