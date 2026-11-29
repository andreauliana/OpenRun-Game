# REVIEW_V48 — developer-junior (WJ1/WJ2/WJ3)

## WJ1 (fatto, 28/11 09:45) — riferimento Mac
- `misura_pi` Mac 60 Hz → `v48_w2_misura/misura.txt` (vedi RIASSUNTO 28/11). p99 max 3.07 ms (lv_01), nessun frame oltre budget.

## WJ3 (fatto, 28/11 10:00) — core libretro / pi
- Core libretro compila; `pi/` assente (script non verificabili). Solo elenco, nessuna modifica a `pi/`.

## WJ2 — review passi @developer
### 2026-11-28 19:32 — W1 Pad SNES/PS1 (diff letto)
- Runner `main.cpp`: joystick generico aggiunge assi 5/4 (>16000) -> `Pad::A` (R2/gas) e `Pad::Down` (L2/freno), euristica PS-style. Core libretro `sglavinated_libretro.cpp`: D-pad->Up/Down/Left/Right, B->Pad::A (gas), A->Pad::B (freno), R2->Pad::A, L2->Pad::Down, Y->X, X->Y, START->Start, SELECT->Select; analogico LX/LY deadzone ±0.5. Coerenza tasto-per-tasto: croce/assi ok; R2 gas ok; L2/freno Down ok; Cerchio/A SNES -> Pad::B nel core coerente col freno; ramo GC runner non interamente nel diff (non verificabile da diff, ma aggiunta W1 allineata). Nessun tocco REGOLA BLOCCATA/D20.

### 2026-11-28 19:54 — W2 dy2 cerchio in drawEffettiAuto (dev 19:48, renderer.cpp ~3243-3252)
- `dy2=dy*dy` hoistato per riga cerchio fumo/polvere, `dx*dx+dy2<=r2`; stesso int/ordine, stessi pixel. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; prova_gate smoke `wj2_w2_dy2_cerchio_2811_t1_1954_smoke` lv_02_atomico exit 0 (GATE OK, medio 0.601 max 2.751 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash = baseline). `run_tests.sh` exit 8 = 26/27 (132.37 s), unico FAIL `gate_decorazioni` preesistente (skyline lv_03 mancante @grafico).

### 2026-11-28 20:11 — W2 ombraTesto hoist clamp/riga (dev 20:05, renderer.cpp:3419-3434)
- Hoistati `xa=max(0,x0)`, `xb=min(WIDTH-1,x1)`, `ya=max(0,y0)`, `yb=min(HEIGHT-1,y1)` e `riga=d+y*WIDTH` per riga/chiamata; prima ricalcolati 2x per pixel. Stessi indici, stessa operazione `0xFF000000u | ((c>>1)&0x007F7F7Fu)`, stesso ordine: pixel identici. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; prova_gate smoke `wj2_w2_ombra_testo_2811_t1_smoke` lv_02_atomico exit 0 (GATE OK, medio 0.626 max 2.936 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline). `run_tests.sh` exit 8 = 26/27 (136.31 s), unico FAIL `gate_decorazioni` preesistente (skyline lv_03 mancante @grafico).

### 2026-11-28 20:24 — W2 drawLuceGalleria num incrementale + vetroSpento (dev 20:20, renderer.cpp:1996-2039)
- `num=(xA-x0)*s->width` per riga, `src[num/w]`, `num+=s->width`: sostituisce `x*s->width/w` (stessa sequenza intera/ordine). Lampada spenta: `vetroSpento(c)` (LUT 3 canali da `Renderer::lerpColore` con stessi operandi `0xFF101018u,0.6f`, alpha 0xFF) bit-identica al vecchio `lerpColore(c,0xFF101018u,0.6f)`. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_luce_galleria_2811_t1_smoke" lv_02_atomico smoke` exit 0 (28/11 20:24, GATE OK, medio 0.600 max 3.027 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (131.80 s, questo turno), unico FAIL `gate_decorazioni` preesistente (skyline lv_03 mancante @grafico). gate_t1.sh non eseguito da me (dev exit 0 20:20).

### 2026-11-28 20:41 — W2 drawDetrito hoist dy/siDy/coDy per riga (dev 20:35, renderer.cpp:2329-2334)
- `dy=(f32)(py-y)` invariante per riga; `siDy=si*dy`, `coDy=co*dy` hoistati, riusati in `lx=co*dx+siDy, ly=-si*dx+coDy`. Stessi operandi/ordine float/interi, stessi confronti, stessi pixel. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_detrito_2811_t1_smoke" lv_02_atomico smoke` exit 0 (28/11 20:41, GATE OK, medio 0.600 max 2.751 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949). `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (132.05 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me (dev exit 0 20:35).

### 2026-11-28 20:57 — W2 drawLuceGalleria numQ/numR divisione rimossa (dev 20:51, renderer.cpp:~2027)
- Dev: `src[num/w]` sostituito con quoziente/resto dello stesso numeratore (`numQ=numIniziale/w`, `numR=numIniziale%w`, `src[numQ]`, poi `numR+=s->width; while(numR>=w){numR-=w;++numQ;}`). Operandi non negativi, divisione troncata identica, stesso idx texel; pixel bit-identici. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_luce_galleria_div_2811_t1_smoke" lv_02_atomico smoke` exit 0 (28/11 20:57, GATE OK, 500 fr, medio 0.609 max 2.820 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` timeout tool 120s due volte; verificato 1-25 da output (23 FAIL preesistente) + `ctest --test-dir UFFICIO/Officina/build -R gate_corsie --output-on-failure` exit 0 (1/1 PASS, 1.68 s) + `ctest -R gate_tratti --output-on-failure` exit 0 (1/1 PASS, 12.65 s) = 26/27, unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me (dev exit 0 20:51).

### 2026-11-29 07:03 — W2 drawSprite trasp hoistato (dev 29/11 06:57, renderer.cpp:2789-2834)
- `bool trasp = (col >> 24) == 0` calcolato una volta per pixel; aggiornato solo quando `col` cambia nella ricerca texel pieno (`trasp = (col >> 24) == 0` dopo lookup). Sostituisce fino a 4 rivalutazioni di `(col >> 24) == 0` (test ramo ricerca, due condizioni cicli, continue finale). Stessi rami/ordine/texel, pixel identici. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_drawsprite_trasp_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 07:03, GATE OK, 500 fr, medio 0.765 max 3.826 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (171.47 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me.

### 2026-11-29 07:19 — W2 drawSkyline LUT alpha normalizzata (dev 29/11 07:10, renderer.cpp:2426-2437,2484-2486,2494-2495)
- Dev: LUT skyline normalizza a 0 `idx==0 || (c&0xFF000000u)==0`, loop usa `col==0` al posto di `(col>>24)==0`. Equivalente: per idx!=0 col era trasparente solo se alpha 0; ora LUT=0 e test `col==0` identico; per idx==0 gia' continue prima. Scrittura `dst[x]=col`/`lerpColore` invariata. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_skyline_lut_alpha_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 07:19, GATE OK, 500 fr, medio 0.695 max 2.905 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (176.56 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me.

### 2026-11-29 07:35 — W2 drawHudDati contagiri soglia Bayer per tacca (dev 29/11 07:30, renderer.cpp:3641-3657)
- `frazione` dipende dalla sola tacca `i`; dev sposta `/16.0f` per pixel a `sogliaScala = frazione * 16.0f` per tacca. Confronto stretto equivalente: `frazione > (BAYER+0.5)/16` iff `(BAYER+0.5) < frazione*16` (scaling potenza di 2 esatto in float). Stessi colori/pixel, resa e replay IDENTICI. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_contagiri_soglia_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 07:35, GATE OK, 500 fr, medio 0.710 max 3.785 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash=baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (146.29 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me (dev exit 0 07:30).

### 2026-11-29 08:00 — W2 drawImboccoGalleria bayerX hoistato (dev 29/11 07:54, renderer.cpp:~2199-2248)
- Dev hoista `const u8 bayerX = bayerRiga[x & 3];` una volta per pixel nella collina della galleria e lo riusa nei 4 rami che prima rileggavano `bayerRiga[x&3]`: sporco cemento (`(f32)bayerX > rg.sogliaSporco`), erba/strato superficie (`bayerX < 10`), trama strato roccia (`bayerX < 4`) e sporco roccia basso (`bayerX < 8`). `bayerRiga` è `BAYER4[y&3]`, invariante nel pixel; stesso u8, stessi confronti/rami, stessi pixel. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_imbocco_bayerx_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 08:00, GATE OK, 500 fr, medio 0.904 max 6.367 ms fr 428 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (159.57 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me.

### 2026-11-29 08:19 — W2 drawSprite sxSwBase + largh ColCamp (dev 29/11 08:12, renderer.cpp:2744-2767,2854; renderer.h:521)
- Dev: `sxSwBase=sxIni*sw` hoistato fuori dal loop colonna; `tx1=(sxSwBase+(c+1)*sw)/w` (stessa somma/div intera, operandi non negativi). `ColCamp` +`largh`; in setup `largh=tx1-tx0` dopo mirror (differenza invariata dallo scambio specchio), in ricerca `pCol->largh` al posto di `pCol->tx1-tx0`. Stessi tx0/tx1/texel/rami/pixel, resa e replay IDENTICI. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_drawsprite_colcamp_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 08:19, GATE OK, 500 fr, medio 0.722 max 6.164 ms fr 246 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 8 = 26/27 (152.15 s, questo turno), unico FAIL `gate_decorazioni` preesistente skyline lv_03 mancante @grafico. gate_t1.sh non eseguito da me.

## Note
- Nessun tocco a REGOLA BLOCCATA / auto giocatore / pose. `pi/` assente; misure Pi 400 e skyline lv_03 attese.
