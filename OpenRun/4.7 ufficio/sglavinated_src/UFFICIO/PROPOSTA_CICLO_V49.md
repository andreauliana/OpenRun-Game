# Proposta prossimo ciclo V49 (Claude, 13/12) — DA APPROVARE

Non e' in RICHIESTA.md: gli agenti non lo seguono finche' Andrea non dice ok.
Regole di sempre: base legacy 08/11 e milestone 18/11 bloccate e **tutte attive**;
`drawPlayerCar`, HUD, menu, cartelloni sponsor e font non si toccano; i paletti solo
con la chiave `pali_variabili` (Andrea 13/12 sera).
La legacy resta intatta nel ramo `legacy/v4.7` (e nel tag `v4.7-legacy`): ogni novita' va
su main dietro una chiave di `config.json`, cosi' il comportamento legacy resta riproducibile.

Letto: `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md` (13/12 14:41),
`RICHIESTA.md` (V48 [~]), `ANDREA_REVIEW.md` (sezioni 2-5, D20),
`UFFICIO/out/developer/ULTIMO_TURNO.md`, `../strumenti/ciclo.sh`,
`motore_nuovo/CMakeLists.txt`, `motore_nuovo/web/LEGGIMI.md`, `motore_nuovo/android/`,
`src/game/game.cpp` (rivali, urti, scia), `src/render/renderer.cpp/.h` (bande, paletti).
Verifica parallela (sterzo, menu, uscite): `UFFICIO/VERIFICA_GIOCO_STERZO_PIATTAFORME_13DIC.md` (PR #150).

## Perche' un ciclo nuovo

V48 e' esaurito: W1, W3, W4, WJ1, WJ3, WG1 fatti; W2 non sposta piu' niente e il resto
aspetta le misure vere del Pi 400. Dalle 14:15 developer e junior girano a vuoto.
Il ciclo nuovo torna su **velocita' percepita, rivali e gioco**, col motore separato
dalle sue uscite.

## Controllo del 13/12 sera (main f0a3904, misurato qui)

Build Release Linux pulita (0 avvisi). `ctest -j1` **28/28** (77 s).

**Frame rate.** `misura_pi` 10 s per pista (solo nucleo: update + render + CRT):

| Pista | media | p99 | max | oltre 16,7 ms |
|---|---|---|---|---|
| lv_01_neon | 0,47 | 0,56 | 1,38 | 0% |
| lv_02_atomico | 0,46 | 0,61 | 0,82 | 0% |
| lv_03_foglie | 0,48 | 0,64 | 1,81 | 0% |
| lv_04_cromo | 0,48 | 0,62 | 0,85 | 0% |
| lv_05_spray | 0,48 | 0,61 | 0,67 | 0% |
| lv_06_desktop | 0,49 | 0,60 | 2,11 | 0% |
| gara a tappe | 0,50 | 0,59 | 2,52 | 0% |

`prova_gate soak` (30.000 fotogrammi) su tutti e 6 i livelli: replay IDENTICO, media
0,34-0,41 ms, massimo 4,25 ms, nessun fotogramma oltre 16,7 ms. Il nucleo ha margine
enorme. **Non misurati:** il runner (copia della texture e scala a schermo) e il Pi 400
vero. Sono le due cose che possono ancora far perdere fotogrammi.

**Velocita' percepita: effetto "ruota di carro" (misurato).** Col nucleo vero, alla punta
la strada avanza di **480-495 unita' per fotogramma** (massimo 493). Due disegni si
ripetono con un passo troppo corto per questa velocita':
- **bande della strada** (asfalto, erba, cordoli: 2 segmenti per colore, periodo 800 u):
  sopra 400 u per fotogramma, cioe' **sopra ~250 km/h**, l'occhio non capisce piu' in che
  verso vanno e le vede rallentare o tornare indietro. Succede nel **63-90%** dei
  fotogrammi di guida (autopilota, 30 s per pista);
- **paletti** (uno ogni 600 u): stesso effetto gia' **sopra ~210 km/h** (84-95% dei
  fotogrammi). Alla punta sembrano scivolare piano verso l'orizzonte.
- Il tratteggio di mezzeria (periodo 2000 u) va bene a tutte le velocita'. (Correzione
  alla verifica della PR #150: il disegno `cur.index & 1` di `renderer.cpp:1650` e' un dettaglio della
  galleria, non i paletti; i paletti usano `ROADSIDE_MARKER_SPACING` = 600.)
- Prova fatta (fuori dal repo, solo disegno): con **bande da 3 segmenti** (periodo 1200,
  soglia 600 u > 505 u anche con la scia al 102%) l'effetto sparisce a ogni velocita'.
  Stessa velocita' e stessa gara (283-290 km/h medi identici), costo uguale
  (`misura_pi` render 0,24-0,31 ms contro 0,25-0,30). Video affiancato a 60 fps:
  `velocita_strobo.mp4` nei file del progetto (A oggi, B bande da 3, C bande da 3 +
  paletti ogni 1200).

**Rivali e urti (letto sul codice, `src/game/game.cpp`).**
- Sportellata, tamponamento, rivale che sbanda 5 s, -3% a botta, KO alla 4a, vendicativo
  che insegue, aggressivo che chiude: ci sono e funzionano (gate `urto`, `crash` verdi).
- **Il rivale colpito non mostra niente**: nessuna scintilla, nessun fumo, nessun danno
  visibile; si accende solo il triangolo colorato. Scintille e ammaccature ci sono solo
  sull'auto del giocatore (dentro `drawPlayerCar`, bloccata).
- **Incidente del rivale** (`aggiungiSpriteRivale`, `:2242`): salto di 0,8 s con lo sprite
  specchiato ogni 0,08 s, poi scivola al bordo. Niente fumo, polvere o rimbalzo
  all'atterraggio.
- **Il giocatore non puo' far schiantare un rivale**: spinto contro il bordo resta
  bloccato a `RIVALE_X_MAX` (`:3661`). (Gia' segnalato dalla PR #150.)
- **Rivali tra loro**: non si toccano mai. Chi arriva dietro rallenta, si sposta di lato
  o viene rimesso indietro di colpo se troppo vicino (`:2050-2060`): niente duelli da
  guardare davanti a te.
- **Scia**: c'e' (dopo 1 s dietro un'auto, fino al 102% della punta, `:2933`) ma non si
  vede e non si sente. Chi gioca non sa di averla. Il sorpasso al pelo invece ha suono
  e +0,5 s.

**Confronto con lo studio ROM (misurato col nucleo vero, 60 Hz).** Metro: sezione "Riferimento
di guida" di `REGOLE_AUTO_GIOCATORE.md` e il documento "Esperienza di guida di riferimento (studio
ROM)" del 18/11. Il riferimento da' valori per aggiornamento: dove non si sa se gira a 60 o 30 Hz
ci sono tutte e due le letture. OpenRun: programma di prova fuori dal repo (guida automatica,
senza traffico, 150 s per pista e per velocita'). Numeri completi: `misure_rom_13dic.txt` nei file
del progetto.

| Punto | Riferimento (60 Hz / 30 Hz) | OpenRun oggi | Esito |
|---|---|---|---|
| Volante: premere / tornare | 33 / 67 ms (Normal), ritorno lento la meta' | 0,06 / 0,12 s | coerente |
| Tocchi brevi | quasi niente, pieno deciso | 1 fotogramma 3 u, 2 → 13, 3 → 35, 6 → 92, 12 → 175 u | coerente (non lineare) |
| Presa alla punta | nessun calo | laterale 833 u/s a 73 km/h, 799 a 293 (-4%) | quasi coerente |
| Attraversare la strada a sterzo pieno | tutta la carreggiata in 0,36 / 0,71 s | solo l'asfalto, a regime, 1,68-1,75 s; dal centro al bordo 0,90-0,95 s | **2,4-4,8 volte piu' lento** (peso, scelta 11/11) |
| Accelerazione | 0-200 in 1,9-2,8 / 3,7-5,6 s; punta in 5,5-6,4 / 11-12,8 s | 0-100 0,32 s, 0-200 1,35, 0-250 2,95, 0-280 8,1, 0-290 12,0 s | piu' scattante in basso, punta come la lettura a 30 Hz |
| Freno dalla punta a 0 | 0,8 / 1,6 s | 1,98 s (da 278) | **piu' lungo di tutte e due** |
| Gas mollato | dopo 1 s 164 / 224 km/h | da 284: 221 dopo 1 s, 134 dopo 3 s (30 Hz: 224 e 104) | vicino alla lettura a 30 Hz |
| Troppo veloci in curva | si esce di lato, niente testacoda | mai fuori strada; la coda parte da 234 km/h (lv_02, 03, 05), da 249 (lv_04, 06), solo alla punta su lv_01; testacoda da 264 km/h: lv_03 1-4, lv_05 9-10 in 150 s; lv_01, 04, 06 mai | **diverso**: si gira invece di allargare |
| Stridio | solo avviso: sterzo a fondo, >= 240 km/h, al pareggio | stride 16-21 s su 150 s gia' a 220 km/h, senza coda fuori; tenere la curva frena | **troppo frequente**, non e' piu' un avviso |
| Fuori strada a due zone | tetti ~210 e ~88 km/h | tetti 72% e 30% della punta (dal codice) | coerente |
| Partenza perfetta | contagiri 55-78% | finestra 0,55-0,85 (dal codice) | coerente |
| Urto col traffico | 110 km/h + scivolata chiusa col controsterzo | x0,85 di lato, 70% del veicolo da dietro, spinta 900 u/s (dal codice) | diverso, non applicato per regola |
| Oggetti a bordo strada | 3 soglie (100 / 210 km/h) + 1 caso su 4 | cartelloni: sopra 50% incidente, sotto botta x0,6 (dal codice) | piu' semplice |

In piu' rispetto al riferimento OpenRun ha: peso, sovrasterzo e controsterzo, centrifuga a sterzo
mollato, ciglio con memoria, rivali con carattere ed errori, sportellate con memoria e KO, incroci
con traffico, scia, sorpasso al pelo, partenza in griglia coi giri. **Verdetto:** piu' ricco e
piu' fisico del riferimento; meno leggibile in tre punti (testacoda al posto dell'uscita larga,
stridio sempre acceso, frenata lunga) e piu' lento nella schivata. Proposta sotto:
V49-GUIDA-LEGGIBILE, dietro una chiave, legacy di serie.

## Le due regole del V49 (Andrea 13/12)

**Regola 1 — Additivo, sempre.** Ogni novita' sta in **file nuovi** o in **funzioni
nuove**, accesa da una **chiave nuova di `config.json`**. Con la chiave spenta il gioco
e' identico a prima: stessi pixel (`screenshot` confrontato byte per byte su 6
livelli), stesso replay (`gara` IDENTICO), stessi tempi. Nel codice esistente entra
solo la riga che chiama la funzione nuova, dentro `if (config.<chiave>)`. Gli elementi
legacy restano tutti implementati e attivi.

**Regola 2 — Resa al massimo.** Ogni blocco dichiara il suo rischio sulla resa e lo
misura con `misura_pi` prima e dopo, chiave spenta e accesa:
```
./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v49_<blocco>_prima" 5
./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v49_<blocco>_dopo" 5
```
Tetto per blocco: **p99 +0,10 ms** su ogni livello e su `gara` (sul Pi conta circa 5
volte: +0,5 ms, dentro i 12 ms). Spenta: differenza entro il rumore (±0,05 ms).
Nessuna allocazione nel ciclo di gioco. Se il tetto non si rispetta, si semplifica
l'effetto; non si toglie altro per fare spazio. I numeri vanno nella riga di
ULTIMO_TURNO (p99 peggiore prima/dopo, con livello e update/render/CRT).

## Architettura: 1 motore, uscite organizzate (Andrea 13/12)

Di default c'e' **un motore principale** e **almeno 3 uscite**. Un agente, in un
turno, lavora **o sul motore o su una sola uscita**: il blocco lo dice nel titolo
(`[MOTORE]` o `[USCITA: nome]`).

| Parte | Cosa contiene | Dove sta oggi (non si sposta nulla) |
|---|---|---|
| **MOTORE** | gioco, guida, strada, render, audio, dati. Niente SDL, niente piattaforma | target `sglavinated_core` (`motore_nuovo/src/core, game, gameplay, player, road, render, audio, input`) + `motore_nuovo/dati/` |
| **U1 Desktop** (riferimento) | Mac, Linux, Raspberry Pi 400 con SDL2 | `src/runner/` + `../pi/` |
| **U2 RetroPie** | core libretro per RetroArch | `src/libretro/` |
| **U3 Android** | APK, tocco, pad Bluetooth | `src/runner_android/` + `motore_nuovo/android/` + `.github/workflows/android_apk.yml` |
| **U4 Browser** | WebAssembly, pagina 404 | `motore_nuovo/web/` + ramo `__EMSCRIPTEN__` di `src/runner/main.cpp` |

Regole del confine:
- Un'uscita non contiene logica di gioco: passa i tasti (`Pad`), riceve l'immagine
  320x224 e l'audio. Se un'uscita ha bisogno di qualcosa dal motore, si aggiunge una
  funzione nuova al motore, mai una copia del codice.
- Una modifica al MOTORE deve lasciare compilabili tutte le uscite. Sul Mac si
  provano U1 e U2 (`ctest -j1`, `-DBUILD_LIBRETRO=ON`); U3 la compila GitHub Actions;
  U4 la compilera' il blocco U4-BROWSER qui sotto.
- Le cartelle restano dove sono: spostarle cambierebbe la base legacy. Questa
  tabella e' la mappa. Una struttura `uscite/<nome>/` vera si fa solo se Andrea la
  chiede (scelta G).

## Blocchi additivi, in ordine di priorita'

### 1. [MOTORE] V49-VELOCITA — niente "ruota di carro" alla punta — FATTO da Claude 13/12 (PR #151)
Andrea 13/12 sera: "usa l'opzione migliore che non faccia sembrare le strisce tornare indietro;
i paletti possono cambiare intensita' in alcuni tratti, non sempre presenti". Fatto cosi':
- `bande_lunghe` (accesa in `config.json`): bande da 3 segmenti (periodo 1200), anche il
  puntino sulle pareti della galleria passa da ogni 2 a ogni 6 segmenti.
- `pali_variabili` (accesa in `config.json`): regola unica in `src/road/paletti_variabili.h`,
  usata dal disegno e dall'urto (un paletto che non si vede non si abbatte). Mai a 600: passo
  minimo 1200. In curva (|curva| >= 0,15) sempre ogni 1200; in rettilineo tratti di 76800
  unita' (~2,6 s alla punta): 5 su 8 regolari, 2 radi (ogni 2400), 1 senza. Il primo tratto,
  la partenza, e' regolare. Presenti 40-43% dei posti di prima.
- Prove (x86): chiavi spente = 43.200 fotogrammi identici a main (6 piste x 2 piloti x 60 s,
  hash del framebuffer); `bande_lunghe` da sola = stessa guida, cambia solo il disegno;
  accese: replay identico in due run, `ctest -j1` 28/28, gate `pali` OK su lv_01 e lv_06;
  `misura_pi` render medio 0,24-0,29 ms (prima 0,25-0,30), p99 nel rumore, sotto il tetto.
  Avanzamento massimo alla punta ~500 u < meta' periodo (600). Video:
  `bande_paletti_prima_dopo.mp4` (file di progetto `ciclo_v49_13dic/`).
- `cordoli` (Andrea 13/12 sera: "le strisce bianche ai lati non mi piacciono, non credo fossero
  mai state chieste, rimuovili"): `"pieni"` in `config.json`, cordolo tutto col colore del tema.
  Altri valori: `"tema"` (colore del tema e la sua ombra a bande), `"bianchi"` o chiave assente
  = quelli di prima. Il parapetto dei ponti non cambia. Video `cordoli_prima_dopo.mp4`.
- Resta: le luci a terra verso il ponte (ogni 3 segmenti, periodo 600) alla punta possono
  ancora sembrare tornare indietro; sono animate e si vedono solo vicino ai ponti.


### 2. [MOTORE] V49-RIVALI-EFFETTI — botte e incidenti dei rivali che si vedono (@developer, junior WJ)
**Andrea 13/12: si' alle scintille negli impatti con gli altri concorrenti.**
- Nuovo: `render/effetti_rivali.h/.cpp`, chiave `effetti_rivali`. Disegna sopra lo
  sprite del rivale, con pochi colori e trama Bayer: scintille dal lato colpito (0,2 s)
  a ogni sportellata; fumo grigio dal cofano dalla 2a botta, nero in KO; nuvola di
  polvere e piccolo rimbalzo all'atterraggio dell'incidente; fumo dalle gomme quando
  sbaglia una curva (`erroreS`). Legge solo lo stato del rivale che c'e' gia' (`urti`,
  `koS`, `incidenteS`, `erroreS`, `sbandataS`).
- **Rischio resa: BASSO-MEDIO.** Particelle in un vettore fisso (max 64), nessuna
  allocazione, solo per i rivali in vista (di solito 0-3).
- **Fine:** Regola 1; accesa, `gara` e `urto` IDENTICI (solo disegno); `misura_pi`
  entro il tetto; screenshot di sportellata, KO e incidente in
  `UFFICIO/Officina/Test area/v49_rivali/`; `ctest -j1` 28/28.

### 3. [MOTORE] V49-RIVALI-SFIDA — il giocatore puo' mandare un rivale fuori (@developer)
- Chiave `rivale_fuori`. Voce nuova del vocabolario: un rivale spinto con una
  sportellata forte contro il bordo sopra il 55% della punta fa incidente (lo stesso
  salto di oggi, `incidenteRivale`). Nessuna costante esistente cambia; la soglia e'
  una costante nuova `RIVALE_FUORI_V`.
- Facoltativo nello stesso blocco, chiave `duelli_rivali`: due rivali affiancati a meno
  di 250 u si danno una sportellata ogni tanto (secondo carattere), con le scintille del
  blocco 2; raramente uno dei due va lungo. Cosi' davanti al giocatore succede qualcosa.
- **Rischio resa: MOLTO BASSO** (controlli in `update`, 8 rivali).
- **Fine:** Regola 1; accesa, gate nuovo `rivale_fuori` (spinta al bordo a 60% = incidente,
  a 40% = solo botta) e replay IDENTICO; tempi d'arrivo dei rivali nel gate `gara`
  stampati prima/dopo (la classifica puo' cambiare solo a chiave accesa); `ctest -j1`
  29/29.

### 4. [MOTORE] V49-SCIA — la scia si vede e si sente (@developer)
- Chiave `scia_visibile`. Quando la scia e' attiva (`sciaS_ >= 1`): righe d'aria corte
  ai lati dello schermo nel colore del tema, a trama, e un soffio leggero (effetto audio
  nuovo, monofonico). La scia in se' non cambia.
- **Rischio resa: BASSO** (poche righe orizzontali, solo in scia).
- **Fine:** Regola 1; accesa, replay IDENTICO; `misura_pi` entro il tetto; screenshot in
  scia; `ctest -j1` 28/28.

### 5. [MOTORE] V49-CIELO — la musica si vede nel cielo (@developer, junior WJ)
- Nuovo `render/cielo_musica.h/.cpp`, chiave `cielo_musica`: finestre dello skyline che
  si accendono sul battito e fascia di cielo che pulsa coi colori del tema, solo sopra
  l'orizzonte, usando `InfoMusica`. Niente esplosioni.
- **Rischio resa: MEDIO** (fascia fino a 320x~60 px). Solo righe intere, solo dove cambia.
- **Fine:** Regola 1; `misura_pi` render entro il tetto; `gara` IDENTICO; 6 screenshot
  in `UFFICIO/Officina/Test area/v49_cielo/`; `ctest -j1` 28/28.

### 6. [USCITA: Browser] U4-BROWSER — build automatica come per Android (@developer)
- Workflow nuovo `.github/workflows/web_build.yml` che lancia `web/build_web.sh` e
  pubblica il pacchetto come pre-release, come `android_apk.yml`.
- **Rischio resa: nessuno sul gioco.**
- **Fine:** workflow verde su main; la pagina si apre in Chromium headless e gira 10 s
  senza errori in console; nessun file esistente cambiato.

### 7. [USCITA: RetroPie] U2-PARI — il core da' lo stesso gioco del desktop (@developer-junior)
- Prova nuova `test/prova_core_pari.cpp`: stessi tasti registrati, motore diretto e
  core libretro (`retro_run`): immagine finale e replay devono coincidere.
- **Rischio resa: nessuno** (solo test).
- **Fine:** passa su 2 livelli e `gara`, registrata in ctest; se non coincidono, elenco
  delle differenze in `REVIEW_V49.md`, senza correggere il core.

### Dopo (stesse regole, priorita' piu' bassa)
- **[MOTORE] V49-GUIDA-LEGGIBILE**, chiave `guida_leggibile` (spenta di serie = guida legacy
  identica). Accesa: stridio solo vicino al pareggio con sterzo a fondo (non frena); oltre il
  pareggio prima si allarga, il testacoda arriva solo se si insiste con sterzo e gas; frenata
  dalla punta a 0 in ~1,2 s. Peso, sovrasterzo e controsterzo restano. Rischio resa: nessuno.
  Fine: stesso programma di prova del confronto ROM, numeri prima/dopo per pista. Aspetta la scelta N.
- **[MOTORE] V49-CURVA**, chiave `curva_pulita`: curva forte tenuta al pareggio senza
  ciglio/fuori strada/sovrasterzo = suono breve nuovo. Rischio molto basso.
- **[MOTORE] V49-PERSONAGGI**, chiave `personaggi_sprite`: se ci sono i PNG di Gianni e
  Gesu' di Andrea li disegna al posto dei cubetti; senza PNG tutto identico. Rischio basso.
- **[MOTORE] V49-FANTASMA**, chiave `fantasma`: auto fantasma del record in SINGLE RACE.
  Rischio medio-alto (seconda simulazione). Aspetta la scelta D.

### Nuovi blocchi chiesti da Andrea il 13/12 sera
- **[MOTORE] V49-PERSONAGGI-FERMO — FATTO da Claude 13/12 (PR #151), chiave `personaggi_fumetti`
  (accesa):** "e' ora di implementare i personaggi e i fumetti" / "a macchina ferma arriva Gesu'
  oppure la foglia Gianni, come nella prima versione". Si disegnano gli show che la logica
  (`gameplay/show.*`) calcolava gia' senza disegnarli: incidente -> Gesu', uscita di strada e
  inattivita' -> Gianni, e il nuovo show "fermo" (3 s da fermo in gara: Gianni, alla sosta dopo
  Gesu', a turno). Fumetto bianco col bordo scuro e la coda, testo di `dati/frasi.json` col font
  dell'HUD. I periodici (ogni ~4 s) restano non disegnati. Personaggio: le pose di Andrea in
  `dati/sprite_raw/personaggi/<gianni|gesu>/pose_NN.sglraw` (Gianni 00-07, Gesu' 00-03, indice 0
  trasparente, piedi in basso al centro del riquadro 72x88 / 72x96); finche' non ci sono, il
  cubetto del segnale dell'11/11 (verde Gianni, blu Gesu') come segnaposto dichiarato. Nuovi
  file `render/scena_personaggi.*`; `OrigineShow::Fermo` e `ShowManager::fermo()` aggiunti.
  Prove: chiave assente = 43.200 fotogrammi identici a main; gate nuovo `gate_personaggi`
  (ctest 29/29): Gianni alla prima sosta, Gesu' alla seconda, fumetto con testo, ~2700 pixel
  diversi dalla corsa spenta, fotogrammi identici fino al primo show disegnato, replay
  identico. Costo con un personaggio a schermo: render +0,03 ms medio, +0,08 ms p99 (x86).
  Video: `personaggi_fumetti.mp4`. Resta ad Andrea: disegnare le pose (scelta B).
- **[MOTORE] V49-TERRENO, chiave `fondi_variabili` (Andrea 13/12 sera):** una o due varianti
  di fondo stradale da alternare alle bande che sfarfallano (per esempio lastre di cemento o
  porfido, come il ponte ha il suo impalcato), solo in zone designate attorno a incroci e bivi
  gia' presenti ("simil GTA"); acqua in mezzo al percorso dove ha senso nei livelli (canale
  sotto un ponte basso, guado allagato in citta'); piu' elementi su misura per livello. Le
  zone si scrivono in `livello.json` (campo nuovo, assente = come oggi). Fine: Regola 1,
  `percorso` e `gara` IDENTICI a chiave spenta, `misura_pi` entro il tetto, screenshot per zona.
- **[MOTORE] V49-CITTA, chiave `citta_viva`:** solo nelle zone attorno a bivi e incroci
  esistenti: via che si stringe tra le facciate, chicane tra due isolati, incrocio doppio,
  gente sul marciapiede che attraversa o chiacchiera, auto che esce da un passo carraio.
  Fuori da quelle zone il tracciato resta quello di oggi; chiave spenta = identico.
  Fine: Regola 1, gate `percorso` e `gara` IDENTICI a chiave spenta, `misura_pi` entro il tetto.
- **[MOTORE] V49-CARATTERE-RIVALI, chiave `carattere_rivali`:** ogni rivale ha un profilo di
  guida e un aspetto: carogna (chiude la porta, cerca la sportellata, taglia la traiettoria),
  tontolone (frena tardi, va lungo, ogni tanto si gira da solo), regolare, veloce e pulito,
  il rilassato che fuma col gomito fuori (nuvoletta dal finestrino). Nome, bandiera e
  livrea danno il background; il profilo di guida non dipende dalla provenienza (niente
  stereotipi). Fine: Regola 1; gate nuovo che misura i profili (sportellate cercate,
  uscite lunghe, testacoda) su 3 gare; `gara` IDENTICO a chiave spenta.
- **Idee di Andrea da decidere a parte:** un rivale che gioca con ago e siringa. Una scena
  cosi' porta il gioco a 18+ negli store (Android compreso). Non e' nei blocchi.

### Junior e grafico
- @developer-junior: U2-PARI e WJ su ogni passo del developer (ricompila, prova
  dedicata, confronto `misura_pi` prima/dopo, una riga in `REVIEW_V49.md`), tutti i
  passi non rivisti in un turno.
- @grafico: nessun blocco nuovo; resta WG2 (converte solo quando Andrea cambia un PNG).
- U3 Android: la seconda fase (tocco, dopo la prova di Andrea sul telefono) la fa
  Claude, fuori dal ciclo.

## Ottimizzazioni del flusso agenti (proposte, NON applicate)

1. **Grafico fuori dal giro quando non c'e' nulla.** `AGENTI_ATTIVI="developer
   developer-junior"`; il grafico si accende solo quando Andrea consegna PNG nuovi.
   Un terzo di richieste in meno, nessuno script nuovo.
2. **Ogni blocco ha una fine raggiungibile senza Andrea.** Le parti che aspettano
   Andrea vanno in un blocco a parte gia' `[-]`; quando i passi sono `[x]` il capo crea
   `FINITO` (gia' previsto da `ciclo.sh`) e il ciclo si ferma invece di consumare il
   limite gratuito.
3. **Nessun passo senza prova.** Un passo vale `[x]` solo se ULTIMO_TURNO riporta
   comando, exit code e i numeri `misura_pi` prima/dopo. Se mancano resta `[~]`; dopo
   due turni senza prova sullo stesso passo, una riga in `PER_CLAUDE.md` e si passa oltre.
4. **Capo meno spesso.** Un giro su cinque invece di uno su tre.
5. **Modello migliore al developer.** Il primo della panchina al @developer; junior e
   capo sui modelli piu' leggeri.
6. **Un turno, una parte.** Motore o una sola uscita per turno: diff piccoli, review
   piu' facile, un'uscita rotta non blocca le altre.

## Scelte che spettano ad Andrea (separate)

- **A. Cielo musicale (5):** finestre, fascia di cielo o entrambe, e quanto forte.
  DEFAULT: entrambe, leggere.
- **B. Personaggi:** misura e fotogrammi di Gianni e Gesu'. DEFAULT: 32x48 px, 2 fotogrammi.
- **C. Curva pulita:** solo suono, o anche +0,3 s. DEFAULT: solo suono.
- **D. Fantasma:** voce di menu (es. GHOST ON/OFF in SINGLE RACE) o resta spento.
- **E. Pi 400:** quando riprendi la prova, `misure_pi400/<data>/riepilogo.txt`
  sostituisce i numeri del Mac come metro della Regola 2.
- **F. Flusso:** si o no ai punti 1-6 qui sopra, uno per uno.
- **G. Cartelle:** mappa motore/uscite come sopra (DEFAULT) o `uscite/<nome>/` vere.
- **H. Bande da 3 segmenti:** DECISO 13/12 (Andrea: "vedi tu, l'opzione migliore"): accese.
- **I. Paletti:** DECISO 13/12: intensita' variabile per tratti, mai a 600 (blocco 1). Per
  tornare a quelli di prima basta `"pali_variabili": false`.
- **J. Rivale fuori e duelli (3):** Andrea 13/12: si' alle scintille negli impatti coi
  concorrenti. Chiavi accese dopo la tua prova.
- **K. Citta' piu' cittadine:** Andrea 13/12 sera: si' anche sui tracciati di oggi, ma solo
  attorno ai bivi e agli incroci gia' fatti: li' il tracciato si complica perche' si e' in
  citta' (vie diverse, succedono cose, la gente si incontra). Blocco V49-CITTA qui sotto.
- **L. Opzioni "pazzerelle"** (ognuna un elemento nuovo, come incroci, ponti e gallerie):
  passaggio a livello col treno, ponte levatoio da saltare, cantiere con birilli che chiude
  una corsia, isolato che divide la strada in due per 300 m, elicottero della TV che segue la
  gara. DEFAULT: si sceglie tu l'ordine; ognuno con la sua chiave e il suo screenshot.
- **M. Direzione artistica "da citta' satirica" (moda del momento):** si', ma a modo nostro:
  marchi finti e insegne ironiche (gia' regola), radio con battute, tramonti e neon; niente
  nomi, loghi, font o luoghi di altri giochi. DEFAULT: prima prova su un solo livello.
- **N. Guida leggibile (V49-GUIDA-LEGGIBILE):** si/no. DEFAULT: no, la guida resta quella legacy.

## Fuori dal ciclo agenti
- Tag `v4.7-legacy`: lo crei tu dal link gia' dato (il ramo `legacy/v4.7` c'e').
