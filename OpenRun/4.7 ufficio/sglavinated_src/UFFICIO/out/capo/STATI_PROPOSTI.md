# STATI PROPOSTI — Capo (2026-12-14 Turno 1, ora 1/12)

## Stato tappa/blocco
- **V48 [~]** unico blocco (RICHIESTA_APERTA). Gate V48: p99 <= 12 ms su tutti i livelli su Pi 400 (misura Andrea); finche' manca, no-regressione p99 su Mac. W3: soak 6 livelli 60 Hz, nessun frame > 16,7 ms. 60 Hz solo.
- Legacy 08/11/vocabolario/auto giocatore (`drawPlayerCar`, pose, costanti REGOLA BLOCCATA, D20 B) NON toccare. Nessuna RISPOSTA DI ANDREA nuova; D20 B vale.
- Nessun CP chiudibile: CP-002/003/004 APERTI (no review indipendente). CP-008 CHIUSO. Nessun nuovo CP (no gate+review indipendente registrata insieme).

## Evidenze lette (non rieseguite dal capo)
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (14/12 09:04): verifica post-merge V49 (HEAD 19b5834). `gate_t1.sh` exit 0 (GATE T1 OK, 6/6, gara 4/4, replay IDENTICO, screenshot P1 OK, freq 60/50 OK). Nessuna modifica codice/test/dati; W1/W3/W4 chiusi, W2 fermo (manca misura Pi 400). Spike lv_05 18.82 ms non riprodotto (jitter OS, replay IDENTICO).
- Junior `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (14/12 09:07): WJ2 su dev 09:04 POSITIVO 0 bloccanti; prova dedicata `prova_gate ... lv_05_spray smoke` exit 0 (replay IDENTICO, medio 0.681 max 4.074 ms). Backlog precedente già chiuso (08:40).
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (14/12 08:57): WG2 fermo; `vg3_controllo.py` exit 0 (sola lettura). Nessun asset/licenza esterna.
- Officina `UFFICIO/Officina/STATUS_OFFICINA.md` (agg. 14/12 righe dev/jr): coerente con handoff sopra.
- SCAMBIO_RECENTE CHK 1-3 (13/12) = controlli auto, non peer review. Gate non rieseguito dal capo.

## Deleghe (1 passo per turno)

| Ruolo | Task | Percorsi scrivibili | Criterio completamento | Revisore |
|---|---|---|---|---|
| @developer | W2 solo se Andrea porta `../pi/` misure Pi 400 (`riepilogo.txt`) o se `misura_pi` Mac indica funzione pesante: 1 funzione/turno, prima/dopo, replay/resa IDENTICI. Altrimenti FERMO (non fare micro-ottimizzazioni). | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/` | misura prima/dopo + comando+exit; nessun tocco REGOLA BLOCCATA/D20; 60 Hz solo | @developer-junior |
| @developer-junior | WJ2 sul prossimo passo dev quando esce (1 riga in `REVIEW_V48.md`: passo, esito, prova). Se nessun passo nuovo: fermo. | `motore_nuovo/test/*.cpp`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/` | riga per passo con esito e prova (comando+exit) o "niente da revisionare"; nessuna modifica codice prodotto | @developer (peer) |
| @grafico | WG2 fermo. Nessuna azione salvo PNG nuovo di Andrea. | `GRAFICA/**`, `UFFICIO/Dipartimento Grafico/**`, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/` | se nessun PNG nuovo: 1 riga diario e stop; se conversione: solo `png_a_raw.py` + catalogo + vg3 exit 0 | @developer-junior (se asset cambia) |

## Blocchi / decisioni per Andrea (DEFAULT, proseguo senza attesa)
- Q-V48-WG1: 2 `vg3_converti_*` one-off. DEFAULT B = lasciare fermi. Non confermato da Andrea; capo non modifica ANDREA_REVIEW (da trascrivere da Andrea/Claude).
- D21 residui vg3 auto Andrea: DEFAULT A. Non confermato.
- Misure Pi 400 assenti: gate V48 p99 non chiudibile; DEFAULT no-regressione Mac + `misura_pi`. W2 resta fermo finche' non arrivano misure Pi o un hotspot misurato.
- Nessuna domanda con RISPOSTA DI ANDREA nuova. §7 ANDREA_REVIEW senza voci [APERTA].
