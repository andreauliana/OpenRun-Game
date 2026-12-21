# Ultimo turno developer - 21/12/2026 (Turno 1)

- Blocco: V51 [~], passo U3 ripetuto (una funzione per turno).
- Profilo del turno su lv_03 (timer temporaneo, poi tolto): disegnaFondoViale 0.027 ms/frame, applicaNotte 0.192 ms/frame, resto ~0.55 ms.
- File cambiato: motore_nuovo/src/render/notte.cpp (commit 0fb3985e): luce dei fari solo dentro i coni (intervalli fusi), cache per colore delle 4 varianti, tabella lFari per frame; stessi numeri per la fascia di luce.
- Comando: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3/finale_hash" lv_03_foglie soak - exit 0, GATE OK, replay 2x IDENTICO.
- Pixel: prova_gate.log finale byte-identico al baseline (git diff --no-index senza output): 500/500 frameHash.
- Comando: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3/viale_gara_dopo" lv_01_neon gara - exit 0, GATE GARA OK, 4 percorsi replay IDENTICO pos 2/5/3/1.
- Resa: misura_pi 5 s lv_03 render 0.78 ms (p99 1.30/1.31) vs 0.76/0.78 prima (p99 1.23/1.47): rumore host, nessun p99 dimostrabilmente piu' basso.
- Prossimo: drawSprites/scenario (0.55 ms del render lv_03).
- gate_t1.sh non eseguito; nessuna modifica a dati o GRAFICA.
