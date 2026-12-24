# ULTIMO_TURNO — @developer-junior

- Data/ora: 24/12/2026 15:50 (turno 4)
- Blocco/passo: V51 UJ2 review U4a/U4b (urti_leggibili + urti_a_schermo, dev 14:12/13:18, HEAD a9888716)
- File cambiati: `UFFICIO/out/developer-junior/REVIEW_V51.md`, `UFFICIO/bacheche/developer-junior/diario.md`, `UFFICIO/bacheche/developer-junior/RIASSUNTO.md`, `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (nessun src/test/config)
- Comandi (exit code):
  - `cmake --build UFFICIO/Officina/build --target misura_urti` -> exit 0
  - `./UFFICIO/Officina/build/misura_urti 10` (OFF 0 0) -> exit 0
  - `./UFFICIO/Officina/build/misura_urti 10 0 1 1` (ON 0 1 1) -> exit 0
  - `cmake --build UFFICIO/Officina/build --target prova_gate` -> exit 0
  - `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_u4ab_off" lv_01_neon gara` -> exit 0
  - `cmake --build UFFICIO/Officina/build --target prova_core_pari` -> exit 0
  - `./UFFICIO/Officina/build/prova_core_pari` (default) -> exit 0
  - `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj2_corepari" lv_03_foglie` -> exit 0
  - `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj2_corepari" lv_04_cromo` -> exit 0
  - `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj2_corepari" lv_05_spray` -> exit 0
  - `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj2_corepari" lv_06_desktop` -> exit 0
- Esito: OFF curva traffico 37 err 31px (2 senza contatto), rivale 5 err 25px (2). ON curva traffico 61 err 1px (0 senza contatto), rivale 16 err 1px (0 senza contatto); dritto err 0/1px. gara OFF 4/4 IDENTICO. core_pari gara+lv_01..lv_06 IDENTICI (0 frame diversi, audio IDENTICO).
- Gate_t1: non eseguito.