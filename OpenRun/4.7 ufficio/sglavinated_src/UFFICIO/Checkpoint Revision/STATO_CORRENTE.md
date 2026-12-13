# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-13 (Turno 2, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA (V48 [~]), SCAMBIO_RECENTE, handoff ruoli, REGISTRO_REVISIONI, STATUS_OFFICINA. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). |
| Stato attività | Turno 2: `STATI_PROPOSTI.md` riscritto; nessun CP chiudibile (no gate+review indipendente su CP aperti). Dev 13/12 09:42 W2 hoist in `drawSegmentTrapezoid` (`renderer.cpp`), gate_t1 exit 0 (6/6 gara 4/4 P1 IDENTICO), nessuna review jr. Jr 13/12 09:49 WJ1 `misura_pi` permesso negato; WJ2 nessuna nuova review su 09:42; WJ3 core libretro `cmake --build ... --target sglavinated_libretro` exit 0, check `../pi` ok (nota commento stale 4.5). Gf 13/12 10:07 WG2 fermo, `vg3_controllo.py` exit 0. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Ultima jr WJ2 POSITIVA 12/12 20:03 copre dev 19:57. **Dev 20:16 e 09:42 non ancora rivisti.** |
| Build/test | Dev 09:42 gate_t1 exit 0; jr 09:49 libretro build exit 0 (no gate/run_tests). Gf vg3 exit 0. STATUS_OFFICINA drift riga dev (stale 20:16). Gate non rieseguito dal capo. Pi 400/`../pi` non verificati; 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 10:07, WG2 fermo; vg3 exit 0)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 09:42, W2 hoist doppia/singola; gate_t1 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (13/12 09:49, WJ1 perm neg; WJ3 core exit 0)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (jr 09:49; dev riga stale 20:16)

## Prossime azioni
1. @developer-junior: **priorità** WJ2 review indipendente dev 09:42 (coprire anche eventuale gap 20:16). WJ1 solo se permesso `misura_pi` sbloccato.
2. @developer: dopo WJ2 POS su 09:42, prossimo W2 output-identico (1/turno, no drawPlayerCar/pose/D20/REGOLA BLOCCATA); aggiornare STATUS_OFFICINA/ULTIMO_TURNO.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea.
4. @capo: nessun CP chiudibile ora; aggiornare registro/dossier solo se arrivano gate+review indipendenti.

## Blocchi / decisioni
- Dev 09:42 senza review jr (WJ2 dovuta).
- WJ1 bloccato (permesso). DEFAULT: WJ2/W2 su gate/run_tests.
- D21 DEFAULT A (non confermato Andrea); capo non modifica ANDREA_REVIEW.
- Pi 400 misure assenti. DEFAULT: no-regressione Mac.

## Blocchi / decisioni
- **Dev 09:42 senza review jr:** review dovuta (WJ2). Dev 20:16 anche non rivisto nel registro precedente.
- **WJ1 bloccato (permesso harness `misura_pi`):** misura riferimento Pi/Mac non aggiornata. DEFAULT: procedere con WJ2/W2 su evidenza gate/run_tests.
- **D21 (DEFAULT A, non confermato Andrea):** vg3 exit 0; residui noti auto Andrea restano. Capo non edita ANDREA_REVIEW.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.