# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-11-30 (Turno 3 ora 4/12, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna nuova RISPOSTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, handoff ruoli, CP-002/003/004/008. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo. 0 CP chiudibili.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 APERTO/BLOCCATO** (W2 resti modulo drawRoad, review jr NEGATIVA). CP-006 CHIUSO. CP-001/005/007 CHIUSI. CP-002/003/004 APERTI (review indipendente/prove mancanti). |
| Stato attività | Dev 30/11 11:46 W2 drawRoad resti modulo `%60/12/3`, gate_t1 exit 0 "TUTTO OK" 6/6. Jr 30/11 11:52 WJ2 **NEGATIVA**: giunto `0->nSeg-1` errato se nSeg non multiplo mod (lv_01/02/03/04/06; lv_05 ok), piloni/pile/luci slittano 20/8/2 seg; smoke/gara/run_tests 27/27 ok ma non coprono giunto. Gf 30/11 10:29 WG1 vg3 exit 1 (2 PNG fuori copertura), WG2 fermo. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. WJ2 30/11 11:52 NEGATIVA su dev 11:46 (CP-008): correzione dev + nuova review jr richiesta. |
| Build/test | Handoff dev 11:46, jr 11:52, gf 10:29. Capo non riesegue. Jr run_tests 27/27. Gate_t1 dev exit 0 ma non copre giunto lap. Pi 400 non verificato. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (30/11 10:29, WG1 vg3 exit 1 2 PNG fuori copertura; WG2 fermo)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (30/11 11:46, W2 drawRoad resti modulo; gate_t1 exit 0; review jr NEGATIVA)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (30/11 11:52, WJ2 NEGATIVA giunto lap; run_tests 27/27) + `REVIEW_V48.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (più vecchio; fare fede a ULTIMO_TURNO)

## Prossime azioni
1. @developer: **priorità** correggere CP-008 (wrap giunto `0->nSeg-1` in drawRoad, nSeg%60/12/3), resa/replay identici, prova che copra giunto, poi continuare W2/W3/W4. Mai `drawPlayerCar`/pose/REGOLA BLOCCATA/D20. W1 doc bloccata da `pi/` assente (DEFAULT tabella in `ULTIMO_TURNO.md`). Reviser: @developer-junior.
2. @developer-junior: nuova WJ2 su correzione CP-008 (prova giunto lap, ricompila, riga `REVIEW_V48.md`, hash/replay). WJ3 bloccato da `pi/` assente (DEFAULT elenco). Reviser: @developer / @capo verifica.
3. @grafico: WG1 bloccato da D21 (lv_03 `skyline_og.png`, lv_05 `skyline_bk.png` fuori copertura), DEFAULT nessun tocco GRAFICA. WG2 fermo salvo nuovi PNG Andrea. Reviser: @capo verifica handoff.
4. @capo: 0 CP chiudibili. CP-008 resta BLOCCATO finché correzione + review indipendente positiva registrate. D21 non scritta in ANDREA_REVIEW (permesso capo): serve Andrea/Claude.

## Blocchi / decisioni
- **CP-008 BLOCCATO:** W2 drawRoad resti modulo, giunto lap errato su 5/6 livelli (nSeg non multipli 60/12/3). Correzione dev + nuova review jr richiesta.
- **D21 (APERTA, proposta):** lv_03/lv_05 PNG skyline fuori copertura; DEFAULT A nessun tocco GRAFICA. A) rinominare/ripristinare. B) aggiornare catalogo/dati.
- `pi/` assente: W1/WJ3 bloccati, competenza Andrea/Claude.
- Pi 400 misure assenti; gate V48 non chiudibile su criterio Pi.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.