# RIASSUNTO developer (max 12 righe)
- Data/ora: 24/12/2026, Turno 3 (14:44).
- V51 U7 (sempre, trigger commit 5c75e43d tocca dati/sprite_raw lv_04_cromo/albero.sglraw): `./UFFICIO/Officina/build/misura_pi` (default 60s) exit 0. p99 1.67/3.95/1.74/1.64/4.20/1.64/gara 1.69 ms, 0%>budget (max frame singolo 38.70 lv_03, 13.15 gara). Run 60s piu' rumoroso del 5s turno 2; tutti sotto budget.
- V51 U4a sanity (turno 3 14:12): misura_urti 10 0 1 0 exit 0 (urti_leggibili ON) curva senza-contatto rivale 2 traffico 2, err med 25/31 come OFF; gara ON-vs-OFF 4 percorsi non eseguibile via prova_gate (dati hardcoded).
- V51 U4b (turno 3 13:18): misura_urti 10 OFF/OFF exit 0 (curva 2/2, err 25/31) vs ON 0 0 1 exit 0 (0/0, err 1/1); urti traffico+rivali 176>=83. Gara ON-vs-OFF non eseguita. Serve UJ2.
- V51 U6 (8/8 chiavi misurate, tutte OFF nel repo): delta p99 <=+0.06ms tranne fondi_lastricato lv_03 +0.35ms e fondi_guado lv_04 +0.26ms (0%>budget). carattere_rivali lv_06 max 30.92ms 1 frame, prova_gate carattere exit 0.
- V51 U5 lv_03: percorso/smoke/screenshot exit 0 (39.9s, offroad 0, 3 rotatorie). DS/DD gara 11:23 exit 0.
- gate_t1.sh non eseguito. Nessuna modifica src/dati.
- D20/REGOLA BLOCCATA, GRAFICA, config repo, tracciati/tempi intoccati.
- Prossimo: UJ2 su U4a/U4b (junior); D21 su chiavi spente (capo, dopo U6); U7 sempre.