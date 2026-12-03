# ULTIMO TURNO developer — 03/12/2026 10:50 Turno 2
- Blocco V48 W2 (Pi 400 <12 ms, resa/replay identici). Passo: `Renderer::drawPilone` hoist invarianti interi `w/2`→`w2`, `std::max(0,w/4)`→`luceW`, `w>=4`→`filo`, riusati per torri e trave; stessa aritmetica, stessi pixel.
- File cambiati: `motore_nuovo/src/render/renderer.cpp` (drawPilone). Nessuna costante gameplay; drawPlayerCar/pose/D20 intoccate; nessun file .md nuovo; GRAFICA non toccato.
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/w2_pilone_base_0312" lv_01_neon screenshot` exit 0 `GATE SCREENSHOT P1 OK` (pre-edit baseline).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/w2_pilone_new_0312" lv_01_neon screenshot` exit 0 `GATE SCREENSHOT P1 OK`.
- Comando: `git diff --no-index "UFFICIO/Officina/Test area/w2_pilone_base_0312" "UFFICIO/Officina/Test area/w2_pilone_new_0312"` exit 0 output vuoto (byte-identico).
- Comando: `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 `GATE T1: TUTTO OK`, 6/6 `GATE PERCORSO OK`, gara 4/4 replay IDENTICO, `GATE SCREENSHOT P1 OK`, ms/frame max <5.5 (limite 20).
- W2 Pi 400 resta in attesa `misure_pi400/<data>/riepilogo.txt` (Andrea; `../pi/` fuori perimetro); fallback Mac p99 non peggiorato.
