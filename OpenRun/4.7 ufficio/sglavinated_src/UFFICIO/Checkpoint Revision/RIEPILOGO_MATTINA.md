# Riepilogo mattina — OpenRun 4.7 (V51)

Data: 2026-12-25 (capo, sintesi da STATO_CORRENTE/REGISTRO/ANDREA_REVIEW/handoff)

## Cosa e' stato fatto (per blocco/agente)
- **V51 [~]** attivo (V49 [x]). Base legacy 08/11 + lavoro dic PR#176-185 bloccati; 60 Hz solo; nessuna chiave accesa nel config repo.
- **@developer (U4a/U4b,U5,U6,U7):** U4a/U4b confermati (misura_urti ON contatto0, 09:33). U6 completa 8/8 chiavi spente (foto+misura_pi+gara IDENTICO chiave spenta; jingle_radio escluso). U5 verifica lv_03 25/12 10:25: percorso/gara/misura_urti exit 0, 3 rotatorie 77 lampioni, no crash/fix (ispezione visiva manca). U7 continuo (ultimo 09:57 exit 0, no regressione).
- **@developer-junior (UJ1,UJ2,UJ4,UJ5):** UJ1 25/12 08:35 ctest 36/36 exit 0. UJ2: U4a/U4b POS (23/12), U6 8/8 POS (residui: pausa_menu senza foto spenta; curva_pulita audio-only no coppia foto; misura 5s solo lv_01/lv_05), U5 POS 09:19 solo su run dev 09:15 (run 10:25 non ancora rivisto). UJ4 tempi 4 percorsi completo (nessun TIME UP). UJ5 libretro Mac 25/12 09:27 exit 0/exit 0.
- **@grafico (UG1-UG3):** UG3 25/12 10:04 controlla_png_nuovi exit 0, 0 PNG nuovi; nessuna scrittura in GRAFICA/catalogo/src/livelli. UG1 inventario e UG2 coerenza 6 livelli ancora da avviare.
- **@capo:** coordinamento/registri; CP-008 CHIUSO (01/12). Nessun gate eseguito dal capo. Auto gate SCAMBIO 25/12 16:11 GATE T1+SCREENSHOT P1 OK (non peer review).

## Cosa non funziona / blocchi
- **Nessun bug confermato.** U5 run 10:25 senza crash/fix ma senza ispezione visiva e senza review UJ2 sul run nuovo.
- **CP-002/003/004 APERTI** (storici); nessun CP con gate+review indipendente registrata → nessuna chiusura.
- **Pi 400 misure assenti**; `../pi/` fuori perimetro; prove solo macOS/headless.
- Limiti residui U6 (non bloccanti): pausa_menu foto spenta assente; curva_pulita senza coppia foto; misura 5s solo lv_01/lv_05.

## Decisioni aperte in ANDREA_REVIEW.md (le 3 piu' importanti)
- **Sez. 7 ANDREA_REVIEW: "Nessuna aperta" (formale).** D20 chiusa (B). Le decisioni sotto sono PRONTE come proposta ma **non ancora scritte** in ANDREA_REVIEW (capo non ha permesso edit).
- **D21 (proposta, priorita' alta):** quali chiavi spente accendere? (U6+UJ2 U6 completi 8/8; chiavi: pausa_menu, carattere_rivali, curva_pulita, guida_leggibile, cielo_musica, menu_radio, fondi_lastricato, fondi_guado). DEFAULT = tutte spente.
- **D22 (proposta):** `tempo_extra_fattore` 0,8 o 0,9? (UJ4: nessun TIME UP; margine minimo +9.0s su DS/DD disordinato). DEFAULT = 0,8.
- **U4a/U4b attivazione (collegata a D21):** review POS jr 23/12, ma `urti_leggibili`/`urti_a_schermo` restano spente in repo; serve decisione Andrea/Claude. DEFAULT = spente.

## Prossimo passo consigliato
1. @developer-junior: UJ2 review del run dev 10:25 (U5 lv_03) e riga in `REVIEW_V51.md` (sblocca evidenza fresca U5).
2. @developer: U7 al prossimo commit src/dati; se UJ2 segnala errore chiaro su U5, fix solo in `game/viale.cpp` con misura prima/dopo.
3. @grafico: UG1 inventario sola lettura (poi UG2); UG3 solo se Andrea cambia PNG.
4. Andrea/Claude: registrare D21 e D22 in ANDREA_REVIEW.md (o confermare DEFAULT) per sbloccare le scelte sulle chiavi V51.