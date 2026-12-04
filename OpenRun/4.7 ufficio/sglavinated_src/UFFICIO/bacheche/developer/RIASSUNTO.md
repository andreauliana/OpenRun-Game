# RIASSUNTO developer (max 12 righe)
- Data/ora: 04/12/2026 09:02 (Turno 2, V48 W2).
- W1 pad SNES/PS1 RetroPie: mappa runner/core già allineata a spec W1 (verificata 07:37), nessuna modifica codice; tabella tasti in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- W2 09:02: passo output-identico `Renderer::drawSegmentTrapezoid` (`motore_nuovo/src/render/renderer.cpp`) — calcolo `stricePerLato` (limite+while) eseguito solo per strada singola allargata (`rami==1 && fattore>1.0f`); nel caso comune fattore<=1/bivio il risultato era sempre 0, evitati mul/sub/compare per riga; stessi valori/pixel, resa/replay IDENTICI.
- W2 Pi 400 <12 ms: attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non eseguito; p99 Mac da non peggiorare.
- W3 soak 6/6 <16,7 ms (02/12). W4 caricamenti <1 s sul Mac (log gate).
- Verifica 04/12/2026 09:02: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 27/27 (139.54 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`.
- REGOLA BLOCCATA/D20, drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md` intoccati.