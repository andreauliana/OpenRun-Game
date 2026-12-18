# RIASSUNTO developer (max 12 righe)
- Data/ora: 18/12/2026 09:15 (Turno 1, V49 V8 foto passaggi).
- V1 (fatto, 09:00): `pausa_menu` (default false) + `motore_nuovo/src/game/pausa_menu.h/.cpp`; hook in game.h/game.cpp/fasi.cpp/CMakeLists.txt. Spenta=pausa identica; accesa=CONTINUE/MENU, MENU->dissolvenza menu. `run_tests.sh` exit 0 (30/30). misura_pi 5s: spenta p99 1.45-1.70 (gara 1.62) / accesa p99 1.43-3.77 (gara 2.71, jitter OS).
- V8 (questo turno): screenshot P1 per i 6 livelli con `prova_gate ... screenshot` (exit 0 ciascuno) in `UFFICIO/Officina/Test area/v49_scene/<livello>/` (3 PPM: curva, sponsor, personaggio+fumetto). Nessun codice toccato.
- Limite V8: il modo screenshot di prova_gate produce solo P1 automatico, non i punti mirati richiesti (entrata/uscita ponte, curve dopo ponte, bivi, incroci, entrata citta). Serve estendere prova_gate o un modo dedicato (vincolo: V8 dice "nessun codice toccato").
- Limite V1: prova scriptata pausa->MENU non automatizzata.
- Prossimo passo V49: estendere cattura scene per V8 (se autorizzato) oppure V2 carattere_rivali; poi V3-V6,V9,V7.
- REGOLA BLOCCATA/D20, pose/auto giocatore, GRAFICA intoccati. Gate: non eseguito in questo turno.
