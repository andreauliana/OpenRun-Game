# STATI PROPOSTI — @capo (2026-12-14 Turno 1, ora 0/12)

## Tappa/blocco attivo
- V48 [~] (Pi 400, RetroPie, 60 fps). Riferimento: RICHIESTA_APERTA.md. Legacy 08/11 + vocabolario + auto giocatore REGOLA BLOCCATA (D20 B chiusa). 60 Hz solo.

## Checkpoint
- CP-002/003/004: APERTI, nessuna review indipendente registrata -> **non chiudibili** (restano APERTI).
- CP-008: CHIUSO (01/12). Nessun nuovo CP apribile/chiudibile: nessun gate+review indipendente nuovo registrato.

## Verifiche (handoff letti, capo non riesegue gate)
- @developer 14/12 09:04 (ULTIMO_TURNO): verifica post-merge V49 (HEAD 19b5834), nessuna modifica codice/dati. `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 (6/6, gara 4/4, replay IDENTICO, screenshot P1 OK, freq 60/50 OK). Log: `UFFICIO/Officina/Test area/gate_t1.log` (fuori git). W2 fermo (no misure Pi 400).
- @developer-junior 14/12 09:07 (ULTIMO_TURNO + REVIEW_V48): WJ2 POS su dev 09:04. `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_v48_dev0904_1412" lv_05_spray smoke` exit 0, replay IDENTICO. 0 bloccanti.
- @grafico 14/12 08:57 (STATUS_GRAFICO_PER_CAPO): WG2 fermo. `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` exit 0 (14/12 09:21). 0 risorse esterne. Handoff, non approvazione.
- SCAMBIO_RECENTE CHK 1-3 13/12: controlli automatici, **non peer review**.

## Gate V48 (stato)
- W1/W3/W4/WJ1/WJ3/WG1: dichiarati fatti dagli handoff; W3/W4 senza prova ripetibile nel repo (segnalato STATO_CORRENTE/VERIFICA 13/12) -> non dichiarare chiusi dal capo oltre lo stato handoff.
- W2: BLOCCATO da assenza misure Pi 400 reali (`misure_pi400/<data>/riepilogo.txt`). DEFAULT: no-regressione Mac + `misura_pi` prima/dopo solo se hotspot reale.

## Deleghe (ruoli 4.7 AGENTS.md)
| Task | Responsabile | Revisore indipendente | Percorsi (task) | Criterio completamento |
|---|---|---|---|---|
| W2 solo con misura Pi 400 Andrea o hotspot reale da `misura_pi` (prima/dopo, 1 funzione/turno, no drawPlayerCar) | @developer | @developer-junior | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/`, `UFFICIO/Officina/STATUS_OFFICINA.md` | misura prima/dopo in ULTIMO_TURNO + gate_t1 exit 0 + review jr POS; senza Pi 400: FERMO |
| WJ2 su prossimo passo dev (se esce) | @developer-junior | @developer (peer) | `motore_nuovo/test/*.cpp` (solo se serve), `UFFICIO/out/developer-junior/`, `UFFICIO/Officina/STATUS_OFFICINA.md` | comando+exit code+misure in REVIEW_V48; 0 bloccanti o NEG motivato |
| WG2: convertire solo se Andrea cambia PNG | @grafico | @developer o @developer-junior (review indipendente se consegna) | `GRAFICA/**`, `UFFICIO/Dipartimento Grafico/**`, `motore_nuovo/dati/sprite_raw/**` (solo png_a_raw.py), `UFFICIO/out/grafico/` | vg3_controllo.py exit 0 + provenienza/licenza; altrimenti fermo |

## Blocchi / decisioni necessarie (Andrea/Claude)
- Misure Pi 400 assenti: W2 non chiudibile. **DEFAULT:** nessuna micro-ottimizzazione senza numero.
- D21 DEFAULT A (residui vg3 auto Andrea) non confermato da Andrea. Capo non edita ANDREA_REVIEW.
- Q-V48-WG1 (2 `vg3_converti_*` one-off): DEFAULT B lasciare fermi. Trascrizione in ANDREA_REVIEW solo Andrea/Claude.
- `../pi/` fuori `sglavinated_src/`: non creare/modificare (DEFAULT usare solo se leggibile).
- Nessuna domanda nuova con RISPOSTA DI ANDREA; §7 ANDREA_REVIEW = "Nessuna aperta". Non creo FINITO (V48 [~]).
