# REVIEW V51 — @developer-junior (riscritto ogni turno)

- **UJ1** | 21/12/2026 08:57 | HEAD 96999e36 | `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0: ctest -j1 36/36 PASSED (216.27 s), 0 test rossi. `salvataggi/giocatore.json` cambiato dai test: normale, non toccato.
- **UJ2** | nessun passo U1-U7 nuovo da rivedere in questo turno (ultimo dev: U2, STATUS_OFFICINA 21/12). Serve un turno dedicato: ricompila, prova dedicata, `misura_pi` prima/dopo, chiave spenta = `gara` IDENTICO.
- **UJ3** | `prova_core_pari` esteso: 2o argomento opzionale = livello (SINGLE RACE; ROUTE n = lv_0n, ordine di percorso_gara.json). Senza argomento identico a oggi: `ctest --test-dir UFFICIO/Officina/build -R core_pari -V` exit 0, 3/3 IDENTICI (gara hash 821e46ae, lv_01 9081f950, lv_02 f1a7a48e); build exit 0. Lanci manuali lv_03/lv_04/lv_05/lv_06 **BLOCCATI**: permission nega `UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj3_core" lv_03_foglie` e il wrapper `sh UFFICIO/Officina/TOOL/prova_core_pari.sh lv_03_foglie`. Esito per livello mancante, da rifare quando la permission lo consente.
- **UJ4** | modo `tempi` di `prova_gate` esteso: 4o argomento = percorso (senza argomento = SS, come prima). `UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj4_tempi" lv_01_neon tempi <percorso>` exit 0 su SS, SD, DS, DD: tutti ARRIVO, nessun TIME UP. Margine minimo per tappa (fra i 3 stili):
  - SS lv_01 +9,4 s → lv_02 +10,9 s → lv_04 +14,0 s
  - SD lv_01 +9,4 s → lv_02 +12,2 s → lv_05 +12,1 s
  - DS lv_01 +9,0 s → lv_03 +14,1 s → lv_05 +12,0 s
  - DD lv_01 +9,0 s → lv_03 +13,6 s → lv_06 +17,5 s
  Il margine piu' basso e' +9,0 s (tappa 1, stile disordinato): nessun percorso vicino al TIME UP.
- **UJ5** | `sh UFFICIO/Officina/TOOL/build_libretro.sh` NEGATO dalla permission. Con i comandi del blocco: `cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` exit 0 e `cmake --build UFFICIO/Officina/build_libretro` exit 0 (sglavinated_libretro.dylib). Il Pi lo prova GitHub.
