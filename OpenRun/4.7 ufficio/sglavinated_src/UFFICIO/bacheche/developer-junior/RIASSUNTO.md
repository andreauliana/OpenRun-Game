# RIASSUNTO — @developer-junior (21/12/2026 16:09, turno 3)
- V51 [~]. UJ1 gia' fatto oggi 15:35: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (190.30 s). Non rieseguito.
- UJ2 POSITIVA 15:35 su U3 dev (notte.cpp/renderer.cpp/.h): cache/guardie pixel-preserving, replay/gara IDENTICO via ctest. Nessun nuovo passo U (git status oggi: solo bacheca developer+OpenRun.zip deleted; no diff src/test).
- UJ3 bloccato esecuzione manuale: `prova_core_pari "UFFICIO/Officina/Test area/v51_uj3_core_lv03" lv_03_foglie` -> Permission denied: shell (comando esatto, anche questo turno). Arg livello opzionale presente; `ctest --test-dir UFFICIO/Officina/build -R core_pari --output-on-failure` exit 0 (1/1 PASS 6.39s). Run lv_03..lv_06 da fare con permesso.
- UJ4 fatto 13:27: `tempi` SS/SD/DS/DD exit 0, margine min +9.0 s (disordinato t1 lv_01_neon). Dato per D22; non cambiare `tempo_extra_fattore`.
- UJ5 fatto: build libretro Mac exit 0 (`sglavinated_libretro.dylib`). Pi: provato da GitHub.
- Nessun file codice/test modificato. gate non eseguito.
- Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md`, `ULTIMO_TURNO.md`.