# Ultimo turno developer — Turno 1, 03/12/2026 07:50
- Blocco V48 W2 Pi 400 <12 ms: passo output-identico (una funzione pesanta, fallback p99 Mac senza peggiorare; Pi 400 in attesa `misure_pi400/<data>/riepilogo.txt` da Andrea, `../pi/` fuori perimetro; `misura_pi` permission denied).
- Passo: `Renderer::drawTerraSospesa` ramo `spiaggia`, `motore_nuovo/src/render/renderer.cpp`. `(f32)bayerRigaSpiaggia[x&3]+0.5f < sogliaBayerSfuma` (4 classi, operandi costanti per riga) precalcolato in `bayerCelle[4]`; per-pixel una sola lettura. STESSA espressione, stessi operandi, stessi pixel. Nessuna costante gameplay; REGOLA BLOCCATA/D20 intoccate.
- File produzione cambiati: `motore_nuovo/src/render/renderer.cpp` (solo questo). Diario/RIASSUNTO/ULTIMO_TURNO amministrativi. Nessun altro file; `GRAFICA/`, `../pi/`, `RICHIESTA.md`, `SCAMBIO.md`, `REGOLE_AUTO_GIOCATORE.md`, `giocatore_pose/`, `sprite_raw/giocatore/pose/` non toccati.
- Build: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- Byte-identita': screenshot lv_03 pre `...w2_terra_baseline_0312` e post `...w2_terra_after_0312` `lv_03_foglie screenshot` exit 0 `GATE SCREENSHOT P1 OK`; `git diff --no-index base after` exit 0 no output.
- Gate (eseguito in questo turno 03/12/2026 07:50): `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`.
- CTest (eseguito in questo turno 03/12/2026 07:50): `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 27/27 (135.02 s).
- Misure (gate, output-identico): smoke ms/frame medio 0.600-0.658 max ~2.8-3.2 (limite 20); CARICAMENTO livello ~4-6 ms init ~9-14 ms; replay 2x IDENTICO su 6/6.
- Log: `UFFICIO/Officina/Test area/gate_t1.log`; output screenshot `UFFICIO/Officina/Test area/w2_terra_baseline_0312`, `UFFICIO/Officina/Test area/w2_terra_after_0312`, `UFFICIO/Officina/Test area/screenshot_p1`.
