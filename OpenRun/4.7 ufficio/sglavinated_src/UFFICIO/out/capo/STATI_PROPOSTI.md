# STATI PROPOSTI — CAPO (2026-12-29 T2(2/12))

Base: TAPPE.md (Tappa 1 gate soddisfatto da legacy/v4.7; build pulita/no crash 5 min confermati da auto-gate). V51 [~] attivo (ANDREA_REVIEW prec. ass.). Nessun CP chiudibile (CP-002/003/004 APERTI, CP-008 CHIUSO). Nessuna review+gate nuova che chiuda un checkpoint.

## Stati proposti (V51)
| Passo | Stato proposto | Evidenza | Blocco |
|---|---|---|---|
| U4a urti_leggibili | **FATTO codice+prova dev, REVIEW UJ2 POS** | dev 11:34 gara ON/OFF 4/4 IDENTICO exit 0; UJ2 POS misura_urti. Chiave repo spenta. | Attesa prova/decisione Andrea (no D aperta). |
| U4b urti_a_schermo | **PARZIALE** | dev 03:48 misura_urti OFF/ON e0 + gara OFF 4/4 ID e0; manca gara IDENTICO 4 percorsi ON/OFF urti_a_schermo esplicita. UJ2 misura_urti POS. | Evidenza gara ON/OFF mancante; poi UJ2. |
| U5 rotatorie/viale lv_03 | **PARZIALE** | dev 22:01 gara 4/4 IDENTICO e0 + misura_urti e0; no fix. | manca p99/frame esplicito + UJ2. |
| U6 schede chiavi | **IN CORSO** | pausa_menu/carattere_rivali/curva_pulita: UJ2 POS. menu_radio: fatto (manca UJ2). dev 23:47: misura 5s urti_leg/urti_schermo e0 (no costo sist.) ma mancano foto e gara ON. Mancano guida_leggibile,cielo_musica e foto/gara complete per altre. | U6 incompleto => D21 non pronta. |
| U7 regresso p99 | **MONITORAGGIO** | dev 29/12 00:12: misura_pi 5s exit 0 (commit 5a520d0) p99 1.06/1.53/1.82/1.87/1.55/1.62/gara 3.38 ms, 0%>budget, no regresso evidente. Regresso 6/7 vs a0ec0628 segnalato prima ma assoluti ok. | Se Pi mostra problema o Andrea chiede: indagare. |
| UJ1 ctest | **VERDE** | jr 29/12 00:04 run_tests.sh exit 0, 36/36, 216.15s, HEAD 05f06aff. | prossimo primo turno giornata. |
| UJ2 U4a/U4b misura_urti/U6(3)/U7 | **POSITIVE** | REVIEW_V51.md. | restano U5, menu_radio, U4b gara ON/OFF, nuove schede U6. |
| UJ3 core 6 livelli | **POSITIVE** | lv03-06 IDENTICI (Claude/jr). | nessuno. |
| UG3 conversioni | **NO-OP** | gf 29/12 00:16 controlla_png_nuovi_g4.py exit 0, 0 PNG nuovi. | solo se Andrea cambia PNG. |

## Deleghe (ruoli AGENTS.md)
| Ruolo | Responsabile | Task prossimo | Percorsi | Criterio completamento |
|---|---|---|---|---|
| developer | @developer | 1) Produrre prova gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo` (toggle su copia dati, config repo resta spenta) e riportare comando+exit+esito. 2) Completare U6: per ogni chiave rimanente (guida_leggibile,cielo_musica e chiavi senza foto/garaON) foto on/off stesso punto + misura_pi on/off + gara IDENTICO off; 1 riga/chiave. 3) U7 al prossimo commit src/dati. | `motore_nuovo/src/**`, `motore_nuovo/dati/**` (config repo non cambiare per prove), `UFFICIO/Officina/Test area/v51_*`, `UFFICIO/out/developer/`, `UFFICIO/bacheche/developer/` | Comandi+exit code+misure in ULTIMO_TURNO; chiavi repo spente; replay/gara IDENTICO a chiave spenta. |
| developer-junior | @developer-junior | 1) UJ2 review U5 e U6 menu_radio (ricompila, prova dedicata, misura_pi prima/dopo, gara IDENTICO off). 2) UJ2 U4b quando dev fornisce gara ON/OFF. 3) UJ1 primo turno giornata (fatto oggi). | `motore_nuovo/test/**` (solo se richiesto), `UFFICIO/Officina/Test area/`, `UFFICIO/out/developer-junior/REVIEW_V51.md`, `UFFICIO/out/developer-junior/`, `UFFICIO/bacheche/developer-junior/` | Riga per passo in REVIEW_V51.md con comando/exit/esito (POSITIVA/NEGATIVA+motivo). |
| grafico | @grafico | UG3: convertire solo se Andrea cambia un PNG; altrimenti no-op. Non toccare sponsor/auto/pose salvo conversione richiesta. | `GRAFICA/**` (solo originali/catalogo), `motore_nuovo/dati/sprite_raw/**` via tool, `UFFICIO/Dipartimento Grafico/**`, `UFFICIO/out/grafico/`, `UFFICIO/bacheche/grafico/` | Se conversione: comando+exit+raw aggiornato+catalogo; se no-op: 1 riga diario/ULTIMO_TURNO. |

## Decisioni per Andrea (DEFAULT, proseguire senza attesa)
- **D22** (PRONTA, da registrare in ANDREA_REVIEW da Andrea/Claude; capo no perm): `tempo_extra_fattore`? DEFAULT **0,8** (invariato). Alternative: 0,9 / altro.
- **D21** (quando U6 completo): quali chiavi spente accendere? DEFAULT **tutte spente**. Dipende da schede U6 complete.

## Blocchi
- Capo non puo' editare `ANDREA_REVIEW.md` (serve Andrea/Claude per registrare D22).
- Pi 400 misure assenti (rischio su U7 regresso p99).
- `../pi/` e `.github/` fuori perimetro.
- Gate auto 29/12 00:12 OK ma non peer review.
- Nessun file creato fuori percorsi consentiti; nessuna modifica a RICHIESTA.md/SCAMBIO.md.
