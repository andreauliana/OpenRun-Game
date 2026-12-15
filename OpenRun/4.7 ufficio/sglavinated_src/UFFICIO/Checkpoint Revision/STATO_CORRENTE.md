# Stato corrente — OpenRun 4.7

> **Verifica Claude 13/12 sera (main 5e2e5cd, ciclo fermo per limite gratuito):** lavoro agenti 1-13/12 tutto tenuto. Build pulita, `ctest -j1` 28/28. Resa identica PROVATA: hash di 37.800 frame (6 livelli + gara, 90 s) uguali fra codice del 01/12 e di oggi, CRT compreso. `drawPlayerCar`/`drawHud` identici al 01/12. Paletti (`drawRoadsideMarkers`) ritoccati il 02-03/12 con micro-ottimizzazioni identiche: area chiusa, non ritoccarla piu'. Dettaglio e proposte di pulizia: `UFFICIO/archivio_per_claude/VERIFICA_AGENTI_13DIC.md` (per Andrea/Claude).
> **Senza prova nel repo (segnalati, non modificati):** W3 chiuso con un frame lv_02 da 22,66 ms (soglia 16,7, non ripetuto); W4 solo nel diario; `Test area/gate_t1.log` e' fuori da git.

> Scheda di avvio. Aggiornata: 2026-12-15 (Turno 5 ora 8/12, @capo coord conferma 2). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 B chiusa; D21/Q-WG1 DEFAULT non confermati), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA V48, SCAMBIO_RECENTE (CHK auto 1-3 15/12, non peer review), handoff grafico/officina/dev/jr, REGISTRO/CP. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps**. W1/W3/W4/WJ1/WJ2/WJ3/WG1 dichiarati fatti (W3/W4 senza prova ripetibile nel repo). W2 fermo senza misure Pi 400 reali. V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). Nessun altro CP chiudibile (manca gate+review indipendente). |
| Stato attività | T5 8/12 (coord conferma 2): 0 CP chiudibili (no gate+review indipendente registrati). Dev 14/12 09:04 post-merge V49: `gate_t1.sh` exit 0 (6/6, gara 4/4, replay IDENTICO, P1 OK); W2 fermo noPi. Jr 14/12 19:25 gate_t1 exit 0; WJ2 PR #154/#155 POS 0 bloccanti; nessun passo dev nuovo da revisionare. Gf 14/12 09:44 WG2 fermo, `vg3_controllo.py` exit 0. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. WJ2 copre fino a PR #155/HEAD a64a3f1 (POS 0 bloccanti). Nessun passo dev aperto non revisionato. |
| Build/test | Claude 13/12: ctest -j1 28/28, 37.800 frame identici al 01/12. Dev 09:04 gate_t1 exit 0. Jr 19:25 gate_t1 exit 0. CHK auto 15/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo. 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (14/12 09:44, WG2 fermo; vg3 exit 0)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (14/12 09:04, verifica post-merge V49; gate_t1 exit 0; W2 fermo no Pi)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `UFFICIO/out/developer-junior/REVIEW_V48.md` (14/12 19:25/19:10 WJ2 fino PR #155 POS 0 bloccanti)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (agg. 14/12, coerente)

## Prossime azioni
1. @developer: FERMO salvo misura Pi 400 Andrea (`../pi/`) o hotspot reale da `misura_pi` con prima/dopo; no micro-ottimizzazioni; no drawPlayerCar/pose.
2. @developer-junior: WJ2 solo su prossimo passo dev se/quando esce.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea; converti one-off non toccati (DEFAULT B).
4. @capo: nessun CP chiudibile; aprire/chiudere CP solo con gate+review indipendente registrata.

## Blocchi / decisioni
- **D20 (RISPOSTA DI ANDREA B, 27/11):** ottimizzazioni drawPlayerCar tenute; drawPlayerCar/pose restano REGOLA BLOCCATA.
- **D21 (DEFAULT A, non confermato Andrea):** residui vg3. Capo non edita ANDREA_REVIEW. Proseguire con DEFAULT A.
- **Q-V48-WG1 (DEFAULT B, da trascrivere in ANDREA_REVIEW da Andrea/Claude):** 2 `vg3_converti_*` one-off. Lasciare fermi. Proseguire.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac + misura_pi. W2 fermo.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.