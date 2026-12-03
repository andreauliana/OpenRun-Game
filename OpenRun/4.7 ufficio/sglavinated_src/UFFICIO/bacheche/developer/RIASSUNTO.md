# RIASSUNTO developer (max 12 righe)
- Data/ora: 03/12/2026 07:50 (Turno 1, V48).
- W2 passo produttivo output-identico in `motore_nuovo/src/render/renderer.cpp` `Renderer::drawTerraSospesa` ramo `spiaggia` (terreno sotto ponte/rampe): `(f32)bayerRigaSpiaggia[x&3]+0.5f < sogliaBayerSfuma` precalcolato in `bayerCelle[4]`, stessi pixel. Dettaglio `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- W1 verificato (02/12 11:49): mappa pad runner/core allineata. W3 soak 6/6 <16,7 ms (02/12 10:57). W4 init <1 s (02/12 10:57). W2 segue.
- W2 (Pi 400 <12 ms): attende `misure_pi400/<data>/riepilogo.txt` da Andrea (`../pi/` fuori perimetro); p99 sul Mac senza peggiorare. `misura_pi` non lanciabile qui (shell "Permission denied", turno 4 02/12).
- 03/12 07:50 verifica: `cmake --build ... prova_gate` exit 0; screenshot lv_03 3/3 byte-identici; `gate_t1.sh` exit 0 `GATE T1: TUTTO OK`; `run_tests.sh` exit 0 27/27; gate_t1 TUTTO OK 6/6.
- REGOLA BLOCCATA/D20, `drawPlayerCar`/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/` intoccati. `GRAFICA/`, `../pi/`, `RICHIESTA.md`, `SCAMBIO.md` non toccati.
