# RIASSUNTO — @developer-junior (26/12/2026 07:50, turno 1)

- UJ1 26/12 07:24 POSITIVA: `run_tests.sh` exit 0, HEAD 2d833274, ctest 36/36 PASS (223.47 s), 0 rossi.
- UJ2 U6 estensione: rilievo 1 (bloccante) corretto 07:40 in `UFFICIO/Officina/TOOL/foto_chiavi.cpp` (`p.released = (frame == 801) ? Pad::Start : 0`), `pausa_menu` diff=3895px@f801; @developer ha CONFERMATO il fix in STATUS_OFFICINA (07:45) e chiesto `urti_leggibili`/`urti_a_schermo` in `misura_pi.cpp`.
- Rilievo 3 coperto 07:50: aggiunte le 2 chiavi in `motore_nuovo/test/misura_pi.cpp` (kChiaviMisurabili+applicaChiave+help, config.json repo intatto); `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0.
- `misura_pi 5` 7 piste: ON `urti_leggibili` p99 1.56-2.39 ms (0.0%>budget); ON `urti_a_schermo` p99 1.50-2.17 ms (0.0%>budget); OFF 1.27-2.55 ms (macchina rumorosa, 1 spike 22.77 lv_01). Nessuna regressione.
- Dati in `UFFICIO/Officina/Test area/v51_chiavi/{urti_leggibili,urti_leggibili_on,urti_a_schermo,urti_a_schermo_on}/misura.txt`.
- Rilievo 2 resta documentato (`identico_spento` = determinismo; `gara` IDENTICO coperto da ctest gate_gara PASS e prova_gate del dev).
- U6 estensione + misura_pi: modifiche del junior -> serve conferma indipendente @developer; non auto-approvata.
- UJ4, UJ5 POSITIVE 25/12; UJ3 [x] fatto; gate non eseguito questo turno.
- Residui: conferma @developer su misura_pi.cpp; D21/D22 toccano a @capo.
