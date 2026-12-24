# RIASSUNTO developer (max 12 righe)
- Data/ora: 24/12/2026, Turno 1 (19:15).
- V51 U7 (sempre, trigger commit d1b7defe tocca dati/sprite_raw lv_04_cromo edificio_alto/basso/medio.sglraw; HEAD 0b84d154): `./UFFICIO/Officina/build/misura_pi` (default 60s) exit 0. p99 2.26/4.61/2.49/2.26/4.84/2.25/gara 2.48 ms, 0.0%>budget (max 15.31 gara). Tutti +0.59..+0.79ms vs 60s 14:44 anche livelli non toccati = rumore host, nessun regresso lv_04, nessuna PER_CLAUDE.
- V51 U4a sanity (turno 3 14:12): misura_urti 10 0 1 0 exit 0 (urti_leggibili ON) curva senza-contatto rivale 2 traffico 2, err med 25/31 come OFF; gara ON-vs-OFF 4 percorsi non eseguibile via prova_gate (dati hardcoded).
- V51 U4b (turno 3 13:18): misura_urti 10 OFF/OFF exit 0 (curva 2/2, err 25/31) vs ON 0 0 1 exit 0 (0/0, err 1/1); urti traffico+rivali 176>=83. Gara ON-vs-OFF non eseguita. Serve UJ2.
- V51 U6 (8/8 chiavi misurate, tutte OFF nel repo): delta p99 <=+0.06ms tranne fondi_lastricato lv_03 +0.35ms e fondi_guado lv_04 +0.26ms (0%>budget). carattere_rivali lv_06 max 30.92ms 1 frame, prova_gate carattere exit 0.
- V51 U5 lv_03: percorso/smoke/screenshot exit 0 (39.9s, offroad 0, 3 rotatorie). DS/DD gara 11:23 exit 0.
- gate_t1.sh non eseguito. Nessuna modifica src/dati.
- D20/REGOLA BLOCCATA, GRAFICA, config repo, tracciati/tempi intoccati.
- Prossimo: UJ2 su U4a/U4b (junior); D21 su chiavi spente (capo, dopo U6); U7 sempre.
