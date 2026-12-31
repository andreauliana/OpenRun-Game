# RIEPILOGO MATTINA (capo) — 2026-12-31
Fonte: STATO_CORRENTE/REGISTRO coda, ULTIMO_TURNO dev 31/12 13:20 jr 30/12 19:55 gf 28/12 02:42, REVIEW_V53, ANDREA_REVIEW.

## Cosa fatto (per blocco/agente)
- V53 D1 (lv_03 rotatoria interna): [FATTO] dev; review C4/C5/C9 NEGATIVA (contatto lv_03 72.3%>60%) ma fix bloccato da vincolo "no ritocco botta_piena senza prova Andrea".
- V53 D2 (botta_piena): [FATTO] dev; C9 NEGATIVA (in vista 1.1s<1.2s: curva 0.9s, vel50 0.8s; foto mancanti; colpi 82%, traversate 2.8%) ma ritocco bloccato da prova Andrea.
- V53 D3 (traffico/salti lato): [CHIUSO leva non sicura] dev 31/12 12:41; nudge tentato+revertito (peggio). C8 resta info, non errore vero fissabile.
- V53 E (motore leggero, 3 famiglie): dev 31/12 E1-E4 tentati, 4 no-gain, tutti revertiti; impronta misura_pi identica; E [CHIUSO no-gain].
- V53 A1 (animazione sterzo opzionale): [BLOCCATO] richiede hook in drawPlayerCar/risolviPosa (REGOLA BLOCCATA) — non realizzabile senza deroga.
- @developer-junior: C10 review/censimento; vuoto=6 controlli di fila (ultimo 30/12 19:55). Fermo.
- @grafico: UG3 no-op 28/12 (0 PNG). Fermo.
- @capo: checkpoint/stati allineati; nessun CP nuovo (manca review indipendente chiudibile). FINITO creato (condizione stop V53).

## Cosa non funziona / blocchi
- D2: sensazione "botta di fianco" da confermare al pad da Andrea; metrica in-vista sotto 1.2s in 2 casi.
- D3: contatti traffico/incrocio restano in misura (leva codice non sicura, no fix netto).
- A1 impossibile nel perimetro attuale (REGOLA BLOCCATA su renderer/pose).
- Gate auto 31/12 09:27 (gate_t1+P1) OK ma non peer review. Pi 400 assente; prova macOS/headless.
- CP-002/003/004 APERTI; CP-008 CHIUSO. Nessun CP chiudibile.

## Decisioni aperte in ANDREA_REVIEW.md (3 piu importanti)
1. **D21 [APERTA] V51 U6** — Quali chiavi spente accendere? (pausa_menu, carattere_rivali, curva_pulita, guida_leggibile, cielo_musica, menu_radio, fondi_lastricato, fondi_guado). DEFAULT: A) nessuna.
2. **D22 [APERTA] V51 UJ4** — `tempo_extra_fattore`: quanto tempo in piu a ogni tappa? A) 0,8 (oggi) B) 0,9 piu facile. DEFAULT: A) 0,8.
3. **A1 (decisione necessaria, non in Dxx)** — Animazione sterzo opzionale: serve deroga esplicita REGOLA BLOCCATA per 1 hook in `drawPlayerCar`/`risolviPosa`, oppure indicare via alternativa conforme. DEFAULT: non fare.

## Prossimo passo consigliato
- Andrea: provare D2 botta_piena al pad (chiave spenta di default), poi rispondere D21/D22 e decidere A1.
- Agenti: restare fermi (FINITO). Riavvio solo su nuova richiesta/deroga di Andrea; se riapre, primo passo dev = solo fix autorizzato (A1 con deroga o D2 post-prova), con review jr indipendente + gate_t1.