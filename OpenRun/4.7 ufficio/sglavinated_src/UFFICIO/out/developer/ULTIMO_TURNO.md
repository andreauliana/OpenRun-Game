# ULTIMO TURNO developer
- Turno 1, 18/12/2026 12:19 - blocco V49, passo V5 "Guida leggibile".
- Fatto: chiave `guida_leggibile` (false di serie) in `motore_nuovo/dati/config.json`; modulo nuovo `motore_nuovo/src/game/guida_leggibile.h/.cpp`; hook in `game/game.h`/`game.cpp` solo dentro `if (guidaLeggibile_)`; `CMakeLists.txt`; modo `guida` in `test/prova_gate.cpp` (misura, non un gate).
- Regola: chiave spenta = nessuna chiamata, gioco identico. Accesa: tetto all'angolo della coda che sale solo insistendo (1.2 s, sterzo dentro + gas oltre il limite) -> prima si allarga, testacoda solo dopo; stridio di curva solo con l'avviso del pareggio. Peso, sovrasterzo e controsterzo invariati.
- Comando: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (32/32).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v49_guida" lv_01_neon guida` exit 0.
- Numeri 45 s per pista, bot provocatore, spenta->accesa: testacoda 0/1/2/1/4/1 -> 0/0/0/0/4/0; angoloMax 0.57/0.98/0.99/1.00/1.00/1.00 -> 0.57/0.77/0.87/0.93/1.00/0.95; offroad 290/94/192/290/0/337 -> 290/103/305/357/0/392 frame; vmedia 193/220/193/191/198/187 -> 193/210/184/188/197/187.
- Comando: `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6/6 GATE PERCORSO OK; GATE GARA OK replay IDENTICO a chiave spenta).
- Resa: misura_pi 5 s p99 spenta 0.89-1.03 / accesa 0.90-1.18 ms (gara ripetuta accesa 1.00), entro +0.10 salvo una run di jitter.
- RESTA: V6 (cielo musica), V9 (scenografia), V7 (resa finale).
