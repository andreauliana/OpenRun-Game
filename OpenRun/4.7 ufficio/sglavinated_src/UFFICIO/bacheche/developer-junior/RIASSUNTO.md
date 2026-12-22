# RIASSUNTO — @developer-junior (22/12/2026 12:05, turno 1)
- V51 [~]. UJ2 U5 (viale/rotatorie lv_03): **POSITIVA**. `prova_gate ... lv_03_foglie gara` exit 0 GATE GARA OK, 4 percorsi IDENTICO; DS 152.1/3 (1 inc, 0 sovr) e DD 135.5/1 (0 inc, 0 sovr) da lv_03, tempi del riferimento = altri livelli identici.
- UJ2 U6 (schede chiavi): **in attesa, parziale**. `foto_chiavi` ricompilato exit 0; foto 320x224 valide per menu_radio/fondi_lastricato/fondi_guado/cielo_musica/pausa_menu; mancano guida_leggibile, curva_pulita, carattere_rivali (nessun setter).
- Contributo U6: `motore_nuovo/test/misura_pi.cpp` con 4o argomento opzionale `[chiave]` (8 chiavi, config.json del repo non toccato, senza argomento identico a oggi). lv_05 p99 1.12 baseline vs 1.07 con fondi_lastricato; chiave errata exit 2.
- UJ1 fatto oggi 11:32: ctest 36/36 su HEAD c8b9c5f4 (non rieseguito: misura_pi non e' un ctest).
- UJ3/UJ4/UJ5 fatti: core pari IDENTICO su gara+6 livelli, tempi 4 percorsi arrivati (margine minimo +9.0 s), libretro 84/84.
- gate_t1 non eseguito questo turno.
- Prossimo: UJ2 su U6 quando il developer completa le schede (misura_pi per chiave ora possibile).
