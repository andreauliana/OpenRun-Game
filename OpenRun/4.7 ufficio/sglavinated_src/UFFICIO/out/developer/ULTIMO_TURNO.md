# ULTIMO_TURNO (developer) — max 15 righe
- Data/ora: 01/01/2027 10:56. Blocco V53, passo D3 (C8 traffico attraversato, rivali_attenti).
- Azione: dietro `rivali_attenti_` in `game.cpp` (caso dz<900 dx<250) il rivale rallenta a 0.92*v.passo per non affiancare il traffico alla stessa velocita'. Nudge 60u resta ma e' al cap del clamp 60/frame; nessuna leva laterale sicura senza rompere C8 salti lato.
- File cambiati: `motore_nuovo/src/game/game.cpp`; `UFFICIO/bacheche/developer/diario.md`; `UFFICIO/bacheche/developer/RIASSUNTO.md`; `UFFICIO/out/developer/ULTIMO_TURNO.md`.
- Build: `cmake --build UFFICIO/Officina/build --target misura_gara --target prova_gate --target misura_urti` — exit 0.
- Default safe: `./UFFICIO/Officina/build/misura_gara corsa 4 pulita` — exit 0 (SS 109s, SD 120s, DS 120s, DD 108s, anomalie nessuna).
- D3 tempi: `./UFFICIO/Officina/build/misura_gara rivali 13-24 +rivali_attenti` — exit 0 (0 spariti/comparsi/rimasti, delta entro 1s).
- Ref: `./UFFICIO/Officina/build/misura_urti 10 0 0 0 1 1` (key OFF) — exit 0 (traffico 38 episodi, 13 in vista; conteggio falsato da mismatch coord misura_urti).
- Gate: gate_t1.sh non eseguito.
- Blocco: D3 traffico non chiudibile senza conteggio C8 affidabile (fix misura_urti junior). D2 bloccato Andrea. E chiuso. A1 bloccato REGOLA BLOCCATA.