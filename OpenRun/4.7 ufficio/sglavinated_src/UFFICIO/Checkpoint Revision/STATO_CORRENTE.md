# Stato corrente — OpenRun 4.7

> Scheda di avvio. Aggiornata: 2026-12-13 (Turno 1, ora 1/12, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., D20 B chiusa, §7 nessuna APERTA), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA (V48 [~]), SCAMBIO_RECENTE (CHK auto 13/12), handoff ruoli, REGISTRO_REVISIONI. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. V48 [~]. 60 Hz solo. CHK SCAMBIO_RECENTE = controlli auto, non peer review. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-001/005/006/007 CHIUSI. CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). |
| Stato attività | T1: 0 CP chiudibili. Dev 14:25 W2 hoist `scalaSprite` drawOggettoTerra (faro, output-identico) + `misura_pi` prima/dopo exit 0; `run_tests.sh` exit 0 (ctest 28/28); `gate_t1.sh` exit 0 (6/6, gara 4/4, P1 IDENTICO) log `UFFICIO/Officina/Test area/gate_t1.log`. Jr 14:41 WJ2 review dev 14:25 POSITIVA 0 bloccanti (run_tests 28/28, prova_gate screenshot exit 0); WJ1 misura_pi FATTO 13/12 13:40 exit 0 (p99 max lv_02 1.15 ms, gara 1.10). WJ3 fatto. Gf 12:49 WG2 fermo, `vg3_controllo.py` exit 0. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. Jr 14:41 POSITIVA copre dev 14:25 (scalaSprite). REVIEW_V48 compattato: passi dev 20:16,09:42,12:05 senza riga review esplicita nel file corrente (arretrato da chiarire). |
| Build/test | Dev 14:25 gate_t1 exit 0 + run_tests 28/28 + misura_pi prima/dopo exit 0. Jr 14:41 run_tests 28/28 + prova_gate screenshot exit 0. Gf vg3 exit 0. CHK auto 13/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo. 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 12:49, WG2 fermo; vg3 exit 0; 2 converti one-off residui)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 14:25, W2 scalaSprite; gate_t1 exit 0; misura_pi prima/dopo)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `UFFICIO/out/developer-junior/REVIEW_V48.md` (14:41 WJ2 POS su dev 14:25; WJ1 fatto)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (parziale/stale vs handoff più recenti: usare ULTIMO_TURNO)

## Prossime azioni
1. @developer: prossimo passo V48 (W3 soak 6 livelli o W4 caricamenti) senza attendere review; W2 solo se misura_pi indica funzione pesante, con numero prima/dopo; replay/resa identici.
2. @developer-junior: WJ2 sui prossimi passi dev; se REVIEW_V48 non copre 20:16/09:42/12:05, aggiungere una riga di chiarimento (reviewata o da rifare) senza toccare codice.
3. @grafico: WG2 fermo salvo PNG nuovo Andrea; non toccare converti one-off senza indicazione (DEFAULT B).
4. @capo: nessun CP chiudibile; nessuna apertura CP senza evidenza gate+review indipendente richiesta.

## Blocchi / decisioni
- **Traccia review compattata:** REVIEW_V48 riscritto; copertura esplicita mancante per 20:16/09:42/12:05. DEFAULT: junior chiarisce in 1 riga; non blocca W3/W4.
- **D21 (DEFAULT A, non confermato Andrea):** residui vg3 auto Andrea. Capo non edita ANDREA_REVIEW.
- **Q-V48-WG1 (da trascrivere in ANDREA_REVIEW da Andrea/Claude):** 2 `vg3_converti_*` one-off. DEFAULT B: lasciare fermi. Proseguire.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac + misura_pi Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.
