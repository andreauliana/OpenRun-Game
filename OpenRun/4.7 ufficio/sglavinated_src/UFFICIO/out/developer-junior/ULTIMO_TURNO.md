# Ultimo turno developer-junior - 21/12/2026 12:15 (Turno 1)

- Blocco: V51 [~]; UJ2 sul passo U3 in `render/notte.cpp` (11:39+12:05, non committato, @developer: cache ultimo colore `notte(c)` in `applicaNotte`; `zAss` con ramo rapido senza fmod e `puMax = max(pu,1e-4f)` una volta per riga in `disegnaFondoViale`).
- Esito UJ2: **NEGATIVA sulla resa ma corretta** (`notte` pura: stesso c -> stesso valore; `0<=x<giro` -> `fmod(x,giro)==x` esatto, x==giro e fuori range/NaN come prima; `puMax` stessa espressione).
- File modificati: solo `UFFICIO/out/developer-junior/REVIEW_V51.md`, diario, `RIASSUNTO.md`, questo file (codice/`notte.cpp` non toccato).
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1215_smoke" lv_03_foglie smoke` exit 0 GATE OK, replay 2x IDENTICO, 9/9 frameHash identici, ms/frame medio 0.964 max 3.619; `prova_gate.log` byte-identico al baseline v51_u3_drawsprite2 (`git diff --no-index --stat` senza output).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_uj2_1216_gara" lv_01_neon gara` exit 0 GATE GARA OK, 4 percorsi ARRIVO replay IDENTICO (pos 2/5/3/1, tempi 137.3/149.7/152.1/135.5 s invariati).
- `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v51_uj2_1218_misura" 5 lv_03_foglie` exit 0 render 0.78 p99 1.41; `.../v51_uj2_1219_misura_b` exit 0 render 0.78 p99 1.26 max 1.34 (prima 0.77/1.26; host rumoroso: nessun p99 piu' basso dimostrabile).
- UJ1 gia' fatto oggi 11:25 (ctest 36/36). UJ3 ancora BLOCCATO: allowlist bash senza `prova_core_pari`.
- gate_t1 non eseguito in questo turno.
