# RIASSUNTO developer (max 12 righe)
- Data/ora: 04/12/2026 10:15 (Turno 3, V48 W2).
- W1 pad SNES/PS1 RetroPie: mappa runner/core allineata (verificata 07:37); tabella tasti in `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- W2 10:15: passo output-identico `Renderer::drawSegmentTrapezoid` — hoist `rumbleMisto = calcolaMisto && !sospeso`; per riga rumble usa rumbleQui diretto quando mix inattivo/sospeso, altrimenti select su misto; rimosso `oltre`. Stessi valori/pixel, resa/replay IDENTICI. File: `motore_nuovo/src/render/renderer.cpp`.
- W2 Pi 400 <12 ms: attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non eseguito; p99 Mac da non peggiorare.
- W3 soak 6/6 <16,7 ms (02/12). W4 caricamenti <1 s sul Mac (log gate).
- Verifica 04/12/2026 10:15: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 ctest 28/28 (131.50 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` (timeout 900000) exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK` gara 4/4 replay IDENTICO `GATE SCREENSHOT P1 OK`.
- Gate eseguito in questo turno (sopra). Log: `UFFICIO/Officina/Test area/gate_t1.log`.
- Vincoli: REGOLA BLOCCATA/D20, drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md` intoccati. Nessuna costante gameplay.
- Prossimo: W2 continua (una funzione pesante/turno, output-identico) finché non arrivano misure Pi 400; poi W3/W4/W1 follow-up se richiesto.