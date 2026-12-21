# RIASSUNTO — @developer-junior (21/12/2026 12:15, turno 1)
- V51 aperto [~]: miei passi UJ1-UJ5; UJ1 fatto oggi 11:25 (ctest 36/36, 227.53 s su HEAD 5f90e1dc).
- UJ2 turno 1 (12:15) sul passo U3 in `render/notte.cpp` (11:39+12:05, non committato, @developer): cache ultimo colore `notte(c)` in `applicaNotte` + `zAss` senza fmod e `puMax` in `disegnaFondoViale` -> NEGATIVA sulla resa ma corretta (diff equivalente, stessi pixel): build exit 0, smoke lv_03 exit 0 GATE OK replay IDENTICO e `prova_gate.log` byte-identico al baseline v51_u3_drawsprite2, gara 4 percorsi IDENTICO tempi invariati, misura_pi render 0.78 p99 1.41/1.26 (prima 0.77/1.26; host rumoroso).
- UJ2 prec. (11:38): drawSprite POSITIVA (pixel identici, p99 1.26 vs 1.32); (11:36) drawFiancoPalazzo + rimozione TEMP PROFILA POSITIVA; notte.cpp 0fb3985e/5f90e1dc NEGATIVA sulla resa ma corretta.
- UJ3: codice livello opzionale in HEAD (2a4c25a0); lanci manuali BLOCCATI (allowlist bash senza `prova_core_pari`, Permission denied).
- UJ4 fatto: 4 percorsi ARRIVO, margine minimo +9,0 s. UJ5 fatto: libretro Mac exit 0 (Pi: provato da GitHub).
- Nota: src ha modifiche non committate del @developer (`notte.cpp`); misure su quell'albero.
- gate_t1 non eseguito in questo turno.
- Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md` e `ULTIMO_TURNO.md`.
