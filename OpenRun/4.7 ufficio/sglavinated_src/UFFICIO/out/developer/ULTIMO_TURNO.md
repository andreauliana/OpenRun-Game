# Ultimo turno developer - 21/12/2026 (Turno 1, 12:05)

- Blocco: V51 [~], passo U3 ripetuto (una funzione per turno): disegnaFondoViale.
- File cambiati: motore_nuovo/src/render/notte.cpp (ramo rapido zAss = playerZ+z se gia' in [0, giro), altrimenti fmod come prima; puMax = max(pu, 1e-4f) una volta per riga invece di 7 ripetizioni, stessa espressione -> stessi float; include la cache di notte(c) in applicaNotte del turno precedente rimasta non committata).
- Comando: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3_viale" lv_03_foglie smoke - exit 0, GATE OK, replay 2x IDENTICO.
- Pixel: prova_gate.log 500/500 righe identiche al baseline v51_u3_drawsprite2 (grep -vxF senza differenze); avvolgimento wrapCount=2 zFinale=480548.6, inattivita maxBollaDopoIdle=1440 identici.
- Comando: sh UFFICIO/Officina/TOOL/gate_t1.sh - exit 0, GATE T1: TUTTO OK (6/6 GATE PERCORSO OK); gara 4 percorsi replay IDENTICO pos 2/5/3/1 tempi 137.3/149.7/152.1/135.5 s.
- Comando: sh UFFICIO/Officina/TOOL/run_tests.sh - exit 0, ctest 36/36 passati.
- Resa: misura_pi 5 s lv_03 -> render 0.77, p99 1.27 (media 1.11) vs render 0.77, p99 1.25/1.26 prima; dentro il rumore host, nessun p99 dimostrabilmente piu' basso.
- Log: UFFICIO/Officina/Test area/v51_u3_viale/ (prova_gate.log, prova_gate_avvolgimento.log, prova_gate_inattivita.log, misura_a).
- Prossimo: drawRoad/drawSegmentTrapezoid o drawSprites rimasto (lv_03 render 0.77, obiettivo U3 <= 0.45 ms).
