# REVIEW_V48 — developer-junior (WJ1/WJ2/WJ3)

## WJ1 (fatto, 28/11 09:45) — riferimento Mac
- `misura_pi` Mac 60 Hz → `v48_w2_misura/misura.txt`. p99 max 3.07 ms (lv_01), nessun frame oltre budget.

## WJ3 (fatto, 28/11 10:00) — core libretro / pi
- Core libretro compila; `pi/` assente (script non verificabili). Solo elenco, nessuna modifica a `pi/`.

## WJ2 — review passi @developer
### 2026-11-28 19:32 — W1 Pad SNES/PS1 (diff letto)
- Runner/core mappa coerente (croce/assi, R2 gas, L2 freno, B/A, START/SELECT). No REGOLA BLOCCATA/D20.

### 2026-11-28 19:54 — W2 drawEffettiAuto dy2 hoist (renderer.cpp ~3243)
- `dy2=dy*dy` hoistato per riga cerchio; stessi int/ordine/pixel. prova_gate smoke `wj2_w2_dy2_cerchio_2811_t1_1954_smoke` exit 0, replay IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-28 20:11 — W2 ombraTesto clamp/riga hoist (renderer.cpp:3419-3434)
- Clamp xa/xb/ya/yb e `riga=d+y*WIDTH` hoistati; stessi indici/pixel. smoke `wj2_w2_ombra_testo_2811_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-28 20:24 — W2 drawLuceGalleria num incrementale + vetroSpento (renderer.cpp:1996-2039)
- `num` incrementale stesso idx; `vetroSpento` LUT bit-identica a lerpColore. smoke `wj2_w2_luce_galleria_2811_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-28 20:41 — W2 drawDetrito siDy/coDy per riga (renderer.cpp:2329-2334)
- `dy` invariante per riga; `siDy/coDy` hoistati, stessi operandi/ordine/pixel. smoke `wj2_w2_detrito_2811_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-28 20:57 — W2 drawLuceGalleria numQ/numR (renderer.cpp:~2027)
- Divisione rimossa con quoziente/resto stesso numeratore; idx texel identico. smoke `wj2_w2_luce_galleria_div_2811_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 verificato 1-25 + ctest corsie/tratti (gate_decorazioni preesistente).

### 2026-11-29 07:03 — W2 drawSprite trasp hoistato (renderer.cpp:2789-2834)
- `trasp` calcolato una volta per pixel, aggiornato solo su cambio `col`; stessi rami/texel. smoke `wj2_w2_drawsprite_trasp_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-29 07:19 — W2 drawSkyline LUT alpha normalizzata (renderer.cpp:2426-2437,2484-2495)
- LUT azzera idx==0 o alpha==0, loop usa `col==0`; equivalente, stessi pixel. smoke `wj2_w2_skyline_lut_alpha_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-29 07:35 — W2 drawHudDati contagiri soglia Bayer (renderer.cpp:3641-3657)
- `sogliaScala=frazione*16` per tacca; confronto stretto equivalente (potenza di 2), stessi pixel. smoke `wj2_w2_contagiri_soglia_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-29 08:00 — W2 drawImboccoGalleria bayerX hoistato (renderer.cpp:~2199-2248)
- `bayerX=bayerRiga[x&3]` hoistato, riusato in 4 rami; stessi confronti/pixel. smoke `wj2_w2_imbocco_bayerx_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-29 08:19 — W2 drawSprite sxSwBase + largh ColCamp (renderer.cpp:2744-2767,2854; renderer.h:521)
- `sxSwBase` hoistato, `ColCamp.largh` riusato; stessi tx/texel/pixel. smoke `wj2_w2_drawsprite_colcamp_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh 26/27 (gate_decorazioni preesistente).

### 2026-11-29 08:33 — W2 drawTesto pyRiga hoistato (renderer.cpp:3557,3584)
- `pyRiga` hoistato per riga in font mini/HUD; stessi argomenti/pixel. smoke `wj2_w2_drawtesto_pyriga_2911_t1_smoke` exit 0, IDENTICO, baseline. run_tests.sh timeout 120s dopo test 23 + ctest 24-27 exit 0 = 26/27 (gate_decorazioni preesistente).

### 2026-11-29 08:45 — W2 drawTitolo pyRiga hoistato (renderer.cpp:3633)
- Dev (29/11 08:39) hoista `pyRiga=y+r*scala+d` per riga fuori dal loop k 16 colonne in `drawTitolo` (2 passi ombra/testo); y/r/scala/d invarianti su k, stessi argomenti ombraTesto/fillRect, stessi pixel. No drawPlayerCar/pose/REGOLA BLOCCATA/D20.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_drawtitolo_pyriga_2911_0845_smoke" lv_02_atomico smoke` exit 0 (29/11 08:45, GATE OK, 500 fr, medio 0.852 max 14.149 ms fr 364 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (155.28 s, questo turno; gate_decorazioni PASS, `GRAFICA/scenari/lv_03_foglie/skyline.png` presente come untracked in worktree). gate_t1.sh non eseguito da me.

### 2026-11-29 09:06 — W2 Road::project quotaAcquaMenoCam hoist (road.cpp:591-639)
- Dev (29/11 08:58) hoista `quotaAcquaMenoCam = quotaAcquaSeg - camY` fuori dal loop 4 campioni per segmento in `Road::project`; `quotaAcquaSeg` e `camY` invarianti sui sample del segmento/frame, stessi operandi/ordine in `orizzonte - s * quotaAcquaMenoCam * 112.0f`, stessi `ps.acquaY`. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_quotaacqua_cam_2911_0906_smoke" lv_02_atomico smoke` exit 0 (29/11 09:06, GATE OK, 500 fr, medio 0.948 max 32.381 ms fr 188 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (151.29 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-29 09:19 — W2 drawRoad faseMoto hoist (renderer.cpp:264-274)
- Dev (29/11 09:13) hoista `faseMoto = tempoS_ * 0.22f` fuori dal loop oggetti a terra in `Renderer::drawRoad`; `tempoS_` costante del frame/drawRoad, stessi operandi/ordine in `std::sin(faseMoto + o.fase)`, stessa corsa/zr/terraOrdine_, resa e replay IDENTICI. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_fasemoto_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 09:19, GATE OK, 500 fr, medio 0.592 max 2.730 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (129.94 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-29 09:36 — W2 drawLuceGalleria LUT paletta (renderer.cpp:2023-2065, renderer.h:547-554)
- Dev (29/11 09:29) aggiunge LUT `lucePalLut_[256]` per `drawLuceGalleria`: ricostruita solo al cambio palette (`lucePalLutPal_`, `lucePalLutNPal_`), ogni voce `palS[i % palSN]` identica al modulo originale; lookup `lucePalLut_[idx]` con idx u8 = stesso colore. `palBaseLuce=s->paletteBase` hoistato, usato solo nel ramo non-palettizzato. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_lucepal_2911_0936_smoke" lv_02_atomico smoke` exit 0 (29/11 09:36, GATE OK, 500 fr, medio 0.587 max 2.722 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (130.09 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-29 09:50 — W2 drawSegmentTrapezoid hoist check/galleria (renderer.cpp:615-634,1009,1041-1047,1319)
- Dev (29/11 09:43) hoista fuori dal loop per riga: `giroMeno900=giro_-900.0f`, `giroMeno250=giro_-250.0f` (soglie ombra portale CHECKPOINT, giro_ costante frame) e `xLDelta=xLf-xLn`, `xRDelta=xRf-xRn` (delta bordi parete galleria, costanti per trapezio). Stessi operandi/ordine -> stessi float, stessa fascia ombra e stessi bordi parete/soffitto (`xl=xLn+xLDelta*t`, `xr=xRn+xRDelta*t`). No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_trapez_checkgall_2911_0950_smoke" lv_02_atomico smoke` exit 0 (29/11 09:50, GATE OK, 500 fr, medio 0.594 max 2.700 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (130.56 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-29 10:03 — W2 drawSegmentTrapezoid faseSfarfallio hoist (renderer.cpp:1066,1073)
- Dev (29/11 09:58) hoista `faseSfarfallio=(u32)(tempoS_*18.0f)` una volta per trapezio galleria in `drawSegmentTrapezoid`; `tempoS_` costante frame, prima ricalcolato in `statoLuce` (3 chiamate/trapezio: lampada, neon sx/dx; ~1200 trapezi/frame lv_02/lv_05). Riuso `faseSfarfallio * 0x9E3779B9u ^ h` con stessi operandi/ordine/u32 -> stesso hash, stessi stati rotte/difettose/accese. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_fasesfarfallio_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 10:03, GATE OK, 500 fr, medio 0.592 max 2.734 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (129.88 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-29 10:18 — W2 drawPortale faseLampi hoist (renderer.cpp, drawPortale)
- Dev (29/11 10:12) hoista `faseLampi=(i32)(tempoS_*8.0f)` fuori dal loop 7 lampade della trave in `drawPortale`; `tempoS_` costante frame, `k` varia, stessa condizione `((k+faseLampi)%4)==0` con stessi operandi/ordine/i32 -> stesse lampade accese. Portali in tutti e 6 i livelli. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_portale_faselampi_2911_t1_smoke" lv_02_atomico smoke` exit 0 (29/11 10:18, GATE OK, 500 fr, medio 0.589 max 2.657 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (129.67 s, questo turno). gate_t1.sh non eseguito da me.

## Note
- Nessun tocco a REGOLA BLOCCATA / auto giocatore / pose. `pi/` assenti; misure Pi 400 da Andrea.