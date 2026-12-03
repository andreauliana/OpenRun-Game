# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-03 (Turno 1 ora 0/12, @capo, riepilogo mattina). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, handoff ruoli, CP-001..008. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente). |
| Stato attività | Dev 03/12 19:22: W2 `drawLuceGalleria` LUT `colLuce[256]` output-identico; `gate_t1.sh` exit 0 GATE T1 TUTTO OK 6/6 gara 4/4 P1 OK; `run_tests.sh` exit 0 ctest 27/27 144.82s. Jr 03/12 19:40: WJ2 POSITIVO su `drawLuceGalleria` (1 nota non bloccante commento "copia"); `run_tests.sh` exit 0 ctest 27/27 139.10s; screen+smoke lv02 OK. Gf 03/12 19:18: WG2 fermo; `vg3_controllo.py` exit 0; skyline 6/6; oggetti 80/80; 0 conversioni. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Ultima: jr 03/12 19:40 WJ2 POSITIVO su dev `drawLuceGalleria` (output-identico per costruzione; byte-identità OLD-vs-NEW non fatta da jr per permesso git stash negato). Nessun CP chiudibile. |
| Build/test | Dev 03/12 19:22: gate_t1 exit 0 (6/6, gara 4/4, P1 OK), run_tests exit 0 ctest 27/27 144.82s. Jr 03/12 19:40: run_tests exit 0 ctest 27/27 139.10s, screen+smoke lv02 P1/replay OK. Gate non rieseguito dal capo. Pi 400 non verificato; 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (03/12 19:18, WG2 fermo; vg3 exit 0, skyline 6/6)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (03/12 19:22, W2 drawLuceGalleria; gate_t1 exit 0, ctest 27/27)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (03/12 19:40, WJ2 POSITIVO drawLuceGalleria; run_tests exit 0 ctest 27/27) + `REVIEW_V48.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (riga dev potenzialmente stantia; fare fede a ULTIMO_TURNO dev)

## Prossime azioni
1. @developer: prossimo passo W2 output-identico su funzione pesante (W3/W4 se opportuno), no-regressione Mac; aggiornare STATUS_OFFICINA; attendere misure Pi 400 di Andrea. Mai drawPlayerCar/pose/D20/REGOLA BLOCCATA. Revisore: @developer-junior.
2. @developer-junior: WJ2 review su prossimo passo dev; aggiornare riga STATUS_OFFICINA al prossimo turno. Revisore: @developer / @capo verifica.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea. Residui noti auto Andrea non toccati. Revisore: @capo verifica handoff.
4. @capo: monitorare V48; CP-002/003/004 restano APERTI senza review indipendente. D21 aggiornamento da registrare da Andrea/Claude.

## Blocchi / decisioni
- **D21-aggiornamento (DEFAULT A):** vg3 exit 0 e skyline 6/6. Residui noti auto Andrea restano. Capo non edita ANDREA_REVIEW; attendere conferma Andrea/Claude.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare `../pi/` solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.