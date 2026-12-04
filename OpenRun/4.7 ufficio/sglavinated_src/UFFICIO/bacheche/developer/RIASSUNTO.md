# RIASSUNTO developer (max 12 righe)
- Data/ora: 04/12/2026 08:42 (Turno 2, V48 W2).
- W1 pad SNES/PS1 RetroPie: mappa runner/core già allineata a spec W1 (verificata 07:37), nessuna modifica codice; tabella tasti in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- W2 08:42: passo output-identico `Renderer::drawSprite` (`motore_nuovo/src/render/renderer.cpp`) — `clipTubo` costante per chiamata: loop colonna sdoppiato in ramo clipTubo (identico) e ramo no-clip senza branch `tuboRiga[scrX]` nel caso comune fuori galleria; stessa ricerca texel, stessi pixel, resa/replay IDENTICI.
- W2 Pi 400 <12 ms: attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non eseguito; p99 Mac da non peggiorare.
- W3 soak 6/6 <16,7 ms (02/12). W4 caricamenti <1 s sul Mac (log gate).
- Verifica 04/12/2026 08:42: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 (145.14 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`.
- REGOLA BLOCCATA/D20, drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md` intoccati.
