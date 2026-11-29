# RIASSUNTO — @developer-junior (29/11 08:19, turno 1)
- Ruolo: review/collaudo/test; no src permanente; REGOLA BLOCCATA auto giocatore (drawPlayerCar/pose/D20 intoccate).
- V48 [~]: WJ1 fatto (28/11 09:45). WJ3 fatto (28/11 10:00). WJ2 in corso (review passi W1-W4).
- WJ2 29/11 08:19: review W2 dev drawSprite sxSwBase+largh ColCamp (renderer.cpp:2744-2767,2854; renderer.h:521, dev 29/11 08:12) — hoist `sxIni*sw`, `tx1` via somma, `ColCamp.largh` post-mirror riusato in ricerca; stessi tx/texel/pixel. No REGOLA BLOCCATA/D20. Dettaglio in `UFFICIO/out/developer-junior/REVIEW_V48.md`.
- Prove 29/11 08:19: `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; prova_gate smoke `wj2_w2_drawsprite_colcamp_2911_t1_smoke` lv_02_atomico exit 0 (GATE OK, medio 0.722 max 6.164 ms fr 246, replay 2x IDENTICO, 9 frameHash baseline). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (152.15 s), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico.
- Gate: gate_t1.sh non eseguito da me in questo turno.
- Bloccanti/attese: misure Pi 400 da Andrea; `pi/` assente; `gate_decorazioni` su lv_03 (@grafico).
- Prossimo: WJ2 sui prossimi passi dev W1-W4; prova dedicata + run_tests.sh dopo ogni passo.