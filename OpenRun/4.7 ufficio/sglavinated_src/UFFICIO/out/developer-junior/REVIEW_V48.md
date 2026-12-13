# REVIEW V48 — @developer-junior

## WJ1 — misura di riferimento Mac (13/12/2026 13:40)
Comando: `cmake --build UFFICIO/Officina/build --target misura_pi` (exit 0). `UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/wj1_misura_pi_1312_v48_turno8" 5` (exit 0). 60 Hz, budget 16.67 ms, 5 s/pista, primi 60 frame esclusi. Nessun codice toccato.
- lv_01_neon:    update 0.07 render 0.48 crt 0.26 | media 0.82 p95 0.89 p99 1.02 max 1.07 ms | >budget 0.0%
- lv_02_atomico: update 0.07 render 0.49 crt 0.27 | media 0.83 p95 0.93 p99 1.15 max 1.39 ms | >budget 0.0%
- lv_03_foglie:  update 0.07 render 0.50 crt 0.26 | media 0.84 p95 0.91 p99 1.02 max 1.05 ms | >budget 0.0%
- lv_04_cromo:   update 0.07 render 0.54 crt 0.27 | media 0.89 p95 0.98 p99 1.10 max 1.18 ms | >budget 0.0%
- lv_05_spray:   update 0.09 render 0.47 crt 0.27 | media 0.83 p95 0.92 p99 0.95 max 1.00 ms | >budget 0.0%
- lv_06_desktop: update 0.07 render 0.48 crt 0.27 | media 0.82 p95 0.87 p99 1.09 max 1.15 ms | >budget 0.0%
- gara_a_tappe:  update 0.07 render 0.55 crt 0.27 | media 0.88 p95 0.95 p99 1.10 max 2.62 ms | >budget 0.0%
Piu' pesante p99: lv_02_atomico 1.15 ms. Artefatti: `UFFICIO/Officina/Test area/wj1_misura_pi_1312_v48_turno8/`.

## WJ2 — review passi @developer
- 13/12 14:41 (turno 1) W2 dev "hoist scalaSprite in drawOggettoTerra (faro anima 4)": `git diff -- motore_nuovo/src/render/renderer.cpp` = solo hoist `scalaSprite` (pxMondo*SPRITE_WORLD_PX*o.scale) calcolata una volta e riusata; stessi operandi/ordine/float, resa/replay IDENTICI. Nessun tocco a drawPlayerCar/risolviPosa/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, nessuna costante gameplay, GRAFICA intatta. `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (ctest 28/28, 133.29s). Prova dedicata: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_v48_w2_faro_1312" lv_03_foglie screenshot` exit 0 (GATE SCREENSHOT P1 OK). **POSITIVO, 0 bloccanti.**
- Precedente: filone W2 POSITIVO (review precedenti); W1 runner/core coerenti (nota non bloccante X/Y naming SDL vs RetroPad).

## WJ3
- Fatto 13/12 09:49: core libretro build exit 0; `../pi/*` percorsi/target OK (nota stale "4.5 updated" in `compila_core_retroarch.sh:4`, non bloccante). Script `pi/` NON modificati.

## Stato
- WJ1 FATTO. WJ2 aggiornato (review W2 hoist scalaSprite POSITIVO). WJ3 fatto. gate_t1.sh non eseguito questo turno. Nessuna release approvata.
