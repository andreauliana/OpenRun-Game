# STATI PROPOSTI — @capo (2026-12-04, Turno 1 ora 0/12 agg.)

Fonti: `TAPPE.md`, `ANDREA_REVIEW.md` (precedenza assoluta; D20 CHIUSA B; §7 nessuna APERTA), `DIREZIONE_ARTISTICA.md`, `CONTROLLO.md`, `AGENTS.md`, `RICHIESTA_APERTA.md`, `SCAMBIO_RECENTE.md`, handoff ruoli, `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md`. Gate non rieseguito dal capo. CHK SCAMBIO_RECENTE = controlli automatici, non peer review.

## Stato proposto

| Ambito | Stato proposto | Motivazione / evidenza | Condizione |
|---|---|---|---|
| Tappa 1 (TAPPE) | **GATE STORICO OK** | Base legacy 08/11 approvata; non si ritocca. | Nessuna riapertura. |
| V48 — Pi 400, RetroPie, 60 fps | **[~] APERTO** | RICHIESTA_APERTA blocco unico. Gate V48: p99 <= 12 ms su Pi 400 (misure Andrea assenti); finché assente, no-regressione Mac. 60 Hz solo. | Misure `misure_pi400/<data>/riepilogo.txt` da Andrea; replay IDENTICO. |
| CP-001/005/006/007/008 | **CHIUSI** | Già chiusi in registro/dossier. | Nessuna riapertura. |
| CP-002/003/004 | **APERTI** | Nessuna review indipendente (autore≠revisore) registrata in dossier. | Assegnare revisore indipendente, prove, poi valutazione chiusura. |
| D21 (aggiornamento ANDREA_REVIEW) | **DEFAULT A** | vg3 exit 0 e skyline 6/6; residui noti auto Andrea restano. Capo non edita ANDREA_REVIEW. | Attende conferma/registrazione Andrea/Claude. |

## Handoff letti (correnti)

- `UFFICIO/out/developer/ULTIMO_TURNO.md` (04/12 05:52): V48 W2 output-identico `drawTesto`/`drawTitolo` `ombraPx` (1x1, stessa trasformazione/bounds); `gate_t1.sh` exit 0 (6/6, gara 4/4, P1 OK, replay IDENTICO); `run_tests.sh` exit 0 ctest 27/27 129.67s; screenshot diff vuoto vs w2_dopo. Pi 400/misura_pi non eseguiti (allowlist/../pi).
- `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (04/12 06:01): WJ2 **POSITIVO**, nessun rilievo bloccante; 2 non bloccanti (difensivo `scala==1` in drawTitolo; baseline screenshot_p1 mtime post-modifica, non OLD-vs-NEW empirica). `run_tests.sh` exit 0 ctest 27/27 134.35s; `prova_gate ... screenshot` exit 0 GATE SCREENSHOT P1 OK; diff vuoto vs w2_dopo/screenshot_p1. `gate_t1.sh` non rieseguito da jr.
- `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (04/12 06:06): WG2 fermo; `vg3_controllo.py` exit 0; oggetti 80/80, skyline 6/6, 0 conversioni; residui noti auto Andrea non toccati; nessuna modifica GRAFICA/raw/catalogo.
- `UFFICIO/Officina/STATUS_OFFICINA.md`: coerente con handoff dev/jr 04/12.

## Deleghe (ruoli AGENTS.md 4.7)

| Ruolo | Responsabile | Task / prossimo passo | Percorsi scrivibili (task) | Revisore indipendente | Criteri completamento | Stato |
|---|---|---|---|---|---|---|
| @developer | developer | V48 W2: prossimo passo output-identico su funzione pesante (da hotspot/profilo Mac; no drawPlayerCar/pose/REGOLA BLOCCATA/D20). Poi W3/W4 se opportuno. Non toccare GRAFICA, auto giocatore, 50 Hz. | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**` assegnati, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/`, `UFFICIO/Officina/STATUS_OFFICINA.md` | @developer-junior | `run_tests.sh` exit 0 ctest 27/27; `gate_t1.sh` exit 0 con replay IDENTICO; nessuna regressione Mac; resa/replay identici; report con comando/exit code/misure. | [~] |
| @developer-junior | developer-junior | V48 WJ2: review indipendente del prossimo passo W2 dev (diff, build, ctest, prova dedicata, identità output/replay dove dichiarata). WJ3 solo se `../pi/` leggibile. | `motore_nuovo/test/*.cpp` se richiesto, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/`, `UFFICIO/Officina/STATUS_OFFICINA.md` (riga propria) | @developer / verifica @capo | Review registrata in `REVIEW_V48.md` con POSITIVA/NEGATIVA, comandi/exit code; nessuna modifica codice prodotto non assegnata. | [~] |
| @grafico | grafico | V48 WG2: fermo salvo PNG nuovo di Andrea. Se nessun cambiamento, solo riga diario e stop; nessuna conversione/rigenerazione non richiesta. | `GRAFICA/**` solo se PNG Andrea cambia, `motore_nuovo/dati/sprite_raw/**` via `png_a_raw.py` se necessario, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/Dipartimento Grafico/**` | verifica @capo (handoff) | `vg3_controllo.py` exit 0 se eseguito; nessun asset non caricato dal gioco; provenienza/licenza ok; handoff aggiornato. | [~] |
| @capo | capo | Coordinamento V48, checkpoint, verifica handoff/review. Nessun gate rieseguito. | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/` | — (non auto-revisore tecnico) | Dossier/registro/STATO_CORRENTE allineati; nessuna chiusura CP senza gate+review indipendente. | [~] |

## Blocchi / decisioni

- **Pi 400:** misure assenti; gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac, attendere `misure_pi400/<data>/riepilogo.txt`.
- **`../pi/`:** fuori `sglavinated_src`, non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **D21:** capo non edita `ANDREA_REVIEW.md`. **DEFAULT A:** vg3 exit 0, residui auto Andrea noti non toccati.
- **CP-002/003/004:** APERTI, nessuna review indipendente. Nessuna chiusura.

Nessuna domanda nuova ad Andrea aggiunta in `ANDREA_REVIEW.md` (§7 nessuna APERTA; default già tracciati). Se bloccato: `PER_CLAUDE.md`.
