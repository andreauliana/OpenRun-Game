# RIASSUNTO CAPO
- Turno 2027-01-01 T3 (ora 4/168): V53 [~]. Nuovo dev 01/01 03:05 D3 C8 traffico (`rivali_attenti` off, rivali_attenti.cpp+game.cpp/game.h). Build exit 0; `misura_gara corsa 4 pulita` exit 0 (SS109 SD120 DS120 DD108). `misura_urti` ON traffico 40 (14 vista) non dimezzato (base 38) ma conta sospetta (r.x vs worldX). `misura_gara rivali 13-24 +rivali_attenti` exit 0 delta ~1s. No gate.
- D0: gate verde 01/01 02:25 resta valido ma NON chiuso (causa non isolata) — manca review indipendente @developer-junior.
- Invariato: D1/D2 fatti (D2 non provato, C9 neg). D3 in corso/bloccato da misura C8. E chiuso. A1 bloccato REGOLA BLOCCATA. Jr vuoto=6 ma deve fare review D0. Gf no-op. Legacy 30/12 intatta.
- Non funziona/limiti: misura_urti traffico sospetta (mismatch coord) => D3 non giudicabile; C8 info vecchie; D0 non deterministico; no prova Pi 400.
- Decisioni Andrea (DEFAULT prosegue): D21 DEFAULT A | D22 DEFAULT A | D2 provare botta_piena | A1 no deroga REGOLA BLOCCATA | D0 accettare gate verde dopo review indipendente.
- Prossimo: @junior priorità review indipendente D0 (gate/prova+misura_gara corsa 4 pulita) poi C8 fix misura_urti; @developer attende C8 affidabile per D3. CP 002/003/004 APERTI.
