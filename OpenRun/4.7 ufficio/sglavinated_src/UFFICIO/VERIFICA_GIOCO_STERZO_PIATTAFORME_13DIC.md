# Verifica gioco, sterzo e piattaforme (13/12, main 8022dba)

Solo lettura: nessun codice cambiato. Riferimento: sezione "Riferimento di guida" di
`REGOLE_AUTO_GIOCATORE.md` e `NOTA_STERZO_ROM.md` (comportamenti scritti con parole nostre,
nessun dato Sega). Vincoli rispettati nelle proposte: solo lavoro additivo (blocchi e file
nuovi), **gli elementi Legacy restano tutti implementati e attivi** (Andrea 13/12), non si
toccano legacy 08/11, `drawPlayerCar`, paletti, HUD, font titoli. 60 Hz, 320x224.

Architettura (Andrea 13/12): **un motore principale** + **uscite** (RetroPie/libretro e
runner SDL, Android, browser). Ogni punto è marcato **[MOTORE]** o **[USCITA]**.
Percorsi dei file relativi a `sglavinated_src/motore_nuovo/`.

Legenda: **verificato** = misurato o eseguito qui; **dedotto** = letto o calcolato dal codice,
da confermare giocando.

---

## I tre problemi più importanti

1. **[MOTORE] Pareggio e sovrasterzo si contraddicono in curva.** Per il riferimento, alla
   velocità di pareggio lo sterzo pieno tiene la linea. In OpenRun il pareggio a tutta velocità
   cade sopra la punta in quasi tutte le curve (si potrebbero fare in pieno), ma il sovrasterzo
   parte appena il carico supera 0,30: sterzo pieno + gas in una curva 0,6 alla punta porta al
   testacoda in circa 1,3 s, in una 0,85-0,9 in circa 0,8 s. Il giocatore non ha una regola
   chiara: "sterzo pieno = tengo" vale solo sotto curva 0,3. (dedotto, calcolo sul codice)
2. **[MOTORE] Percezione della velocità: le bande della strada vanno in "effetto ruota di
   carro" sopra ~250 km/h.** Alla punta la strada avanza di ~495 unità per fotogramma; le bande
   alternate hanno periodo 800 unità (2 segmenti chiari + 2 scuri). Oltre metà periodo per
   fotogramma (≈ 0,86 della punta, ~250 km/h) l'occhio vede le bande rallentare o tornare
   indietro: proprio dove la velocità dovrebbe sentirsi di più. (dedotto, calcolo sul codice)
3. **[USCITA] Le uscite non seguono il motore.** L'APK Android si ricostruisce solo se cambiano
   i file Android (il motore nuovo non arriva al telefono); la versione browser si compila solo
   a mano; il core libretro dichiara 4:3 e RetroArch stira l'immagine 320x224 (contro la decisione
   di Andrea del 4/12: proporzioni mai toccate). (verificato sul codice)

---

## 1. Sterzo e fisica rispetto al riferimento [MOTORE]

Misure fatte compilando `src/player/player.cpp` così com'è con un piccolo programma di prova
(60 Hz, fuori dal repo). Riferimento: carreggiata 512 u, valori per aggiornamento (60 o 30 Hz,
non chiarito nello studio).

| Punto | Riferimento | OpenRun (misurato) | Dove | Esito |
|---|---|---|---|---|
| Volante: pressione / ritorno | ritorno lento la metà | 0,06 s / 0,12 s | `src/player/player.h:108-113` | **coerente** |
| Tocchi non lineari | tocco ≈ niente, pieno deciso | 1 fotogramma 3 u, 3 f. 34 u, 6 f. 89 u | `player.h:120-122`, `player.cpp:56` | **coerente** |
| Presa laterale | piena da ~40% della punta, nessun calo | piena dal 25%, -5% alla punta | `player.h:106-107` | piccola differenza (la regola scritta dice "non cala") |
| Attraversare la strada a sterzo pieno | ~0,35 s (60 Hz) o ~0,7 s (30 Hz) | 1,73 s al 25%, 1,77 s al 50%, 1,87 s alla punta | `player.h:105`, inerzia `player.h:125-128` | **2,5-5 volte più lento** |
| Inerzia | nessuna | 0,03-0,08 s sterzo, 0,10-0,45 s spinta curva | `player.h:125-128` | scelta di Andrea 11/11, da tenere |
| Spinta in curva | a gradini, pareggio = sterzo pieno | continua `1200 x curva x v²` | `src/game/game.cpp:83`, `:2812-2820` | regola del pareggio presente (`game.cpp:2783-2797`) |
| Sovrasterzo | non esiste (solo stridio + flag) | parte con carico > 0,30, testacoda all'angolo pieno | `game.cpp:97-109`, `:2742-2779` | **in conflitto col pareggio** (punto 1 sopra) |
| Stridio | solo avviso, non frena | avviso vicino al pareggio (`game.cpp:2794`) ma tenere la curva frena (`CURVA_ATTRITO`, `game.cpp:330`, `:2800`) | | differenza: lo stridio leggero arriva insieme a un freno |
| Fuori strada a due zone | tetti 210 / 88 km/h, -2/-3 km/h per agg. | tetti 72% / 30%, -2 / -3 km/h per fotogramma | `player.h:136-143`, `player.cpp:94-99` | **coerente** |
| Bordo duro | si ferma, nessun rimbalzo | rimbalzo verso la strada 380 u/s | `game.cpp:132`, `:3753` | scelta di Andrea 18/11, da tenere |
| Frenata punta → 0 | 0,8 s (60 Hz) o 1,6 s (30 Hz) | **2,08 s** (il commento dice 1,8 s) | `player.h:96-97` | più lunga; commento sbagliato |
| Gas mollato | -2 km/h per agg., lineare | esponenziale: 78% dopo 1 s, 47% dopo 3 s | `player.h:99` | forma diversa |
| Accelerazione | (tabelle LOW/HIGH) | 50% in 0,63 s, 90% in 3,85 s, 99% in 9,8 s | `player.h:89-94` | plausibile |
| Urto col traffico | rallenta a ~110 km/h e sbanda, si riprende col controsterzo | spinta laterale 900 u/s, velocità x0,85 o 70% del veicolo | `game.cpp:229-233`, `:3634-3690` | non applicato: **solo se Andrea lo chiede** (regola) |

Curve per livello (numero di tratti con curva > 0,3, dove parte il sovrasterzo alla punta /
con curva ≥ 0,6): lv_01 6/1, lv_02 8/6, lv_03 9/7, lv_04 3/1, lv_05 8/6, lv_06 5/1.
Pareggio alla punta superato solo da 5 tratti in tutto il gioco (lv_02 0,9, lv_03 0,8 x3,
lv_05 0,9): lv_01, lv_04, lv_06 non chiedono mai di alzare il piede per la regola del pareggio.

## 2. Rivali, urti, crash [MOTORE]

- **Sportellate**: funzionano (guizzo, spinta, rivale che sbanda 5 s, vendicativo che insegue;
  `game.cpp:3000-3036`, `:3655-3668`). Il rivale colpito perde il 3% di punta per botta, KO
  dopo 4 botte (`game.cpp:245-249`, `:3676-3685`).
- **Manca il crash del rivale causato dal giocatore**: il salto con giravolta (`incidenteRivale`,
  `game.cpp:2250`) parte solo per errori in curva (`:2140`), tamponamenti tra rivali e traffico
  (`:2086`) e incroci (`:4131`). Spingere un rivale contro il ciglio a tutta velocità non lo fa
  mai schiantare: viene solo bloccato al bordo (`RIVALE_X_MAX`, `:3659`). È l'effetto più
  spettacolare che c'è già nel motore e il giocatore non lo può provocare. (verificato sul codice)
- Il giocatore va in crash dopo troppe sportellate di fila (`COLPI_INCIDENTE`, `:3687`): resta.
- Rivali che sbagliano curva con probabilità per carattere: presente (`:261-266`, `:2130-2142`).

## 3. Prestazioni e frame rate [MOTORE]

`misura_pi` (Release, container Linux x86, 10 s per pista, autopilota), ms per fotogramma:

| Pista | update | render | crt | media | p95 | p99 | max | oltre budget |
|---|---|---|---|---|---|---|---|---|
| lv_01_neon | 0,05 | 0,34 | 0,21 | 0,60 | 0,68 | 0,72 | 0,77 | 0% |
| lv_02_atomico | 0,06 | 0,32 | 0,20 | 0,58 | 0,66 | 0,71 | 1,01 | 0% |
| lv_03_foglie | 0,06 | 0,36 | 0,21 | 0,63 | 0,77 | 0,85 | 1,22 | 0% |
| lv_04_cromo | 0,06 | 0,35 | 0,20 | 0,61 | 0,73 | 0,76 | 1,69 | 0% |
| lv_05_spray | 0,06 | 0,35 | 0,21 | 0,62 | 0,72 | 0,80 | 0,94 | 0% |
| lv_06_desktop | 0,05 | 0,36 | 0,20 | 0,62 | 0,73 | 0,79 | 0,89 | 0% |
| gara a tappe | 0,05 | 0,40 | 0,21 | 0,66 | 0,73 | 0,82 | 1,96 | 0% |

Build pulita, ctest seriale 28/28 (104 s). Il render pesa ~60% del fotogramma, la CRT ~35%.
**Manca la misura sul Pi 400 vero** (lo script `pi/misura_pi400.sh` c'è, non è mai stato
lanciato): sul Cortex-A72 ci si aspetta 5-10 volte di più, quindi ~3-8 ms, sotto i 16,7 ms,
ma è dedotto. Galleria lv_05 lenta: corretta da PR #143 (unita).

## 4. Percezione della velocità [MOTORE]

- Avanzamento: `velocità x 72 x (1 + 0,65 v)` (`game.cpp:74-75`, `:2674-2677`): alla punta
  ~29 700 u/s = 495 u per fotogramma = 2,5 segmenti.
- Bande della strada: 2 segmenti per colore (`render/renderer.h:398`, `renderer.cpp:315`),
  periodo 800 u. Sopra 400 u per fotogramma (≈ 86% della punta) le bande vanno in aliasing.
  Lo stesso vale per tutto ciò che si ripete ogni 2-4 segmenti (linee di mezzeria, paletti
  `cur.index & 1`, `renderer.cpp:1650`). Paletti e oggetti più radi danno ancora il senso
  di velocità.
- Proposta additiva (punto P2 sotto): una seconda frequenza di bande per l'alta velocità,
  oppure bande più lunghe sopra una soglia, senza cambiare colori e stile.

## 5. Menu [MOTORE]

`src/game/fasi.cpp:150-240`: RACE SERIES / SINGLE RACE (scelta ROUTE con sinistra/destra) / EXIT,
demo dopo l'attesa, logo ufficiale. Funziona con pad, stick e tastiera (verificato sul codice).
Manca:
- **scelta della musica prima della gara** (l'idea del progetto è la musica + visualizzatore;
  oggi il brano si cambia solo in gara con R o Start+freno, `runner/main.cpp:658-666`);
- una pagina **opzioni/comandi** (sensibilità sterzo, volume, CRT, tasti);
- EXIT non ha senso nel browser e su Android (nel browser porta alla home del sito).
- **Pausa → menu iniziale: non c'e'.** La pausa (`src/game/game.cpp:2489-2504`, scritta `:3454`)
  mostra solo PAUSE e si chiude con Start. Non esiste una voce per tornare al menu e
  ricominciare: Select+Start (`runner/main.cpp:653-655`) ed Esc chiudono il programma. Nel core
  libretro il commento dice "Select = menu" (`libretro/sglavinated_libretro.cpp:90`), ma Select
  in gara non fa niente (usato solo per non aprire la pausa, `game.cpp:2493`). (verificato sul codice)
- **Salvataggi**: nome e classifica si scrivono solo nei risultati a fine gara (`fasi.cpp:453`,
  `:493-506`), in modo atomico (`salvataggi.cpp:142`). Uscire a meta' gara non li rovina; la
  gara interrotta non entra in classifica. Un ritorno al menu dalla pausa non deve chiamare
  `salva()`: cosi' i salvataggi restano come sono.
- Il testo d'aiuto dice "START: OK" ma conferma anche il gas (`fasi.cpp:179`, `:222`): dettaglio.

## 6. Uscite

### RetroPie, runner SDL [USCITA]
- Verificato sul codice: GameController + joystick generico, Retrolink letto dai numeri grezzi,
  croce, stick (zona morta 15%, pieno al 90%, `player.h:116-117`), dorsali e grilletti,
  collegamento a caldo (`runner/main.cpp:270-390`, `:605-607`). Andrea l'ha provato sul Pi il 3/12.
- `pi/LEGGIMI.md` dice "Start + A" per il brano successivo, il commento in `main.cpp:658` dice
  "Start+B": sono lo stesso tasto (A del SNES = Pad::B), ma conviene scriverlo uguale.

### RetroPie, core libretro [USCITA]
- **`aspect_ratio = 4/3`** in `src/libretro/sglavinated_libretro.cpp:248`: con "Core provided"
  RetroArch allarga 320x224 a 4:3. Andrea ha deciso il 4/12 che le proporzioni non si toccano:
  dovrebbe essere 320/224.
- Manca `RETRO_ENVIRONMENT_SET_INPUT_DESCRIPTORS`: nel menu comandi di RetroArch i tasti
  non hanno nome.
- Stick: X e Y mappati (`:116-123`). Niente sponsor PNG (solo .sglraw), niente salvataggi di stato.

### Android (PR #145) [USCITA]
- `.github/workflows/android_apk.yml:9-13`: l'APK parte solo per i file Android. **Le modifiche
  al motore non arrivano al telefono** finché nessuno lancia il workflow a mano.
- `src/runner_android/main_android.cpp:157-178`: solo pad riconosciuti da SDL come GameController;
  niente joystick generico né Retrolink grezzo (il desktop li ha).
- Touch: prima versione (terzi dello schermo). Uscita audio a coda (`:414-461`), pausa in
  background (`:397-398`), Game sullo heap (`:345`). **Mai provato su un telefono vero.**

### Browser (PR #109 su main) [USCITA]
- `web/build_web.sh` solo a mano sul Mac, nessun workflow: la versione del sito resta indietro
  rispetto a main.
- `web/LEGGIMI.md`: pad "da provare su un pad vero", niente touch; telefoni: gioco nascosto.
- Salvataggi in IndexedDB, classifica online: presenti.

---

## Miglioramenti in ordine di priorità

Ogni punto è un blocco nuovo; nessun elemento Legacy viene tolto o spento. Dove serve cambiare
un valore di guida, la proposta è un **profilo di guida nuovo** (es. `"guida": "riferimento"` in
`config.json`), con il profilo attuale come predefinito: chi gioca oggi non vede differenze.

| # | Tipo | Cosa | Criterio di verifica |
|---|---|---|---|
| P1 | MOTORE | Il sovrasterzo parte solo **oltre il pareggio** (rapporto spinta/sterzo pieno > 1), non dal carico 0,30: "sterzo pieno tiene, più forte scivoli". Blocco nuovo che calcola la soglia; costanti attuali intatte nel profilo predefinito. | Programma di prova: punta, gas, sterzo pieno dentro, curva 0,6 per 3 s → nessun testacoda, linea entro ±100 u; curva 0,9 alla punta → scivola fuori. ctest 28/28. |
| P2 | MOTORE | Velocità percepita: bande della strada che non vanno in aliasing sopra ~250 km/h (periodo più lungo o seconda banda sopra soglia), stessi colori. | Cattura a 60 fps a 200, 250, 293 km/h: le bande scorrono sempre verso il giocatore. ctest 28/28, `misura_pi` p99 invariato ±0,05 ms. |
| P3 | MOTORE | Crash del rivale provocato dal giocatore: sportellata forte con il rivale al bordo (o oltre metà punta) → `incidenteRivale` già esistente. | Prova: rivale a x vicino a `RIVALE_X_MAX`, sportellata a ≥ 60% della punta → salto e giravolta; sotto soglia solo sbandata come oggi. |
| P4 | MOTORE | Profilo "riferimento": attraversamento a sterzo pieno ~1,0-1,2 s (oggi 1,8), frenata ~1,2 s (oggi 2,1), presa piena dal 40% senza calo. Andrea lo prova e decide. | Programma di prova come sopra: tempi misurati entro ±10%. Profilo predefinito: numeri identici a oggi. |
| P5 | USCITA | libretro: `aspect_ratio` 320/224 e descrittori dei tasti. | RetroArch con "Core provided": nessuna deformazione; menu comandi con i nomi. |
| P6 | USCITA | Android: workflow APK anche sui cambi di `src/**` e `dati/**`; joystick generico come sul desktop. | Un commit al motore produce un APK nuovo nella pre-release; pad generico riconosciuto nel log. |
| P7 | USCITA | Browser: workflow che compila `web/sito/` come artifact a ogni push su main. | Lo zip esce dalle Actions senza il Mac; avvio in Chromium headless a 60 fps. |
| P8 | MOTORE | Menu: pagina "RADIO" prima della gara (scelta brano col visualizzatore) e pagina comandi. | Dal menu si sceglie il brano, la gara parte con quello; demo e logo invariati. |
| P9 | USCITA | Misura vera sul Pi 400 con `pi/misura_pi400.sh`. | `riepilogo.txt` con p99 < 12 ms (obiettivo V48) su tutte le piste e `get_throttled=0x0`. |
| P8b | MOTORE | Menu di pausa (blocco nuovo): PAUSE con CONTINUE / MAIN MENU, su/giu' e Start; MAIN MENU chiude la gara e torna al menu senza toccare `salvataggi/`. Stessa cosa nel core libretro (anche Select = menu, come dice il commento). | Prova: in gara Start → MAIN MENU → menu iniziale; `giocatore.json` identico byte per byte prima e dopo; nuova gara parte regolare; Select+Start esce ancora. ctest 28/28. |
| P10 | MOTORE | Piccoli: commento frenata (1,8 → 2,1 s), testo d'aiuto del menu, LEGGIMI Start+A/B. | Solo testo; ctest 28/28. |

Solo con Andrea: urto col traffico come nel riferimento (rallenta a ~110 km/h e sbanda),
cambio manuale, esiti degli urti a soglie di velocità (regola in `REGOLE_AUTO_GIOCATORE.md`).

## Cosa è verificato e cosa è dedotto
- **Verificato qui**: build Release pulita e ctest seriale 28/28 su main 8022dba; `misura_pi`
  (tabella sopra); tempi di accelerazione, frenata, rilascio, attraversamento e colpetti con il
  `player.cpp` vero; lettura del codice di menu, input, libretro, Android, browser, workflow.
- **Dedotto**: conflitto pareggio/sovrasterzo (calcolo con le costanti di `game.cpp`, senza
  l'accelerazione); aliasing delle bande (calcolo, da confermare con una cattura a 60 fps);
  prestazioni sul Pi 400; comportamento su telefono e pad nel browser (mai provati).
