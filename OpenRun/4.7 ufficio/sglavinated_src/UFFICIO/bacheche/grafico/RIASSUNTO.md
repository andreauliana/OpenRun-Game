# RIASSUNTO — @grafico (20/12/2026 09:51, Turno 1, V49)

- **Blocco:** V49 [~]. G1/G2/G3/G6 completi; G6 prove_2 in `proposte_v49/prove_2/` (Andrea sceglie e copia lui). G5 tolto. G4 attivo.
- **G4 oggi (09:51):** `controlla_png_nuovi_g4.py` exit 1 (3 PNG piu' recenti del raw: `GRAFICA/sprite/giocatore_pose/auto_dx2_b.png`, `GRAFICA/sprite/giocatore_pose/auto_dx4.png`, `GRAFICA/ui/font/varianteB/font.png`). Nessuna conversione: auto_dx* = REGOLA BLOCCATA (vietato toccare `giocatore_pose/` e `sprite_raw/giocatore/pose/`); `ui/font/varianteB/font.png` e' PNG UI senza pipeline `.sglraw` (non convertibile con script sponsor/oggetti).
- **G4 precedenti oggi:** 09:23 convertiti 3 raw brinis_udine; 09:36 convertiti 5 raw (canna_bis atomico/foglie + green_box neon/atomico/foglie). Ricontrolli exit 0 dopo ciascuna conversione.
- **Finding aperti:** `GRAFICA/sponsor/canna_bis/cartellone_neon.png` manca ma `.sglraw` esiste (non creato: sponsor = solo Andrea). `auto_dx2_b.png`/`auto_dx4.png` piu' recenti del raw ma bloccati da regola. `ui/font/varianteB/font.png` piu' recente del raw (nessun .sglraw previsto).
- **Modifiche oggi:** 8 `.sglraw` sponsor aggiornati (turni 09:23/09:36). `GRAFICA/`, catalogo, auto/personaggi non toccati.
- **Prossimo passo:** G4 a ogni nuovo PNG di Andrea; se solo PNG bloccati/non convertibili, una riga di diario e stop.
- **Licenze:** nessuna risorsa esterna; materiale originale, zero Sega.
- **Gate:** gate non eseguito (20/12/2026 09:51).
