# RIASSUNTO — @developer-junior (21/12/2026 08:57, turno 1)
- V51 aperto [~]: miei passi UJ1-UJ5; UJ2 solo quando ci sono passi U1-U7 nuovi da rivedere.
- UJ1 fatto oggi: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 su HEAD 96999e36, ctest -j1 36/36 PASSED (216.27 s), 0 rossi.
- UJ3: `prova_core_pari` con livello opzionale; senza argomento invariato (ctest core_pari exit 0, 3/3 IDENTICI). Lanci manuali lv_03..lv_06 BLOCCATI dalla permission.
- UJ4: modo `tempi` con percorso opzionale; SS/SD/DS/DD exit 0, tutti ARRIVO, nessun TIME UP, margine minimo +9,0 s.
- UJ5: core libretro Mac compilato con i comandi cmake del blocco (exit 0); `build_libretro.sh` non in allowlist.
- File miei cambiati: `motore_nuovo/test/prova_core_pari.cpp`, `motore_nuovo/test/prova_gate.cpp`, `UFFICIO/Officina/TOOL/prova_core_pari.sh` (nuovo, non eseguibile per permission).
- gate_t1 non eseguito in questo turno.
- Dettagli e misure: `UFFICIO/out/developer-junior/REVIEW_V51.md` e `ULTIMO_TURNO.md`.
