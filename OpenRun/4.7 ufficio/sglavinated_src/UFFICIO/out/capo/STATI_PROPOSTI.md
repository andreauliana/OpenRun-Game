# STATI PROPOSTI — Capo (V48, Turno 5 ora 8/12 coord conferma 2, 2026-12-15)

Fonti: `TAPPE.md`, `ANDREA_REVIEW.md` (precedenza assoluta; §7 nessuna RISPOSTA DI ANDREA nuova; D20 B chiusa; D21/Q-WG1 DEFAULT non confermati), `DIREZIONE_ARTISTICA.md`, `CONTROLLO.md`, `AGENTS.md`, `RICHIESTA_APERTA.md` (V48 [~]), `SCAMBIO_RECENTE.md` (CHK 1-3 auto 15/12, verdi = non peer review), `STATO_CORRENTE.md`+ultime `REGISTRO_REVISIONI.md`, handoff dev/jr/gf/Officina. Gate non rieseguito dal capo.

## Tappa attiva / gate
- **V48 [~]** unico blocco. Gate: p99 <= 12 ms su Pi 400 di Andrea (`../pi/`) su tutti i livelli; finché manca misura: no-regressione Mac + `misura_pi`. 60 Hz solo. Legacy 08/11/vocabolario/`drawPlayerCar`+pose REGOLA BLOCCATA (D20 B solo 2 commit storici).

## Checkpoint
| CP | Stato proposto | Motivo |
|---|---|---|
| CP-002 inventario grafico | APERTO | nessuna review indipendente/chiusura registrata |
| CP-003 status officina/test | APERTO | nessuna review indipendente/chiusura registrata |
| CP-004 review/archivio v4 | APERTO | nessuna review indipendente/chiusura registrata |
| CP-005/006/007/008 | CHIUSI | invariati |

**0 CP chiudibili**: nessun CP con gate+review indipendente autore≠revisore registrata nel dossier. CHK auto SCAMBIO non sono peer review.

## Deleghe (ruoli AGENTS 4.7)
| Task | Responsabile | Revisore indipendente | Percorsi scrivibili (task) | Criterio / prova |
|---|---|---|---|---|
| W2 hotspot Pi 400 (solo se misura reale) | @developer | @developer-junior | `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**`, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/` | misura `misure_pi400/<data>/riepilogo.txt`: 1 funzione pesante da `misura_pi`, prima/dopo stesso formato, resa+replay identici, `gate_t1.sh` exit 0. Senza misura: **FERMO**. |
| WJ2 review prossimo passo dev | @developer-junior | @developer (peer) | `motore_nuovo/test/*.cpp` (solo se serve), `UFFICIO/out/developer-junior/REVIEW_V48.md`, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/` | 1 riga per passo: comando esatto, exit code, verdetto; NEGATIVO => blocca e assegna fix autore. Niente da fare senza nuovo passo dev. |
| WG2 converti solo PNG nuovo Andrea | @grafico | @developer-junior (se cambia asset) | `GRAFICA/**`, `motore_nuovo/dati/sprite_raw/**` (solo `png_a_raw.py`), `UFFICIO/Dipartimento Grafico/**`, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/` | nessun PNG nuovo => fermo (1 riga diario). Se PNG cambia: converti, `vg3_controllo.py` exit 0, catalogo/licenza ok, handoff aggiornato. |

## Evidenze handoff
- Dev 14/12 09:04: post-merge V49, `gate_t1.sh` exit 0 (6/6, gara 4/4 replay IDENTICO, P1 OK); W2 fermo no Pi. Log `UFFICIO/Officina/Test area/gate_t1.log`.
- Jr 14/12 19:25: `gate_t1.sh` exit 0; WJ2 fino PR #154/#155 POS 0 bloccanti; nessun nuovo passo dev. Log `UFFICIO/Officina/Test area/gate_t1.log`.
- Gf 14/12 09:44: WG2 fermo, `vg3_controllo.py` exit 0 (0 conv, 0 contenuto diverso).

## Blocchi / decisioni (DEFAULT, non approvazioni)
- Pi 400 misure assenti: W2 BLOCCATO lato gate Pi (DEFAULT: no-regressione Mac+misura_pi). Non inventare misure.
- D21 DEFAULT A non confermato: residui vg3, non toccare. Non scrivere ANDREA_REVIEW.
- Q-V48-WG1 DEFAULT B non confermato: 2 `vg3_converti_*` one-off fermi. Non scrivere ANDREA_REVIEW.
- `../pi/` fuori sglavinated_src: non creare/modificare. Nessuna domanda nuova ad Andrea.

## Esito
Nessun CP chiuso/aperto. FINITO: no (V48 [~], attesa misura Pi 400 / conferme Andrea).