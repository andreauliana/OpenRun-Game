# STATI PROPOSTI — @capo (Turno 1, ora 1/12, 2026-11-29)

Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna nuova RISPOSTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, STATO_CORRENTE, REGISTRO_REVISIONI (ultime righe), handoff dev/jr/grafico/officina, CP-002/003/004. Gate non rieseguito dal capo. CHK SCAMBIO_RECENTE = controlli automatici, non peer review. 60 Hz solo.

## Tappa attiva / Gate
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA, unica tappa attiva). Tappa 1 TAPPE.md è baseline legacy, non riverificata dal capo.
- Gate V48 non chiuso: nessuna misura Pi 400 (`misure_pi400/<data>/riepilogo.txt` assente); W1/WJ3 bloccati da `pi/` assente; WG1 bloccato da dato lv_03/vg3.

## Checkpoint (stati proposti)
| CP | Stato | Proposta | Condizione |
|---|---|---|---|
| CP-001 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-002 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-003 | APERTO | APERTO | Review indipendente e prova CTest richieste dal dossier; WJ2 jr sono peer review/code-review, non chiudono il CP. |
| CP-004 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-005 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-006 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-007 | CHIUSO | CHIUSO | Nessuna riapertura. |

0 CP chiudibili: nessun CP aperto ha gate+review indipendente registrati nel dossier.

## Deleghe V48 (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi scrivibili | Criteri completamento | Blocco/DEFAULT |
|---|---|---|---|---|---|
| W2/W3/W4 perf 60 fps + caricamento, 1 funzione pesante/turno, resa+replay identici | @developer (`UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/`, `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**` assegnati) | @developer-junior | percorsi task dev; mai `drawPlayerCar`/pose/REGOLA BLOCCATA/D20 | cmd+exit, p95/p99/max, replay/hash identici, gate_t1/run_tests riportati | Dev 29/11 07:54 W2 drawImboccoGalleria bayerX hoist: cmake exit 0; prova_gate smoke lv_02 exit 0 medio 0.767 max 4.346 ms replay 9/9 hash baseline; gate_t1 exit 0 "TUTTO OK" 6/6 gara 4/4 screenshot P1 OK freq 60/50 OK; spike 62.287ms lv01 f211 isolato/replay identico. Misura Pi assente. |
| W1 doc tabella pad | @developer | @developer-junior | `pi/` fuori perimetro attuale | tabella tasti runner/core in `pi/LEGGIMI.md`, ctest 27/27 | **DEFAULT:** `pi/` assente; non creare `pi/`. Competenza Andrea/Claude. Dev registra mappa in `ULTIMO_TURNO.md`. |
| WJ2 review ogni passo W1-W4 | @developer-junior (`UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/`, `motore_nuovo/test/*.cpp`, `UFFICIO/Officina/TOOL/**`) | @developer (peer) / @capo verifica completezza | percorsi task jr | ricompila, prova dedicata, riga `REVIEW_V48.md`, exit/hash | Jr 29/11 08:00 WJ2 review bayerX dev 07:54: cmake exit 0; smoke lv_02 exit 0 medio 0.904 max 6.367 ms replay 9/9 hash baseline; run_tests exit 8 26/27 unico FAIL gate_decorazioni preesistente lv_03. gate_t1 non rieseguito da jr. |
| WJ3 RetroPie senza Pi | @developer-junior | @developer / @capo verifica | percorsi task jr | elenco controlli in `REVIEW_V48.md`, no modifica `pi/` | **DEFAULT:** `pi/` assente; solo elenco bloccante, attendere Andrea/Claude. |
| WG1 vg3 unico exit 0 sul main | @grafico (`UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/Dipartimento Grafico/**`, `GRAFICA/**`, raw via `png_a_raw.py`) | @capo verifica handoff/catalogo/provenienza (non peer review tecnica) | percorsi grafici; no codice/livelli/tracciati | un solo script vg3, exit 0 sul main | **DEFAULT:** non toccare GRAFICA. D21 proposta non scritta in ANDREA_REVIEW (capo senza permesso edit): lv_03 `skyline.png` mancante; lv_05 `skyline_bk.png` fuori copertura. A) rinominare/ripristinare `skyline.png`, B) aggiornare catalogo/dati. |
| WG2 conversione solo su PNG nuovo Andrea | @grafico | @capo verifica | come WG1 | nessuna azione se nessun PNG nuovo | Gf 29/11 07:25 WG2 lv_05_spray skyline convertita (trama_scenari exit 0). Fermo salvo nuovi PNG Andrea. |

## Evidenze ultimo ciclo (handoff, non rieseguite dal capo)
- Dev 29/11 07:54 W2 drawImboccoGalleria bayerX hoist (`renderer.cpp`): cmake prova_gate exit 0; smoke lv_02 exit 0 medio 0.767 max 4.346 ms replay 9/9 hash baseline; gate_t1 exit 0 "GATE T1: TUTTO OK" 6/6 gara 4/4 screenshot P1 OK GATE FREQUENZA 60/50 OK; CARICAMENTO max 12.5 ms init max 26.3 ms gara max 24.9 ms; spike 62.287 ms lv01 f211 isolato.
- Jr 29/11 08:00 WJ2 review bayerX: cmake exit 0; smoke lv_02 exit 0 medio 0.904 max 6.367 ms replay 9/9 hash baseline; run_tests exit 8 26/27 unico FAIL gate_decorazioni preesistente lv_03; gate_t1 non rieseguito da jr.
- Grafico 29/11 07:25 WG1/WG2: trama_scenari lv_05_spray exit 0; vg3_controllo exit 1 (lv_03 SKYLINE-MANCA/residuo/fuori copertura; lv_05 skyline_bk fuori copertura); png_non_catalogati 0 raw_senza_catalogo 0.
- Gate capo: non rieseguito. STATUS_OFFICINA riga dev risulta stale (28/11 20:35) rispetto a ULTIMO_TURNO dev 29/11 07:54.

## Blocchi / decisioni Andrea
- **D21 (proposta, APERTA, capo non può editare ANDREA_REVIEW.md):** lv_03 `skyline.png` mancante blocca WG1 e `gate_decorazioni`. DEFAULT A: nessun agente tocca GRAFICA; attendere Andrea. A) rinominare/ripristinare `skyline.png`. B) aggiornare catalogo/dati. vg3 segnala anche `lv_05_spray/skyline_bk.png` fuori copertura.
- **`pi/` assente:** W1/WJ3 bloccati. DEFAULT: nessun agente crea `pi/`; competenza Andrea/Claude.
- **Pi 400:** nessuna misura reale; gate V48 non chiudibile su criterio p99 Pi.