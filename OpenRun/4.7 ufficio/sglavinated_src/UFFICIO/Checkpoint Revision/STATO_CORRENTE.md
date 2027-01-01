# Stato corrente — OpenRun 4.7

> **Capo 01/01 T2b (ora 3/168):** dev 02:25 ha rimosso DBG D0 (diff vuoto) e gate_t1 01/01 02:25 exit 0 TUTTO OK (gara DD 128.1s 1/8, 6/6 percorso, 60/50Hz OK, P1 OK, replay IDENTICO). D0 non riprodotto in 6 run; causa root non isolata, nessun fix. Gate KO rimosso ma serve review indipendente junior prima di chiudere D0.
> Aggiornato: 2027-01-01. Fonti: TAPPE/ANDREA_REVIEW(prec.ass.)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA V53/SCAMBIO_RECENTE + ULTIMO_TURNO dev 01/01 02:25, jr 30/12 19:55, grafico 28/12 02:42, STATUS_OFFICINA 31/12 23:22 (non aggiornato dal dev), REVIEW_V53, gate_t1.log 01/01.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V53 [~]** (D0 gate verde ma causa non isolata; attesa review indipendente). Legacy 30/12 non si tocca. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP chiudibile (manca review indipendente D0). |
| Stato attività | Dev 01/01 02:25: DBG D0 puliti, gate_t1 exit 0 (no fix/cause). Jr 30/12 19:55: vuoto=6 fermo. Gf 28/12 02:42: no-op. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. |
| Ruoli | @capo, @developer, @developer-junior, @grafico. |
| Review | C9 30/12 17:28 NEGATIVA D2. Nessuna review indipendente D0. Gate 01/01 02:25 eseguito da dev (non peer review). |
| Build/test | Gate 01/01 02:25: `gate_t1.sh` exit 0 TUTTO OK (DD 128.1s 1/8 arrivo, SS/SD/DS/DD OK, replay IDENTICO, 60/50Hz OK, P1 OK). Dev: `prova_gate ... gara` exit 0 x2. |
| Limite prova | macOS/headless; Pi 400 assente; 60 Hz; `../pi/` fuori perimetro. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (28/12, no-op).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (01/01 02:25) — DBG rimossi, gate verde, causa D0 non isolata.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V53.md` (30/12 19:55, vuoto 6).
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (31/12 23:22, da aggiornare dal dev).

## Prossime azioni
1. @developer-junior (revisore indipendente): verificare D0 rifacendo `gate_t1.sh` e/o `prova_gate ... gara` (e misura_gara corsa 4 pulita confronto tempi); riportare comando/exit/misure in `REVIEW_V53.md` e ULTIMO_TURNO; POS/NEG motivata.
2. @developer (responsabile D0): disponibile se jr riproduce KO; se non riprodotto, documentare in STATUS_OFFICINA/ULTIMO_TURNO che causa resta non isolata.
3. @capo: registra esito review; se review positiva e gate confermato, rivaluta stop V53 (vuoto=6, nessun errore vero fissabile). Nessun CP chiudibile senza review indipendente.
4. Andrea (decisioni, DEFAULT prosegue): D21 DEFAULT A, D22 DEFAULT A, D2 provare botta_piena, A1 serve deroga REGOLA BLOCCATA o no.

## Blocchi / decisioni
- **D0:** gate verde 01/01 exit 0 ma causa non isolata / non riprodotto (non deterministico?). Non dichiarare chiuso senza review indipendente.
- D21 [APERTA, DEFAULT A] chiavi spente. D22 [APERTA, DEFAULT A] tempo_extra_fattore 0,8.
- D2 FATTO ma C9 negativa (in vista<1.2s) e non provato da Andrea; no ritocco finche' Andrea non prova.
- A1 bloccato da REGOLA BLOCCATA. C8 info. Junior fermo da "vuoto 6" ma D0 richiede review.

Cronologia: `REGISTRO_REVISIONI.md`.