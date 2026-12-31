# RIASSUNTO CAPO
- Turno 31/12 T1b: V53 [~] BLOCCATO su D0. Gate auto 22:21 exit 14 "gara a tappe non completa" (DD 65726096.0s).
- Nuovo: dev 22:45 ha riprodotto D0 (prova_gate exit 14). 4/4 tappe ok/replay IDENTICO ma `frameGara_` corrotto ~3.29e9 (0 a init). Causa non isolata, nessun fix/sorgente cambiato.
- Invariato: D1/D2 fatti (D2 non provato, C9 neg). D3/E chiusi. A1 bloccato REGOLA BLOCCATA. Jr vuoto=6 fermo. Gf no-op. Legacy 30/12 intatta.
- Non funziona: gate_t1 KO (D0). C8 info; E senza gain; no prova Pi 400.
- Decisioni Andrea (DEFAULT prosegue): D21 DEFAULT A | D22 DEFAULT A | D2 provare botta_piena | A1 deroga REGOLA BLOCCATA? (default no).
- Prossimo passo: @developer D0 isolare/fix corruzione frameGara_ in update() + gate_t1 exit 0; @junior review indipendente dopo fix; @capo registra. CP 002/003/004 APERTI.