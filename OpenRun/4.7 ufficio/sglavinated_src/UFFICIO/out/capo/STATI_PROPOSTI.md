# STATI PROPOSTI — Capo (2026-12-14 Turno 1, ora 0/12)

## Stato tappa/blocco
- **V48 [~]** (unico blocco aperto, RICHIESTA_APERTA). Gate V48: p99 <= 12 ms su tutti i livelli su Pi 400 (misura Andrea); finché manca, no-regressione p99 su Mac. W3: soak 6 livelli 60 Hz, nessun frame > 16,7 ms. 60 Hz solo.
- Legacy 08/11/vocabolario/auto giocatore (`drawPlayerCar`, pose, costanti REGOLA BLOCCATA, D20 B) NON toccare.
- Nessun CP chiudibile: CP-002/003/004 APERTI senza review indipendente; CP-008 CHIUSO. Nessun nuovo CP (no gate+review indipendente registrata insieme).

## Evidenze lette (non rieseguite dal capo)
- Handoff dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 14:25): W2 hoist `scalaSprite` drawOggettoTerra, output-identico; `run_tests.sh` exit 0 (ctest 28/28); `gate_t1.sh` exit 0 (6/6, gara 4/4, P1 IDENTICO); `misura_pi` prima/dopo exit 0 (p99 max 2.55->1.05 ms Mac). Gate non rieseguito dal capo.
- Handoff junior `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (14:41): WJ2 review dev 14:25 POSITIVA, 0 bloccanti; run_tests 28/28 exit 0; prova_gate screenshot exit 0. Gap: REVIEW_V48 non copre esplicitamente passi dev 12/12 20:16, 13/12 09:42, 13/12 12:05.
- Handoff grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 15:22): WG2 fermo; `vg3_controllo.py` exit 0 (sola lettura). Nessun asset/licenza esterna.
- Officina `UFFICIO/Officina/STATUS_OFFICINA.md` stale (ultimo 18/11/12:05 dev) — usare ULTIMO_TURNO dei ruoli.
- SCAMBIO_RECENTE CHK 1-3 (13/12) = controlli auto, non peer review.

## Deleghe (prossimo passo, 1 per turno)

| Ruolo | Task | Percorsi scrivibili | Criterio completamento | Revisore |
|---|---|---|---|---|
| @developer | W4 (o W3) prossimo: misurare/caricare leggero avvio+menu+livelli (W4) oppure soak 6 livelli 60 Hz (W3). W2 solo se `misura_pi` indica funzione pesante, con numero prima/dopo. No attesa review. | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/` | comando+exit code+misura; replay/resa IDENTICI; nessun tocco REGOLA BLOCCATA; 60 Hz solo | @developer-junior |
| @developer-junior | WJ2 arretrato: aggiungere 1 riga chiarimento in `UFFICIO/out/developer-junior/REVIEW_V48.md` per passi dev 12/12 20:16, 13/12 09:42, 13/12 12:05 (rivisto/non rivisto + motivo). Poi WJ2 sul prossimo passo dev. | `motore_nuovo/test/*.cpp`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/` | riga per passo con esito e prova (comando+exit) o "non rivisto" motivato; nessun codice toccato per chiarimento | @developer (peer) |
| @grafico | WG2 fermo. Nessuna azione salvo PNG nuovo di Andrea. | `GRAFICA/**`, `UFFICIO/Dipartimento Grafico/**`, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/` | se nessun PNG nuovo: 1 riga diario e stop; se conversione: solo `png_a_raw.py` + catalogo + vg3 exit 0 | @developer-junior (indipendente, se asset cambia) |

## Blocchi / decisioni per Andrea (DEFAULT, proseguo senza attesa)
- Q-V48-WG1 residui `vg3_converti_*` one-off: DEFAULT B = lasciare fermi. (Da trascrivere in ANDREA_REVIEW da Andrea/Claude; capo non modifica ANDREA_REVIEW.)
- D21 residui vg3 auto Andrea: DEFAULT A. Non confermato.
- Misure Pi 400 assenti: gate V48 non chiudibile; DEFAULT no-regressione Mac.
- REVIEW_V48 compatto: copertura 20:16/09:42/12:05 da chiarire (DEFAULT: junior chiarisce in 1 riga, non blocca W3/W4).
- Nessuna domanda con RISPOSTA DI ANDREA nuova da applicare.
