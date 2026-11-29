# STATI PROPOSTI — @capo (Turno 1, ora 1/12, 2026-11-29)

Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna nuova RISPOSTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, STATO_CORRENTE, REGISTRO (ultime righe), handoff dev/jr/grafico, STATUS_OFFICINA. Gate non rieseguito dal capo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. 60 Hz solo.

## Tappa attiva / Gate
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). Gate V48 non chiuso: nessuna misura Pi 400 (`misure_pi400/<data>/riepilogo.txt` assente); W1/WJ3 bloccati da `pi/` assente; WG1 bloccato da dato vg3/D21.

## Checkpoint (stati proposti)
| CP | Stato | Proposta | Condizione |
|---|---|---|---|
| CP-001 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-002 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-003 | APERTO | APERTO | Review indipendente e prova CTest richieste; WJ2 peer review non chiude CP. |
| CP-004 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-005 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-006 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-007 | CHIUSO | CHIUSO | Nessuna riapertura. |

0 CP chiudibili: nessun CP aperto ha gate+review indipendente registrati nel dossier.

## Deleghe V48 (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi scrivibili | Criteri completamento | Stato/Blocco |
|---|---|---|---|---|---|
| W2/W3/W4 perf+caricamento 60 fps, 1 funzione pesante/turno, resa+replay identici | @developer (`UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/`, `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**` assegnati) | @developer-junior | percorsi task dev; mai `drawPlayerCar`/pose/REGOLA BLOCCATA/D20 | cmd+exit, p95/p99/max, replay/hash identici, gate_t1/run_tests riportati | Dev 29/11 09:58 W2 faseSfarfallio hoist (renderer.cpp, statoLuce): cmake exit 0; smoke lv_02 exit 0 medio 0.593 max 2.853 ms replay 9/9 hash baseline; gate_t1 exit 0 "TUTTO OK" 6/6 gara 4/4 screenshot P1 OK. Misura Pi assente. |
| W1 doc tabella pad | @developer | @developer-junior | `pi/` fuori perimetro | tabella tasti in `pi/LEGGIMI.md`, ctest 27/27 | **DEFAULT:** `pi/` assente; non creare `pi/`. Competenza Andrea/Claude. |
| WJ2 review ogni passo W1-W4 | @developer-junior (`UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/`, `motore_nuovo/test/*.cpp`) | @developer (peer) / @capo verifica completezza | percorsi task jr | ricompila, prova dedicata, riga `REVIEW_V48.md`, exit/hash | Jr 29/11 10:03 WJ2 review faseSfarfallio: cmake exit 0; smoke lv_02 exit 0 medio 0.592 max 2.734 ms replay 9/9 hash baseline; run_tests exit 0 27/27 (129.88s). Nessun rilievo. |
| WJ3 RetroPie senza Pi | @developer-junior | @developer / @capo verifica | percorsi task jr | elenco in `REVIEW_V48.md`, no modifica `pi/` | **DEFAULT:** `pi/` assente; elenco bloccante, attendere Andrea/Claude. |
| WG1 vg3 unico exit 0 sul main | @grafico (`UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/Dipartimento Grafico/**`, `GRAFICA/**`, raw via `png_a_raw.py`) | @capo verifica handoff/catalogo/provenienza | percorsi grafici; no codice/livelli/tracciati | un solo script vg3, exit 0 sul main | **DEFAULT:** non toccare GRAFICA. D21 APERTA proposta: lv_03 skyline mancante; lv_05 skyline_bk fuori copertura. A) rinominare/ripristinare `skyline.png` B) aggiornare catalogo/dati. |
| WG2 conversione solo su PNG nuovo Andrea | @grafico | @capo verifica | come WG1 | nessuna azione se nessun PNG nuovo | Gf 29/11 07:25 WG2 lv_05_spray skyline convertita. Fermo salvo nuovi PNG Andrea. |

## Evidenze (handoff, non rieseguite dal capo)
- Dev 29/11 09:58 W2 faseSfarfallio hoist: cmake exit 0; smoke lv_02 exit 0 medio 0.593 max 2.853 ms replay 9/9 hash baseline; gate_t1 exit 0 "TUTTO OK" 6/6 gara 4/4 screenshot P1 OK.
- Jr 29/11 10:03 WJ2 review faseSfarfallio: cmake exit 0; smoke lv_02 exit 0 medio 0.592 max 2.734 ms replay 9/9 hash baseline; run_tests exit 0 27/27 (129.88s).
- Grafico 29/11 07:25 WG1/WG2: trama_scenari lv_05_spray exit 0; vg3 exit 1 (lv_03 SKYLINE-MANCA/residuo/fuori copertura; lv_05 skyline_bk fuori copertura); png_non_catalogati 0 raw_senza_catalogo 0.
- Gate capo: non rieseguito. STATUS_OFFICINA riga dev stale (28/11 20:35, ultimo report 09:58 non ancora riflesso).

## Blocchi / decisioni Andrea
- **D21 (proposta, APERTA, capo non può editare ANDREA_REVIEW.md):** lv_03 `skyline.png` mancante/fuori tracciamento git. DEFAULT A: nessun agente tocca GRAFICA; attendere Andrea. A) rinominare/ripristinare `skyline.png`. B) aggiornare catalogo/dati. vg3 segnala anche `lv_05_spray/skyline_bk.png` fuori copertura.
- **`pi/` assente:** W1/WJ3 bloccati. DEFAULT: non creare `pi/`; competenza Andrea/Claude.
- **Pi 400:** nessuna misura reale; gate V48 non chiudibile su criterio p99 Pi.
