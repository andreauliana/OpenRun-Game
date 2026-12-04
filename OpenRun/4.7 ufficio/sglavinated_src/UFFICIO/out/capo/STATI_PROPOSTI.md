# STATI PROPOSTI — @capo (2026-12-04, Turno 2 ora 2/12)

Fonti: `TAPPE.md`, `ANDREA_REVIEW.md` (prec. ass.; D20 CHIUSA B; §7 nessuna APERTA), `DIREZIONE_ARTISTICA.md`, `CONTROLLO.md`, `AGENTS.md`, `RICHIESTA_APERTA.md`, `SCAMBIO_RECENTE.md`, handoff ruoli (`UFFICIO/out/*/ULTIMO_TURNO.md`, `STATUS_GRAFICO_PER_CAPO.md`, `STATUS_OFFICINA.md`), `UFFICIO/Checkpoint Revision/` (STATO_CORRENTE, REGISTRO). Gate non rieseguito dal capo. CHK SCAMBIO_RECENTE = controlli auto, non peer review.

## Stato proposto

| Ambito | Stato proposto | Motivazione / evidenza | Condizione |
|---|---|---|---|
| Tappa 1 (TAPPE) | **GATE STORICO OK** | Base legacy 08/11 approvata; non si ritocca. | Nessuna riapertura. |
| V48 — Pi 400, RetroPie, 60 fps | **[~] APERTO** | Unico blocco attivo (RICHIESTA_APERTA). Gate p99 <=12 ms su Pi 400 assente; DEFAULT no-regressione Mac. 60 Hz solo. Replay identico. | `misure_pi400/<data>/riepilogo.txt` da Andrea; prova Pi e `misura_pi` sul target. |
| CP-001/005/006/007/008 | **CHIUSI** | Registro/dossier. | Nessuna riapertura. |
| CP-002/003/004 | **APERTI** | Nessuna review indipendente (autore≠revisore) registrata; nessun gate+review da chiudere ora. | Revisore indipendente + prove, poi chiusura. |
| D21 | **DEFAULT A** | Capo non edita ANDREA_REVIEW; vg3 exit 0/skyline 6/6 da handoff grafico. | Attende conferma Andrea/Claude. |

## Handoff letti (correnti, da file out/)

- `UFFICIO/out/developer/ULTIMO_TURNO.md` (04/12 08:10, W2 drawSegmentTrapezoid): `motore_nuovo/src/render/renderer.cpp`. carrLx/carrRx calcolati una volta a ramo singolo, riuso in prato/loop rami (bivio aperto identico). Pixel/replay identici. Comandi: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 (144.63 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 (6/6, gara 4/4, P1 OK). Log `UFFICIO/Officina/Test area/gate_t1.log`. Pi 400 attende misure Andrea; `misura_pi` non eseguito. REGOLA BLOCCATA/D20/drawPlayerCar/pose intoccati.
- `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (04/12 08:24, WJ2 review 08:10): POSITIVO, 0 bloccanti, 1 non bloccante (byte-identita' OLD-vs-NEW non eseguita da jr). Comandi: `run_tests.sh` exit 0 ctest 27/27 (149.94 s); `prova_gate .../wj2_w2_trapezoid_0412_smoke_lv01 lv_01_neon smoke` exit 0, replay IDENTICI. `gate_t1.sh` non eseguito da jr. Nessun codice prodotto.
- `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (04/12 06:38, WG2 fermo): `vg3_controllo.py` exit 0; skyline 6/6, oggetti 80/80, 0 conversioni; residui noti auto Andrea non toccati.
- `UFFICIO/Officina/STATUS_OFFICINA.md`: contiene righe piu' datate in tabella (07:47/08:24); i dettagli correnti sono negli `ULTIMO_TURNO` sopra (riportare nel dossier CP se si apre).

## Deleghe (ruoli AGENTS.md 4.7)

| Ruolo | Responsabile | Task / prossimo passo | Percorsi scrivibili (task) | Revisore indipendente | Criteri completamento | Stato |
|---|---|---|---|---|---|---|
| @developer | developer | V48 W2 prossimo passo output-identico su funzione pesante (Mac), no drawPlayerCar/pose/D20/REGOLA BLOCCATA/50 Hz/GRAFICA. | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**` se assegnati, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/`, riga `STATUS_OFFICINA.md` | @developer-junior | `run_tests.sh` exit 0 ctest 27/27; `gate_t1.sh` exit 0 replay IDENTICO; resa/replay identici; report comandi/exit/misure. | [~] |
| @developer-junior | developer-junior | WJ2 review indipendente sul prossimo W2 dev; aggiorna REVIEW_V48.md + riga STATUS_OFFICINA. WJ3 solo se `../pi/` leggibile. | `motore_nuovo/test/*.cpp` se assegnato, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/`, riga `STATUS_OFFICINA.md` | @developer / verifica @capo | Review POS/NEG con comandi/exit; nessuna modifica non assegnata. | [~] |
| @grafico | grafico | WG2 fermo salvo PNG nuovo Andrea (poi solo conversione via tool previsto). | `GRAFICA/**` se PNG Andrea cambia, `motore_nuovo/dati/sprite_raw/**` solo `png_a_raw.py` se necessario, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/Dipartimento Grafico/**` | verifica @capo | `vg3_controllo.py` exit 0 se eseguito; no asset non caricati; provenance/licenza ok; handoff aggiornato. | [~] |
| @capo | capo | Coordina V48/checkpoint; non riesegue gate. | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/bacheche/capo/` | — | Dossier/registro/STATO_CORRENTE allineati; nessuna chiusura CP senza gate+review indipendente. | [~] |

## Blocchi / decisioni

- Pi 400: misure assenti → p99 V48 non chiudibile. **DEFAULT:** no-regressione Mac.
- `../pi/` fuori `sglavinated_src`: non creare/modificare. **DEFAULT:** solo lettura se presente.
- D21: capo non edita ANDREA_REVIEW. **DEFAULT A:** vg3 ok, residui auto Andrea noti invariati.
- CP-002/003/004: APERTI, nessuna review indipendente → nessuna chiusura in questo turno.
- Nessun CP chiudibile ora (nessun nuovo gate+review indipendente registrati su dossier da chiudere).

Nessuna domanda nuova ad Andrea in ANDREA_REVIEW (§7). Domande ad Andrea: nessuna (se serve -> `ANDREA_REVIEW.md` con DEFAULT). Se bloccato: `PER_CLAUDE.md`.