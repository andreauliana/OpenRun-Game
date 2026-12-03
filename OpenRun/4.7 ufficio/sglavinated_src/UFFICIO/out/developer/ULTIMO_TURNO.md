Blocco V48 W2 (Pi 400 60fps, output-identico; W1 pad resta chiuso, W3/W4 verificati).
Passo 2 produttivo: `Renderer::drawRoadsideMarkers`, palette hoist output-identico.
File cambiati produzione: `motore_nuovo/src/render/renderer.cpp` (`pal_[1]`/`pal_[14]`/`pal_[5]` -> `palSxPaletto`/`palDxPaletto`/`palPuntaPaletto`, 1 hoist + 3 usi; stessi u32/pixel/replay).
Consegna doc: `UFFICIO/bacheche/developer/diario.md` (1 riga), `UFFICIO/bacheche/developer/RIASSUNTO.md`, `UFFICIO/out/developer/ULTIMO_TURNO.md`.
Verifica 03/12/2026 09:59:
`cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
`./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/w2_pali_base_0312" lv_01_neon screenshot` exit 0 `GATE SCREENSHOT P1 OK`.
`./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/w2_pali_new_0312" lv_01_neon screenshot` exit 0 `GATE SCREENSHOT P1 OK`.
`git diff --no-index "UFFICIO/Officina/Test area/w2_pali_base_0312" "UFFICIO/Officina/Test area/w2_pali_new_0312"` exit 0 output vuoto (screenshot byte-identici).
`sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 `GATE T1: TUTTO OK` 6/6 `GATE PERCORSO OK`, gara 4/4 replay IDENTICO, `GATE SCREENSHOT P1 OK`.
Gate eseguito in questo turno. `misura_pi` non lanciato; `misure_pi400/<data>/riepilogo.txt` assente; `../pi/` fuori perimetro.
Limiti rispettati: no costanti gameplay; no `drawPlayerCar`/pose/REGOLA BLOCCATA/D20; no `GRAFICA/`; no `RICHIESTA.md`/`SCAMBIO.md`; no nuovi .md.
