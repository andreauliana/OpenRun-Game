# REVIEW V51 — @grafico (21/12/2026 09:41)

## UG1 Inventario grafiche di dicembre (sola lettura) — FATTO 21/12 09:12
- Script: `python3 "UFFICIO/Dipartimento Grafico/TOOLS/inventario_v51_ug1.py"` exit 0 (21/12/2026 09:12).
- `obj_viale_*` (lv_03, 17 PNG): tutti hanno .sglraw aggiornato (data PNG <= raw), NESSUNA voce in `GRAFICA/CATALOGO_GRAFICO.json`.
- Palazzi `_alt` in gioco: nessun `*_alt.png` trovato in GRAFICA; esistono `edificio_alto/medio/basso` per lv_01-06, tutti con raw aggiornato, nessuna voce catalogo.
- Pose auto (Andrea): 15 `GRAFICA/sprite/giocatore_pose/auto_*.png` con raw aggiornato in `motore_nuovo/dati/sprite_raw/giocatore/pose/`; 3 `car-custom_*.png` senza raw. `auto_dx2_b.png` e `auto_dx4.png` segnalati piu' recenti del raw in turni precedenti ma REGOLA BLOCCATA (non convertiti). Catalogo non copre le pose.
- Font HUD: `GRAFICA/ui/font/varianteB/font.png` (560x71, PNG) senza raw e senza voce catalogo; `born2bsporty` ha PNG+catalogo.
- Personaggi/UFO: `GRAFICA/sprite/gianni.png`, `gesu.png`, `gesu_2.png`, `sprite/ufo/ufo.png` esistono, nessun raw, nessuna voce catalogo.
- Nessun file in GRAFICA toccato.

## UG2 Coerenza 6 livelli vs DIREZIONE_ARTISTICA.md (sola lettura) — FATTO 21/12 09:41
- Evidenza dati: `python3 "UFFICIO/Dipartimento Grafico/TOOLS/controllo_coerenza_v51_ug2.py"` exit 0 (21/12/2026 09:41, sola lettura). Screenshot/prova_gate non eseguiti (U6 non disponibile; prova_gate shell permission denied); verifica dithering/resa visiva non possibile senza immagini (modello senza input immagine). Nessun file in GRAFICA toccato.
- **lv_01_neon** — palette.json 16 nomi ma colori saturi puri (0,255,255 255,0,255 255,255,255 255,128,0 128,255,128): conflitto con regola "niente colori saturi puri" (DA/AGENTS). Proposta: palette neon con toni accesi ma non puri (es. ciano/magenta smorzati) da decidere con Andrea.
- **lv_01_neon** — skyline 256x128, 442 colori (molti gradienti): ok per atmosfera neon; verificare dithering a vista quando possibile.
- **lv_02_atomico** — palette named pastello coerente con DA (rosa/menta/giallo burro/cromo), ma contiene bianco 255,255,255. Proposta: bianco leggermente smorzato se si ritocca (solo su richiesta Andrea).
- **lv_02_atomico** — skyline 494 colori, oggetti 3-7 colori: coerente; stile_cartellone atomico ok.
- **lv_03_foglie** — deriva tematica: DA descrive "palm trees, sea side, beach, Jamaica, blue sky" di giorno; il livello ora e' notte Udine/viale (blocchi `notte`+`viale`, PR #184/#185, intenzionale). Palette/oggetti restano psichedelici-foglie (coerenti col nome) ma scena complessiva non matcha piu' la riga DA. Proposta: aggiornare solo la nota descrittiva in DIREZIONE_ARTISTICA.md? (file di Andrea: NON toccare) -> segnalazione a Andrea/Capo.
- **lv_03_foglie** — skyline 61 colori (pulito), 17 obj_viale_* presenti con raw ok ma senza voce catalogo (vedi UG1). Coerenza interna viale buona (dimensioni/conta colori 4-12).
- **lv_04_cromo** — manca `GRAFICA/scenari/lv_04_cromo/palette.json` (unico livello senza). Proposta: creare palette.json coerente con DA (grigi, cromo, blu elettrico, bianco smorzato) quando Andrea conferma la direzione.
- **lv_04_cromo** — `tema_grafico.skyline` = `skyline.futurista` (formato id diverso dagli altri `scenario.lv_0X_*.skyline`) e `stile_cartellone` = `neon` (cross-level). Proposta: allineare id/nota catalogo a convenzione livello.
- **lv_04_cromo** — `scenario_richiesto.note_per_scenografo` dice "DA FARE: scenario non ancora disegnato" ma skyline.png e oggetti esistono; `tema_grafico.nota` cita "python3 non disponibile..." (stale). Proposta: pulizia nota in livello.json solo se blocco dev lo chiede.
- **lv_05_spray** — `palette.json` con nomi generici c0-c15 e 8 slot neri placeholder (c8-c15 = 0,0,0), contiene 255,220,0/255,255,255/0,0,0. Proposta: palette nominata coerente con DA (nero, rosso, giallo, grigio cemento) e senza saturi puri.
- **lv_05_spray** — in `GRAFICA/scenari/lv_05_spray/oggetti/` ci sono backup/varianti: `obj_albero_bk.png`, `obj_cassonetto_bk.png`, `obj_cespuglio_og.png` (non usati, violano "niente varianti/bozze in GRAFICA"). Non tocco/cancello; proposta: rimozione su conferma Andrea.
- **lv_05_spray** — `obj_cassonetto.png` ha 18 colori (>16). Proposta: ridurre a <=16 in un pass di pulizia sprite (solo se Andrea chiede).
- **lv_05_spray** — `stile_cartellone` = `atomico` (cross-level) e note stale "DA FARE"/"python3 non disponibile". Proposta: riallineare nota/stile cartellone in dati livello (task dev).
- **lv_06_desktop** — `palette.json` generica c0-c15 con 10 slot neri placeholder; solo 6 colori reali. Proposta: palette nominata desktop (azzurro, verde prato, grigio bevel, rosa shocking/lime accent) coerente DA.
- **lv_06_desktop** — `obj_cespuglio_bk.png` presente in GRAFICA (variante). Non tocco; proposta: rimozione su conferma Andrea.
- **lv_06_desktop** — `stile_cartellone` = `foglie` (cross-level) e note stale "DA FARE"/"python3 non disponibile". Proposta: riallineare (task dev).
- **Cross-level** — formato palette incoerente: lv_01-03 named; lv_04 assente; lv_05-06 placeholder. Proposta: normalizzare formato palette (nomi significativi, 16 colori reali) livello per livello con ok Andrea.
- **Cross-level** — skyline color count: lv_01 442, lv_02 494, lv_03 61, lv_04 87, lv_05 93, lv_06 8. Forte dispersione (non un difetto da sola) ma lv_01/02 molto ricchi vs lv_06 minimale; coerenza di "dithering/16-color feel" da verificare a vista.

## UG3 Conversione su cambio PNG Andrea
- Nessun PNG nuovo da convertire rilevato in questo turno. Se Andrea cambia PNG: oggetti `converti_oggetti_raw.py`, sponsor `converti_sponsor_raw.py`, pose auto `converti_pose_auto.py` (solo conversione), personaggi/UFO `converti_personaggi.py`/`converti_ufo.py`. PNG senza convertitore -> riga in `PER_CLAUDE.md`.

## Stato / blocchi
- UG1: completato. UG2: completato (dati; verifica visiva limitata). UG3: nessuna azione.
- Gate: gate non eseguito (21/12/2026 09:41).
- Licenze: nessuna risorsa esterna aggiunta, zero Sega.
