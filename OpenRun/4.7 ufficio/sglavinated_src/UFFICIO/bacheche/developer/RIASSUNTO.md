# RIASSUNTO developer (max 12 righe)
- Data/ora: 18/12/2026 12:19 (Turno 1, V49 V5 guida_leggibile).
- V5: chiave `guida_leggibile` false di serie + modulo `game/guida_leggibile.h/.cpp`: il tetto all'angolo della coda sale solo insistendo (sterzo dentro + gas oltre il limite) -> prima si allarga, testacoda solo dopo 1.2 s; stridio di curva solo vicino al limite con sterzo a fondo. Peso, sovrasterzo e controsterzo invariati.
- Prova: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 (32/32); `prova_gate ... guida` exit 0 (per pista spenta->accesa: testacoda 9->4 in totale, angoloMax giu' su 5 piste, piu' fuori strada); `sh UFFICIO/Officina/TOOL/gate_t1.sh` exit 0 GATE T1: TUTTO OK (6/6 GATE PERCORSO OK).
- Resa: misura_pi 5 s p99 spenta 0.89-1.03 / accesa 0.90-1.18 ms (gara ripetuta accesa 1.00), entro +0.10 salvo jitter.
- Fatto prima: V1, V8 (solo P1), V2, V3, V4. Prossimo: V6 (cielo musica).
- REGOLA BLOCCATA/D20, pose/auto giocatore, GRAFICA intoccati.
