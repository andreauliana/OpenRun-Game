# CP-008 — V48 W2 resti modulo drawRoad: giunto lap

| Campo | Valore |
|---|---|
| Stato | BLOCCATO |
| Aperto / ultima modifica | 2026-11-30 / 2026-11-30 |
| Ambito e criteri di completamento | Correggere difetto rendering W2 in `Renderer::drawRoad` (resti incrementali su `lontano.index % 60/12/3`): al giunto `0->nSeg-1` il decremento modulare è errato se `nSeg` non multiplo del modulo. Criteri: resa identica al baseline pre-W2 su giunto lap (piloni/pile/luci), replay/hash invariati, gate_t1 exit 0, review indipendente @developer-junior positiva, nessun tocco a drawPlayerCar/pose/REGOLA BLOCCATA/D20/costanti gameplay. |
| Responsabile | @developer |
| Revisore indipendente | @developer-junior (diverso dall'autore) |
| Percorsi autorizzati | `motore_nuovo/src/render/renderer.cpp`, `UFFICIO/out/developer/`, `UFFICIO/out/developer-junior/`, `UFFICIO/Officina/Test area/` (log generati) |
| Decisioni richieste ad Andrea | Nessuna |
| Handoff Designer (se grafica coinvolta) | non applicabile |
| Handoff Officina (se codice/build/test coinvolti) | [STATUS_OFFICINA.md](../Officina/STATUS_OFFICINA.md) (più vecchio; fare fede a handoff ULTIMO_TURNO) |

## Sintesi

- Obiettivo: ottimizzazione W2 drawRoad (sostituire 3 `%` per segmento con resti incrementali).
- Esito corrente: REVIEW NEGATIVA @developer-junior 30/11 11:52. Difetto di resa al giunto di fine giro.
- Blocco / prossimo passo: @developer corregge il wrap al giunto `0->nSeg-1` (o ricalcolo sicuro) mantenendo resa/replay identici; @developer-junior riesegue WJ2 con prova che copra il giunto.

## Modifiche

| Percorso/file | Scopo | Autore |
|---|---|---|
| `motore_nuovo/src/render/renderer.cpp` | W2 resti incrementali `(index%60/12/3)` in drawRoad | @developer (turno 11:46) |

## Prove

| Data | Comando/verifica | Exit code/esito | Misura essenziale | Log o evidenza |
|---|---|---|---|---|
| 2026-11-30 | `cmake --build UFFICIO/Officina/build --target prova_gate` (dev 11:46) | exit 0 | build ok | [ULTIMO_TURNO dev](../out/developer/ULTIMO_TURNO.md) |
| 2026-11-30 | `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/dev_20261130_1146_resti_modulo_smoke" lv_02_atomico smoke` | exit 0 GATE OK | 500fr medio 0.596 max 2.766ms, replay 2x IDENTICO, frameHash 9/9 baseline lv_02 | [ULTIMO_TURNO dev](../out/developer/ULTIMO_TURNO.md) |
| 2026-11-30 | `sh UFFICIO/Officina/TOOL/gate_t1.sh` (dev 11:46) | exit 0 "GATE T1: TUTTO OK" | GATE PERCORSO 6/6, gara 4/4 replay IDENTICO, SCREENSHOT P1 OK, smoke max 3.960ms | [gate_t1.log](../Officina/Test%20area/gate_t1.log) |
| 2026-11-30 | `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_resti_modulo_3011_1152_smoke" lv_02_atomico smoke` (jr) | exit 0 GATE OK | 500fr medio 0.598 max 2.804ms, replay IDENTICO, 9 frameHash baseline | [ULTIMO_TURNO jr](../out/developer-junior/ULTIMO_TURNO.md) |
| 2026-11-30 | `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_resti_modulo_3011_1152_gara" lv_01_neon gara` (jr) | exit 0 GATE GARA OK | 4 gare SS/SD/DS/DD baseline, replay IDENTICO | [ULTIMO_TURNO jr](../out/developer-junior/ULTIMO_TURNO.md) |
| 2026-11-30 | `sh UFFICIO/Officina/TOOL/run_tests.sh` (jr 11:52) | exit 0 | 27/27 (131.39s) | [ULTIMO_TURNO jr](../out/developer-junior/ULTIMO_TURNO.md) |

Nota: le prove eseguite non coprono il giunto di fine giro (wrap `0->nSeg-1`). Il difetto è rilevato da review codice/nSeg.

## Review indipendente

- Revisore: @developer-junior
- File/diff esaminati: `motore_nuovo/src/render/renderer.cpp` drawRoad (resti incrementali `%60/12/3`); verifica nSeg da tratti; giunto attraversato ogni tappa (`game.cpp:2693,3148`).
- Esito: NEGATIVA
- Rilievi e correzioni richieste: per decremento normale equivalenza ok; al giunto `0->nSeg-1` il `-1` modulare è errato se `nSeg` non multiplo del modulo. nSeg: lv_01 4540, lv_02 5200, lv_03 5240, lv_04 4840, lv_06 4840 non multipli (lv_05 5640 ok). Piloni/pile/luci slittano 20/8/2 segmenti in coda di giro. Correggere wrap mantenendo resa/replay identici; nuova review jr con prova che copra giunto.
- Nuova review dopo correzione: IN ATTESA
- Status di reparto consultati (se applicabile): handoff dev 11:46, jr 11:52.
- Handoff Designer verificato: non applicabile.
- Handoff Officina verificato: STATUS_OFFICINA più vecchio (dev 09:59/jr 11:52 riga jr presente); prove da ULTIMO_TURNO.

## Decisione di Andrea

- Stato: NON RICHIESTA
- Decisione e data: n/d

## Eventi

- `2026-11-30` — apertura: T3(4/12) @capo. Responsabile @developer, revisore @developer-junior. Rilievo WJ2 NEGATIVA su giunto lap drawRoad; correzione e nuova review richieste.

## Chiusura

- Esito finale:
- Evidenze/review completate:
- Decisione di Andrea o motivazione per cui non è richiesta: non richiesta (difetto tecnico interno V48 W2).
- Chiuso da Capo il `YYYY-MM-DD`: