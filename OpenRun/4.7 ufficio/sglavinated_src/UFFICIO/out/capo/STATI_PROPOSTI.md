# STATI PROPOSTI — capo (Turno 1 ora 1/12 coord6, 2026-12-17, V48)
Tappa attiva: **V48 [~] Pi 400/RetroPie/60fps** (RICHIESTA_APERTA). Gate V48: p99<=12ms su Pi 400 reale (`../pi/`, mancante) OPPURE no-regressione Mac+`misura_pi` (DEFAULT). 60 Hz solo. Gate T1 ultimo verde: dev 14/12 09:04 `gate_t1.sh` exit 0; CHK auto 16/12 gate T1/screenshot P1 OK (non peer review). Gate non rieseguito dal capo.
Legacy 08/11, vocabolario, `drawPlayerCar`/pose/AUTO_GIOCATORE_* bloccati (D20 RISPOSTA B). G1 sponsor annullato.

## Stati checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 MIG1 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 Status Officina/test | APERTO | handoff presente, manca review indipendente + prova/motivazione |
| CP-004 Coerenza doc 4.7 | APERTO | nessuna review indipendente registrata |
| CP-008 | CHIUSO (01/12) | review jr POSITIVA + gate_t1 exit 0 |
| Nuovi CP | nessuno | nessun gate+review indipendente nuova |
**0 CP chiudibili** (manca gate+review indipendente; CHK auto non è peer review).

## Handoff verificati
- Dev `UFFICIO/out/developer/ULTIMO_TURNO.md` (17/12 08:00): V48 W3 soak 30000f 6 livelli, `prova_gate ... soak` exit 0 6/6 replay IDENTICO; picchi isolati jitter OS; nessuna modifica codice; W2 fermo no misure Pi 400. Ultimo gate verde 14/12 09:04 exit 0.
- Jr `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `REVIEW_V48.md` (14/12 19:25): gate_t1 exit 0, 6/6 0 fuori, gara 4/4 IDENTICO, freq 60/50 OK; WJ2 fino PR#155 POS 0 bloccanti.
- Grafico `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (17/12 08:31): `vg3_controllo.py` exit 1 (sola lettura), 0 conv, residui decisione Andrea; no modifiche GRAFICA/raw/script.
- Officina `UFFICIO/Officina/STATUS_OFFICINA.md` coerente (riga dev 17/12).

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi | Criterio completamento |
|---|---|---|---|---|
| W2 hotspot Pi 400 (solo se misure reali) | @developer | @developer-junior (WJ2) | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/` | misura_pi prima/dopo su hotspot reale, replay IDENTICO, gate_t1 exit 0; no drawPlayerCar/pose/legacy. DEFAULT: fermo senza misure Pi 400 |
| WJ2 review prossimo passo dev (o verifica soak W3 se utile) | @developer-junior | @developer (se jr tocca codice) / @capo verifica prove | `motore_nuovo/test/*.cpp` (se serve), `UFFICIO/out/developer-junior/REVIEW_V48.md`, `UFFICIO/out/developer-junior/` | run_tests/ctest verde, prova dedicata, 1 riga per passo; 0 bloccanti |
| WG2 fermo salvo PNG Andrea | @grafico | @capo verifica catalogo/licenza (non peer review) | `GRAFICA/**`, `motore_nuovo/dati/sprite_raw/**` solo via `png_a_raw.py`, `UFFICIO/out/grafico/` | nessuna conversione non richiesta; vg3 exit 0 solo dopo decisione Andrea; provenienza/licenza ok |
| Coord/checkpoint | @capo | — (no auto-review tecnica) | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | stati/evidenze tracciati; CP chiuso solo con gate+review indipendente+decisione |

## Blocchi / decisioni (DEFAULT, si prosegue)
- `../run.sh` assente (CHK auto 16/12 09:42+12:16; fuori perimetro). **DEFAULT:** Andrea/Claude ripristina `../run.sh` o adegua `../strumenti/verifica.sh`.
- D21 residui vg3: **DEFAULT A** (non confermato) — non convertire/catalogare/cancellare; attendere Andrea.
- Q-V48-WG1 due `vg3_converti_*`: **DEFAULT B** (non confermato) — lasciare fermi.
- W2 fermo: nessuna misura Pi 400 reale. **DEFAULT:** no micro-ottimizzazioni.
- CP-002/003/004 restano APERTI.
- Domande nuove per Andrea: nessuna. (D20 ha RISPOSTA B; D21/Q-WG1 hanno DEFAULT, si prosegue.) | FINITO no.
