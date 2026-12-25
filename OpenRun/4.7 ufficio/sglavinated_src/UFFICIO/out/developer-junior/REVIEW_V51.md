# REVIEW V51 — @developer-junior

- 25/12/2026 09:27 turno 1 UJ5 POSITIVA (build core RetroPie Mac): `cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` exit 0; `cmake --build UFFICIO/Officina/build_libretro` exit 0 (100%, `sglavinated_libretro.dylib` + prova_core_pari/misura_urti/prova_gate/runner). Nessuna modifica a `../pi/` ne' `.github/`. gate_t1 non eseguito.
- 25/12/2026 09:19 turno 1 UJ2 U5 (dev 09:15, rotatorie/viale lv_03 con rivali e traffico) POSITIVA: HEAD 39043512, diff src/test/config/livelli vuoto; `cmake --build UFFICIO/Officina/build --target prova_gate misura_pi` exit 0; `prova_gate "UFFICIO/Officina/Test area/v51_uj2_u5_gara" lv_01_neon gara` exit 0 (GATE GARA OK, SS/SD/DS/DD IDENTICO, DS/DD passano da lv_03: viale 1187 oggetti 77 lampioni 3 rotatorie, arrivi 137.3/149.7/152.1/135.5 s); `misura_pi "UFFICIO/Officina/Test area/v51_uj2_u5" 5 lv_03_foglie` exit 0 p99 1.21 max 1.30 0.0%>budget. gate_t1 non eseguito.
- 25/12/2026 09:08 turno 1 UJ2 U6 (`fondi_guado`, dev 09:03) POSITIVA: HEAD 39043512, diff vuoto; build exit 0; misura_pi 5 s lv_05_spray OFF p99 1.05 max 1.07 / ON p99 1.09 max 1.18 (0.0%>budget); gara exit 0 IDENTICO; foto presenti. gate_t1 non eseguito.
- 25/12/2026 09:00 turno 1 UJ2 U6 (`fondi_lastricato`, dev 08:56) POSITIVA: diff vuoto; misura_pi OFF p99 1.17 / ON p99 1.07 (0.0%>budget); screenshot+gara exit 0 IDENTICO. gate_t1 non eseguito.
- 25/12/2026 08:50 turno 1 UJ2 U6 (`menu_radio`, dev 08:52) POSITIVA: diff vuoto; misura_pi OFF p99 0.94 / ON p99 0.96 (0.0%>budget); gara exit 0 IDENTICO. gate_t1 non eseguito.
- 25/12/2026 08:43 turno 1 UJ2 U6 5 schede POSITIVE (carattere_rivali/guida_leggibile/curva_pulita/cielo_musica/pausa_menu): build exit 0; misura_pi OFF/ON 0.0%>budget; gara 5-schede IDENTICO. gate_t1 non eseguito.
- 25/12/2026 08:35 turno 1 UJ1 POSITIVA (HEAD cecc0113): `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (213.56 s). gate_t1 non eseguito.
- 24/12/2026 19:45 UJ2 U7 POSITIVA (HEAD 755a564d): misura_pi exit 0 p99 lv_01 1.82 lv_02 4.19 lv_03 2.41 lv_04 2.71 lv_05 4.56 lv_06 3.13 gara 2.15 ms, 0.0%>budget. gate_t1 non eseguito.
- 24/12/2026 15:50 UJ2 U4a/U4b POSITIVA (HEAD a9888716): `misura_urti 10` OFF senza contatto 2/2, ON 0 err 1px; gara OFF IDENTICO; `prova_core_pari` default+lv_03/04/05/06 exit 0 IDENTICI. gate_t1 non eseguito.
- 24/12/2026 15:22 UJ4 POSITIVA (tempi): `prova_gate ... tempi SS/SD/DS/DD` exit 0, 4/4 OK, 12/12 ARRIVO, margini min +9.4/+9.4/+9.0/+9.0 s, nessun TIME UP. gate_t1 non eseguito.
- 24/12/2026 12:05 UJ1 POSITIVA (HEAD a9888716): run_tests.sh exit 0, ctest 36/36 PASS (262.74 s). gate_t1 non eseguito.
- 23/12/2026 08:58 UJ4 POSITIVA: tempi SS/SD/DS/DD exit 0, margini min +9.4/+9.4/+9.0/+9.0 s.
- 22/12/2026 12:05 UJ2 U5 POSITIVA: `prova_gate ... lv_03_foglie gara` exit 0, 4 percorsi IDENTICO.
- 22/12/2026 11:38 UJ5 POSITIVA: build libretro exit 0. 21/12 UJ3 FATTO (Claude): core_pari lv_03-lv_06 IDENTICI.
