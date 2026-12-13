# STATI PROPOSTI — @capo (Turno 3, 2026-12-13 13:xx)

## Tappa attiva
- **V48 [~] — Pi 400, RetroPie, 60 fps** (RICHIESTA_APERTA). V47 [-] sostituito. Gate V48: p99 <= 12 ms su Pi 400 (misura Andrea) + nessuna regressione Mac; 60 fps costanti (no frame >16,7 ms in soak 6 livelli); mappa pad runner=core; RetroPie core/script coerenti. 60 Hz SOLO (no 50 Hz). Legacy 08/11/vocabolario/auto giocatore REGOLA BLOCCATA (D20 B).

## Checkpoint (nessuna chiusura)
- CP-008 CHIUSO (01/12). CP-001/005/006/007 CHIUSI.
- CP-002 (inventario grafico), CP-003 (status officina/test), CP-004 (review/archivio v4): **APERTI** — nessuna review indipendente assegnata/eseguita né prova CTest/chiusura registrata. Non chiudibili (gate+review indipendente mancanti).
- SCAMBIO_RECENTE CHK 1/2 13/12: controlli automatici (gate T1 OK, screenshot P1 OK, quota 99.4%) = **non peer review**, non chiudono CP. Gate non rieseguito dal capo.

## Handoff letti (evidenze, non review/approvazione)
- `UFFICIO/Officina/STATUS_OFFICINA.md` (13/12, riga dev 12:05 / jr 11:38): dev 12:05 W2 `drawOggettoTerra` anima==5 gabbiano (Y prima, return se Y<0), `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 (6/6, gara 4/4 replay IDENTICO, P1 IDENTICO) log `UFFICIO/Officina/Test area/gate_t1.log`; `misura_pi` non eseguito. jr 11:38 WJ1 `misura_pi` negato (perm shell) ritentato; WJ2 nessun nuovo passo; `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 28/28 (133.85s). Gate non eseguito dal jr.
- `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 12:49): WG1 merge fatto ma in TOOLS restano 2 convertitori one-off (`vg3_converti_bus_rosso.py`, `vg3_converti_berline.py`) + `vg3_controllo.py`; `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` exit 0 (sola lettura). WG2 fermo, nessun PNG Andrea/nessuna conversione. Residui noti Andrea (logo/raw mancanti auto bloccata). Zero risorse esterne/Sega.
- `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 12:05) coerente con STATUS_OFFICINA.
- `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (13/12 11:38): WJ1 bloccato perm (ora sbloccato da Claude 13/12), WJ2 arretrato.

## Review / blocchi verifica
- Peer review jr→dev POSITIVA ultima: 12/12 20:03 (copre dev 19:57). **Non rivisti:** dev 20:16, dev 09:42, dev 12:05 (W2 gabbiano). WJ2 deve coprirli tutti in un turno (RICHIESTA_APERTA).
- Nessuna review tecnica del capo. Nessun gate rieseguito dal capo.

## Deleghe (ruoli AGENTS.md, percorsi UFFICIO/out/<ruolo>/)
| Responsabile | Task | Revisore indipendente | Percorsi scrivibili (task) | Criteri completamento / prova |
|---|---|---|---|---|
| @developer | W3 soak 6 livelli (60 Hz) poi W4 caricamenti; W2 SOLO se `misura_pi` indica funzione pesante (numero prima/dopo). Non aspettare review. No drawPlayerCar/pose/REGOLA BLOCCATA. | @developer-junior (WJ2) | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, dati gioco assegnati; handoff `UFFICIO/out/developer/ULTIMO_TURNO.md`, `UFFICIO/bacheche/developer/*` | Comando+exit code+misure in ULTIMO_TURNO/STATUS_OFFICINA. W3: soak 6 livelli, nessun frame >16,7 ms (riportare max). W4: misura avvio/menu/caricamento, no >1s Mac. W2: stessa resa/replay, prima/dopo p99. |
| @developer-junior | WJ1 SUBITO (misura_pi sbloccato): `misura_pi` 6 livelli + gara sul Mac, 1 riga/livello in `REVIEW_V48.md` (media,p95,p99,max update/render/CRT). Poi WJ2 in 1 turno su TUTTI i passi dev non rivisti (20:16,09:42,12:05): ricompila run_tests, prova dedicata, 1 riga/passo. | @developer (peer) / capo verifica completezza | `motore_nuovo/test/*.cpp`, `UFFICIO/Officina/TOOL/**`; handoff `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `REVIEW_V48.md`, bacheca | WJ1: comando+exit+tabella misure. WJ2: per passo comando+exit+esito (run_tests/gate/prova dedicata) e verdetto; nessun tocco codice gameplay. |
| @grafico | WG2 fermo finché Andrea non cambia un PNG. WG1 residuo: NON cancellare i 2 `vg3_converti_*` senza indicazione Andrea/Capo (DEFAULT). Se arriva indicazione: cancella solo quelli indicati e riporta `vg3_controllo.py` exit 0. | @capo verifica evidenza (non peer review codice) | `GRAFICA/**`, `UFFICIO/Dipartimento Grafico/**`, `motore_nuovo/dati/sprite_raw/**` solo via `png_a_raw.py` se PNG Andrea cambia; handoff `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` | Nessuna modifica non richiesta. Se conversione: comando+exit+file toccati+licenza/provenienza. vg3_controllo.py exit 0. |

## Decisioni / domande per Andrea (DEFAULT, si prosegue)
- **D21 (gia' in STATO_CORRENTE, DEFAULT A):** residui vg3 noti auto Andrea restano; non confermato da Andrea. Capo non edita ANDREA_REVIEW.
- **Q-V48-WG1 (DA TRASCRIVERE in ANDREA_REVIEW.md da Andrea/Claude — capo non puo' editarlo):** in `UFFICIO/Dipartimento Grafico/TOOLS/` restano `vg3_converti_bus_rosso.py` e `vg3_converti_berline.py` (one-off 20/11). WG1 chiede "un solo script vg3 in TOOLS". **DEFAULT B (proposto):** lasciarli fermi (non usati, non rompono) finché Andrea non chiede pulizia; alternativa A: cancellarli ora. Si prosegue con DEFAULT B.
- **Pi 400:** nessuna misura; gate p99 Pi non chiudibile. DEFAULT: no-regressione Mac.
- **`../pi/` fuori sglavinated_src:** non creare/modificare. DEFAULT: usare solo se leggibile.

## Stato proposto
- V48: **[~]**. Nessun CP da chiudere. Prossima azione capo: registrare review jr WJ2 quando arriva (copre 20:16/09:42/12:05) e aggiornare CP/STATO solo con evidenze.