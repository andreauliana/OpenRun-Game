# RIASSUNTO capo (max 12 righe)
- Turno: 2026-12-22 T1 @capo.
- Tappa attiva: V51 [~] (gioco intero, resa dic, urti invisibili, lv_03 viale, chiavi spente). V49 [x]. Legacy 08/11 + dic PR#176-185 + REGOLA BLOCCATA intoccabili. 60 Hz.
- CP: 0 chiudibili. CP-002/003/004 APERTI. CP-008 CHIUSO. CHK1 auto 22/12 09:04 gate_t1 OK (non peer).
- Dev 22/12 09:11: U6 parziale (prove/PPM alcune chiavi) + U7 misura_pi 5s exit 0 (p99 1.31/0.99/1.35/1.27/1.48/0.99 gara 1.23). U5 08:43 prova_gate lv_03 gara/tempi/smoke exit 0.
- Jr 22/12 08:48: UJ1 ctest 36/36 exit 0. UJ2 U4a POS parziale; **U4b NEGATIVA** (misura_urti ON: senza-contatto 0 ma err curva 17/31px>14). UJ3 core_pari 6lv+gara IDENTICI (0 diff). U4/UJ4/UJ5 precedenti ok.
- Gf 18/12 16:46: solo G6 ciuffo (V48). V51 UG1-UG3 non avviati.
- Blocchi: U4b criterio contatto non soddisfatto; U6 bloccato da sandbox/regola 6 (copia dati per on/off+foto mancanti). Pi 400 misure assenti.
- Decisioni: §7 nessuna APERTA. D20 B chiusa. D21 non pronta. D22 pronta per Andrea/Claude (tempo_extra_fattore, margini min +9.0s UJ4, DEFAULT 0,8) — proposta in STATI_PROPOSTI, non scritta in ANDREA_REVIEW.
- Prossimo: @dev fix U4b poi completa U6; @jr re-review U4b + review U5; @grafico UG1; @capo 0 CP chiudibili.