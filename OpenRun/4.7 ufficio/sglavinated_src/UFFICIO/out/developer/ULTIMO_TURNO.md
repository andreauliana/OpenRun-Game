# Ultimo turno developer
- Data/ora: 29/11/2026 08:27 (Turno 1).
- Blocco e passo: V48 [~] W2 (Pi 400 sotto i 12 ms) — passo "alleggerisci una funzione pesante per turno"; W1 resta bloccato (`pi/` e `misure_pi400/` assenti, L2/R2 gia' identici in runner/core, `pi/LEGGIMI.md` fuori perimetro).
- Funzione del turno: `Renderer::drawTesto` — `pyRiga` (`y + r + d` per il font mini, `y + r*scala + d` per il 5x7) calcolato una volta per riga invece che per ogni colonna del carattere; stessi argomenti a ombraTesto/fillRect, stessi pixel, resa e replay IDENTICI; `drawPlayerCar`/pose/REGOLA BLOCCATA/D20 intoccate.
- File cambiati: `motore_nuovo/src/render/renderer.cpp`.
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` — exit 0.
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v48_w2_drawtesto_pyriga_2911_0827" lv_02_atomico smoke` — exit 0, "GATE OK", 500 fr, medio 0.903 ms, max 13.223 ms (fr 175, limite 20), replay 2x IDENTICO, frameHash 9/9 IDENTICO al baseline.
- Comando: `sh UFFICIO/Officina/TOOL/gate_t1.sh` — exit 0, "GATE T1: TUTTO OK", GATE PERCORSO OK 6/6, gara 4/4 replay IDENTICO, GATE SCREENSHOT P1 OK; eseguito 29/11/2026 alle 08:27 in questo turno, log `UFFICIO/Officina/Test area/gate_t1.log`, 0 righe FALLITO, CARICAMENTO livello max 8.4 ms, init max 40.6 ms, gara max 17.5 ms, 0 righe fuori budget.
- Non eseguiti in questo turno: run_tests.sh, misura p99, soak. Nessun documento nuovo oltre a diario, RIASSUNTO e questo file.
