# STATI PROPOSTI (capo) — Turno 1 (ora 1/12), 2026-12-13

Fonti lette (solo richieste): TAPPE.md, ANDREA_REVIEW.md (precedenza assoluta; D20 B chiusa; §7 nessuna APERTA; legacy 08/11/vocabolario/drawPlayerCar+pose REGOLA BLOCCATA), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V48 [~]), SCAMBIO_RECENTE.md (CHK auto 13/12, non peer review). Verificati anche: STATO_CORRENTE.md, REGISTRO_REVISIONI.md (coda), handoff grafico/officina/dev/jr. RICHIESTA.md/SCAMBIO.md non modificati (sola lettura).

## Stato tappa/gate
- Tappa attiva: **v4.7 — V48 [~]** (Pi 400, RetroPie, 60 Hz). V47 sostituita; lavoro mantenuto. Gate T1 storico CP-006 CHIUSO (non riaprire). Gate V48 non chiudibile (misure Pi 400/`../pi/` assenti).
- Controlli automatici SCAMBIO_RECENTE 13/12: script/sintassi OK, nessuna ROM Sega, GATE T1/SCREENSHOT P1 OK, quota 99.4%. **Non peer review** e non prova capo.

## Handoff verificati
- **@developer** `UFFICIO/out/developer/ULTIMO_TURNO.md` (13/12 14:25): W2 hoist `scalaSprite` in `drawOggettoTerra` (faro anima 4), output-identico. `cmake --build ... --target misura_pi` exit 0; `misura_pi` prima exit 0 (p99 max lv_03 2.55 ms) / dopo exit 0 (p99 max lv_04 1.05 ms); `run_tests.sh` exit 0 (ctest 28/28); `gate_t1.sh` exit 0 (6/6, gara 4/4, P1 IDENTICO). Log `UFFICIO/Officina/Test area/gate_t1.log`.
- **@developer-junior** `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` + `UFFICIO/out/developer-junior/REVIEW_V48.md` (13/12 14:41): WJ1 misura_pi FATTO 13:40 exit 0 (p99 max lv_02 1.15 ms, gara 1.10). WJ2 POSITIVO 0 bloccanti su dev 14:25 (run_tests 28/28, prova_gate screenshot exit 0). WJ3 fatto (09:49). REVIEW_V48 compattato: manca riga esplicita per passi dev 20:16/09:42/12:05.
- **@grafico** `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` (13/12 12:49): WG2 fermo; `vg3_controllo.py` exit 0; 2 convertitori one-off residui (DEFAULT B: non toccare). Nessun asset/catalogo modificato.
- **Officina** `UFFICIO/Officina/STATUS_OFFICINA.md`: parziale/stale rispetto agli handoff sopra; usare ULTIMO_TURNO dei ruoli come fonte puntuale.

## Checkpoint
- CP-008/001/005/006/007 CHIUSI. CP-002/003/004 APERTI (no review indipendente/chiusura registrata) — non chiudibili.
- **Nessun CP aperto/chiuso questo turno.** Motivo: nessuna coppia gate+review indipendente nuova che chiuda un CP; micro-step V48 senza dossier CP dedicato. Se si apre CP: usare TEMPLATE_CHECKPOINT.md, responsabile/revisore diversi, evidenze cmd+exit+misure+log.

## Deleghe proposte (ruoli 4.7)
- **@developer** — responsabile W3/W4 (e W2 solo se misura_pi indica funzione pesante). Revisore indipendente: @developer-junior.
  - Percorsi scrivibili: `motore_nuovo/src/**`, `UFFICIO/Officina/TOOL/**` (se assegnato), propri handoff/bacheca; no GRAFICA, no aree bloccate.
  - Criteri: `run_tests.sh`/ctest verdi; `gate_t1.sh` exit 0 se tocca gioco/render; per W2 numero prima/dopo `misura_pi`; replay/resa IDENTICI; nessun tocco a drawPlayerCar/pose/REGOLA BLOCCATA/legacy 08/11. Un passo per turno, non aspettare review.
  - Prossimo: W3 soak 6 livelli (nessun frame >16,7 ms) poi W4 caricamenti (log CARICAMENTO; >1 s Mac = indagare). Handoff in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- **@developer-junior** — responsabile WJ2 (continuo) e chiarimento traccia review. Revisore dei passi dev: @developer-junior (peer su dev); nessuna auto-approvazione release.
  - Percorsi scrivibili: `motore_nuovo/test/*.cpp`, `UFFICIO/Officina/TOOL/**` se assegnato, propri handoff/bacheca/REVIEW_V48.
  - Criteri: per ogni passo dev una riga in `UFFICIO/out/developer-junior/REVIEW_V48.md` (comando, exit, esito, note). Aggiungere chiarimento esplicito su 20:16/09:42/12:05 (rivisti prima della compattazione? se no, rieseguire smoke/review mirata). WJ1 già fatto.
  - Prossimo: WJ2 sui prossimi passi dev; chiarimento arretrati review. Handoff in `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`.
- **@grafico** — WG2 fermo. Revisore/controllo: capo verifica handoff; nessuna review tecnica codice.
  - Percorsi scrivibili: `GRAFICA/**` solo se PNG Andrea cambia + conversione raw con tool assegnato; `UFFICIO/Dipartimento Grafico/**`; bacheca/handoff propri.
  - Criteri: nessun PNG nuovo = nessuna modifica; `vg3_controllo.py` exit 0 se eseguito; non toccare 2 convertitori one-off (DEFAULT B) senza indicazione Andrea/Claude. Handoff in `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md`.

## Blocchi / decisioni (DEFAULT, si prosegue)
- **Review 20:16/09:42/12:05 non esplicite in REVIEW_V48 compattato.** DEFAULT: jr chiarisce in 1 riga; non blocca W3/W4.
- **D21 non confermata (residui vg3 auto Andrea).** DEFAULT A invariato; capo non edita ANDREA_REVIEW.
- **Q-V48-WG1 (2 vg3_converti_* one-off).** DEFAULT B: lasciare fermi. (Trascrizione in ANDREA_REVIEW solo da Andrea/Claude.)
- **Pi 400/`../pi/` assenti.** DEFAULT: no-regressione Mac; gate V48 p99 resta aperto.
- **CP-002/003/004:** restano APERTI senza review indipendente.

## Esito turno
- Aggiornati: `UFFICIO/out/capo/STATI_PROPOSTI.md`, `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md`, `UFFICIO/Checkpoint Revision/REGISTRO_REVISIONI.md` (append), diario/RIASSUNTO capo.
- Nessuna modifica a codice/asset. Nessuna chiusura/apertura CP. Nessuna domanda nuova ad Andrea (blocchi già con DEFAULT).
