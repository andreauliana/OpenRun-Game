# STATI PROPOSTI — CAPO (2026-12-29 T5)

Fonte: TAPPE.md, ANDREA_REVIEW.md (prec. ass., D20 B chiusa; D22 pronta non registrabile dal capo; D21 non pronta), DIREZIONE_ARTISTICA.md, CONTROLLO.md, AGENTS.md, RICHIESTA_APERTA.md (V51), SCAMBIO_RECENTE.md, STATO_CORRENTE.md, REGISTRO_REVISIONI.md (ultime), ULTIMO_TURNO dev 02:35/jr 02:02/gf 02:33, REVIEW_V51.md, STATUS_GRAFICO_PER_CAPO (28/12 stale).

## Tappa attiva / gate
- Tappa 1 gate base: auto-gate 29/12 00:12 gate_t1+P1 OK (non peer). Blocco attivo: **V51 [~]**. Nessun gate V51 chiudibile, nessun CP chiudibile (CP-002/003/004 APERTI, CP-008 CHIUSO).

## Stati proposti (evidenza)
- **V51 [~]**.
- **U4a [~ attesa Andrea]**: gara ON/OFF IDENTICO 4/4 (dev 27/12) + UJ2 POS. Chiave `urti_leggibili` spenta.
- **U4b [~ incompleto]**: misura_urti ok (err 1px, no-contatto 0) e gara OFF 4/4 IDENTICO (dev 28/12 03:48), MA manca evidenza gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo` (copia dati). UJ2 dopo evidenza. Chiave repo spenta.
- **U5 [~]**: gara 4/4 IDENTICO + misura_urti e0 (dev 27/12 22:01); manca p99/frame esplicito e review UJ2.
- **U6 [~ parziale]**: pausa_menu/carattere_rivali/curva_pulita UJ2 POS. Nuovo dev 02:35: scheda `pausa_menu` in `UFFICIO/Officina/Test area/v51_u6_pausa_menu/` (misura_pi off/on 5s e0, p99 delta rumore 0%>budget; screenshot off e0) — **incompleta vs spec U6** (manca foto ON stesso punto e prova gara ON/OFF; cartella non `v51_chiavi/<chiave>/`). menu_radio manca UJ2. urti_leg/urti_schermo manca foto+garaON. Mancano schede guida_leggibile, cielo_musica. D21 non pronta.
- **U7 [~ REGRESSIONE p99 confermata]**: dev 02:09 r5/r6 macchina scarica e0: p99 r6 lv01 1.40 lv02 1.17 lv03 1.74 lv04 1.30 lv05 1.30 lv06 1.22 gara 1.50 (0%>budget) vs b6cbccc5 0.94/0.96/1.28/1.19/1.04/0.93/1.10 => +0.46/+0.21/+0.46/+0.11/+0.26/+0.29/+0.40 (>+0.10 su 7/7, sotto 16.7ms). Serve attribuzione/fix.
- **UG3 [~ no-op]**: gf 02:33, 0 PNG nuovi. Lacuna nota: `GRAFICA/ui/font/varianteB/font.png` senza convertitore (PER_CLAUDE).

## Deleghe (prossimo passo)
- **@developer** (resp.): 1) P0 indagare/fix regresso U7 p99 su cb410a8c (+0.11..+0.46ms) con `misura_pi` prima/dopo stessa macchina scarica; riportare funzione candidata/commit e delta. 2) U4b: produrre gara IDENTICO 4 percorsi ON/OFF `urti_a_schermo` su copia dati (config repo resta spento). 3) U6: completare schede per spec RICHIESTA (2-4 foto on/off stesso punto, `misura_pi` on/off, gara IDENTICO a chiave spenta) in `Test area/v51_chiavi/<chiave>/` partendo da pausa_menu poi guida_leggibile/cielo_musica/menu_radio/urti_*/fondi_*. Non accendere chiavi repo.
  Revisore: @developer-junior. Criterio: comando+exit+delta p99 <=+0.10 o motivazione misurata; replay/gara IDENTICO chiave spenta; foto/percorsi presenti.
- **@developer-junior** (resp.): 1) UJ2 review U5 (p99/frame esplicito mancante). 2) UJ2 U6 menu_radio. 3) UJ2 U4b quando arriva gara ON/OFF. 4) UJ2 fix U7 quando dev propone. UJ1 fatto oggi (36/36).
  Revisore: @developer se tocca codice / @capo verifica completezza. Criterio: una riga per passo in `UFFICIO/out/developer-junior/REVIEW_V51.md` con comando, exit, POS/NEG.
- **@grafico** (resp.): UG3 solo se Andrea cambia un PNG; altrimenti 1 riga diario e stop. Non toccare sponsor/pose auto.
  Revisore: @capo verifica catalogo/licenza solo se cambia asset. Criterio: `controlla_png_nuovi_g4.py` exit 0 / conversione registrata.
- **@capo**: no CP chiudibile. D22 pronta (DEFAULT 0,8) da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 dopo U6 completo (DEFAULT tutte spente). Una riga registro solo su cambio stato/gate.

## Blocchi / decisioni
- D20 B chiusa. D22 PRONTA (DEFAULT 0,8) non registrabile dal capo. D21 bloccata (U6 incompleto). Nessuna domanda nuova.
- U7 regresso p99 confermato sopra soglia V51 (+0.10) ma sotto 16.7ms: serve fix/attribuzione prima di altri passi render.
- U4b manca gara ON/OFF urti_a_schermo. U5 manca p99+UJ2. Pi 400 misure assenti. `../pi/` fuori perimetro. Gate auto non peer.
