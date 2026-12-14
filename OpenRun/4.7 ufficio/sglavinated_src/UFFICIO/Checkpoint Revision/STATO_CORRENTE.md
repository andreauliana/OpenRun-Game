# Stato corrente — OpenRun 4.7

> **Verifica Claude 13/12 sera (main 5e2e5cd, ciclo fermo per limite gratuito):** lavoro agenti 1-13/12 tutto tenuto. Build pulita, `ctest -j1` 28/28. Resa identica PROVATA: hash di 37.800 frame (6 livelli + gara, 90 s) uguali fra codice del 01/12 e di oggi, CRT compreso. `drawPlayerCar`/`drawHud` identici al 01/12. Paletti (`drawRoadsideMarkers`) ritoccati il 02-03/12 con micro-ottimizzazioni identiche: area chiusa, non ritoccarla piu'. Dettaglio e proposte di pulizia: `UFFICIO/archivio_per_claude/VERIFICA_AGENTI_13DIC.md` (per Andrea/Claude).
> **Senza prova nel repo (segnalati, non modificati):** W3 chiuso con un frame lv_02 da 22,66 ms (soglia 16,7, non ripetuto); W4 solo nel diario; `Test area/gate_t1.log` e' fuori da git.

> Scheda di avvio. Aggiornata: 2026-12-14 (Turno 1 ora 0/12, @capo coord). Fonti lette: TAPPE, ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA (V48 [~]), SCAMBIO_RECENTE (CHK auto 1-3 13/12, non peer review), handoff ruoli, STATO_CORRENTE/REGISTRO/CP-002-004. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps**. W1/W3/W4/WJ1/WJ3/WG1 dichiarati fatti (W3/W4 senza prova ripetibile nel repo). W2 fermo senza misure Pi 400 reali. V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). |
| Stato attività | T1 0/12 (coord): 0 CP chiudibili. Dev 14/12 09:04 post-merge V49 no-code: `gate_t1.sh` exit 0 (6/6, gara 4/4, replay IDENTICO, P1 OK). Jr 14/12 09:36 WJ2 PR #154 (HEAD 9a17f0c) POS 0 bloccanti (smoke lv_03/lv_05 exit 0, replay IDENTICO); gate_t1 non rieseguito su HEAD 9a17f0c. Gf 14/12 09:39 WG2 fermo, `vg3_controllo.py` exit 0. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr 09:36 WJ2 POS copre PR #154; nessun passo dev aperto non revisionato. Nota jr: gate_t1/gate visivo menu-LOADING su HEAD 9a17f0c resta al developer. |
| Build/test | **Claude 13/12: ctest -j1 28/28, 37.800 frame identici al 01/12.** Dev 09:04 gate_t1 exit 0 (log `UFFICIO/Officina/Test area/gate_t1.log`, fuori git). Jr 09:36 prova_gate smoke lv_03/lv_05 exit 0. Gf vg3 exit 0. CHK auto 13/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo. 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (14/12 09:39, WG2 fermo; vg3 exit 0)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (14/12 09:04, verifica post-merge V49; gate_t1 exit 0; W2 fermo no Pi)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `UFFICIO/out/developer-junior/REVIEW_V48.md` (14/12 09:36 WJ2 PR #154 POS 0 bloccanti)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (agg. 14/12, coerente)

## Prossime azioni
1. @developer: FERMO salvo misura Pi 400 Andrea (`../pi/`) o hotspot reale da `misura_pi` con prima/dopo; no micro-ottimizzazioni. Se serve, gate_t1 su HEAD 9a17f0c.
2. @developer-junior: WJ2 solo su prossimo passo dev se/quando esce.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea; converti one-off non toccati (DEFAULT B).
4. @capo: nessun CP chiudibile; aprire/chiudere CP solo con gate+review indipendente registrata.

## Blocchi / decisioni
- **D21 (DEFAULT A, non confermato Andrea):** residui vg3 auto Andrea. Capo non edita ANDREA_REVIEW.
- **Q-V48-WG1 (da trascrivere in ANDREA_REVIEW da Andrea/Claude):** 2 `vg3_converti_*` one-off. DEFAULT B: lasciare fermi. Proseguire.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac + misura_pi. W2 fermo.
- **`../pi/` fuori sglavinated_src/`:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.
