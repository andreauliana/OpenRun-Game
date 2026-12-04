# ULTIMO_TURNO developer (max 15 righe)
- Data/ora: 04/12/2026 10:15 — Turno 3, V48 W2 (Pi 400 sotto 12 ms, passo output-identico).
- Blocco/passo: W2 micro-opt in `Renderer::drawSegmentTrapezoid` (`motore_nuovo/src/render/renderer.cpp`). Hoist trapezio `rumbleMisto = calcolaMisto && !sospeso`; nel loop per riga `rumble = rumbleMisto ? ((misto>=0.5f)?rumbleOltre:rumbleQui) : rumbleQui`, rimosso `oltre`. Quando mix tema inattivo o strada sospesa evita select per riga; stessi valori/pixel, resa e replay IDENTICI.
- File cambiati: `motore_nuovo/src/render/renderer.cpp`; `UFFICIO/bacheche/developer/diario.md`; `UFFICIO/bacheche/developer/RIASSUNTO.md`; `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- Comandi ed exit code (04/12/2026 10:15): `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (ctest 28/28, 131.50 s); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 con timeout strumento 900000 (`GATE T1: TUTTO OK`, 6/6 `GATE PERCORSO OK`, gara 4/4 replay IDENTICO, `GATE SCREENSHOT P1 OK`).
- Gate: eseguito in questo turno (sopra). Log: `UFFICIO/Officina/Test area/gate_t1.log`.
- Vincoli: nessuna costante gameplay; drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione curva, `giocatore_pose/`, `sprite_raw/giocatore/pose/`, REGOLE_AUTO_GIOCATORE.md, REGOLA BLOCCATA/D20, `GRAFICA/`, `RICHIESTA.md`, `SCAMBIO.md` intoccati.
- W2 Pi 400: attende `misure_pi400/<data>/riepilogo.txt` (Andrea); `misura_pi` non eseguito; p99 Mac da non peggiorare.
- W1 tabella tasti: confermata allineata runner/core (07:37).