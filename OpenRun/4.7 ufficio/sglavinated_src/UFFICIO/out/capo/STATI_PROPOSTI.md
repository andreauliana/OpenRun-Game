# STATI PROPOSTI — @capo (2026-12-14 Turno 1, ora 0/12)
- **Tappa/blocco attivo:** V48 [~] (Pi 400, RetroPie, 60 fps). Riferimento: RICHIESTA_APERTA.md. Legacy 08/11+vocabolario+auto giocatore/`drawPlayerCar` REGOLA BLOCCATA (D20 B chiusa). 60 Hz solo.

## Checkpoint
- CP-002/003/004 APERTI: nessuna review indipendente registrata nei dossier -> **non chiudibili** (restano APERTI).
- CP-001/005/006/007/008: non oggetto di chiusura in questo turno (CP-008 gia' CHIUSO). Nessun gate+review indipendente nuovo registrato -> nessuna chiusura.

## Verifiche (handoff letti; capo non esegue gate)
- @developer 14/12 09:04 (ULTIMO_TURNO, post-merge V49 HEAD 19b5834, no-code): `gate_t1.sh` exit 0 (6/6, gara 4/4, replay IDENTICO, P1 OK, freq 60/50 OK). Log: `UFFICIO/Officina/Test area/gate_t1.log` (fuori git). W2 fermo (no misure Pi 400).
- @developer-junior 14/12 09:36 (ULTIMO_TURNO + REVIEW_V48, WJ2 PR #154 HEAD 9a17f0c): POSITIVO 0 bloccanti; `prova_gate` smoke lv_03 exit 0 + lv_05 exit 0, replay IDENTICO. `gate_t1.sh`/`run_tests.sh` non rieseguiti dal jr su HEAD nuovo. Residuo: gate_t1/gate visivo menu-LOADING su HEAD 9a17f0c al developer.
- @grafico 14/12 09:39 (STATUS_GRAFICO_PER_CAPO): WG2 fermo. `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` exit 0. 0 risorse esterne. Handoff, non approvazione.
- SCAMBIO_RECENTE CHK 1-3 13/12: controlli automatici, **non peer review**.

## Gate V48
- W1/W3/W4/WJ1/WJ3/WG1: dichiarati fatti da handoff (W3/W4 senza prova ripetibile nel repo, per nota STATO/VERIFICA 13/12) -> non dichiarati chiusi dal capo oltre handoff.
- W2: BLOCCATO senza misure Pi 400 reali (`misure_pi400/<data>/riepilogo.txt`). DEFAULT: no-regressione Mac + `misura_pi` prima/dopo solo se hotspot reale.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi (task) | Criterio completamento |
|---|---|---|---|---|
| W2 solo con misura Pi 400 Andrea o hotspot reale da `misura_pi` (1 funzione/turno, prima/dopo; no drawPlayerCar/auto) | @developer | @developer-junior | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/`, `UFFICIO/Officina/STATUS_OFFICINA.md` | misura prima/dopo in ULTIMO_TURNO + `gate_t1.sh` exit 0 + review jr POS; senza Pi 400: FERMO |
| WJ2 sul prossimo passo dev (se/quando esce); segnalare se serve gate_t1 su HEAD 9a17f0c | @developer-junior | @developer (peer) | `motore_nuovo/test/*.cpp` (solo se serve), `UFFICIO/out/developer-junior/`, `UFFICIO/Officina/STATUS_OFFICINA.md` | comando+exit code+misure in REVIEW_V48; 0 bloccanti o NEG motivato |
| WG2: convertire solo se Andrea cambia PNG | @grafico | @developer o @developer-junior (review indipendente se consegna) | `GRAFICA/**`, `UFFICIO/Dipartimento Grafico/**`, `motore_nuovo/dati/sprite_raw/**` (solo png_a_raw.py), `UFFICIO/out/grafico/` | `vg3_controllo.py` exit 0 + provenienza/licenza; altrimenti fermo |

## Blocchi / decisioni (Andrea/Claude)
- Misure Pi 400 assenti: W2 non chiudibile. **DEFAULT:** nessuna micro-ottimizzazione senza numero.
- D21 DEFAULT A (residui vg3 auto Andrea) non confermato. Capo non edita ANDREA_REVIEW.
- Q-V48-WG1 (2 `vg3_converti_*` one-off): DEFAULT B lasciare fermi. Trascrizione in ANDREA_REVIEW solo Andrea/Claude.
- `../pi/` fuori `sglavinated_src/`: non creare/modificare (DEFAULT usare solo se leggibile).
- Nessuna RISPOSTA DI ANDREA nuova; §7 ANDREA_REVIEW = "Nessuna aperta". Nessun FINITO (V48 [~]).
