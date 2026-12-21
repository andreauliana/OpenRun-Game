# RIASSUNTO developer (max 12 righe)
- Data/ora: 21/12/2026 (Turno 1).
- Blocco V51 [~]: U1 e U2 completati; U3 in corso (primo giro su applicaNotte).
- U3: in motore_nuovo/src/render/notte.cpp una passata sola per riga, cache letta solo al cambio di colore.
- La variante run-length (doppia scansione della riga) misurava peggio ed e' stata scartata: non resta nel codice.
- Pixel: soak lv_03_foglie 30000 frame x2 exit 0 GATE OK, replay 2x IDENTICO, 500/500 frameHash uguali a prima (primi 1000 frame 17/17).
- Gara: prova_gate gara exit 0 GATE GARA OK, 4 percorsi replay IDENTICO, pos 2/5/3/1, sovrapposizioni 0/1/0/0.
- Resa lv_03 con misura_pi 5 s: prima render 0.78-0.83 ms (p99 1.55-1.80), dopo 0.77-0.83 (p99 1.32-3.22): nessun p99 dimostrabilmente piu' basso, rumore host +/-0.1 ms.
- U3 si ripete sul prossimo passo: disegnaFondoViale.
- Nessuna modifica a dati o GRAFICA; REGOLA BLOCCATA/D20 intoccati. gate_t1.sh non eseguito.
