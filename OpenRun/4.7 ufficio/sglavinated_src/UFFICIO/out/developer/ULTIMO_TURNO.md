# Ultimo turno developer - 21/12/2026 (Turno 2, 11:25)

- Blocco: V51 [~], passo U3 ripetuto (una funzione per turno): drawSprite.
- File cambiati: motore_nuovo/src/render/renderer.cpp (colCamp_ e righe senza divisioni per colonna/riga: q/resto di sw/w e sh/h avanzano con un riporto; profilazione temporanea aggiunta e rimossa).
- Comando: ./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u3_drawsprite2" lv_03_foglie smoke - exit 0, GATE OK, replay 2x IDENTICO.
- Pixel: prova_gate.log 500/500 righe identiche al baseline v51_u3_palazzi (grep -vxF senza differenze); avvolgimento wrapCount=2 zFinale=480548.6, inattivita maxBollaDopoIdle=1440 identici.
- Comando: sh UFFICIO/Officina/TOOL/gate_t1.sh - exit 0, GATE T1: TUTTO OK (6/6 GATE PERCORSO OK); gara 4 percorsi replay IDENTICO pos 2/5/3/1 tempi 137.3/149.7/152.1/135.5 s.
- Comando: sh UFFICIO/Officina/TOOL/run_tests.sh - exit 0, ctest 36/36 passati.
- Resa: misura_pi 5 s lv_03 x2 -> render 0.77, p99 1.25/1.26 (media 1.11/1.12) vs render 0.78-0.80, p99 1.27-1.49 prima.
- Log: UFFICIO/Officina/Test area/v51_u3_drawsprite2/ (prova_gate.log, misura_a, misura_b).
- Prossimo: disegnaFondoViale o road (lv_03 render 0.77, obiettivo U3 <= 0.45 ms).
