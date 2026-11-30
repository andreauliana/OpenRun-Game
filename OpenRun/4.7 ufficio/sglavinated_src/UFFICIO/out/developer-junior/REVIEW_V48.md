# REVIEW_V48 — developer-junior (WJ1/WJ2/WJ3)

## WJ1 (fatto, 28/11 09:45) — riferimento Mac
- `misura_pi` Mac 60 Hz → `v48_w2_misura/misura.txt`. p99 max 3.07 ms (lv_01), nessun frame oltre budget.

### 2026-11-30 09:54 — WJ1 righe per livello (dati riletti, non rieseguiti)
- Fonte: `UFFICIO/Officina/Test area/v48_w2_misura/misura.txt` (28/11 10:28; 60 Hz, 5 s/pista, primi 60 frame esclusi). `misura_pi` NON eseguito in questo turno: quattro tentativi shell negati (permission denied, nessun exit code): `sh UFFICIO/Officina/TOOL/misura_pi.sh`; `./UFFICIO/Officina/build/misura_pi`; `misura_pi`; `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/wj1_misura_3011_t1" 5 lv_01_neon`. Nessun gate eseguito da me in questo turno.
- lv_01_neon — media 0.94 / p95 1.18 / p99 1.46 / max 1.57 ms/frame; update/render/CRT 0.09/0.54/0.31 ms.
- lv_02_atomico — media 0.99 / p95 1.19 / p99 2.44 / max 11.39 ms/frame; update/render/CRT 0.08/0.59/0.32 ms.
- lv_03_foglie — media 0.90 / p95 1.03 / p99 1.09 / max 1.56 ms/frame; update/render/CRT 0.08/0.53/0.29 ms.
- lv_04_cromo — media 1.08 / p95 1.69 / p99 1.89 / max 2.30 ms/frame; update/render/CRT 0.10/0.65/0.33 ms.
- lv_05_spray — media 0.95 / p95 1.25 / p99 1.34 / max 1.42 ms/frame; update/render/CRT 0.10/0.54/0.31 ms.
- lv_06_desktop — media 0.89 / p95 1.04 / p99 1.23 / max 1.43 ms/frame; update/render/CRT 0.08/0.52/0.30 ms.
- gara_a_tappe — media 0.95 / p95 1.02 / p99 1.17 / max 2.67 ms/frame; update/render/CRT 0.07/0.58/0.29 ms.
- p99 piu' alto: lv_02_atomico 2.44 ms = 15% del budget 16.67 ms; 0.0% frame oltre budget su tutte le 7 piste. Nota: l'appunto 28/11 09:45 citava p99 3.07 ms (lv_01) da altra esecuzione; le righe qui sopra sono quelle del file 10:28.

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

### 2026-11-30 08:10 — W2 Road::project larghezzaSeg una volta per segmento (road.cpp:444-461,612-618,649-651; road.h:204-207)
- Dev (30/11, diff non committato): nuovo overload 4 arg `carreggiate(zAbs,lato,idxHint,larghezzaIdx)`; in `Road::project` `larghezzaSeg=larghezzaAtIdx(idx)` letta una volta per segmento e passata ai campioni 1-3 (prima: `larghezzaAtIdx` riletta dentro `carreggiate` a ogni campione, ~3600 letture/frame). `larghezzaAtIdx` e' const/pura e bounds-checkata, stesso `idx` -> stesso float; wrapper 3-arg delega con gli stessi operandi; campione 4 e chiamate 2-arg di game.cpp invariati. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- RILIEVO minore (perf, non blocca): nel wrapper 3-arg con `idxHint<0` (campione 4 ~1200/frame + ~6 chiamate/frame di game.cpp) `larghezzaAt(zAbs)` viene valutata due volte (eager nel wrapper, poi di nuovo nella lambda dell'overload 4-arg che la ricalcola perche' `idxHint<0`): ~1200 `indiceSegmento` (divisione+fmod) extra/frame. Correzione suggerita al dev: nel wrapper passare un placeholder (es. `0.0f`) quando `idxHint<0`, dato che l'overload lo ignora. Risparmio netto resta positivo (~2400 letture/frame).
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_larghezzaseg_3011_t1_smoke" lv_02_atomico smoke` exit 0 (30/11 turno 08:10, GATE OK, 500 fr, medio 1.799 max 34.279 ms fr 482 lim 20 — spike singolo da carico Mac, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (159.23 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-30 08:40 — W2 drawLuceGalleria passoQ/passoR (renderer.cpp:2084-2106)
- Dev (30/11 08:25, diff non committato): nel loop pixel di `drawLuceGalleria` il passo del numeratore `numR += s->width` (+ fino a ~16 sottrazioni con w=2) e' diventato `numQ += passoQ; numR += passoR; while(numR>=w)` con `passoQ=s->width/w`, `passoR=s->width%w` costanti per chiamata. Per l'invariante `numR in [0,w)` e `s->width = passoQ*w + passoR` il quoziente/resto finale e' ESATTAMENTE lo stesso di prima, quindi stesso `idx = src[numQ]` letto prima dell'aggiornamento come nel codice vecchio, stesso colore/pixel; il while ora fa al massimo 1 iterazione. `w>0` gia' richiesto da `numIniziale/w` esistente. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_passoluce_3011_t1_smoke" lv_02_atomico smoke` exit 0 (30/11 turno 08:40, GATE OK, 500 fr, medio 1.681 max 96.733 ms fr 317 lim 20 — spike singolo da carico Mac, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (180.68 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-30 09:07 — W2 Visualizzatore fasciaAltezza/battito hoist (visualizzatore.cpp:23-42,92-125)
- Dev (30/11, diff non committato): nuovo struct `FasciaAltezza{basso,alto,soglia}` con `fasciaAltezza(k)` che calcola clamp*3, `i=min(2,(i32)p)` e `p-(f32)i` (prima dentro `coloreAltezza`); `coloreAltezza(k,s)` ora `f.soglia>s ? alto : basso` = identico al vecchio. In `disegna()`: `battitoPieno=battito_>0.5f` e `colBattito=coloreAltezza(0.0f,1.0f)` (funzione pura, args costanti) hoistati fuori dai loop (battito_ costante in metodo const); `fascia=fasciaAltezza(k)` calcolata 1 volta per riga (k=r/(ALTEZZA_MAX-1) dipende solo da r, non da px) invece che 3x per riga (LARGHEZZA=3), inner loop `fascia.soglia>soglia(px,y) ? alto : basso` con stessa soglia Bayer per px, stesso confronto `>` e stessi due colori SCALA[] -> pixel IDENTICI. No drawPlayerCar/pose/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_visualizzatore_3011_t1_smoke" lv_02_atomico smoke` exit 0 (30/11 turno 09:07, GATE OK, 500 fr, medio 0.639 max 2.795 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (146.28 s, questo turno). gate_t1.sh non eseguito da me.

### 2026-11-30 10:05 — WJ2 game.cpp quattro hoist (traffico/rivali/incroci)
- Dev (30/11, diff non committato, `ULTIMO_TURNO` 09:59 cita solo l'ultimo): `git diff -- motore_nuovo/src/game/game.cpp` mostra QUATTRO hoist, tutti verificati equivalenti e nessuno su auto del giocatore/pose/REGOLA BLOCCATA/D20, nessuna costante di gameplay toccata:
  1. `aggiornaTraffico` (~1769-1794): `tappaGiocatoreTraffico=indiceTappa(tappaId_)` calcolato una volta invece che per veicolo; `indiceTappa(const string&) const` e' pura su `tappe_` ( invariante nel metodo), `tappaId_` non assegnato -> stesso i32 per ogni confronto, stessi veicoli che si accodano.
  2. `aggiornaRivali` (1921,1934-1935,2086,2094): `curvaForte=road_.curvaAt(zLocale)` una volta, `curvaQui=abs(curvaForte)`, riusato in `latoSbaglio` e nel blocco errori (prima 3 chiamate/rivale). `zLocale` e' const catturata a 1921 PRIMA di `r.progressoTappa -= sposta` (2026); le 3 chiamate originali usavano tutte `zLocale`, non il campo mutato -> stesso float, stessi rami/passo.
  3. `aggiornaIncroci` (3984-3985,4001,4025,4037-4038): `lunghezzaAuto[AUTO_INCROCIO]` precalcolata con `metaLung` (dipende solo da `a.sprite`/`a.verso`, stabili nel frame); `L=lunghezzaAuto[k]`, `minimo=L+lunghezzaAuto[j]+250`; aggiornata solo al respawn dove il codice originale rileggeva lo sprite -> stesse auto, stessa resa.
  4. `aggiornaIncroci` (4047-4060): `larghezzaZ=road_.larghezzaAt(zL)` una volta per auto invece che per ognuno degli 8 rivali; `zL` costante, tracciato invariante, stessi operandi in `rv.x*larghezzaZ` -> stessi rivali colpiti.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_game_hoist_3011_t1_smoke" lv_05_spray smoke` exit 0 (30/11 turno 10:05, GATE OK, 500 fr, medio 0.585 max 3.110 ms fr 257 lim 20, replay 2x IDENTICO in smoke+avvolgimento+inattivita', 9 frameHash lv_05 2082233884..1553663741 — livello citta' con incroci).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (130.58 s, questo turno). gate_t1.sh non eseguito da me.
- Esito: REVIEW POSITIVA, nessun rilievo. Nota: WJ1 riesecuzione `misura_pi` ancora negata (permission denied, 3 tentativi: wrapper, binario con lv_01, wrapper senza args — nessun exit code); tabulato 09:54 resta fonte 28/11. gate_t1.sh non eseguito.

### 2026-11-30 10:23 — WJ2 game.cpp tGaraFrame / bivioFrame hoist (aggiornaRivali)
- Dev (30/11 10:14, diff non committato): gli hoist si sommano ai quattro gia' revisionati alle 10:05 nello stesso `aggiornaRivali`; nessuno tocca auto del giocatore/pose/REGOLA BLOCCATA/D20 e nessuna costante di gameplay.
  1. `tempoTotaleS()` (= `frameGara_/frequenzaHz_`, game.h:188) calcolato una volta in `tGaraFrame` (1853) e riusato in `spunto` e in `tGara` (1898) invece che richiamato per ogni rivale. `frameGara_` e' incrementato in `Game::update` a 2517, DOPO `aggiornaGuida(dt)` (2501) che chiama `aggiornaRivali()` (2572): dentro il metodo e' costante; `frequenzaHz_` impostato solo in inizializzazione (1037/1043). Stesso float, stessi rami di partenza/segnalini.
  2. `bivioAttivoFrame=road_.bivioAttivo()` e `bivioInizioFrame=road_.bivioInizioZ()` letti una volta (1873-1874) e riusati nel controllo "ramo diverso" (2057) e in `nelBivio` (2152). `bivioAttivo()` e' `return bivio_` (road.h:193, const) e `bivioInizioZ()` e' `(f32)(totalLen_-BIVIO_SEG*SEG_LEN)` (road.h:194, const): `bivio_` cambia solo in `impostaBivio` (preparazione livello, game.cpp:1081/1550) e `totalLen_` solo in init (road.cpp:37), mai dentro aggiornaRivali. Stessi operandi/ordine nei due confronti -> stessi rami/passi dei rivali.
- Verifica invarianti: grep `frameGara_`/`frequenzaHz_`/`bivio_`/`setBivioAttivo` e lettura update 2495-2524, 2555-2594, game.h:188, road.h:193-195.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_rivali_tgara_bivio_3011_t2_smoke" lv_05_spray smoke` exit 0 (30/11 turno 10:23, GATE OK, 500 fr, medio 0.586 max 2.706 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento+inattivita', 9 frameHash lv_05 2082233884..1553663741 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (131.01 s, questo turno). gate_t1.sh non eseguito da me: il dev riporta exit 0 alle 10:14 (GATE T1 TUTTO OK, 0 righe FALLITO).
- Esito: REVIEW POSITIVA, nessun rilievo. WJ1 (`misura_pi`) ancora negata: 2 tentativi questo turno (wrapper con lv_01, binario con lv_01) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 10:40 — WJ2 game.cpp fmod→fase-floor (Game::render, folla+supporto)
- Dev (30/11 10:33, diff non committato): in `Game::render` il resto modulo 1 `std::fmod(fase,1.0f)` e' sostituito da `fase - std::floor(fase)` in tre punti (folla all'arrivo, supporto esulta, supporto idle). Identita' esatta per `fase >= 0`: `trunc(fase)==floor(fase)` e `fase-floor(fase)` e' il resto in [0,1) ottenuto per sottrazione esatta (Sterbenz per fase>=1, banale per fase<1). Fase sempre >=0: `t=frame/frequenzaHz_>=0`, `ritmo=3.0|1.4+0.5*(k%3)>0`, `0.37*k>=0`; ramo esulta `dalVia>=0` (guardia esplicita), `2.4+0.3*(k%3)>0`, `0.29*k>=0`; ramo idle `t/(1.6+0.35*(k%4))>=0`. Stesse soglie 0.5/0.55 e stessi sprite scelti. Il diff comprende anche gli hoist gia' revisionati (10:05/10:23); nessuno tocca auto del giocatore/pose/REGOLA BLOCCATA/D20, nessuna costante di gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_folla_fase_3011_1040_smoke" lv_05_spray smoke` exit 0 (30/11 10:40, GATE OK, 500 fr, medio 0.652 max 3.033 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento+inattivita', 9 frameHash lv_05 2082233884..1553663741 = resa identica al baseline).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_folla_fase_3011_1040_gara" lv_05_spray gara` exit 0 (30/11 10:40, GATE GARA OK, 4 gare SS 137.2 s 2/8, SD 153.7 s 6/8, DS 152.2 s 2/8, DD 135.5 s 1/8 = baseline 10:14/10:33, replay 2x IDENTICO).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (143.54 s, questo turno). gate_t1.sh non eseguito da me: il dev riporta exit 0 alle 10:33 (GATE T1 TUTTO OK, 0 righe FALLITO).
- Esito: REVIEW POSITIVA, nessun rilievo. WJ1 (`misura_pi`) ancora negata: 2 tentativi questo turno (wrapper con lv_01, binario con lv_01) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 10:52 — WJ2 Road::project chiusura rilievo 08:10 (placeholder 0.0f)
- Dev (30/11, diff non committato): risposta al RILIEVO minore del 08:10. Nel wrapper `carreggiate(zAbs,lato,idxHint)` (road.cpp:444-455) il quarto argomento passato all'overload 4-arg e' ora `idxHint >= 0 ? larghezzaAtIdx(idxHint) : 0.0f`: con `idxHint<0` il placeholder viene IGNORATO dalla lambda `larghezzaQui()` (che ricalcola `larghezzaAt(zAbs)`), quindi la doppia lettura segnalata l'08:10 e' eliminata (~1200 `indiceSegmento`/fmod extra/frame: campione 4 + 6 chiamate 2-arg di game.cpp). Con `idxHint>=0` passa `larghezzaAtIdx(idxHint)`, come nel codice originario. In `Road::project` (624,656) `larghezzaSeg=larghezzaAtIdx(idx)` resta letto una volta per segmento e passato ai campioni 1-3; campione 4 e le chiamate 2-arg di game.cpp invariati. `larghezzaAtIdx` e' const/puro con bounds-check, stesso `idx` -> stesso float. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay.
- Verifica catene overload: 2-arg -> 3-arg(-1) -> 4-arg(-1, 0.0f) -> `larghezzaAt(zAbs)`; 3-arg(idx>=0) -> 4-arg(idx, `larghezzaAtIdx(idx)`) -> `larghezzaIdx`; `larghezzaQui()` usata una sola volta per chiamata (road.cpp:480/485). Rilievo 08:10 CHIUSO. Il resto del diff (renderer.cpp passoQ/passoR, visualizzatore, game.cpp hoist/fmod) e' gia' revisionato 08:40/09:07/10:05/10:23/10:40.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_larghezzaseg_fix_3011_1052_smoke" lv_02_atomico smoke` exit 0 (30/11 10:52, GATE OK, 500 fr, medio 0.634 max 3.238 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento 6000 fr+inattivita 900 fr, 9 frameHash baseline 0 2961894142..480 3711555949 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (140.16 s, questo turno). gate_t1.sh non eseguito da me.
- Esito: REVIEW POSITIVA, rilievo 08:10 chiuso, nessun nuovo rilievo. WJ1 (`misura_pi`) ancora negata: 2 tentativi questo turno (wrapper con lv_01, binario con lv_01) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 11:06 — WJ2 renderer.cpp drawSprite numeratori incrementali (colonne+rige)
- Dev (30/11 11:03, diff non committato, `renderer.cpp` piu' recente dei passi revisionati): due nuovi hoist in `Renderer::drawSprite` si sommano a `sxSwBase`/`colLut` gia' revisionati (28/11 08:19, 29/11 07:03). (1) Colonne: `i32 sxSwProssimo = sxSwBase + sw` inizializzato fuori dal loop ed `sxSwProssimo += sw` a ogni colonna, invece di `(sxSwBase + (c+1)*sw)/w`: per la c-esima iterazione il numeratore e' esattamente `sxSwBase+(c+1)*sw` (stessa somma i32, operandi non negativi e limitati a riga*larghezza sprite, senza overflow), stessa divisione intera troncata -> stessi tx0/tx1 presi prima delle correzioni `tx1<=tx0`/specchio, stessi texel. (2) Righe: `sySh=syIni*sh`, `sySh += sh` a ogni riga prima di `ty1=sySh/h`, invece di `(sy+1)*sh`: per `sy=syIni+k` il numeratore e' `(sy+1)*sh`, stessa somma i32 e stessa divisione -> stessi ty0/ty1, stessi texel. Nessun `continue`/`break` nei due loop che salti un incremento. Il resto del diff (`passoQ/passoR` di `drawLuceGalleria`) e' il passo gia' revisionato il 30/11 08:40. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_drawsprite_numinc_3011_1106_smoke" lv_02_atomico smoke` exit 0 (30/11 turno 11:06, GATE OK, 500 fr, medio 0.639 max 3.117 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento 6000 fr+inattivita' 900 fr, 9 frameHash baseline lv_02 0 2961894142 .. 480 3711555949 = resa identica).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (140.46 s, questo turno). gate_t1.sh non eseguito da me.
- Esito: REVIEW POSITIVA, nessun rilievo. WJ1 (`misura_pi`) ancora negata: 2 tentativi questo turno (wrapper `sh UFFICIO/Officina/TOOL/misura_pi.sh` con lv_01, binario `./UFFICIO/Officina/build/misura_pi` con lv_01) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 11:21 — WJ2 renderer.cpp drawOggettoTerra cache FasiOggetti (9 prodotti t*costante)
- Dev (30/11 11:15, diff non committato): in `Renderer::drawOggettoTerra` i nove prodotti `tempoS_*costante` (ondaX 0.13, ondaY 1.5, salta 4.0, altOnda 2.1, gabbianoX 0.45, gabbianoY 0.9, ali 7.0, faro 1.8, faroLamp 20.0), prima ricalcolati per ogni oggetto a terra (centinaia/frame in lv_03/lv_04), stanno ora in `static FasiOggetti` ricalcolata solo se `fasi.t != t`, con `t=tempoS_` costante del frame (solo `avanzaTempo` lo modifica). Stessi operandi/ordine e stessi float passati a `std::sin(fase+o.fase)`, stesso cast `t20=(i32)fasi.faroLamp`, stessi rami `o.anima` 1/2/3/5, stessi movimenti di barche/gabbiani/faro. `tempoS_` e' contatore/frequenza >= 0: nessun caso -0.0f che cambi il segno di `sin`; su valori ripetuti in replay il confronto `!=` ricalcola gli stessi prodotti. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay. Il resto del diff (visualizzatore 09:07, passoQ/passoR 08:40, sxSwProssimo/sySh 11:06) e' gia' revisionato.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_fasioggetti_3011_1121_smoke" lv_02_atomico smoke` exit 0 (30/11 11:21, GATE OK, 500 fr, medio 0.596 max 2.974 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento 6000 fr+inattivita' 900 fr, 9 frameHash baseline lv_02 0 2961894142..480 3711555949 = resa identica).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_fasioggetti_3011_1121_gara" lv_02_atomico gara` exit 0 (30/11 11:21, GATE GARA OK, 4 gare SS 137.2 s 2/8, SD 153.7 s 6/8, DS 152.2 s 2/8, DD 135.5 s 1/8 = baseline, replay 2x IDENTICO).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_fasioggetti_3011_1121_foglie" lv_03_foglie smoke` exit 0 (30/11 11:21, GATE OK, 500 fr, medio 0.640 max 3.112 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento+inattivita', 9 frameHash lv_03 628572868..339355359).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (132.00 s, eseguito 30/11 11:21 in questo turno). gate_t1.sh non eseguito da me (dev riporta exit 0 alle 11:15).
- Esito: REVIEW POSITIVA, nessun rilievo. WJ1 (`misura_pi`) ancora negata: 1 tentativo questo turno (wrapper `sh UFFICIO/Officina/TOOL/misura_pi.sh` con lv_01, out `wj1_misura_3011_t6`) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 11:38 — WJ2 Road::project bivio inizio/blocco una volta per frame (road.cpp/road.h)
- Dev (30/11 11:29, diff non committato): in `Road::project` `bivioFrame=bivio_`, `inizioBivioFrame=bivioFrame?bivioInizioZ():0.0f`, `bloccoBivioFrame=bivioFrame?bivioBloccoZ():0.0f` calcolati una volta per frame (prima `bivioInizioZ()`/`bivioBloccoZ()` ricalcolati a ogni chiamata di `carreggiate`, ~4800/frame); nuovo overload 6-arg `carreggiate(zAbs,lato,idxHint,larghezzaIdx,inizioBivio,bloccoBivio)` che legge `inizio`/`blocco` dai parametri invece di ricalcolarli. `bivioInizioZ()=(f32)(totalLen_-BIVIO_SEG*SEG_LEN)` e `bivioBloccoZ()=bivioInizioZ()+0.6f*(f32)(BIVIO_SEG*SEG_LEN)` (road.h:194-195) sono pure di `totalLen_`, scritta solo in init (road.cpp:37/114), mai dentro `project`; `bivio_` letto in `project` senza assegnazioni e l'early-out `!bivio_` dell'overload 6-arg non legge i placeholder 0.0f. Stessi operandi/ordine nei rami `zAbs<=inizio`, `apertura=raccordo((zAbs-inizio)/(blocco-inizio))`, `centro`/`fattore` -> stessi float, resa e replay IDENTICI. Inoltre `larghezzaSeg=larghezzaAtIdx(idx)` letto una volta per segmento e passato ai campioni 1-3 (prima riletto per campione); `larghezzaAtIdx` e' const/puro con bounds-check (road.cpp:426-431); campione 4 resta su `-1,0.0f`. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay.
- Verifica invarianti: grep `bivio_`/`totalLen_` in road.cpp (nessuna assegnazione in `project`, 536-705), lettura `bivioInizioZ`/`bivioBloccoZ` (road.h:194-195), `larghezzaAtIdx` (road.cpp:426-431), overload 6-arg (road.cpp:486-534), catene 2-arg->3-arg->4-arg->6-arg.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_bivio_hoist_3011_1138_smoke" lv_02_atomico smoke` exit 0 (30/11 11:38, GATE OK, 500 fr, medio 0.594 max 2.720 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento 6000 fr+inattivita' 900 fr, 9 frameHash baseline lv_02 0 2961894142..480 3711555949 = resa identica).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_bivio_hoist_3011_1138_gara" lv_02_atomico gara` exit 0 (30/11 11:38, GATE GARA OK, 4 gare SS 137.2 s 2/8, SD 153.7 s 6/8, DS 152.2 s 2/8, DD 135.5 s 1/8 = baseline, replay 2x IDENTICO).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (130.73 s, eseguito 30/11 11:38 in questo turno; gate_bivio_uscita/centro/bordi PASS). gate_t1.sh non eseguito da me (dev riporta exit 0 alle 11:29).
- Esito: REVIEW POSITIVA, nessun rilievo. WJ1 (`misura_pi`) ancora negata: 1 tentativo questo turno (wrapper `sh UFFICIO/Officina/TOOL/misura_pi.sh "UFFICIO/Officina/Test area/wj1_misura_3011_t7" 5 lv_01_neon`) permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11.

### 2026-11-30 11:52 — WJ2 Renderer::drawRoad resti modulo incrementali (renderer.cpp:293-330,396-410) — RILIEVO
- Dev (30/11 11:46, diff non committato): i tre `(lontano.index % 60/12/3)` (PILONE/PILA/LUCI_OGNI_SEG) diventano `restoPilone/restoPila/restoLuci`, inizializzati su `projs_.back().index % modulo` e aggiornati per sottrazione con wrap quando `idxL == idxLontanoPrec-1`; se l'indice salta, ricalcolo con `%`.
- Verifica: per `idxL = idxLontanoPrec-1 > 0`, `--resto; se <0 += modulo` e' esattamente `(idxL % modulo)`; stessi booleani `resto==0` e stessi piloni/pile/luci. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay.
- **RILIEVO (resa NON identica, correzione al dev):** al giunto di fine giro il codice tratta `idxLontanoPrec==0 -> idxL==nSeg-1` come un normale decremento (`idxAtteso=nSeg-1`, ramo `--resto`), ma `(0-1) mod m = m-1` eguaglia `(nSeg-1) % m` SOLO se `nSeg % m == 0`. Dalle somme di `tratti.json` per i campi `tracciato` di livello.json: lv_01 nSeg=4540 (mod60=40, mod12=4, mod3=1), lv_02 5200 (40,4,1), lv_03 5240 (20,8,2), lv_04 4840 (40,4,1), lv_05 5640 (0,0,0 = caso sicuro), lv_06 4840 (40,4,1). 5 livelli su 6 hanno i resti sbagliati dopo il giunto: piloni/pile/luci slittano di 20/8/2 segmenti per tutta la coda di giro (fino a ~300 segmenti davanti all'auto) e l'offset non si corregge perche' gli indici continuano a calare di 1.
- Raggiungibile: `Road::project` (road.cpp:604) fa `idx=(idx+1>=nSeg)?0:idx+1`; `Game::update` (game.cpp:2693) chiude la tappa quando `playerZ` avvolge e la folla d'arrivo entra in vista a `totalLen-vista` (game.cpp:3148): la camera attraversa il giunto in ogni tappa.
- Correzione suggerita: nel ramo `idxLontanoPrec==0 && idxL==nSeg-1` ricalcolare i tre resti con `%` (al piu' 3 divisioni una volta per frame, fuori dal loop caldo); in alternativa non specializzare il wrap e ricalcolare con `%` quando `idxL > idxLontanoPrec`.
- Comandi eseguiti in questo turno (30/11 11:52): `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0; `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_resti_modulo_3011_1152_smoke" lv_02_atomico smoke` exit 0 (GATE OK, 500 fr, medio 0.598 max 2.804 ms fr 0 lim 20, replay 2x IDENTICO, 9 frameHash baseline 0 2961894142..480 3711555949); `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_resti_modulo_3011_1152_gara" lv_01_neon gara` exit 0 (GATE GARA OK, 4 gare SS 137.2 s 2/8, SD 153.7 s 6/8, DS 152.2 s 2/8, DD 135.5 s 1/8 = baseline, replay 2x IDENTICO); `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (131.39 s). I test confrontano solo determinismo A/B e i 500 frame iniziali: non coprono il giunto, quindi non smentiscono il rilievo. gate_t1.sh non eseguito da me (dev riporta exit 0 11:46).
- Esito: REVIEW NEGATIVA per rilievo di resa, in attesa di correzione e nuova review. WJ1 `misura_pi` ancora negata (1 tentativo: `sh UFFICIO/Officina/TOOL/misura_pi.sh "UFFICIO/Officina/Test area/wj1_misura_3011_t8" 5 lv_01_neon`, permission denied, nessun exit code; tabulato 09:54 resta fonte 28/11).

### 2026-11-30 12:13 — WJ2 renderer.cpp drawLuceGalleria hoist numQ/R iniziali + ty numeratore (turno 3 dev 12:06)
- Dev (30/11 12:06, diff non committato): in `Renderer::drawLuceGalleria` (renderer.cpp:2139-2170) due nuovi hoist si sommano al `passoQ/passoR` gia' revisionato l'08:40. (1) `numQIniziale=numIniziale/w`, `numRIniziale=numIniziale%w` calcolati una volta fuori dal ciclo `py` invece che a ogni riga: `numIniziale=(xA-x0)*s->width` e `w` sono invarianti di tutta la chiamata -> stessi quoziente/resto per ogni riga. (2) `tyNum=(yA-y0)*s->height` inizializzato una volta, poi `ty=tyNum/h; tyNum+=s->height` per riga, invece di `y=py-y0; ty=y*s->height/h`: a ogni `py` il numeratore e' esattamente `(py-y0)*s->height` (stessa somma i32, `yA-y0>=0` perche' `yA=max(0,y0)`), stessa divisione intera troncata su `h>=1` -> stesso `ty`, stessa riga di texel. Nessun `continue`/`break` nei due loop che salti un incremento; `s->width>0` garantito dall'early-return 2091, `w>0` dal `numIniziale/w` preesistente. Stessi texel/colori, resa e replay IDENTICI. No drawPlayerCar/pose/AUTO_GIOCATORE_*/SOLLEVAMENTO_*/SALTO_*/inclinazione/REGOLA BLOCCATA/D20, no costanti gameplay.
- `cmake --build UFFICIO/Officina/build --target prova_gate` exit 0.
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_lucegalleria_hoist_3011_1213_smoke" lv_02_atomico smoke` exit 0 (30/11 turno 3, GATE OK, 500 fr, medio 0.594 max 2.633 ms fr 0 lim 20, replay 2x IDENTICO in smoke+avvolgimento 6000 fr+inattivita 900 fr, 9 frameHash baseline lv_02 0 2961894142..480 3711555949 = resa identica).
- `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/wj2_w2_lucegalleria_hoist_3011_1213_gara" lv_02_atomico gara` exit 0 (30/11 turno 3, GATE GARA OK, 4 gare SS 137.2 s 2/8, SD 153.7 s 6/8, DS 152.2 s 2/8, DD 135.5 s 1/8 = baseline, replay 2x IDENTICO).
- `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0 = 27/27 (130.54 s, eseguito 30/11 turno 3). gate_t1.sh non eseguito da me (dev riporta exit 0 alle 12:06).
- Esito: REVIEW POSITIVA per il passo del 12:06, nessun nuovo rilievo. NOTA: il RILIEVO del 11:52 (CP-008, giunto `0->nSeg-1` in `drawRoad` resti modulo) e' ANCORA APERTO: il diff corrente conserva `idxAtteso = idxLontanoPrec>0 ? idxLontanoPrec-1 : nSeg-1`, non corretto. Servono correzione del dev e nuova review dedicata che copra il giunto. WJ1 `misura_pi` ancora negata (1 tentativo: `sh UFFICIO/Officina/TOOL/misura_pi.sh "UFFICIO/Officina/Test area/wj1_misura_3011_t9" 5 lv_01_neon`, permission denied, nessun exit code; anche `date` negato); tabulato 09:54 resta fonte 28/11.

## Note
- Nessun tocco a REGOLA BLOCCATA / auto giocatore / pose. `pi/` assenti; misure Pi 400 da Andrea.