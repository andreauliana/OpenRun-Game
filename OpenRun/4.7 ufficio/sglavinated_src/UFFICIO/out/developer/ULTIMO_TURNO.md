# ULTIMO TURNO — developer
- Data/ora: 13/12/2026 12:32 (Turno 2, V48 W1 verifica)
- Blocco/passo: V48 W1 Pad SNES/PS1 su RetroPie — verifica mappa runner/core; nessuna modifica codice (L2/R2 gia' mappati).
- File cambiati: nessun file codice/dati; aggiornati solo diario/RIASSUNTO/ULTIMO_TURNO di turno.
- Verifica: `sh UFFICIO/Officina/TOOL/run_tests.sh` (ctest -j1) exit 0 — 28/28 PASS (Total 134.28 s). gate_t1.sh non eseguito in questo turno.

## Mappa pad (runner = core, W1)
| Azione | SNES/PS1 | RetroPad (core) | Runner SDL2 GameController | Runner joystick generico |
|---|---|---|---|---|
| Sterzo/menu | Croce | UP/DOWN/LEFT/RIGHT | DPAD + asse LX/LY | assi 0/1 + hat0 |
| Gas (Pad::A) | SNES B / PS1 Croce | B (+R2 +R) | A (bottom) + R shoulder + R2 trigger axis | btn2 + btn5(R) + axis5>16000 (R2) |
| Freno (Pad::B/Down) | SNES A / PS1 Cerchio / Giu' | A->Pad::B; L2/L/Down->Pad::Down | B(right)->Pad::B; L shoulder->Down; L2 trigger axis->Down | btn1->Pad::B; btn4(L)->Down; axis4>16000(L2)->Down; Giu' |
| Pausa | Start | START | START | btn9 |
| Esci | Select+Start | SELECT+START | BACK+START | btn8+btn9 |

- Note: retrolink SNES (runner) ha mappa grezza dedicata (btn1=B gas, btn0/3 freno). L2/R2 mappati in runner (assi trigger GC + assi 4/5 joystick generico) e core (L2/R2). REGOLA BLOCCATA/D20 rispettate.
