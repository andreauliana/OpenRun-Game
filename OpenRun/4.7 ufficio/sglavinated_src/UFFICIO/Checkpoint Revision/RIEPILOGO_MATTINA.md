# Riepilogo mattina — OpenRun 4.7 (V49)

Data: 2026-12-20 (capo, sintesi da STATO_CORRENTE/REGISTRO/ANDREA_REVIEW/handoff)

## Cosa e' stato fatto (per blocco/agente)
- **V48 [x]** chiuso da Andrea 17/12. **V49 [~]** attivo (pausa/menu, rivali con carattere, gioco, tempi, resa). Base legacy 08/11, drawPlayerCar/pose REGOLA BLOCCATA, solo 60 Hz.
- **@developer (V1-V8):** V1 pausa_menu, V2 carattere_rivali, V3 tempi, V4 curva_pulita, V5 guida_leggibile, V6 cielo_musica, V7 misura_pi, V8 foto scene. 20/12 03:40: registrati in CMake `prova_curva_pulita` e `prova_carattere_rivali` (nessun codice gioco). Gate T1 20/12 03:58 exit 0 (6/6 percorso+gara+freq, replay IDENTICO, smoke 0.606-0.702 ms max 3.449, caricamento max 14.9 ms). ctest 36/36 exit 0.
- **@developer-junior (J1-J4):** J1 ctest 36/36 exit 0 (20/12 03:40, HEAD 22cf68c). J2 review V1-V8 POSITIVE (V2/V4 avevano rilievi poi risolti; V2 POS 19/12 con carattere_gara 3 gare). J3 core_pari PASS. J4 libretro Mac exit 0; Pi provato da GitHub. Nessun passo nuovo da revisionare.
- **@grafico (G1-G6):** G1 inventario, G2 proposte (palazzi tenuti da Andrea), G3 ottimizzazioni (lettura), G4 conversioni PNG→raw fatte, G5 tolto. G6 prove_2: albero/cespuglio/ciuffo fatti (18/12 16:46, exit 0), **resta bidone**. Nessuna modifica a GRAFICA/ o catalogo; proposte non approvate.
- **@capo:** coordinamento/registri; nessun CP chiudibile. CHK6 auto 03:30 gate_t1 exit 0 (non peer, non in dossier come review indipendente).

## Cosa non funziona / blocchi
- **Nessun bug aperto confermato.** V9 (scenografia) tolto da Andrea 18/12: non rimettere.
- **CP-002/003/004 APERTI** (storici); nessun CP con gate+review indipendente registrata → nessuna chiusura.
- **Pi 400 misure assenti** (solo Mac/headless). CMakeLists con 2 test nuovi non committato (nota, non blocco).
- Limite prova: macOS/headless; `../pi/` fuori sglavinated_src.

## Decisioni aperte in ANDREA_REVIEW.md (3 piu' importanti)
- **Sez.7: "Nessuna aperta".** D20 chiusa (B, tenere ottimizzazioni drawPlayerCar) — non riaprire.
- **D21 (V48, default usato):** NON confermata in ANDREA_REVIEW; STATO_CORRENTE segna "DEFAULT A non confermato (si prosegue)". Serve conferma/chiusura esplicita di Andrea se vuole formalizzarla.
- **Q-WG1 (default B):** non confermata (nota STATO_CORRENTE). Serve solo conferma formale, nessun impatto sul codice.

## Prossimo passo consigliato
1. @grafico: completare G6 bidone (un oggetto per turno) se Andrea vuole altre prove; altrimenti fermo.
2. @developer/@junior: nessun passo V49 residuo; solo se nasce un blocco nuovo o una correzione richiesta da Andrea/review. Se serve, commit CMakeLists (decisione dev/fuori capo).
3. @capo: non aprire/chiudere CP senza gate+review indipendente in dossier; quando Andrea decide su proposte G6/palazzi, registrare esito e aggiornare checkpoint/stato.
4. Prima di qualunque chiusura V49: gate_t1 + review indipendente fresca registrate nello stesso dossier.