# Proposta prossimo ciclo V49 (Claude, 13/12) — DA APPROVARE

Non e' in RICHIESTA.md: gli agenti non lo seguono finche' Andrea non dice ok.
Nessun file esistente e' stato cambiato. Regole di sempre: base legacy 08/11 e
milestone 18/11 bloccate; `drawPlayerCar`, HUD, menu, cartelloni sponsor, paletti e
font non si toccano.

Letto: `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md` (13/12 14:41),
`RICHIESTA.md` (V48 [~]), `ANDREA_REVIEW.md` (sezioni 2-5, D20),
`UFFICIO/out/developer/ULTIMO_TURNO.md`, `../strumenti/ciclo.sh`,
`motore_nuovo/CMakeLists.txt`, `motore_nuovo/web/LEGGIMI.md`, `motore_nuovo/android/`.

## Perche' un ciclo nuovo

V48 e' esaurito: W1, W3, W4, WJ1, WJ3, WG1 fatti; W2 non sposta piu' niente (p99 sul
Mac 0,65-1,23 ms contro 12 ms di soglia) e il resto aspetta le misure vere del Pi 400.
Dalle 14:15 developer e junior girano a vuoto. Il ciclo nuovo torna su **grafica e
gioco**, con il motore separato dalle sue uscite.

## Le due regole del V49 (Andrea 13/12)

**Regola 1 — Additivo, sempre.** Ogni novita' sta in **file nuovi** o in **funzioni
nuove**, accesa da una **chiave nuova di `config.json`**. Con la chiave spenta il gioco
e' identico a prima: stessi pixel (`screenshot` confrontato byte per byte su 6
livelli), stesso replay (`gara` IDENTICO), stessi tempi. Nel codice esistente entra
solo la riga che chiama la funzione nuova, dentro `if (config.<chiave>)`.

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

### 1. [MOTORE] V49-CIELO — la musica si vede nel cielo (@developer, junior WJ)
Il cuore del progetto e' il visualizzatore della musica; oggi c'e' solo lo spettro
nell'HUD. Si aggiunge un effetto **sopra l'orizzonte**: finestre dello skyline che si
accendono sul battito e una fascia di cielo che pulsa coi colori del tema del livello
(palette e trama Bayer esistenti), usando solo `InfoMusica`.
- Nuovo: `render/cielo_musica.h/.cpp`, chiave `cielo_musica` (true/false).
- **Rischio resa: MEDIO.** Disegna su una fascia larga (fino a 320x~60 px per frame).
  Si scrive solo dove cambia e solo righe intere; niente fusioni pixel per pixel.
- **Fine:** Regola 1 verificata (spenta = identico); accesa replay `gara` IDENTICO;
  `misura_pi` render p99 entro +0,10 ms; `ctest -j1` 28/28; `gate_t1.sh` exit 0;
  6 screenshot in `UFFICIO/Officina/Test area/v49_cielo/` per Andrea.

### 2. [MOTORE] V49-PERSONAGGI — Gianni e Gesu' pronti per gli sprite (@developer)
Il segnale "Fermo" (cubetti verde e blu + fumetto) e' la versione piccola da espandere
con gli sprite di Andrea. Si prepara il motore a riceverli, senza disegnarli.
- Nuovo: `render/personaggi_sprite.h/.cpp`, chiave `personaggi_sprite`. Se esistono
  `GRAFICA/personaggi/gianni_*.png` e `gesu_*.png` (+ raw e voce di catalogo) li
  disegna al posto dei cubetti, con la stessa comparsa a trama.
- **Rischio resa: BASSO.** Due sprite piccoli, solo da fermi; caricati all'avvio del
  livello, mai nel ciclo.
- **Fine:** Regola 1; senza PNG il segnale e' identico al pixel anche a chiave
  accesa; con un PNG di prova (solo nella Test area, poi cancellato) compare e sparisce
  ripartendo; `misura_pi` entro il tetto; `ctest -j1` 28/28; in ULTIMO_TURNO la
  misura e il numero di fotogrammi attesi, da passare ad Andrea.

### 3. [MOTORE] V49-CURVA — voce nuova "Curva pulita" (@developer, junior WJ)
Una curva forte tenuta tutta vicino al pareggio (`Player::sterzoPieno`) senza ciglio,
fuori strada o sovrasterzo da' un suono breve nuovo (monofonico).
- Nuovo: funzione e costanti `CURVA_PULITA_*`, chiave `curva_pulita`. Nessuna
  costante del vocabolario cambia.
- **Rischio resa: MOLTO BASSO** (un controllo per frame in update).
- **Fine:** Regola 1; accesa, il conteggio delle curve pulite nel gate `gara` e'
  uguale nei due giri; con premio solo sonoro i tempi delle tappe non cambiano;
  `misura_pi` update entro il tetto; `ctest -j1` 28/28. Voce nuova proposta in
  ULTIMO_TURNO (Claude la mette nel vocabolario dopo l'ok).

### 4. [USCITA: Browser] U4-BROWSER — build automatica come per Android (@developer)
Oggi il browser si compila solo a mano sul Mac con emsdk. Si aggiunge un workflow
nuovo `.github/workflows/web_build.yml` che lancia `web/build_web.sh` e pubblica il
pacchetto come pre-release, come fa `android_apk.yml`.
- **Rischio resa: nessuno sul gioco** (solo build). Nel browser si misura con la
  prova del punto Fine.
- **Fine:** il workflow verde su main; la pagina si apre in Chromium headless e gira
  10 s senza errori in console; nessun file esistente cambiato.

### 5. [USCITA: RetroPie] U2-PARI — il core da' lo stesso gioco del desktop (@developer-junior)
Una prova nuova `test/prova_core_pari.cpp`: stessi tasti registrati, una volta col
motore diretto e una col core libretro (`retro_run`): l'immagine finale e il replay
devono coincidere.
- **Rischio resa: nessuno** (solo test). Il tempo del core si misura una volta sola
  con `misura_pi` come riferimento.
- **Fine:** la prova passa su 2 livelli e `gara`; registrata in ctest (29 prove); se
  non coincidono, elenco delle differenze in `REVIEW_V49.md`, senza correggere il core.

### 6. [MOTORE] V49-FANTASMA — sfida col proprio record in SINGLE RACE (@developer)
Il replay e' deterministico: si salva l'input del giro migliore di ogni ROUTE e si
mostra un'auto fantasma (trama Bayer 50%) che lo ripete.
- Nuovo: `game/fantasma.h/.cpp`, `salvataggi/fantasma_<n>.bin`, chiave `fantasma`.
- **Rischio resa: MEDIO-ALTO.** E' una seconda simulazione dell'auto in ogni frame e
  uno sprite in piu'. Si simula solo la posizione dall'input, senza urti.
- **Fine:** Regola 1; il fantasma rifa' il tempo del record al frame; nessuna
  collisione; `misura_pi` p99 entro il tetto; `ctest -j1` 28/28. **Aspetta la
  scelta D di Andrea sul menu**: prima solo il motore, chiave spenta di serie.

### Junior e grafico
- @developer-junior: U2-PARI e WJ su ogni passo del developer (ricompila, prova
  dedicata, confronto `misura_pi` prima/dopo, una riga in `REVIEW_V49.md`), tutti i
  passi non rivisti in un turno.
- @grafico: nessun blocco nuovo; resta WG2 (converte solo quando Andrea cambia un PNG).
- U3 Android: la seconda fase (tocco, dopo la prova di Andrea sul telefono) la fa
  Claude, fuori dal ciclo.

## Ottimizzazioni del flusso agenti (proposte, NON applicate)

1. **Grafico fuori dal giro quando non c'e' nulla.** Oggi ogni giro chiama il modello
   per scrivere "niente da convertire". Proposta: `AGENTI_ATTIVI="developer
   developer-junior"` e il grafico si accende solo quando Andrea consegna PNG nuovi.
   Un terzo di richieste in meno, nessuno script nuovo.
2. **Ogni blocco ha una fine raggiungibile senza Andrea.** V48 non poteva chiudersi
   perche' dipendeva dal Pi: gli agenti hanno girato a vuoto per ore. Le parti che
   aspettano Andrea vanno in un blocco a parte gia' `[-]`; quando i passi sono `[x]`
   il capo crea `FINITO` (gia' previsto da `ciclo.sh`) e il ciclo si ferma invece di
   consumare il limite gratuito.
3. **Nessun passo senza prova.** Un passo vale `[x]` solo se ULTIMO_TURNO riporta
   comando, exit code e i numeri `misura_pi` prima/dopo. Se mancano, il capo lo
   lascia `[~]`; dopo due turni senza prova sullo stesso passo, una riga in
   `PER_CLAUDE.md` e si passa al passo dopo.
4. **Capo meno spesso.** Oggi lavora un giro su tre e riscrive soprattutto
   STATO_CORRENTE (che ha anche una sezione doppia). Proposta: un giro su cinque.
5. **Modello migliore al developer.** Con 9 modelli in panchina, il primo della lista
   al @developer (scrive codice); junior e capo sui modelli piu' leggeri.
6. **Un turno, una parte.** Motore o una sola uscita per turno (vedi Architettura):
   diff piccoli, review piu' facile, un'uscita rotta non blocca le altre.

## Scelte che spettano ad Andrea (separate)

- **A. Cielo musicale (1):** che cosa si muove (finestre, fascia di cielo, entrambe)
  e quanto forte. DEFAULT: entrambe, leggere, chiave accesa dopo il tuo ok.
- **B. Personaggi (2):** misura e fotogrammi di Gianni e Gesu'. DEFAULT: 32x48 px,
  2 fotogrammi ciascuno.
- **C. Curva pulita (3):** solo suono, o anche +0,3 s. DEFAULT: solo suono (non
  tocca il bilanciamento).
- **D. Fantasma (6):** il menu e' tuo. Una voce (es. GHOST ON/OFF nella scelta del
  percorso di SINGLE RACE) o resta spento finche' non decidi.
- **E. Pi 400:** quando riprendi la prova, `misure_pi400/<data>/riepilogo.txt`
  sostituisce i numeri del Mac come metro della Regola 2.
- **F. Flusso:** si o no ai punti 1-6 qui sopra, uno per uno.
- **G. Cartelle:** tenere la mappa motore/uscite come sopra (DEFAULT, niente si
  sposta) oppure creare davvero `uscite/<nome>/` spostando i runner.

## Fuori dal ciclo agenti
- Tag `v4.7-legacy`: lo crei tu dal link gia' dato (il ramo `legacy/v4.7` c'e').
