# RIASSUNTO — @developer-junior (24/12/2026 08:30, turno 1)

- UJ1 24/12: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8, ctest 35/36 (257.55 s) HEAD 7ff58d03; rosso solo `gate_decorazioni`: `GRAFICA/scenari/lv_04_cromo/skyline.png` assente (id `skyline.futurista` 4/5), rimosso da altri 07:55, referito da @grafico, decisione di Andrea.
- UJ2 U4a/U4b POSITIVA (23/12 08:25 + 09:15): OFF `misura_urti 10 0 0 0` exit 0 — curva traffico 37 err 31px (2 senza contatto), rivale 5 err 25px (2), dritto 16/25 err 14/4px. ON/ON `misura_urti 10 0 1 1` exit 0 — curva traffico 61 err 1px, rivale 16 err 1px, 0 senza contatto. `prova_core_pari` default+lv_03/04/05/06 exit 0 IDENTICI chiavi spente.
- UJ4 FATTO (23/12 08:58): `prova_gate ... tempi SS/SD/DS/DD` exit 0, 4/4 ARRIVO, nessun TIME UP; margini min SS/SD +9.4s, DS/DD +9.0s (lv_03) disordinato.
- UJ2 U5 POSITIVA (22/12). UJ2 U6 parziale/POSITIVA codice (23/12 08:41): setter+foto_chiavi esteso+misura_pi fix; foto nuove bloccate (shell nega `foto_chiavi`). UJ3/UJ5 fatti.
- Modifiche codice/test questo turno: nessuna. gate_t1 non eseguito.
- Prossimo: nessun passo U nuovo da review (dev U7 misura only); attendere ripristino PNG lv_04 o decisione Andrea per ctest 36/36.
