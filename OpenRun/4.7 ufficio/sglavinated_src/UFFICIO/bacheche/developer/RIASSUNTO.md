# RIASSUNTO developer (max 12 righe)
- Data/ora: 31/12/2026 23:22 Turno 1 (D0).
- D0: gate_t1 exit 14 "gara a tappe non completa" (SCAMBIO 22:21) riprodotto: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v53" lv_01_neon gara` => exit 14. 4/4 casi (SS/SD/DS/DD) arrivo si, replay IDENTICO, tappe giuste; frameGara corrotto a base float ~ -451.0 (0xC3E0C000) + frame reali => fallisce check `frame < 15000`.
- Isolamento: frameGara_==0 a fine avviaGara() e a inizio update() frame 0; si corrompe durante frame 0 dentro `aggiornaRivali()` (`motore_nuovo/src/game/game.cpp`), nel loop principale rivali (dopo setup pre-loop, prima di fine loop). Scrittura out-of-bounds tipo float su u32; punto esatto non ancora identificato.
- Nessun fix applicato (no hack prova_gate/test junior, no cambio costanti gameplay). DBG rimossi, sorgente pulita.
- Build: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- Gate gara eseguito (exit 14). gate_t1.sh non eseguito in questo turno.
- Blocchi: D0 aperto (causa da isolare dentro loop rivali). D2 bloccato (botta_piena/Andrea). D3 chiuso (C8 info). E chiuso (4 tentativi no-gain). A1 bloccato (REGOLA BLOCCATA).
- Vincoli: no legacy/tracciati/grafica/audio/test junior; novita' solo dietro chiave spenta.
- Prossimo: D0 — bisect dentro il for i=0..RIVALI di aggiornaRivali() per trovare la scrittura out-of-bounds e correggere in poche righe; poi riverificare gara.