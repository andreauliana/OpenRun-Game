# Stato corrente — OpenRun 4.7

> **Capo 01/01 T3 (ora 4/168):** nuovo handoff dev 03:05 (D3 C8 traffico, `rivali_attenti` off): nudge in rivali_attenti.cpp + hook game.cpp/game.h. Build exit 0; `misura_gara corsa 4 pulita` exit 0 (SS109 SD120 DS120 DD108, invariato). `misura_urti 10 0 0 0 1 1` con chiave ON: traffico 40 (14 vista) non dimezzato (baseline 38) ma conto sospetto (misura_urti r.x vs worldX). `misura_gara rivali 13-24 +rivali_attenti` exit 0, delta ~1s. D0 gate verde 01/01 02:25 resta non chiuso: review indipendente junior mancante.
> Aggiornato: 2027-01-01. Fonti: TAPPE/ANDREA_REVIEW(prec.ass.)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA V53/SCAMBIO_RECENTE + ULTIMO_TURNO dev 01/01 03:05, jr 30/12 19:55, grafico 28/12 02:42, STATUS_OFFICINA 01/01 03:05, REVIEW_V53, gate_t1.log 01/01.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V53 [~]**. Legacy 30/12 non si tocca. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile (manca review indipendente D0). |
| Stato attività | Dev 01/01 03:05: D3 C8 traffico (chiave off), build/misure ok, no gate. Jr 30/12 19:55: vuoto=6 fermo; review D0 assegnata e non fatta. Gf 28/12 02:42: no-op. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. |
| Ruoli | @capo, @developer, @developer-junior, @grafico. |
| Review | C9 30/12 17:28 NEGATIVA D2. Nessuna review indipendente D0. D3 non dichiarato finito (no C9). |
| Build/test | Gate 01/01 02:25: `gate_t1.sh` exit 0 TUTTO OK. Dev 01/01 03:05: build exit 0; `misura_gara corsa 4 pulita` exit 0; `misura_urti`+`rivali 13-24` exit 0 (vedi handoff). No gate nuovo. |
| Limite prova | macOS/headless; Pi 400 assente; 60 Hz; `../pi/` fuori perimetro. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (28/12, no-op).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (01/01 03:05) — D3 C8 traffico; conto C8 sospetto per misura_urti.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V53.md` (30/12 19:55, vuoto 6).
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (01/01 03:05).

## Prossime azioni
1. @developer-junior (revisore D0, priorità): review indipendente D0 — rifare `gate_t1.sh` o `prova_gate ... gara` e `misura_gara corsa 4 pulita` (base SS109 SD119 DS117 DD106 ±1s); riportare comando/exit/misure in `REVIEW_V53.md` e ULTIMO_TURNO; POS/NEG motivata.
2. @developer-junior (C8, se dopo D0): verificare/fix conteggio traffico in `misura_urti` (r.x vs worldX mismatch segnalato da dev) come passo C8 proprio; poi rieseguire misura.
3. @developer (D3): attendere conteggio C8 affidabile; se misura conferma non dimezzato, valutare altra leva piccola o dichiarare limite. D2 bloccato.
4. @capo: registra review D0; rivaluta stop V53 solo se D0 chiuso e nessun errore vero fissabile.
5. Andrea (decisioni, DEFAULT prosegue): D21 DEFAULT A, D22 DEFAULT A, D2 provare botta_piena, A1 no deroga REGOLA BLOCCATA (default).

## Blocchi / decisioni
- **D0:** gate verde 01/01 ma causa non isolata; serve review indipendente junior.
- **D3/C8:** conta traffico in misura_urti sospetta (coord mismatch); numero non affidabile per chiudere D3.
- D21 [APERTA, DEFAULT A]. D22 [APERTA, DEFAULT A].
- D2 FATTO ma C9 negativa e non provato da Andrea; no ritocco.
- A1 bloccato da REGOLA BLOCCATA. Junior vuoto=6 ma review D0 assegnata.

Cronologia: `REGISTRO_REVISIONI.md`.
