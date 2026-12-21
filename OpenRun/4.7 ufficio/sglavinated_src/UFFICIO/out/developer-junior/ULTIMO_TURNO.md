# Ultimo turno developer-junior - 21/12/2026 11:38 (Turno 2)

- Blocco: V51 [~]; UJ2 sul passo U3 `drawSprite` in `render/renderer.cpp` (21/12 11:28, non committato, @developer: `colCamp_` e righe senza divisioni per colonna/riga, quoziente+resto con un riporto).
- Esito UJ2: **POSITIVA** (diff esatto: `sw=qCol*w+rCol`, `0<=rCol<w`, un riporto basta; `sh/h` idem; `colCamp_` e ty0/ty1 identici).
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1310_soak" lv_03_foglie soak` exit 0 GATE OK, replay 2x IDENTICO, ms/frame medio 0.950 max 9.267; log 30000 frameHash + 3 PPM byte-identici al baseline pre-drawSprite 11:21 (`git diff --no-index --stat` fra v51_uj2_1225_soak e v51_uj2_1310_soak: nessun output).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1315_gara" lv_01_neon gara` exit 0 GATE GARA OK, 4 percorsi ARRIVO replay IDENTICO (pos 2/5/3/1, tempi 137.3/149.7/152.1/135.5 s invariati).
- `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v51_uj2_1318_misura" 5 lv_03_foglie` exit 0: render 0.77 p99 1.26 max 1.29 (prima 0.79/1.32; host rumoroso).
- UJ1 gia' fatto oggi 11:25 (run_tests.sh exit 0, ctest 36/36).
- UJ3 ancora BLOCCATO: `./UFFICIO/Officina/build/prova_core_pari "UFFICIO/Officina/Test area/v51_uj3_core" lv_03_foglie` -> Permission denied: shell (allowlist bash di developer-junior senza `prova_core_pari`).
- gate_t1 non eseguito in questo turno.
