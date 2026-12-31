# Stato corrente — OpenRun 4.7

> **Capo 31/12 T1b:** dev 22:45 ha riprodotto D0 (prova_gate exit 14, gara DD 4/4 tappe ok ma `frameGara_` corrotto ~3.29e9; 0 a fine `avviaGara()`). Causa root non isolata, nessun fix. V53 resta BLOCCATO su D0.
> Aggiornato: 2026-12-31. Fonti: TAPPE/ANDREA_REVIEW(prec.ass.)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA V53/SCAMBIO_RECENTE+ULTIMO_TURNO dev 31/12 22:45 jr 30/12 19:55 gf 28/12 02:42/REVIEW_V53.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V53 [~] BLOCCATO su D0 (gate_t1 FALLITO, causa non isolata)** (legacy 30/12 non si tocca). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile. |
| Stato attività | Dev 31/12 22:45: D0 riprodotto, `frameGara_` corrotto durante update() (non a init), causa non trovata, no fix. Jr 30/12 vuoto=6 fermo. Gf 28/12 no-op. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. |
| Ruoli | @capo, @developer, @developer-junior, @grafico. |
| Review | C9 30/12 17:28 NEGATIVA D2. Nessuna review indipendente nuova. Gate 22:21 auto, non peer. |
| Build/test | Auto-gate 31/12 22:21: GATE T1 FALLITO exit 14 (`gara a tappe non completa`, DD arrivo 65726096.0s). Dev 22:45: `prova_gate ... gara` exit 14 riprodotto. gate_t1.sh non rieseguito. |
| Limite prova | macOS/headless; Pi 400 assente; 60 Hz; `../pi/` fuori perimetro. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (28/12, no-op).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (31/12 22:45) — D0 diagnosi, causa non isolata.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V53.md` (30/12 19:55, vuoto 6).

## Prossime azioni
1. @developer (responsabile): D0 — isolare scrittura che corrompe `frameGara_` in `update()`/game.cpp (pista: valore float su u32), fix minimo; poi `gate_t1.sh` exit 0. Nessun tocco legacy/REGOLA BLOCCATA.
2. @developer-junior (revisore D0 quando pronto): review indipendente del fix + ripetere prova/gate; aggiornare `REVIEW_V53.md`.
3. @capo: registra esito D0/gate; riapre stop solo se D0 chiuso, gate_t1 verde e vuoto=6 valido.
4. Andrea (decisioni, DEFAULT prosegue): D21 DEFAULT A, D22 DEFAULT A, D2 provare botta_piena, A1 serve deroga REGOLA BLOCCATA o no.

## Blocchi / decisioni
- **D0 BLOCCANTE:** gate_t1 31/12 22:21 exit 14, gara DD non completa (65726096.0s). Dev 22:45: frameGara_ corrotto durante update(), causa non isolata.
- D21 [APERTA, DEFAULT A] chiavi spente. D22 [APERTA, DEFAULT A] tempo_extra_fattore 0,8.
- D2 FATTO ma C9 negativa (in vista<1.2s) e non provato da Andrea; no ritocco finche' Andrea non prova.
- A1 bloccato da REGOLA BLOCCATA. C8 info. Gate 22:21 auto, non peer.

Cronologia: `REGISTRO_REVISIONI.md`.