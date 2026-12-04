# ULTIMO_TURNO developer (max 15 righe)
- Data/ora: 04/12/2026 08:42 — Turno 2, V48 W2.
- Blocco/passo: W2 Pi 400 <12 ms — ottimizzazione output-identica `Renderer::drawSprite` (oggetti/sprite, loop colonna). `clipTubo` costante per chiamata: sdoppiato loop colonna in ramo clipTubo (identico a prima) e ramo no-clip senza branch `tuboRiga[scrX]` nel caso comune fuori galleria; stessa ricerca texel, stessi pixel, resa e replay IDENTICI.
- File cambiati: `motore_nuovo/src/render/renderer.cpp`.
- Comandi/exit code: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (ctest 27/27, 145.14 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`. Log: `UFFICIO/Officina/Test area/gate_t1.log`.
- Gate: eseguito 04/12/2026 08:42, exit 0.
- W1 mappa pad (riferimento): D-pad/assi sterzo+menu; A=gas B=freno X=selettore Y=retromarcia L1/R1 marcia; L2/R2 gas+freno; Start pausa; Select+Start esci; runner `src/runner/main.cpp` e core `src/libretro/sglavinated_libretro.cpp` allineati (verifica 07:37).
- W2 Pi 400: attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non eseguito; p99 Mac da non peggiorare.
- Intoccati: REGOLA BLOCCATA/D20, drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md`, costanti gameplay.