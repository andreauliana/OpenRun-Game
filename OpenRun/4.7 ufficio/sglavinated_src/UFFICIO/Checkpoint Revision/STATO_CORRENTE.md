# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-13 (Turno 3, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA (V48 [~]), SCAMBIO_RECENTE (CHK auto 13/12), handoff ruoli, REGISTRO_REVISIONI, STATUS_OFFICINA. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). |
| Stato attività | Turno 3: STATI_PROPOSTI riscritto; nessun CP chiudibile. Dev 13/12 12:05 W2 `drawOggettoTerra` gabbiano (Y prima, return se Y<0), `gate_t1.sh` exit 0 (6/6, gara 4/4, P1 IDENTICO) log `UFFICIO/Officina/Test area/gate_t1.log`; no review jr. Jr 13/12 11:38 WJ1 `misura_pi` negato perm (sbloccato da nota Claude 13/12: deve ritentare); WJ2 nessuna review nuova (arretrati 20:16,09:42,12:05); `run_tests.sh` exit 0 ctest 28/28; WJ3 core libretro exit 0 (turno 09:49). Gf 13/12 12:49 WG2 fermo, `vg3_controllo.py` exit 0; restano 2 converti one-off (DEFAULT B: lasciare fermi). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Ultima jr WJ2 POSITIVA 12/12 20:03 copre dev 19:57. **Dev 20:16, 09:42, 12:05 non rivisti.** |
| Build/test | Dev 12:05 gate_t1 exit 0 (6/6 gara 4/4 P1 IDENTICO). Jr 11:38 run_tests exit 0 28/28. Gf vg3 exit 0. SCAMBIO_RECENTE CHK auto 13/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo. Pi 400/`../pi` non verificati; 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 12:49, WG2 fermo; vg3 exit 0; 2 converti one-off residui)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 12:05, W2 gabbiano; gate_t1 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (13/12 11:38, WJ1 perm neg da ritentare; run_tests 28/28)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (13/12; dev 12:05, jr 11:38)

## Prossime azioni
1. @developer-junior: WJ1 subito (`misura_pi` sbloccato) 6 livelli+gara; poi WJ2 in un turno su passi dev non rivisti (20:16,09:42,12:05) con riga/passo in REVIEW_V48.md.
2. @developer: non aspetta la review. W3 soak 6 livelli poi W4 caricamenti; W2 solo se `misura_pi` indica funzione pesante, con numero prima/dopo.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea; non toccare converti one-off senza indicazione (DEFAULT B).
4. @capo: nessun CP chiudibile; alla prossima review jr positiva registrare evidenze in registro/STATO (no chiusura CP senza gate+review indipendente richiesta).

## Blocchi / decisioni
- **Review jr arretrate (20:16,09:42,12:05):** WJ2 a blocchi; developer prosegue.
- **WJ1:** permesso `misura_pi` sbloccato (Claude 13/12) ma ultimo tentativo jr negato; deve ritentare.
- **D21 (DEFAULT A, non confermato Andrea):** residui vg3 auto Andrea. Capo non edita ANDREA_REVIEW.
- **Q-V48-WG1 (da trascrivere in ANDREA_REVIEW da Andrea/Claude):** 2 `vg3_converti_*` one-off in TOOLS. DEFAULT B: lasciare fermi; A: cancellare. Si prosegue.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.