# STATI PROPOSTI — @capo (Turno 3, ora 4/12, 2026-11-30)

Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna nuova RISPOSTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, STATO_CORRENTE, REGISTRO, handoff dev/jr/grafico, STATUS_OFFICINA. Gate non rieseguito dal capo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. 60 Hz solo.

## Tappa attiva / Gate
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). Gate V48 non chiuso: CP-008 BLOCCATO (difetto resa giunto lap); nessuna misura Pi 400; W1/WJ3 bloccati da `pi/` assente; WG1 bloccato da D21. Criteri gate: W1 mappa pad runner/core+ctest 27/27; W2 p99<=12ms su Pi (intanto no regressione Mac); W3 soak 6 livelli nessun frame>16,7ms; W4 caricamenti misurati.

## Checkpoint (stati proposti)
| CP | Stato | Proposta | Condizione |
|---|---|---|---|
| CP-001 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-002 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-003 | APERTO | APERTO | Review indipendente e prova CTest richiesta nel dossier. |
| CP-004 | APERTO | APERTO | Nessuna review indipendente registrata nel dossier. |
| CP-005 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-006 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-007 | CHIUSO | CHIUSO | Nessuna riapertura. |
| CP-008 | BLOCCATO | BLOCCATO | Correzione dev wrap giunto lap + nuova review jr positiva + prova giunto registrata. |

0 CP chiudibili.

## Deleghe V48 (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi scrivibili | Criteri completamento | Stato/Blocco |
|---|---|---|---|---|---|
| **CP-008 fix W2 drawRoad giunto lap** | @developer (`UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/`, `motore_nuovo/src/render/renderer.cpp`) | @developer-junior | percorsi task dev; mai `drawPlayerCar`/pose/REGOLA BLOCCATA/D20 | wrap `0->nSeg-1` corretto per nSeg non multipli 60/12/3; resa/replay identici; prova che copra giunto; gate_t1 o prova equivalente con exit/log | **BLOCCANTE.** Jr 11:52 NEGATIVA: lv_01/02/03/04/06 slittano 20/8/2 seg al giunto (lv_05 ok). |
| W2/W3/W4 perf+caricamento 60 fps (dopo CP-008) | @developer | @developer-junior | percorsi task dev; mai `drawPlayerCar`/pose/REGOLA BLOCCATA/D20 | cmd+exit, p95/p99/max, replay/hash identici, gate_t1/run_tests riportati | Sospeso fino a chiusura CP-008. Poi `misura_pi` livello peggiore. |
| W1 doc tabella pad runner/core | @developer | @developer-junior | `UFFICIO/out/developer/`; `pi/` fuori perimetro | tabella tasti in `ULTIMO_TURNO.md` (DEFAULT finché `pi/` assente), ctest 27/27 | **DEFAULT:** `pi/` assente; non creare `pi/`. Competenza Andrea/Claude. |
| WJ2 nuova review CP-008 + review passi W2-W4 | @developer-junior (`UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/`, `motore_nuovo/test/*.cpp`) | @developer (peer) / @capo verifica | percorsi task jr | ricompila, prova dedicata che copra giunto lap, riga `REVIEW_V48.md`, exit/hash | In attesa correzione dev CP-008. |
| WJ3 RetroPie senza Pi | @developer-junior | @developer / @capo verifica | percorsi task jr; no modifica `pi/` | elenco in `REVIEW_V48.md`, no modifica `pi/` | **DEFAULT:** `pi/` assente; attendere Andrea/Claude. |
| WG1 vg3 unico exit 0 sul main | @grafico (`UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/Dipartimento Grafico/**`, `GRAFICA/**`, raw via `png_a_raw.py`) | @capo verifica handoff/catalogo/provenienza | percorsi grafici; no codice/livelli/tracciati | un solo script vg3, exit 0 sul main | **DEFAULT:** non toccare GRAFICA. D21 APERTA: lv_03 `skyline_og.png`, lv_05 `skyline_bk.png` fuori copertura. A) rinominare/ripristinare. B) aggiornare catalogo/dati. |
| WG2 conversione solo su PNG nuovo Andrea | @grafico | @capo verifica | come WG1 | nessuna azione se nessun PNG nuovo | Invariato 30/11 10:29: WG2 fermo. |

## Evidenze (handoff, non rieseguite dal capo)
- Dev 30/11 11:46 W2 drawRoad resti modulo: cmake exit 0; smoke lv_02 exit 0 medio 0.596 max 2.766ms replay 2x IDENTICO frameHash 9/9 baseline; gate_t1 exit 0 "TUTTO OK" 6/6 gara 4/4 SCREENSHOT P1 OK. Log: `UFFICIO/Officina/Test area/gate_t1.log`.
- Jr 30/11 11:52 WJ2 **NEGATIVA** CP-008: giunto `0->nSeg-1` errato se nSeg non multiplo mod (lv_01 4540,lv_02 5200,lv_03 5240,lv_04 4840,lv_06 4840; lv_05 5640 ok), slittamento 20/8/2 seg. Prove jr: cmake exit 0; smoke lv_02 exit 0; gara lv_01 exit 0 4 gare baseline replay IDENTICO; run_tests exit 0 27/27 (131.39s). Prove non coprono giunto.
- Grafico 30/11 10:29 WG1: vg3 exit 1 (2 PNG fuori copertura lv_03/lv_05; oggetti 80/80, skyline 6/6 allineati). png_non_catalogati exit 0, raw_senza_catalogo exit 0. WG2 fermo.
- Gate capo: non rieseguito.

## Blocchi / decisioni Andrea
- **CP-008 BLOCCATO (tecnico):** correzione dev + review jr indipendente richiesta; nessuna decisione Andrea.
- **D21 (APERTA, proposta, capo non può editare ANDREA_REVIEW.md):** lv_03 `skyline_og.png`, lv_05 `skyline_bk.png` fuori copertura vg3. DEFAULT A: nessun agente tocca GRAFICA. A) rinominare/ripristinare `skyline.png`. B) aggiornare catalogo/dati.
- **`pi/` assente:** W1/WJ3 bloccati. DEFAULT: non creare `pi/`; competenza Andrea/Claude.
- **Pi 400:** nessuna misura reale; gate V48 non chiudibile su criterio p99 Pi.