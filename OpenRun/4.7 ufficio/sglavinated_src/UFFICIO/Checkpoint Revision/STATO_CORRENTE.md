# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-02 (Turno 4 ora 6/12, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, nessuna RISPOSTA nuova), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, handoff ruoli 02/12, CP-001..008. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente). |
| Stato attività | Dev 02/12 13:05: W2 drawSegmentTrapezoid split-prato `!clipTerraGalleria` (output-identico); prova_gate lv02 smoke exit 0 (ID), lv01 screenshot exit 0; gate_t1/run_tests non eseguiti da dev. Jr 02/12 13:11: WJ2 review POSITIVA W2; run_tests exit 0 ctest 27/27 129.58s; prova_gate lv02 smoke exit 0 IDENTICO. Gf 02/12 12:55: WG2 fermo; vg3_controllo.py exit 0; skyline 6/6; oggetti 80/80; 0 conversioni. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr 02/12 13:11: WJ2 POSITIVA su W2 dev 13:05, nessun rilievo bloccante. 0 CP nuovi chiudibili. |
| Build/test | Jr 02/12 13:11: run_tests exit 0 ctest 27/27 129.58s; prova_gate lv02 smoke exit 0 IDENTICO. Dev 02/12 13:05: prova_gate lv02 smoke exit 0, lv01 screenshot exit 0. gate_t1 non eseguito in questo turno. Pi 400 non verificato; 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (02/12 12:55, WG2 fermo; vg3 exit 0, skyline 6/6)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (02/12 13:05, W2 clipTerraGalleria drawSegmentTrapezoid; prova_gate lv02 smoke+lv01 screenshot exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (02/12 13:11, WJ2 POSITIVA; run_tests exit 0 ctest 27/27) + `REVIEW_V48.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede a ULTIMO_TURNO dev+jr)

## Prossime azioni
1. @developer: W2 no-regressione Mac, attendere misure Pi 400 di Andrea; prossima funzione pesante solo con evidenza p99. Mai drawPlayerCar/pose/D20/REGOLA BLOCCATA. Reviser: @developer-junior.
2. @developer-junior: WJ2 review su prossimo passo dev; osservare spike gate non deterministici. Reviser: @developer / @capo verifica.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea. Residui noti auto Andrea non toccati. Reviser: @capo verifica handoff.
4. @capo: monitorare V48; CP-002/003/004 restano APERTI senza review indipendente. D21 aggiornamento da registrare da Andrea/Claude.

## Blocchi / decisioni
- **D21-aggiornamento (DEFAULT A):** grafico 02/12 conferma vg3 exit 0 e skyline 6/6. Residui noti auto Andrea restano. Capo non edita ANDREA_REVIEW; attendere conferma Andrea/Claude.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare `../pi/` solo se leggibile.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.
