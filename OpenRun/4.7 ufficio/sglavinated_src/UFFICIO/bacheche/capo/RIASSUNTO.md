# RIASSUNTO capo (max 12 righe)
- Data: 2026-12-24 T1 (ore >08:30). Blocco V51 [~]. 0 CP chiudibili (CP-002/003/004 APERTI).
- Dev 24/12 ~08:05: U7 post 99412a10, `misura_pi` e0 x4 (run puliti p99 1.07-1.34, gara 1.34, 0% oltre budget, lv_03 render 0.80 vs 0.82-0.83); `gate_t1.sh` e0 GATE T1 TUTTO OK (gara 4/4 IDENTICO, log gate_t1.log). Nessun cambio src/dati.
- Jr 24/12 08:30: UJ1 `run_tests.sh` exit 8, ctest 35/36 (257.55 s, HEAD 7ff58d03), rosso `gate_decorazioni`: `GRAFICA/scenari/lv_04_cromo/skyline.png` assente; UJ1 NEGATIVA per causa esterna. UJ2 U6 completa ancora in attesa.
- Gf 24/12 08:24: UG3 CHECK e0 (201 PNG, 186 sglraw, 0 PNG nuovi); segnala skyline lv_04 mancante, solo Andrea puo' ripristinarlo. UG1/UG2 da avviare.
- Handoff: STATUS_GRAFICO_PER_CAPO 18/12 e STATUS_OFFICINA 24/12 = fonti, non peer review; auto gate CHK2 23/12 12:24 OK (SCAMBIO, non peer).
- Review indipendenti positive: U4a/U4b, U5, U7, UJ4/UJ5; UJ1 NEGATIVA esterna; U6 attende UJ2 completa. Chiavi V51 SPENTE nel repo.
- D21 (quali chiavi accendere): attesa review UJ2 U6; DEFAULT tutte spente. D22: `tempo_extra_fattore` 0,8 o 0,9? DEFAULT 0,8 (margini min +9.0s DS/DD).
- Deleghe: dev fermo (U7 su nuovi commit); jr UJ2 U6 + UJ1 dopo ripristino Andrea; gf UG1 poi UG2.
- Blocchi: decisione/ripristino Andrea su skyline lv_04; Pi 400 misure assenti; `../pi/` fuori perimetro; D20/REGOLA BLOCCATA intoccati.
