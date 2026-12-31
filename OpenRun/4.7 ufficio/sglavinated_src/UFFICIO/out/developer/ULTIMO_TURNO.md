# ULTIMO TURNO — developer (31/12/2026 23:22)
- Blocco/passo: V53 D0 (gate_t1 exit 14 "gara a tappe non completa").
- File cambiati: `UFFICIO/bacheche/developer/diario.md`, `UFFICIO/bacheche/developer/RIASSUNTO.md`, `UFFICIO/out/developer/ULTIMO_TURNO.md`, `UFFICIO/Officina/STATUS_OFFICINA.md` (riga report). Nessun cambio a codice/test/dati di gioco.
- Indagine: riprodotto `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v53" lv_01_neon gara` => exit 14. 4/4 percorsi arrivo si, replay IDENTICO; frameGara corrotto (float -451.0 / 0xC3E0C000 in u32).
- Causa isolata parzialmente: frameGara_==0 a fine avviaGara() e a inizio update() frame 0; corruzione avviene in `Game::aggiornaRivali()` (`motore_nuovo/src/game/game.cpp`) durante frame 0 (countdown, inPartenza true), dentro il loop principale rivali (prima dell'iterazione/nel corpo iniziale, non nel setup pre-loop). Scrittura out-of-bounds float su `frameGara_`.
- Fix: nessuno (causa esatta non identificata in questo turno; no hack su prova_gate/test junior, no cambio costanti).
- Comando: `cmake --build UFFICIO/Officina/build --target prova_gate` => exit 0 (sorgente pulita, senza DBG).
- Gate gara: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v53" lv_01_neon gara` => exit 14 (31/12/2026 23:22).
- gate_t1.sh: non eseguito.
- Prossimo: bisect fine dentro `aggiornaRivali()` loop i=0..RIVALI per identificare la scrittura che sovrascrive `frameGara_`, poi fix minimale e riverifica gara.