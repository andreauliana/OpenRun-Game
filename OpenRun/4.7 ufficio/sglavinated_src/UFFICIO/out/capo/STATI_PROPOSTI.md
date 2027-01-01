# STATI PROPOSTI — CAPO (2027-01-01 T2b, ora 3/168)

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D21/D22 APERTE DEFAULT A, D20 chiusa B), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md V53, SCAMBIO_RECENTE.md, STATO_CORRENTE/REGISTRO, handoff dev 01/01 02:25, jr 30/12 19:55, grafico 28/12 02:42, STATUS_OFFICINA 31/12 23:22 (non aggiornata), REVIEW_V53.md, gate_t1.log 01/01.

## Cambio rispetto a T2
- Dev 01/01 02:25 (nuovo): rimossi DBG D0 (`git diff` vuoto su `game.cpp`/`urti_tra_rivali.cpp`). `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `prova_gate ... lv_01_neon gara` exit 0 (x2) + out v53 exit 0. `gate_t1.sh` 01/01 02:25 exit 0 **TUTTO OK** (6/6 percorso; gara SS 129.1s, SD 143.2s, DS 143.9s, DD 128.1s arrivo si pos 1/8, 0 incidenti, replay IDENTICO; 60/50Hz OK; P1 OK). D0 non riprodotto in 6 run; causa root non isolata; nessun fix.

## Stato tappa/blocchi
- **V53 [~]** (non più BLOCCATO da gate KO). D0: gate verde ma causa non isolata => serve review indipendente prima di considerarlo chiuso. D1/D2 fatti (D2 non provato Andrea; C9 NEGATIVA). D3 chiuso (revert). E chiuso (E1-E4 no-gain). A1 bloccato REGOLA BLOCCATA.
- **Stop V53:** NON applicabile ora (REVIEW_V53 "Da correggere" non vuoto: 2 info C8 + nota D2; D0 non chiuso con causa/fix). Junior "vuoto=6" ma sbloccato per review D0.
- **CP:** 008 CHIUSO. 002/003/004 APERTI. Nessun CP chiudibile (manca review indipendente D0).

## Deleghe (prossimo passo)
| Responsabile | Compito (primo passo non fatto) | Percorsi scrivibili | Criterio completamento |
|---|---|---|---|
| @developer-junior (revisore D0) | **Review indipendente D0/C9**: rifare `sh UFFICIO/Officina/TOOL/gate_t1.sh` (o almeno `prova_gate ... lv_01_neon gara`) e confrontare `misura_gara corsa 4 pulita` tempi con base (SS 109 SD 119 DS 117 DD 106, ±1s). Riportare comando/exit/misure in `UFFICIO/out/developer-junior/REVIEW_V53.md` (riga) e `ULTIMO_TURNO.md`; verdetto POSITIVA/NEGATIVA motivato. | `motore_nuovo/test/**` (solo se assegnato), `UFFICIO/out/developer-junior/**`, `UFFICIO/bacheche/developer-junior/**` | review con comando+exit+misure; autore!=revisore; nessun tocco codice prodotto. |
| @developer (autore contesto D0) | Aggiornare `UFFICIO/Officina/STATUS_OFFICINA.md` con esito gate 01/01 02:25 (exit 0) e nota "causa D0 non isolata". Disponibile se junior riproduce KO per bisect/fix minimo. | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/**`, `UFFICIO/bacheche/developer/**`, `UFFICIO/Officina/STATUS_OFFICINA.md` | handoff coerente con log; no tocco legacy/REGOLA BLOCCATA. |
| @grafico | Fermo (UG3 no-op). | `UFFICIO/out/grafico/**`, `UFFICIO/bacheche/grafico/**` | nessuna azione salvo PNG nuovi di Andrea. |
| @capo | Registra esito review D0; se POSITIVA rivaluta stop V53 (restano note C8/D2 in "Da correggere"). | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/**` | stato coerente con evidenze; no chiusura CP senza review indipendente. |

## Decisioni per Andrea (DEFAULT, si prosegue)
- **D21 [APERTA, DEFAULT A]** chiavi spente: nessuna. (B = elenco da provare) — non blocca.
- **D22 [APERTA, DEFAULT A]** `tempo_extra_fattore` 0,8. (B = 0,9) — non blocca.
- **D2**: provare botta_piena; C9 negativa su in vista<1.2s (no ritocco prima prova).
- **A1**: serve deroga REGOLA BLOCCATA per hook in drawPlayerCar/risolviPosa o via alternativa? DEFAULT: no deroga, resta non fatto.
- **D0 (info)**: gate verde ma causa non isolata (anomalia non deterministica). DEFAULT: accettare gate verde dopo review indipendente; non scavare oltre salvo ripresentarsi.

## Note verifica
- Gate 01/01 02:25 eseguito da @developer (autore contesto), non peer review. Nessuna review indipendente nuova.
- STATUS_OFFICINA non aggiornato dal dev (mostra ancora 23:22). Capo ha verificato gate_t1.log + ULTIMO_TURNO dev.
- MacOS/headless, Pi 400 assente. Gate non rieseguito dal capo.