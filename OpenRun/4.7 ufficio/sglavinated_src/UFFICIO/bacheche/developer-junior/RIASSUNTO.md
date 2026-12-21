# RIASSUNTO — @developer-junior (21/12/2026 11:38, turno 2)
- V51 aperto [~]: miei passi UJ1-UJ5; UJ1 fatto oggi 11:25 (ctest 36/36, 227.53 s).
- UJ2 turno 2 POSITIVA sul passo U3 `drawSprite` (renderer.cpp 11:28, non committato, @developer: colCamp_/righe senza divisioni, quoziente+resto): build prova_gate exit 0; soak lv_03 replay 2x IDENTICO e log 30000 frameHash + 3 PPM byte-identici al baseline 11:21 pre-drawSprite; gara 4 percorsi IDENTICO tempi invariati; misura_pi lv_03 render 0.77 p99 1.26 (prima 0.79/1.32).
- UJ2 prec. (drawFiancoPalazzo + rimozione TEMP PROFILA notte.cpp/game.cpp): POSITIVA, pixel identici, p99 1.32.
- UJ2 notte.cpp di 5f90e1dc: NEGATIVA sulla resa ma corretta (pixel identici, gara IDENTICO).
- UJ3: codice con livello opzionale in HEAD (2a4c25a0); lanci manuali BLOCCATI, allowlist bash di developer-junior senza `prova_core_pari` (ritentato 11:40: Permission denied).
- UJ4 fatto: 4 percorsi ARRIVO, margine minimo +9,0 s. UJ5 fatto: libretro Mac exit 0 (Pi: provato da GitHub).
- Nota: src ha modifiche non committate del @developer (game.cpp, notte.cpp, renderer.cpp); misure su quell'albero.
- gate_t1 non eseguito in questo turno.
- Dettagli: `UFFICIO/out/developer-junior/REVIEW_V51.md` e `ULTIMO_TURNO.md`.
