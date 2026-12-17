# Stato corrente — OpenRun 4.7

> **Claude 17/12 (con Andrea):** V48 CHIUSO [x]. Nuovo blocco **V49** in RICHIESTA.md (pausa che torna al menu, rivali con carattere, tempi, curva pulita, guida leggibile, cielo musicale, resa). Corretti: bidone e cespuglio lv_05, `run.sh` ora in `../strumenti/`, link dell'installer in `../pi/`. `ctest -j1` 30/30. Tolte 34 righe ripetute del registro (riassunte in 2). Mac, Pi (Buster ARM) e browser li prova GitHub a ogni push (workflow Piattaforme). Se nulla cambia: il capo scrive una riga nel diario e si ferma.

> **Verifica Claude 13/12 sera (main 5e2e5cd, ciclo fermo per limite gratuito):** lavoro agenti 01-13/12 tutto tenuto. Build pulita, `ctest -j1` 28/28. Resa identica PROVATA: hash di 37.800 frame (6 livelli + gara, 90 s) uguali fra codice del 01/12 e di oggi, CRT compreso. `drawPlayerCar`/`drawHud` identici al 01/12. Paletti (`drawRoadsideMarkers`) ritoccati il 02-03/12 con micro-ottimizzazioni identiche: area chiusa, non ritoccarla piu'. Dettaglio e proposte di pulizia: `UFFICIO/archivio_per_claude/VERIFICA_AGENTI_13DIC.md` (per Andrea/Claude).
> **Senza prova nel repo (segnalati, non modificati):** W3 chiuso con un frame lv_02 da 22,66 ms (soglia 16,7, non ripetuto); W4 solo nel diario; `Test area/gate_t1.log` e' fuori da git.

> Scheda di avvio. Aggiornata: 2026-12-17 (Turno 1 ora 1/12 coord6, @capo). Fonti: TAPPE, ANDREA_REVIEW (prec. ass., §7 nessuna aperta; D20 B chiusa; D21/Q-WG1 DEFAULT non confermati), DIREZIONE_ARTISTICA, CONTROLLO, AGENTS, RICHIESTA_APERTA V48, SCAMBIO_RECENTE (CHK auto 16/12: ERRORE ../run.sh fuori perimetro; gate/screenshot P1/T1 OK; non peer review), handoff grafico/officina/dev/jr, REGISTRO/CP. Legacy 08/11+vocabolario+drawPlayerCar/pose REGOLA BLOCCATA. 60 Hz solo. Gate non rieseguito dal capo.

| Campo | Stato |
|---|---|
| Fase | v4.7: **V48 [~] — Pi 400, RetroPie, 60 fps**. W1/W3/W4/WJ1/WJ2/WJ3/WG1 dichiarati fatti (W3/W4 senza prova ripetibile nel repo). W2 fermo senza misure Pi 400 reali. V47 sostituito. Base legacy 08/11/vocabolario NON si toccano. |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI (nessuna review indipendente; non chiudibili). Nessun CP chiudibile (manca gate+review indipendente). |
| Stato attività | T1 1/12 coord6 (17/12, capo): 0 CP chiudibili. Blocco esterno: `../run.sh` assente (fuori perimetro) — DEFAULT Andrea/Claude ripristina/adegua. Dev 17/12 08:00 W3 soak 30000f 6 livelli exit 0 6/6 replay IDENTICO, picchi jitter OS, no codice; W2 fermo no misure Pi 400. Jr 14/12 19:25 gate_t1 exit 0; WJ2 fino PR #155 POS 0 bloccanti. Gf 17/12 08:31 WG2 fermo, `vg3_controllo.py` exit 1 (0 conv, residui decisione Andrea). CHK auto 16/12 non peer review. |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | Peer review dev↔jr. WJ2 copre fino a PR #155/HEAD a64a3f1 (POS 0 bloccanti). Nessun passo dev W1-W4 aperto non revisionato; soak W3 17/12 è esecuzione prova (non modifica codice) — jr puo' registrare verifica se utile. |
| Build/test | Claude 13/12: ctest -j1 28/28, 37.800 frame identici al 01/12. Dev 17/12 08:00 prova_gate soak 6 livelli exit 0 replay IDENTICO. Dev 14/12 09:04 gate_t1 exit 0. Jr 14/12 19:25 gate_t1 exit 0. CHK auto 16/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo. 60 Hz solo. |
| Limite prova | macOS/headless; Pi 400 non verificato; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31, WG2 fermo; vg3 exit 1 sola lettura, residui pendenti decisione Andrea)
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (17/12 08:00, W3 soak 30000f 6 livelli exit 0 replay IDENTICO; W2 fermo no misure Pi 400; ultimo gate verde 14/12 09:04 exit 0)
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `UFFICIO/out/developer-junior/REVIEW_V48.md` (14/12 19:25/19:10 WJ2 fino PR #155 POS 0 bloccanti)
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (agg. 18/11, riga dev 17/12; coerente)

## Prossime azioni
1. @developer: FERMO salvo misura Pi 400 Andrea (`../pi/`) o hotspot reale da `misura_pi` con prima/dopo; no micro-ottimizzazioni; no drawPlayerCar/pose. (run.sh fuori perimetro: non toccare.)
2. @developer-junior: WJ2 solo su prossimo passo dev se/quando esce; opzionale verifica riga soak W3 17/12 (nessun codice toccato).
3. @grafico: WG2 fermo salvo PNG nuovo Andrea; non convertire/catalogare/cancellare residui vg3 (DEFAULT A D21).
4. @capo: nessun CP chiudibile; aprire/chiudere CP solo con gate+review indipendente registrata.

## Blocchi / decisioni
- **`../run.sh` assente** (CHK 16/12 09:42+12:16 + dev 09:47): fuori perimetro sglavinated_src. **DEFAULT:** Andrea/Claude ripristina `../run.sh` o adegua `../strumenti/verifica.sh`.
- **D20 (RISPOSTA DI ANDREA B, 27/11):** ottimizzazioni drawPlayerCar tenute; drawPlayerCar/pose REGOLA BLOCCATA.
- **D21 (DEFAULT A, non confermato Andrea):** residui vg3. Capo non edita ANDREA_REVIEW. Proseguire con DEFAULT A.
- **Q-V48-WG1 (DEFAULT B, non confermato Andrea):** 2 `vg3_converti_*` one-off. Lasciare fermi. Proseguire.
- **Pi 400 misure assenti:** gate V48 p99 non chiudibile. **DEFAULT:** no-regressione Mac + misura_pi. W2 fermo.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. **DEFAULT:** usare solo se leggibile.
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata.
- **VG3 exit 1 (16/12):** residui pendenti decisione Andrea (2 raw lv05 senza PNG, 6 PNG senza raw); non convertire. DEFAULT: attendere Andrea.

Cronologia: `REGISTRO_REVISIONI.md`. Template: `TEMPLATE_CHECKPOINT.md`.
