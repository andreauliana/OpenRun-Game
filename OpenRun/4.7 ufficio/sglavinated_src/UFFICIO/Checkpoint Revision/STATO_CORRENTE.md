# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-04 (Turno 1 ora 0/12, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 CHIUSA B, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA, SCAMBIO_RECENTE, handoff ruoli, CP-001..008. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito, lavoro resta. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente). |
| Stato attività | Dev 03/12 19:22: W2 `drawLuceGalleria` LUT output-identico; `gate_t1.sh` exit 0 GATE T1 TUTTO OK 6/6 gara 4/4 P1 OK; `run_tests.sh` exit 0 ctest 27/27 144.82s. Jr 03/12 19:40: WJ2 POSITIVO su `drawLuceGalleria` (1 nota non bloccante commento "copia"); `run_tests.sh` exit 0 ctest 27/27 139.10s; screen+smoke lv02 OK. Gf 03/12 19:18: WG2 fermo; `vg3_controllo.py` exit 0; skyline 6/6; oggetti 80/80; 0 conversioni. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Ultima: jr 03/12 19:40 WJ2 POSITIVO su dev `drawLuceGalleria`. Nessun CP chiudibile (CP-002/003/004 senza review indipendente). |
| Build/test | Dev 03/12 19:22: gate_t1 exit 0 (6/6, gara 4/4, P1 OK), run_tests exit 0 ctest 27/27. Jr 03/12 19:40: run_tests exit 0 ctest 27/27, screen+smoke lv02 OK replay IDENTICO. Gate non rieseguito dal capo. Pi 400 non verificato; 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff

- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (03/12 19:18, WG2 fermo; vg3 exit 0, skyline 6/6)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (03/12 19:22, W2 drawLuceGalleria; gate_t1 exit 0, ctest 27/27)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (03/12 19:40, WJ2 POSITIVO drawLuceGalleria; run_tests exit 0 ctest 27/27) + `REVIEW_V48.md`
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (può essere stantia; fare fede a ULTIMO_TURNO dev/jr)

## Prossime azioni

1. @developer: prossimo passo W2 output-identico su funzione pesante (no-regressione Mac); W3/W4 se opportuno. Aggiornare STATUS_OFFICINA. Attendere misure Pi 400 Andrea. Mai drawPlayerCar/pose/D20/REGOLA BLOCCATA. Revisore: @developer-junior.
2. @developer-junior: WJ2 review indipendente sul prossimo passo dev; aggiornare REVIEW_V48.md e riga STATUS_OFFICINA. Revisore: @developer / verifica @capo.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea. Residui noti auto Andrea non toccati. Revisore: verifica @capo.
4. @capo: monitorare V48; CP-002/003/004 restano APERTI senza review indipendente. Nessuna chiusura CP senza gate+review indipendente registrata.

## Blocchi / decisioni

- **D21-aggiornamento (DEFAULT A):** vg3 exit 0 e skyline 6/6. Residui noti auto Andrea restano. Capo non edita ANDREA_REVIEW; attende conferma Andrea/Claude.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.