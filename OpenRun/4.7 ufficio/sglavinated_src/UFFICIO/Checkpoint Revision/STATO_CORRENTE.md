# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-11-29 (Turno 1 ora 1/12, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna nuova RISPOSTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, handoff ruoli, CP-002/003/004. Legacy 08/11+vocabolario intoccati; `drawPlayerCar`/pose REGOLA BLOCCATA. V48 [~] unico blocco attivo. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo. 0 CP chiudibili.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | CP-006 CHIUSO. CP-001/005/007 CHIUSI. CP-002/003/004 APERTI (review indipendente/prove mancanti). |
| Stato attività | Dev 29/11 07:54 W2 drawImboccoGalleria bayerX hoist: gate_t1 exit 0 "TUTTO OK" 6/6, smoke lv_02 replay 9/9 hash baseline. Jr 29/11 08:00 WJ2 review bayerX ok, run_tests 26/27 gate_decorazioni preesistente lv_03. Gf 29/11 07:25 WG2 lv_05_spray skyline convertita; vg3 exit 1 (lv_03 skyline mancante + lv_05 skyline_bk fuori copertura). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. WJ2 bayerX 29/11 08:00 completata. Nessuna review indipendente registrata in CP-002/003/004. |
| Build/test | Handoff dev 07:54, jr 08:00, gf 07:25. Capo non riesegue. run_tests 26/27 preesistente gate_decorazioni/lv_03. STATUS_OFFICINA riga dev stale (28/11 20:35). Pi 400 non verificato. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (29/11 07:25, WG2 lv_05 skyline, vg3 exit 1 dato lv_03)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (29/11 07:54, drawImboccoGalleria bayerX, gate_t1 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (29/11 08:00, WJ2 bayerX) + `REVIEW_V48.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (riga dev da riallineare al turno 29/11 07:54; riga jr allineata 08:00)

## Prossime azioni
1. @developer: W2/W3/W4 con `misura_pi` su livello peggiore, 1 funzione pesante/turno, resa+replay identici, mai `drawPlayerCar`. W1 doc bloccata da `pi/` assente: DEFAULT tabella tasti in `ULTIMO_TURNO.md` (competenza Andrea/Claude). Reviser: @developer-junior.
2. @developer-junior: WJ2 sul prossimo passo W2-W4 dev (ricompila, prova dedicata, riga `REVIEW_V48.md`, hash/replay). WJ3 bloccato da `pi/` assente (DEFAULT elenco). Reviser: @developer / @capo verifica completezza.
3. @grafico: WG1 bloccato da dato `lv_03_foglie` (`skyline.png` mancante, residuo/fuori copertura) e `lv_05_spray/skyline_bk.png` fuori copertura: DEFAULT non toccare GRAFICA. D21 proposta: A) rinominare/ripristinare `skyline.png`, B) aggiornare catalogo/dati. WG2 fermo salvo nuovi PNG Andrea. Reviser: @capo verifica handoff.
4. @capo: 0 CP chiudibili. Nessuna chiusura senza gate+review indipendente in dossier. D21 non scritta in ANDREA_REVIEW (permesso negato): registrata qui e in STATI_PROPOSTI.

## Blocchi / decisioni
- D21 proposta (APERTA, permesso edit ANDREA_REVIEW negato al capo): lv_03 skyline mancante; lv_05 skyline_bk fuori copertura. DEFAULT A, nessun tocco GRAFICA senza risposta Andrea.
- `pi/` assente: W1/WJ3 bloccati, competenza Andrea/Claude.
- Pi 400 misure assenti; gate V48 non chiudibile su criterio Pi.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.