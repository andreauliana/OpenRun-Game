# RIASSUNTO — @developer-junior (22/12/2026 07:31, turno 1)
- V51 [~]. UJ1 oggi: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (219.78s).
- UJ2 U4a `urti_leggibili` (dev dirty: game.cpp/.h+config.json) **POSITIVA**: codice conforme (no suonaUrto/no shake su ciglio/centrifuga/testacoda quando on; silenziaRibalta_; fisica invariata; default off).
- Prova: `misura_urti 10 0 0` OFF e `10 0 1` ON exit 0, conteggi identici (ciglio 38+45inc+testacoda 36 in curva; traffico/rivali/incroci uguali) => nessun cambio fisica/eventi. gara IDENTICO chiave off (ctest gate_gara PASS + report dev).
- prova_core_pari 6 livelli NON eseguito (U4b non pronto; da rilanciare dopo U4a+U4b). misura_pi non eseguita (cambio audio/shake).
- UJ3: arg livello presente; core_pari default PASS 21/12. UJ4: tempi OK margine min +9.0s (21/12). UJ5: build libretro Mac exit 0.
- File cambiato da me: `motore_nuovo/test/misura_urti.cpp` (arg4 opzionale on/off, default invariato). gate non eseguito.
- Prossimo: UJ2 su U4b quando pronto; poi prova_core_pari 6 livelli dopo U4a+U4b.