# RIASSUNTO developer (max 12 righe)
- Data/ora: 01/01/2027 02:25 Turno 2.
- D0 (gate exit 14 "gara a tappe non completa"): NON riprodotto in questo turno. 6 run gara (5 standalone + 1 nel gate) tutti OK: SS 129.1 s, SD 143.2, DS 143.9, DD 128.1, replay IDENTICO, nessuna corruzione di `frameGara_`.
- `sh UFFICIO/Officina/TOOL/gate_t1.sh` 01/01/2027 02:25: **GATE T1 TUTTO OK, exit 0** (6/6 GATE PERCORSO, gara/frequenza 60-50/screenshot OK, ms/frame medio 0.54-0.88).
- Sorgente: rimossi i DBG D0 da `game.cpp` (e da `urti_tra_rivali.cpp` in sessione parallela); `git diff` su src vuoto = identico a HEAD, quindi identico al gate fallito delle 01:29 → bug **non deterministico** (stessi sorgenti, esiti diversi), causa root ancora non isolata.
- Corruzione storica: su `frameGara_` (u32) finiva un float ~-450 (x rivali init ±450, `game.cpp:1962`), dentro `aggiornaRivali()` al frame 0; finestra nota collisione→laterale.
- Prossimo: D0 — catturare la scrittura con loop di run gara o watchpoint lldb sul binario pulito (niente DBG, che maschera), poi fix in poche righe; poi D3/E/A1 come da ordine.
- Blocchi: D0 aperto (non riprodotto, causa non isolata); D2 bloccato (botta_piena/Andrea); D3 chiuso; E chiuso (4 tentativi no-gain); A1 bloccato (REGOLA BLOCCATA).
- Gate eseguito in questo turno (01/01/2027 02:25, exit 0).
- Vincoli: no legacy/tracciati/grafica/audio/test junior; novita' dietro chiave spenta.
