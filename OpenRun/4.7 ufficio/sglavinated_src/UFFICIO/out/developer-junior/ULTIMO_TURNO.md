# Ultimo turno developer-junior - 21/12/2026 10:20 (turno 1)

- Blocco: V51 [~], passo UJ2: review del passo dev U3 ripetuto (commit 0fb3985e, `render/notte.cpp`).
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` - exit 0.
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1018_soak" lv_03_foglie soak` - exit 0, GATE OK, replay 2x IDENTICO.
- Pixel: `git diff --no-index --stat` fra `Test area/v51_u3/hash_prima` e `v51_uj2_1018_soak` - nessun output (log 30000 righe + 3 PPM identici al baseline 1b1ad38c).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1018_gara" lv_01_neon gara` - exit 0, GATE GARA OK, 4 percorsi replay IDENTICO (pos 2/5/3/1).
- Resa: `misura_pi` 5 s lv_03 x2 - render 0,85/0,83, p99 1,73/1,69, max 1,79/1,76 (host rumoroso: nessun p99 piu' basso dimostrabile).
- Esito: NEGATIVA sulla resa (criterio p99 non dimostrato), correttezza OK.
- ctest non rieseguito in questo turno (ultimo 36/36 alle 08:57, prima di 0fb3985e). gate_t1 non eseguito.
