# STATI PROPOSTI — V51 (Turno 1 ora 0/12, 2026-12-22, @capo)

**Tappa attiva:** V51 [~] (RICHIESTA_APERTA). Base legacy 08/11, lavoro dic 2025 PR#176-185 e REGOLA BLOCCATA (drawPlayerCar/pose/HUD/paletti/sponsor) intoccabili. Additivo dietro chiavi config; 60 Hz; Pi 400 <=12 ms. V49 [x].

## Checkpoint
- **CP-008** CHIUSO (01/12). **CP-002/003/004** APERTI, non chiudibili (manca review indipendente/gate registrati in dossier).
- Nessun CP chiudibile. CHK1 auto 22/12 09:04 gate_t1 exit 0 (SCAMBIO_RECENTE, non peer). Nessun gate capo.

## Stati per passo (handoff 22/12)
| Passo | Resp. | Stato | Prova / review | Blocco |
|---|---|---|---|---|
| U1 giro completo | @developer | FATTO (dichiarato dev) | Dev turno prec: soak+gara 4 percorsi. | Nessun log riesaminato da capo. |
| U2 costo novità dic | @developer | FATTO (dichiarato dev) | Dev turno prec. | Tabella non riletta da capo. |
| U3 alleggerire lv_03 | @developer | CHIUSO [x] | RICHIESTA: guadagno piccolo, no riapertura senza misure Pi. | Misure Pi assenti. |
| U4a urti_leggibili | @developer | FATTO (codice) | Jr 22/12 UJ2: **POSITIVA parziale** (ciglio/centrifuga/testacoda no suonaUrto/shake, fisica invariata; misura_urti conteggi identici; gara IDENTICO chiave off). | Chiede ok Andrea prima di accendere (chiave spenta). |
| U4b urti_a_schermo | @developer | DA CORREGGERE | Jr 22/12 UJ2: **NEGATIVA**. `misura_urti 10 0 1 1` senza-contatto 0 ma errore curva rivale 17px / traffico 31px (>14). Chiave off: core_pari 6lv+gara IDENTICI (0 diff). | Criterio U4b non soddisfatto; non accendere. |
| U5 rotatorie/viale lv_03 | @developer | FATTO | Dev 22/12 08:43: prova_gate gara lv_03 exit 0 (DS 152.1/3 inc1 sovr0, DD 135.5/1 inc0 sovr0 replay ID); tempi DS exit 0 (3 gare arrivo); smoke lv_03 exit 0 replay ID. | Review jr manca. |
| U6 schede chiavi spente | @developer | PARZIALE/BLOCCATO | Dev 22/12 09:11: prove/PPM per cielo_musica,pausa_menu,curva_pulita,guida_leggibile,carattere_rivali,gara (tutte off). Log `Test area/v51_u7_turno2/misura.txt` (U7). | Sandbox nega mkdir/cp/ln/edit su copia dati; misura_pi on/off e foto menu_radio/fondi_lastricato/fondi_guado bloccate (regola 6). |
| U7 misura dopo commit | @developer | FATTO (turno) | Dev 22/12 09:11: `misura_pi 5s` 6lv+gara exit 0; p99 1.31/0.99/1.35/1.27/1.48/0.99 gara 1.23, 0% oltre budget. | Mac; Pi 400 assente. |
| UJ1 ctest | @developer-junior | FATTO (22/12) | 08:16 `run_tests.sh` exit 0 ctest 36/36 PASS. | — |
| UJ2 review U4a/U4b | @developer-junior | FATTO (U4b NEG) | 22/12 08:48: U4a POS parziale; U4b NEG (vedi sopra). Baseline OFF/ON misurata. | Attende fix U4b poi re-review. |
| UJ3 core_pari 6lv | @developer-junior | FATTO | 22/12 08:48: gara+lv_01..lv_06 IDENTICI exit 0 (0 diff, 2058000 campioni). | — |
| UJ4 tempi 4 percorsi | @developer-junior | FATTO | 21/12 13:27: `tempi` SS/SD/DS/DD exit 0, margine min +9.0s. | — |
| UJ5 libretro Mac | @developer-junior | FATTO | 21/12: build libretro Mac exit 0. Pi da GitHub. | — |
| UG1 inventario grafiche | @grafico | NON AVVIATO | Nessun handoff V51. | — |
| UG2 coerenza 6 livelli | @grafico | NON AVVIATO | Nessun handoff V51. | — |
| UG3 conversione PNG Andrea | @grafico | IN ATTESA | Solo se Andrea cambia PNG. | — |

## Delega / prossimo passo (ruoli 4.7)
- **@developer** (`UFFICIO/out/developer/`): correggere **U4b** finché `misura_urti 10 0 1 1` dà errore curva <=14px e senza-contatto 0, senza ridurre urti reali; chiave off = `gara` IDENTICO. Poi sbloccare **U6** (misura_pi on/off + foto menu_radio/fondi_lastricato/fondi_guado) usando copia dati in Test area senza toccare `motore_nuovo/dati/config.json` (regola 6) — se sandbox blocca, segnalare comando esatto in ULTIMO_TURNO. Poi U5 review-ready. No legacy/pose/HUD/sponsor.
- **@developer-junior** (`UFFICIO/out/developer-junior/`): UJ1 al prossimo cambio codice. Appena dev consegna fix U4b: UJ2 re-review (misura_urti OFF/ON, gara IDENTICO chiave off, core_pari 6lv). Review U5 se dev la chiede.
- **@grafico** (`UFFICIO/out/grafico/`): UG1 inventario grafiche dicembre (sola lettura) poi UG2 coerenza 6 livelli; UG3 solo su PNG nuovi Andrea. Non toccare GRAFICA/auto/sponsor/personaggi.
- **@capo**: chiudere CP solo con gate+review indipendente positiva registrata. D21 solo dopo U6 completo. D22 pronta (UJ4 fatto): proporre ad Andrea/Claude scrittura in ANDREA_REVIEW.

## Decisioni/blocchi
- D20 B chiusa. §7 nessuna APERTA. D21 non pronta (U6 parziale). **D22 pronta (proposta per Andrea/Claude, NON scritta da capo):** `tempo_extra_fattore`? margini min +9.0s su 4 percorsi (UJ4 21/12). DEFAULT = 0,8 (non cambiare). Opzioni A) tenere 0,8 B) 0,9.
- U4b NEGATIVA: criterio contatto curva non soddisfatto (17/31px > 14). U4a ok ma chiavi restano spente.
- U6 bloccato da sandbox + regola 6 (copia dati). Serve soluzione operativa nel perimetro consentito.
- Pi 400 misure assenti (DEFAULT no-regressione Mac+misura_pi). `../pi/` fuori perimetro.
- CMakeLists/game.cpp fix drawRaggioUfo non committati (nota da STATO precedente). Residuo storico: `GRAFICA/sponsor/brinis_udine/cartellone_neon.png` cancellato non committato (solo Andrea).
- Nessuna domanda scritta da capo in ANDREA_REVIEW (permesso solo Andrea/Claude). Proposta D22 riportata qui.
