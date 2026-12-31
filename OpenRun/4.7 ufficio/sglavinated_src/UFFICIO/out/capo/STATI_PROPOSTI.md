# STATI PROPOSTI — CAPO (31/12/2026 T1b, ora 0/168)

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D21/D22 APERTE DEFAULT A, D20 chiusa B), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md V53, SCAMBIO_RECENTE.md, STATO_CORRENTE/REGISTRO, handoff dev 31/12 22:45, jr 30/12 19:55, grafico 28/12 02:42, REVIEW_V53.md.

## Cambio rispetto a T1
- Dev 31/12 22:45 (nuovo): D0 riprodotto (`prova_gate ... lv_01_neon gara` exit 14). 4/4 casi SS/SD/DS/DD tappe ok e replay IDENTICO, ma `frameGara_` corrotto (base ~3.29e9; 0 a fine `avviaGara()`), quindi check frame fallisce. Causa root non isolata, nessun fix/sorgente cambiato. gate_t1.sh non rieseguito.

## Stato tappa/blocchi
- **V53 [~] BLOCCATO (D0).** Legacy 4.7 30/12 non si tocca. C1-C8/C10 fatti (vuoto=6). D1/D2 fatti (D2 non provato Andrea; C9 NEGATIVA). D3 chiuso (revert). E chiuso (E1-E4 no-gain). A1 bloccato REGOLA BLOCCATA.
- **CP:** 008 CHIUSO. 002/003/004 APERTI. Nessun CP chiudibile (no gate+review indipendente).

## Deleghe (prossimo passo)
| Responsabile | Compito (primo passo non fatto) | Percorsi scrivibili | Criterio completamento |
|---|---|---|---|
| @developer | **D0**: isolare e correggere la scrittura che corrompe `frameGara_` in update()/game.cpp (diagnosi: corrotto durante update, pattern tipo float->u32; init ok). Fix minimo. | `motore_nuovo/src/**`, `motore_nuovo/dati/**` (solo se necessario), `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/**`, `UFFICIO/bacheche/developer/**` | causa+diff; `prova_gate ... gara` e `gate_t1.sh` exit 0 con gara DD completa; comando/exit/misure. No tocco legacy/REGOLA BLOCCATA. |
| @developer-junior | Fermo finche' non c'e' fix D0. Poi: review indipendente D0 (rifare prova/gate) + aggiornare `REVIEW_V53.md` (riga, POS/NEG). | `motore_nuovo/test/**` (solo se assegnato), `UFFICIO/out/developer-junior/**`, `UFFICIO/bacheche/developer-junior/**` | review con comando/exit, autore!=revisore; nessun tocco codice prodotto. |
| @grafico | Fermo (UG3 no-op). | `UFFICIO/out/grafico/**`, `UFFICIO/bacheche/grafico/**` | nessuna azione salvo PNG nuovi di Andrea. |
| @capo | Registra esito D0; riapre stop solo con gate verde + review indipendente. | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/**` | stato coerente con evidenze. |

## Decisioni per Andrea (DEFAULT, si prosegue)
- **D21 [APERTA, DEFAULT A]** chiavi spente: nessuna. (B = elenco da provare) — non blocca.
- **D22 [APERTA, DEFAULT A]** `tempo_extra_fattore` 0,8. (B = 0,9) — non blocca.
- **D2**: provare botta_piena; C9 negativa su in vista<1.2s (no ritocco prima prova).
- **A1**: serve deroga REGOLA BLOCCATA per hook in drawPlayerCar/risolviPosa o via alternativa? DEFAULT: no deroga, resta non fatto.

## Note verifica
- Nessuna review indipendente nuova; gate 22:21 auto (non peer). Dev 22:45 ha riprodotto (exit 14) ma senza fix. Nessun CP chiudibile.
- Non eseguito gate dal capo. MacOS/headless, Pi 400 assente.