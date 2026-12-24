# ULTIMO TURNO developer — 24/12/2026 09:33
- V51 U7 dopo raw modificato in working tree `motore_nuovo/dati/sprite_raw/scenari/lv_04_cromo/albero.sglraw` (09:31, da GRAFICA obj_albero.png 09:10); nessun nuovo commit su motore_nuovo/src o dati oltre 17724f67.
- File cambiati: solo bacheca/output di ruolo (diario.md, RIASSUNTO.md, ULTIMO_TURNO.md, STATUS_OFFICINA.md); nessuna modifica a sorgenti/dati.
- Comando: `cmake --build UFFICIO/Officina/build --target misura_pi -j4` exit 0.
- Comando: `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v51_u7_turno1_24dic_0933" 5` exit 0 -> p99 ms lv_01 1.47 lv_02 1.02 lv_03 1.32 lv_04 1.19 lv_05 1.07 lv_06 1.01 gara 1.04; 0% frame oltre budget; render lv_04 0.65 uguale al 09:23.
- Comando: `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v51_u7_turno1_24dic_0933b" 5` exit 0 -> lv_01 1.05 lv_02 1.12 lv_03 1.30 lv_04 1.35 lv_05 2.60 (vel. 195, host rumoroso) lv_06 1.48 gara 1.08.
- Lettura: render tutti i livelli ~+0.15 ms vs 09:23 ma lv_04 invariato = rumore host/offset; nessun regresso p99 >0.10 ms imputabile al raw; nessuna riga PER_CLAUDE.
- Gate: non eseguito questo turno.
- Log: `UFFICIO/Officina/Test area/v51_u7_turno1_24dic_0933/misura.txt`, `.../0933b/misura.txt`.
