# ULTIMO_TURNO developer — 01/01/2027 02:25
- Blocco: V53 **D0** (errore "Da correggere": gate_t1 exit 14 "gara a tappe non completa").
- Passo: pulizia del codice DBG D0 + verifica — la corruzione di `frameGara_` non si è ripresentata e il gate completo è riescito OK.
- File cambiati: `motore_nuovo/src/game/game.cpp` (rimossi tutti i probe D0 d0chk/lato1/lato2 → identico a HEAD); `motore_nuovo/src/game/urti_tra_rivali.cpp` (DBG D0 rimossi, ripulito in sessione parallela). `git diff` sui due file: vuoto.
- Comandi e exit: `cmake --build UFFICIO/Officina/build --target prova_gate` → 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v53" lv_01_neon gara` → 0 (x2) e con out `"UFFICIO/Officina/Test area/gara"` → 0; `sh UFFICIO/Officina/TOOL/gate_t1.sh` 01/01/2027 02:25 → **0, GATE T1: TUTTO OK**.
- Misure gate: 6/6 GATE PERCORSO OK; gara SS 129.1 s 1/8, SD 143.2 s 5/8, DS 143.9 s 5/8, DD 128.1 s 1/8, replay IDENTICO; frequenza 60/50 Hz OK; screenshot P1 OK; ms/frame medio 0.54-0.88 (limite 20).
- Esito D0: anomalia **non riprodotta** in 6 run di gara; causa root **non isolata** (comportamento non deterministico: sorgenti ora identiche a HEAD ma il gate delle 01:29 falliva). Nessun fix applicato, nessuna costante di gameplay toccata.
- Prossimo: D0 — catturare la scrittura con run ripetuti o watchpoint lldb sul binario pulito (senza DBG, che maschera), fix in poche righe; poi D3/E/A1.
- Nessuna review richiesta dal blocco in questo turno; gate_t1.sh eseguito in questo turno.
