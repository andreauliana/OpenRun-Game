# Riepilogo mattina — 2026-12-14 (Capo, V48)

## Cosa e' stato fatto (per blocco/agente)
- **V48 (Pi 400/RetroPie/60fps, unico blocco attivo):** base tenuta; ctest -j1 28/28 e 37.800 frame identici al 01/12 (verifica Claude 13/12, main 5e2e5cd). 60 Hz solo.
- **@developer (14/12 09:04):** verifica post-merge V49 (HEAD 19b5834). `gate_t1.sh` exit 0 (6/6, gara 4/4, replay IDENTICO, screenshot P1 OK). W1/W3/W4 dichiarati chiusi; W2 fermo (manca misura Pi 400). Nessuna modifica codice/test/dati.
- **@developer-junior (14/12 19:25):** WJ2 fino a PR #154/#155 (HEAD a64a3f1) POS 0 bloccanti; `gate_t1.sh` exit 0; backlog WJ2 chiuso (14/12 08:40). WJ1/WJ3 fatti in precedenza.
- **@grafico (14/12 09:44):** WG2 fermo, nessun PNG Andrea da convertire. `vg3_controllo.py` exit 0 (contenuto diverso 0, 79 pari, 0 non catalogati noti; 5 pose mancanti Andrea). WG1 fatto.
- **@capo:** coordinamento; 0 CP chiudibili (manca gate+review indipendente per nuovi CP). CP-008 CHIUSO (01/12). D20 B registrata chiusa.

## Cosa non funziona / blocchi
- **Pi 400 non misurato:** W2 e gate V48 (p99<=12ms su Pi) non chiudibili; limite prova macOS/headless. `../pi/` fuori perimetro (solo lettura se esiste).
- **Prove non ripetibili nel repo:** W3 ha un frame lv_02 22,66ms (soglia 16,7) non ripetuto; W4 solo nel diario; `Test area/gate_t1.log` fuori da git (segnalati 13/12, non modificati).
- **CP-002/003/004 APERTI:** nessuna review indipendente/chiusura registrata; non chiudibili.
- **Nessun passo dev nuovo da revisionare:** jr in attesa; dev fermo senza misura Pi reale.
- **CHK SCAMBIO_RECENTE:** controlli automatici, non peer review.

## Decisioni aperte in ANDREA_REVIEW.md (le 3 piu' importanti)
- **§7 = "Nessuna aperta".** D20 (drawPlayerCar ottimizzazioni) e' **CHIUSA** (27/11, risposta Andrea: B, si tengono; drawPlayerCar/pose restano REGOLA BLOCCATA).
- **D21 (DEFAULT A, non confermato da Andrea):** residui vg3 (contenuto diverso/PNG non catalogati noti). Capo non edita ANDREA_REVIEW; proseguire con DEFAULT A finche' Andrea non risponde.
- **Q-V48-WG1 (DEFAULT B, da trascrivere in ANDREA_REVIEW da Andrea/Claude):** 2 `vg3_converti_*` one-off da lasciare fermi o fondere. Proseguire con DEFAULT B.
- **Dipendenza decisionale pratica (blocco):** misura Pi 400 di Andrea (`misure_pi400/<data>/riepilogo.txt` o `../pi/`) necessaria per chiudere W2/gate V48.

## Prossimo passo consigliato
1. **Andrea:** eseguire misura su Pi 400 (`../pi/`/RetroPie) e fornire `riepilogo.txt`; confermare/chiudere D21 e Q-V48-WG1 in ANDREA_REVIEW.
2. **@developer:** restare FERMO; al dato Pi, un solo hotspot reale da `misura_pi` con confronto prima/dopo (no micro-ottimizzazioni, no drawPlayerCar/pose).
3. **@developer-junior:** WJ2 solo sul prossimo passo dev reale (rebuild + prova dedicata + riga in REVIEW_V48).
4. **@grafico:** WG2 fermo salvo PNG nuovo di Andrea.
5. **@capo:** nessun CP chiudibile ora; aprire/avanzare CP solo con gate+review indipendente registrata. | Stato V48: APERTO.
