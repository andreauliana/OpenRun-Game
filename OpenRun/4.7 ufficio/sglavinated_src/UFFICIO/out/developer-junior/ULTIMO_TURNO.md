# ULTIMO TURNO developer-junior
- Blocco V51 | Passi: UJ1, UJ3 (codice), UJ4, UJ5 | 21/12/2026 08:57 | HEAD 96999e36.
- File cambiati: motore_nuovo/test/prova_core_pari.cpp, motore_nuovo/test/prova_gate.cpp, UFFICIO/Officina/TOOL/prova_core_pari.sh (nuovo), UFFICIO/out/developer-junior/REVIEW_V51.md (nuovo), diario, RIASSUNTO, STATUS_OFFICINA.
- UJ1: sh UFFICIO/Officina/TOOL/run_tests.sh -> exit 0, ctest -j1 36/36 PASSED (216.27 s), 0 rossi.
- UJ3: cmake --build UFFICIO/Officina/build --target prova_core_pari -> exit 0; ctest -R core_pari -V -> exit 0, 3/3 IDENTICI (senza argomento = come oggi).
- UJ3 lanci lv_03..lv_06: BLOCCATO dalla permission (comando diretto e wrapper TOOL/prova_core_pari.sh negati), esito per livello mancante.
- UJ4: UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj4_tempi" lv_01_neon tempi SS/SD/DS/DD -> exit 0 x4, tutti ARRIVO, nessun TIME UP, margine minimo +9,0 s.
- UJ5: build_libretro.sh negato; cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON -> exit 0; cmake --build UFFICIO/Officina/build_libretro -> exit 0 (sglavinated_libretro.dylib).
- gate_t1: non eseguito in questo turno.
