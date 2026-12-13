# RIASSUNTO developer (max 12 righe)
- Data/ora: 13/12/2026 13:24 (Turno 1, V48 W3 soak 6 livelli).
- V48 W3: `sh UFFICIO/Officina/TOOL/gate_t1.sh soak` exit 0 (GATE T1: TUTTO OK, 6/6 soak 30000 frame + replay IDENTICO, gara 4/4, screenshot OK). Max ms/frame soak: lv_01 5.209 (f8694), lv_02 22.660 (f9375, >16.7), lv_03 3.328, lv_04 2.735, lv_05 5.311, lv_06 2.668.
- Picco lv_02 non riproducibile (jitter OS): rerun `prova_gate ... lv_02_atomico soak` max 5.364 (f12961) IDENTICO; `misura_pi` (60s/livello) p99 lv_02 3.80 ms max 4.12 ms, tutti i livelli p99 <= 3.91 ms (< budget 16.67). Nessuna correzione codice necessaria.
- W1 completato (mappa pad SNES/PS1 runner=core, ctest 28/28). W2 micro-ott output-identiche fatte; altre W2 solo con `misura_pi` prima/dopo su funzione pesante.
- W4 prossimo: misura avvio/menu/caricamento livelli (log CARICAMENTO del gate: init 8-29 ms su Mac) e togli letture doppie/conversioni ripetute se >1s Mac.
- Misura Pi 400 reale ancora attesa (`misure_pi400/<data>/riepilogo.txt` da Andrea).
- Vincoli: REGOLA BLOCCATA/D20, drawPlayerCar/risolviPosa/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md` intoccati. Nessuna costante gameplay.
- Verifica turno: gate_t1.sh soak eseguito 13/12/2026 13:24 exit 0; misura_pi eseguito 13/12/2026 13:24.
