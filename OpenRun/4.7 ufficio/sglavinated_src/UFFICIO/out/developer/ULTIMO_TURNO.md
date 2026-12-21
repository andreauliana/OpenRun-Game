# ULTIMO TURNO developer
- 21/12/2026, Turno 1 - Blocco V51 [~], passo U3 (primo giro): applicaNotte alleggerita.
- File: motore_nuovo/src/render/notte.cpp (una passata sola per riga, cache letta solo al cambio di colore; la variante run-length con doppia scansione misurava peggio ed e' stata scartata).
- Pixel: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3/hash_finale" lv_03_foglie soak -> exit 0 GATE OK, replay 2x IDENTICO, 500/500 frameHash campionati uguali a prima (primi 1000 frame: 17/17).
- Gara: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3/gara_finale" lv_01_neon gara -> exit 0 GATE GARA OK, 4 percorsi replay IDENTICO, pos 2/5/3/1, sovrapposizioni 0/1/0/0.
- Resa lv_03 (misura_pi 5 s, render media / p99 totale): prima 0.83/1.72, 0.78/1.55, 0.82/1.80; dopo 0.83/3.22 (picco host), 0.77/1.32.
- Differenza dentro il rumore host: nessun p99 dimostrabilmente piu' basso; U3 continua su disegnaFondoViale.
- Nessuna modifica a dati o GRAFICA; REGOLA BLOCCATA/D20 intoccati. gate_t1.sh non eseguito.
