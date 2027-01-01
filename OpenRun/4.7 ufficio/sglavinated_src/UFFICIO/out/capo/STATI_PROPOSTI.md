# STATI PROPOSTI — CAPO (2027-01-01 T3, ora 4/168)

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D21/D22 APERTE DEFAULT A, D20 chiusa B), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md V53, SCAMBIO_RECENTE.md, STATO_CORRENTE/REGISTRO, handoff dev 01/01 03:05, jr 30/12 19:55, grafico 28/12 02:42, STATUS_OFFICINA 01/01 03:05, REVIEW_V53.md.

## Cambio rispetto a T2b
- Dev 01/01 03:05 (nuovo, sovrascrive ULTIMO_TURNO): V53 D3 C8 traffico. `rivali_attenti.cpp` + hook `game.cpp/game.h` (spinta evita traffico), chiave `rivali_attenti` OFF. Build exit 0. `misura_gara corsa 4 pulita` exit 0 (SS109 SD120 DS120 DD108, base invariata). `misura_urti 10 0 0 0 1 1` con chiave ON: traffico 40 (14 vista) vs 38 baseline, salti lato 0; dev segnala conto sospetto (misura_urti confronta r.x vs worldX). `misura_gara rivali 13-24 +rivali_attenti` exit 0, 0 spariti/comparsi/rimasti, delta ~1s. Gate non eseguito. D2 bloccato.

## Stato tappa/blocchi
- **V53 [~]** (un solo blocco in corso, TAPPE legacy 4.7). D0: gate 01/01 02:25 exit 0 verde ma causa non isolata => review indipendente junior ancora mancante. D1/D2 fatti (D2 non provato Andrea; C9 NEGATIVA). D3 in lavoro (conteggio C8 non affidabile). E chiuso. A1 bloccato REGOLA BLOCCATA.
- **Stop V53:** NON applicabile ("Da correggere" non vuoto: C8 info/D2 + D0 non chiuso da review; D3 in corso).
- **CP:** 008 CHIUSO. 002/003/004 APERTI. Nessun CP chiudibile (manca review indipendente D0).

## Deleghe (prossimo passo)
| Responsabile | Compito (primo passo non fatto) | Percorsi scrivibili | Criterio completamento |
|---|---|---|---|
| @developer-junior (revisore D0, priorità) | **Review indipendente D0**: rifare `sh UFFICIO/Officina/TOOL/gate_t1.sh` (o `prova_gate ... lv_01_neon gara`) e `misura_gara corsa 4 pulita` (base SS109 SD119 DS117 DD106 ±1s). Riportare comando/exit/misure in `UFFICIO/out/developer-junior/REVIEW_V53.md` e `ULTIMO_TURNO.md`; verdetto POSITIVA/NEGATIVA motivato. | `motore_nuovo/test/*.cpp` (solo se serve misura), `UFFICIO/out/developer-junior/**`, `UFFICIO/bacheche/developer-junior/**` | review con comando+exit+misure; autore!=revisore; no tocco codice prodotto. |
| @developer-junior (C8 misura, dopo D0) | **C8 affidabilità misura_urti traffico**: verificare mismatch r.x vs worldX segnalato da dev; se confermato, correggere conteggio in `motore_nuovo/test/misura_urti.cpp` (minimo) e rieseguire `misura_urti 10 0 0 0 1 1` OFF/ON rivali_attenti; riportare numeri. | `motore_nuovo/test/*.cpp`, `UFFICIO/out/developer-junior/**`, `UFFICIO/bacheche/developer-junior/**` | prova prima/dopo con stesso comando; nessun cambio gameplay. |
| @developer (autore D3) | **D3 sospeso su misura**: attendere C8 affidabile. Se conta confermata non dimezzata, scegliere una sola leva alternativa piccola dietro `rivali_attenti` o dichiarare limite con evidenza; mantenere `misura_gara corsa 4 pulita` invariata. D2 non toccare. | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/**`, `UFFICIO/bacheche/developer/**`, `UFFICIO/Officina/STATUS_OFFICINA.md` | comando+exit+misura prima/dopo; no tocco legacy/REGOLA BLOCCATA. |
| @grafico | Fermo (UG3 no-op). | `UFFICIO/out/grafico/**`, `UFFICIO/bacheche/grafico/**` | nessuna azione salvo PNG nuovi di Andrea. |
| @capo | Registra review D0 e esito C8; aggiorna stato. | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/**` | stato coerente con evidenze; no chiusura CP senza review indipendente. |

## Decisioni per Andrea (DEFAULT, si prosegue)
- **D21 [APERTA, DEFAULT A]** chiavi spente: nessuna. (B = elenco da provare) — non blocca.
- **D22 [APERTA, DEFAULT A]** `tempo_extra_fattore` 0,8. (B = 0,9) — non blocca.
- **D2**: provare botta_piena; C9 negativa su in vista<1.2s (no ritocco prima prova).
- **A1**: serve deroga REGOLA BLOCCATA per hook in drawPlayerCar/risolviPosa o via alternativa? DEFAULT: no deroga, resta non fatto.
- **D0 (info)**: gate verde ma causa non isolata (anomalia non deterministica). DEFAULT: accettare gate verde dopo review indipendente; non scavare oltre salvo ripresentarsi.

## Note verifica
- Dev 03:05 eseguito da autore (non peer review). Nessuna review indipendente nuova.
- D3 richiede conteggio C8 affidabile (misura_urti sospetta) prima di giudicare efficacia.
- MacOS/headless, Pi 400 assente. Gate non rieseguito dal capo.
