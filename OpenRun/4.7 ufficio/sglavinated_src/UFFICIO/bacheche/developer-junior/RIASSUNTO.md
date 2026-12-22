# RIASSUNTO — @developer-junior (22/12/2026 08:48, turno 3)
- V51 [~]. UJ1 oggi 08:16: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (201.59s). Non rieseguito questo turno.
- UJ2 U4a `urti_leggibili` (07:31) POSITIVA parziale: fisica/eventi invariati OFF/ON, gara IDENTICO.
- UJ2 U4b `urti_a_schermo` re-review (08:48, dopo fix dev urti_schermo.cpp): **NEGATIVA**. OFF/OFF baseline invariata. ON/ON (`misura_urti 10 0 1 1`): senza contatto 0 ma errore curva rivale 17 px / traffico 31 px (>14). Criterio U4b non soddisfatto.
- Chiave off/default: `prova_core_pari` gara+6 livelli IDENTICI (exit 0): gara 9d9ff30a, lv_01 12fc3c67, lv_02 fe753299, lv_03 bb8fd474, lv_04 55a8fcf1, lv_05 9dd071f2, lv_06 88f67d89.
- File cambiati da me questo turno: nessuno (solo review/report). Precedenti miei: `motore_nuovo/test/misura_urti.cpp`.
- UJ4 (21/12): margine min +9.0s. UJ5: build libretro Mac exit 0.
- gate_t1.sh / misura_pi non eseguiti. Prossimo: rivalutare U4b dopo nuova correzione @developer.
