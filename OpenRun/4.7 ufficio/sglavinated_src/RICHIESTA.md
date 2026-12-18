# FOGLIO RICHIESTA — OpenRun v4.7

Stato: [ ] da fare · [~] in corso · [x] fatto · [!] bloccato (scrivi una riga in `PER_CLAUDE.md`) · [-] sospeso (non iniziare)

Questo foglio lo modificano SOLO Andrea e Claude (il ciclo lo legge per scegliere gli agenti). @capo propone gli stati in `UFFICIO/out/capo/STATI_PROPOSTI.md`.
Ruoli: @capo, @developer, @developer-junior, @grafico (AGENTS.md). I nomi vecchi (@sviluppatore, @collaudatore, @builder-developer, @designer) li traducono gli script.
Blocchi chiusi o sospesi fino al 18/11 (T1-RUN, R1, R2, F60, FORK1, DECO1, PIST1, RIV, AUTO1, ENG1, KO1, FIN, PERC1, MIG1; sospesi H, MD0, T5, N, M): `UFFICIO/archivio_per_claude/RICHIESTA_BLOCCHI_CHIUSI_FINO_18NOV.md` (non leggerlo, non riaprirli).
Nuovo blocco: `## BLOCCO <NOME> — @ruolo ...`, righe `| Compito |`, `| Vincoli |`, `| Gate |`, `| Stato | [ ] |`.

<!-- ===== INIZIO AREA V47: lavoro continuo verso la v4.7, dopo i propri passi MIG1 ===== -->
## BLOCCO V47 — avanti verso la v4.7 (continuo) @developer @developer-junior @grafico @capo

**Come si lavora (Andrea 08/11 notte):** non si aspetta l'ok di Andrea. Finiti i tuoi passi MIG1, vai avanti qui, un passo per turno, sempre dentro il raggio d'azione di ANDREA_REVIEW (base legacy e vocabolario non si toccano: si AGGIUNGE). Andrea guarda le parti grafiche quando puo'; il suo parere arriva come blocco nuovo, non ferma questo. Stesse prove di MIG1 (ctest verde, gate exit 0, replay identico, Pi 400 <= 12 ms).

### @developer
- **V1 Guida piu' interessante (+20%), solo aggiunte:** scia dietro un'auto (a meno di ~1500 davanti, stessa corsia, per 1 s: piccolo guadagno di velocita'), sorpasso al pelo (un'auto passata a meno di ~350 di lato: breve suono e +0.5 s di tempo). Niente cambi a sterzo, curve, derapata, incidenti. Una voce nuova per azione in `ULTIMO_TURNO.md` (Claude la mette nel vocabolario).
- **V2 Pausa:** FATTA da Claude 08/11 notte (Start o Invio). Non rifarla; passa al punto dopo.
- **V3 Fluidita':** misura ms/frame su tutti e 6 i livelli (gate `percorso`), elenca i 3 punti piu' lenti e alleggeriscili senza cambiare la resa.
- **V4 Risultati -> gioco:** passaggio piu' morbido (dissolvenza di 0.5 s) fra risultati, menu e partenza.
- **V5 Testi:** tutto quello che si vede a schermo in inglese semplice (fasi, risultati, frasi).

### @developer-junior
- **VJ1** Dopo ogni passo V: prova dedicata col gate esistente e una riga nel tuo `REVIEW_V47.md` (riscritto).
- **VJ2** Ponte e riva: screenshot di spiagge, gabbiani e barche in lv_01, lv_04, lv_06; se in qualche punto sono troppo fitti scrivilo con livello e posizione (Andrea decide).

### @grafico
- **VG1** Dopo G1: quadro di cosa manca (`OGGETTI_LIVELLI.md`, gruppo B) e proposte con anteprima in `UFFICIO/Officina/Test area/grafico/`; mai ritoccare i PNG che Andrea ridisegna (auto, logo, sfondi, oggetti dei livelli).

**Revisione Claude 09/11 pomeriggio:** V1, V3, V4 tenuti con due correzioni. V1: il +0.5 s del sorpasso al pelo scattava a ogni sorpasso (bastava avere l'auto davanti in corsia); ora conta la distanza di lato nel momento del sorpasso. V4: la fase vecchia spariva subito (schermo vuoto) e dal menu alla gara la dissolvenza non si vedeva; ora la scena vecchia si scurisce e quella nuova schiarisce, anche la strada. Non rifare questi punti. Prossimi: @developer V5 (resto dei testi), @grafico V5 frasi.json.

**Revisione Claude 10/11 mattina:** V1-V5 fatti e tenuti (frasi.json in inglese, it1/it2 conservati; splash "OPEN RUN"). VJ1 su V5 fatto. **VJ2 fatto**: gli screenshot di riva li guarda Andrea quando puo', non si aspetta. Tolti i due script di traduzione usa-e-getta (`traduci_frasi_en.py`, `v5_frasi_inglese.py`): il lavoro e' fatto, non ricrearli. Non rifare V1-V5. ctest 27/27 verde sul main del 10/11.

**Perche' stamattina vi siete fermati:** i passi della lista erano finiti alle 08:30. Da qui in poi la lista ha passi **"sempre disponibili"** (segnati ∞): quando i tuoi passi numerati sono [x], fai un passo ∞, uno per turno, su un livello o un file diverso dal turno prima. **"Nessun blocco azionabile" non e' piu' un esito valido** finche' esiste un tuo passo ∞.

### @developer — seconda lista
- **V6 Core libretro (RetroPie).** `cmake -DBUILD_LIBRETRO=ON` compila (Claude 10/11, Linux). Confronta `src/libretro/sglavinated_libretro.cpp` col runner SDL2 (`src/runner/`): partenza con griglia e 3-2-1, pausa con Start, 50/60 Hz da `config.json`, musica .xm e reazioni, nome giocatore salvato, passaggio menu -> gara -> risultati. Correggi nel file libretro solo cio' che manca; elenco in `ULTIMO_TURNO.md`.
- **V7 Niente allocazioni nel ciclo di gioco.** Cerca dentro `Game::update`, `Game::render` e nel renderer `new`, `push_back` senza `reserve`, `std::string` costruite a ogni frame, `resize`. Spostale fuori dal ciclo (prealloca all'avvio del livello). Misura ms/frame (gate `percorso`) prima e dopo; resa e replay IDENTICI.
- **V8 Caricamento.** Misura in ms quanto ci mette a caricare ogni livello e il menu (log nel gate). Se uno supera 1 s sul Mac, alleggerisci (carica una volta sola, niente letture doppie dei file). Non cambiare i dati.
- **∞ V9 Fluidita' a giro:** un livello per turno (lv_01 -> lv_06, poi da capo): gate `percorso`, guarda il frame piu' lento; se supera 8 ms sul Mac trova la funzione e alleggeriscila senza cambiare la resa. Se e' gia' sotto, scrivilo e passa al livello dopo.

### @developer-junior — seconda lista
- **VJ1** resta: dopo ogni passo V del @developer, prova col gate esistente e una riga in `REVIEW_V47.md`.
- **VJ3 50 e 60 Hz:** `prova_gate ... <livello> frequenza` su tutti e 6 i livelli (uno o due per turno). Tempi in secondi uguali alle due frequenze; esiti in `REVIEW_V47.md`.
- **VJ4 Soak:** `prova_gate ... <livello> soak` su tutti e 6 i livelli, uno per turno: replay, ms/frame massimo, eventuali crash.
- **∞ VJ5 Review del codice:** leggi l'ultimo cambio del @developer in `src/` e scrivi in `REVIEW_V47.md` un possibile errore o una semplificazione, con file e riga. Prima di ogni prova ricompila (`run_tests.sh`): mai usare un `prova_gate` vecchio.

### @grafico — seconda lista
- **VG2 [x] CHIUSO (Claude 11/11): frasi.json va bene cosi', non riscriverla piu'.** Era: rileggi le 156 frasi di `motore_nuovo/dati/frasi.json` (`linea1`/`linea2`) e sistema quelle che in inglese suonano strane o restano a meta'. Max 16 caratteri per riga, maiuscole, stesso id e personaggio; `it1`/`it2` non si toccano. Venti frasi per turno.
- **∞ VG3 PNG di Andrea convertiti:** Andrea sta ridisegnando gli oggetti. A ogni turno confronta le date dei PNG in `GRAFICA/scenari/` con i loro `.sglraw`: se un PNG e' piu' nuovo, convertilo con lo script del catalogo (per `comuni/oggetti`: `converti_oggetti_raw.py`) senza ritoccare il disegno, e scrivi quali file. Se e' tutto allineato, scrivilo in una riga e fermati.

| Chi tocca adesso | sostituito dal BLOCCO V48 (27/11) |
|---|---|
| Stato | [-] | (Claude 27/11: V9, VJ5 e VG3 ∞ sostituiti da V48. Il lavoro fatto fino al 27/11 resta tutto, non si rifà e non si annulla) |

<!-- ===== FINE AREA V47 ===== -->

## BLOCCO V48 — Pi 400, RetroPie e 60 fps @developer @developer-junior @grafico @capo

**Andrea 27/11:** si tiene tutto il lavoro degli agenti fino a stamattina (ctest 27/27). Adesso conta che il gioco giri bene sul **Raspberry Pi 400 e su RetroPie**, a **60 fps costanti**, e che l'esperienza di gioco migliori. Basta ritocchi invisibili sul Mac. Un passo per turno, dentro ANDREA_REVIEW (legacy e auto del giocatore non si toccano: `drawPlayerCar` resta bloccata, D20).

**60 Hz (Andrea 27/11):** il gioco si fa, si prova e si misura **solo a 60 Hz** (Mac, HDMI, Raspberry Pi 400, RetroPie). Niente piu' lavoro o prove a 50 Hz: non lanciare `frequenza` o `frequenza_confronto`, VJ3 e' chiuso, la differenza 2,40% su lv_05_spray non conta. Il codice dell'opzione 50 Hz resta com'e' (non si toglie e non si ritocca).

**Riferimento di guida:** chi tocca guida, rivali, urti o tempi controlla la sezione "Riferimento di guida" in fondo a `REGOLE_AUTO_GIOCATORE.md`. Si ottimizza la velocita' del codice, non la sensazione di guida.

**Cartella `pi/` (Claude 30/11):** esiste, ma sta fuori da `sglavinated_src/`: `OpenRun/4.7 ufficio/pi/` (da qui `../pi/`), con `LEGGIMI.md`, `compila_e_installa.sh`, `compila_core_retroarch.sh`, `misura_pi400.sh`. Non si crea un'altra `pi/` e non si modificano quegli script. W1: la tabella dei tasti va in `UFFICIO/out/developer/ULTIMO_TURNO.md`; in `pi/LEGGIMI.md` la copia Claude. WJ3: se `../pi/` non e' leggibile, una riga in `REVIEW_V48.md` e si passa avanti.

**Paletti a bordo strada: chiusi.** Oggi non ci sono al bivio, sul ponte, in galleria e agli incroci, e vanno bene cosi'. Non si ritoccano piu'. La prova `pali` e' tarata su lv_01: su lv_06 esce 27 per la soglia, non per un errore del gioco; non usarla sugli altri livelli.

**Sblocco (Claude 13/12, chiesto da Andrea):**
- `misura_pi` ora e' permesso a @developer e @developer-junior: `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/<nome>" 5` (tutti i livelli + gara) oppure con un livello in fondo. Prima compila: `cmake --build UFFICIO/Officina/build --target misura_pi`. Si lancia dalla cartella `sglavinated_src`, dura meno di 1 s.
- Misura di riferimento (Claude 13/12, Linux, main ee6e2c9, 5 s): p99 da 0,65 a 1,23 ms su tutti i livelli (piu' pesante lv_03_foglie 1,23 ms; render ~0,4 ms, CRT ~0,3 ms, update ~0,1 ms). Il margine e' grande: le micro-ottimizzazioni "da una riga" non spostano piu' niente. W2 si fa solo su una funzione che `misura_pi` indica come pesante, con il numero prima e dopo nella riga di ULTIMO_TURNO.
- **Nessuno aspetta la review.** Il @developer passa al passo successivo anche se la review del junior non e' ancora arrivata. Il @developer-junior rivede in un solo turno TUTTI i passi del developer non ancora rivisti (una riga per passo in `REVIEW_V48.md`).
- W1 fatto (mappa runner = core, 13/12). Lo stick sinistro su/giu' nel core (13/12) e' tenuto: e' uguale al runner. WJ3 fatto. WG1 fatto: `vg3_controllo.py` e' l'unico controllo; i due `vg3_converti_*` sono convertitori, restano.
- Il @grafico ora puo' riscrivere `UFFICIO/out/grafico/ULTIMO_TURNO.md`; gli script `aggiorna_ultimo_turno*.py` (giro attorno al permesso) sono stati tolti.

### @developer
- **W1 Pad SNES e PS1 su RetroPie (subito).** Andrea 27/11: priorita' ai pad comuni (cloni SNES USB, PlayStation 1/2 via adattatore), non a volanti e stick analogici (lo stick resta com'e', nessun lavoro). Stessi tasti nel runner (`src/runner/main.cpp`, usato da Ports) e nel core (`src/libretro/sglavinated_libretro.cpp`): croce = sterzo e menu; gas = B del SNES / Croce PS1 (+ R2); freno = A del SNES / Cerchio PS1 (+ L2, + Giu'); Start = pausa; Select+Start = esci. Oggi nel runner i grilletti L2/R2 dei pad riconosciuti da SDL non sono mappati: aggiungili. Scrivi la tabella dei tasti in `pi/LEGGIMI.md`. **Fine:** runner e core con la stessa mappa; `ctest -j1` 27/27; una riga in `ULTIMO_TURNO.md`.
- **W2 Pi 400 sotto i 12 ms.** Usa `misura_pi` (PR #127: `misura_pi <out> <secondi> [livello|gara]`) invece del gate `percorso`. Prendi il livello con p99 più alto e alleggerisci **una** funzione pesante per turno (render della strada, oggetti, CRT), mai l'auto del giocatore. Quando Andrea porta `misure_pi400/<data>/riepilogo.txt` dal Pi, si lavora su quei numeri. Resa e replay IDENTICI. **Fine:** p99 <= 12 ms su tutti i livelli alla misura di Andrea sul Pi; finché non c'è, p99 sul Mac senza peggiorare.
- **W4 Caricamento leggero.** Misura avvio, menu e caricamento di ogni livello (PNG/raw, musica .xm, tracciati) con i log CARICAMENTO del gate. Se un caricamento supera 1 s sul Mac (sul Pi conta 4-5 volte di piu'), togli letture doppie o conversioni ripetute. Dati e resa identici.
- **W3 60 fps costanti.** In `soak` su tutti i 6 livelli nessun frame sopra 16,7 ms (un frame perso a 60 Hz). Se succede: livello, frame, funzione, correzione.

### @developer-junior
- **WJ1 Misura di riferimento (subito).** `misura_pi` sui 6 livelli + `gara` sul Mac. Una riga per livello in `REVIEW_V48.md`: media, p95, p99, max ms/frame (update/render/CRT). Nessun codice toccato.
- **WJ2 Review di W1-W4** (al posto di VJ5): dopo ogni passo del @developer, ricompila (`run_tests.sh`), prova dedicata e una riga in `REVIEW_V48.md`. Per W1: confronta tasto per tasto la mappa del runner con quella del core.
- **WJ3 RetroPie senza Pi.** Compila il core (`-DBUILD_LIBRETRO=ON`) e controlla che `pi/compila_e_installa.sh` e `pi/LEGGIMI.md` usino percorsi e target che esistono davvero. Solo elenco in `REVIEW_V48.md`, non modificare gli script `pi/`.

### @grafico
- **WG1 Un solo controllo.** Unisci `vg3_date_png_raw.py`, `vg3_png_non_catalogati.py` e `vg3_raw_senza_catalogo.py` in **un** script con gli stessi controlli ed exit code; cancella i tre vecchi e i `_tmp_*.py`. **Fine:** un solo script vg3 in `Dipartimento Grafico/TOOLS/`, exit 0 sul main.
- **WG2 Poi fermo.** Converti solo quando Andrea cambia un PNG. Se non c'è nulla: una riga nel diario e ti fermi. Gli script non si riscrivono più.

| Chi tocca adesso | (Claude 17/12) nessuno: V48 chiuso da Andrea. Si lavora sul BLOCCO V49 qui sotto. |
|---|---|
| Stato | [x] | (Andrea 17/12: "definiamolo come ok") |

## BLOCCO V49 — rivali con carattere, pausa e menu, gioco, tempi e resa @developer @developer-junior @grafico @capo

**Andrea 17/12:** V48 e' chiuso. Ora si lavora su rivali con carattere, pausa che torna al menu e sulle funzioni extra di gioco, di guida, di tempi e di ottimizzazione. Si verifica che funzionino il Mac (principale), il Raspberry Pi e il browser.

**Regola 1 — Additivo, sempre (Andrea 13/12).** Ogni novita' sta in file nuovi o funzioni nuove, accesa da una **chiave nuova di `motore_nuovo/dati/config.json`**. Con la chiave spenta il gioco e' identico: stessi pixel e stesso replay (`gara` IDENTICO). Nel codice esistente entra solo la riga che chiama la funzione nuova, dentro `if (config.<chiave>)`. Base legacy 08/11, `drawPlayerCar` e pose, HUD, paletti: non si toccano (ANDREA_REVIEW.md ha la precedenza). Solo 60 Hz.

**Regola 2 — Resa.** Ogni passo misura `misura_pi` prima e dopo, chiave spenta e accesa (`./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v49_<passo>" 5`). Tetto: p99 +0,10 ms su ogni livello e su `gara`. Nessuna allocazione nel ciclo di gioco. I numeri vanno nella riga di ULTIMO_TURNO.

**Un motore, tre uscite (Andrea 17/12).** Il motore in C++ (`sglavinated_core`) e' il nucleo e non si intacca per una piattaforma. Le uscite sono tre: **macOS** (runner SDL2, la principale), **RetroPie** sul Raspberry Pi 400 (runner in Ports + core libretro) e **browser** (WebAssembly). Android e' un porting successivo (gia' una prova in `motore_nuovo/android/`), stesse regole. Un'uscita passa i tasti e riceve immagine e audio: niente logica di gioco copiata.

**Piattaforme.** A ogni push su main GitHub fa **un solo controllo automatico** (Andrea 18/12, workflow "Piattaforme (Pi 400)" in `.github/workflows/piattaforme.yml`): Debian Buster ARM con GCC 8 come il Pi 400 (runner + core libretro + `ctest -j1`). Mac e browser non si provano piu' su GitHub. Gli agenti non lo toccano; Andrea e Claude leggono il risultato. Sul Mac il junior prova quello che puo' (J4).

**Quando non c'e' niente di nuovo:** il @capo scrive UNA riga nel suo diario e si ferma (non riscrive STATI_PROPOSTI, STATO_CORRENTE, REGISTRO). Gli altri passano al passo successivo della propria lista: ogni ruolo ha lavoro fino in fondo alla lista.

### @developer (un passo per turno, in quest'ordine)
- **V1 Pausa che torna al menu, chiave `pausa_menu`.** Accesa: in pausa due voci, `CONTINUE` e `MENU` (font e colori della pausa di oggi), su/giu' per scegliere, Start o gas per confermare; `MENU` torna al menu con la dissolvenza gia' usata dalla demo (`demo.cpp`), senza salvare il punteggio della corsa interrotta. Spenta: pausa identica a oggi (solo la scritta, Andrea 08/11). Stesse voci nel runner SDL, nel core libretro e nel browser (tutti passano da `Game`). File nuovi `game/pausa_menu.h/.cpp`. **Fine:** `gara` IDENTICO a chiave spenta; con chiave accesa una prova scriptata (pausa, MENU) arriva al menu entro 2 s; `ctest -j1` verde.
- **V2 Rivali con carattere, chiave `carattere_rivali`.** Ogni rivale ha un profilo di guida: carogna (chiude la porta, cerca la sportellata), tontolone (frena tardi, va lungo, ogni tanto si gira da solo), regolare, veloce e pulito, rilassato (piu' lento, nuvoletta dal finestrino). Il profilo e' scritto in un file dati nuovo `dati/rivali_carattere.json` (nome rivale -> profilo), non dipende dalla provenienza. File nuovi `game/carattere_rivali.h/.cpp`. **Fine:** su 3 gare, numeri per profilo in ULTIMO_TURNO (sportellate cercate, uscite lunghe, testacoda); `gara` IDENTICO a chiave spenta; un rivale puo' ancora incidentarsi con probabilita' (regola di Andrea).
- **V3 Tempi: misura, non cambia.** Con la demo/bot gia' esistente fai 3 stili di guida (pulito, medio, disordinato) su tutte le tappe e scrivi in ULTIMO_TURNO il margine di tempo all'arrivo di ogni tappa. Il 14/12 un guidatore disordinato andava in TIME UP alla tappa 1. Proponi un valore per la chiave esistente `tempo_extra_fattore` con i numeri, ma NON cambiarla: la decide Andrea (domanda in ANDREA_REVIEW.md con DEFAULT = valore di oggi).
- **V4 Curva pulita, chiave `curva_pulita`.** Curva forte tenuta al limite senza ciglio, fuori strada o testacoda = un suono breve nuovo (solo effetto nuovo, mono). Spenta = identico.
- **V5 Guida leggibile, chiave `guida_leggibile` (spenta di serie).** Accesa: stridio solo vicino al limite con sterzo a fondo; oltre il limite prima si allarga, il testacoda arriva solo insistendo con sterzo e gas. Peso, sovrasterzo e controsterzo restano. Confronto con la sezione "Riferimento di guida" di `REGOLE_AUTO_GIOCATORE.md`, numeri prima/dopo per pista.
- **V6 Cielo che segue la musica, chiave `cielo_musica`.** Finestre dello skyline che si accendono sul battito e fascia di cielo che pulsa coi colori del tema, solo sopra l'orizzonte, usando `InfoMusica`. File nuovi `render/cielo_musica.h/.cpp`. Rischio resa medio: solo righe intere, solo dove cambia.
- **V8 Foto dei punti di passaggio (subito dopo V1).** Con `prova_gate` fai gli screenshot dei punti che devono essere belli e "cinematografici": entrata e uscita del ponte, curve dopo il ponte, bivi, incroci, entrata in citta', in tutti i 6 livelli. Salvali in `UFFICIO/Officina/Test area/v49_scene/<livello>/<punto>.png` con il segmento nel nome. Nessun codice toccato. Servono al @grafico per G5.
- **V9 Disposizione degli oggetti: [-] TOLTO (Andrea 18/12: "gli elementi del livello non sono tanto convinto onestamente, li toglierei").** Le voci `scenografia` dei 6 `livello.json` e la chiave in `config.json` sono state tolte da Claude. Non rimetterle e non aggiungere oggetti nei livelli. Il codice `game/scenografia.*` resta spento (chiave assente = spenta) e non va ritoccato.
- **V7 Resa di tutto il V49** (alla fine, dopo V6). `misura_pi` con tutte le chiavi V49 accese e spente. Se una chiave supera il tetto, alleggerisci la sua funzione nuova (mai codice legacy). Poi misura i caricamenti (log CARICAMENTO): se uno supera 1 s sul Mac, togli letture doppie.

### @developer-junior
- **J1 ctest completo ogni giorno.** Al primo turno della giornata: `sh UFFICIO/Officina/TOOL/run_tests.sh` (ctest -j1, oggi 30/30). Dopo i test `salvataggi/giocatore.json` risulta cambiato: e' normale, non toccarlo. Una riga in `UFFICIO/out/developer-junior/REVIEW_V49.md` con data, risultato e test rossi. Un test rosso per un file mancante in GRAFICA: una riga in `PER_CLAUDE.md`, non correggere.
- **J2 Review dei passi V1-V7.** In un turno rivedi TUTTI i passi del @developer non ancora rivisti: ricompila, prova dedicata, confronto `misura_pi` prima/dopo, chiave spenta = `gara` IDENTICO. Una riga per passo in `REVIEW_V49.md` (POSITIVA / NEGATIVA con il motivo).
- **J3 Il core RetroPie da' lo stesso gioco (U2-PARI).** Prova nuova `test/prova_core_pari.cpp`: stessi tasti registrati, motore diretto e core libretro (`retro_run`): immagine e replay devono coincidere su 2 livelli e `gara`. La registra in ctest il @developer (CMakeLists.txt) nel suo turno successivo. Se non coincidono, elenco delle differenze in `REVIEW_V49.md`, senza correggere il core.
- **J4 Piattaforme dal Mac.** Compila anche il core RetroPie: `cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` e `cmake --build UFFICIO/Officina/build_libretro`; esito in `REVIEW_V49.md`. Il Pi lo prova GitHub (il browser non piu', Andrea 18/12): scrivi "Pi: provato da GitHub" e passa oltre. Non modificare `../pi/` ne' `.github/`.

### @grafico (Andrea 17/12: "la parte grafica degli oggetti puo' essere migliorata")
- **G1 Inventario (una volta, sola lettura).** Andrea sta controllando gli asset. Scrivi `UFFICIO/out/grafico/REVIEW_V49.md`: tabella livello x oggetto (`obj_*.png` in `GRAFICA/scenari/<livello>/oggetti/` e `GRAFICA/scenari/comuni/oggetti/`) con dimensioni, se ha il suo `.sglraw`, e quali PNG sono identici byte per byte fra livelli (oggi: albero lv_01 = lv_02, voluto da Andrea; bidone lv_05 = lv_06). Gli stessi nomi in livelli diversi sono voluti: ogni livello ha la sua versione dell'oggetto. Elenca a parte le copie di riserva (`_bk`, `_og`). Non rinominare, non spostare, non cancellare nulla in `GRAFICA/`.
- **G2 Proposte di grafica alternativa, un oggetto per turno.** Per gli oggetti che si ripetono in tutti i livelli (albero, cespuglio, ciuffo, edificio basso/medio/alto, bidone) disegna **una** variante per livello, stesse dimensioni, palette e stile del livello (DIREZIONE_ARTISTICA.md, palette piccola e dithering), in `UFFICIO/Dipartimento Grafico/proposte_v49/<livello>/obj_<nome>_alt.png`, piu' un foglio di confronto originale/variante `proposte_v49/confronto_<nome>.png`. Sono proposte: NON vanno in `GRAFICA/` e non si convertono in `.sglraw`. Andrea sceglie e le copia lui. **I cartelloni sponsor non si toccano** (Andrea 17/12): ne' disegni, ne' posizione. Auto e personaggi li disegna solo Andrea: non proporli.
- **G3 Ottimizzazioni (sola lettura).** In `REVIEW_V49.md`: PNG piu' grandi del necessario (bordi vuoti, colori fuori palette), PNG presenti ma mai usati dal catalogo, `.sglraw` senza PNG. Solo elenco con la proposta, nessuna modifica.
- **G5 Livelli belli da attraversare: [-] TOLTO (Andrea 18/12).** Niente piu' proposte di oggetti da mettere nei livelli.
- **G2 esito (Andrea 18/12).** I **palazzi** (`obj_edificio_basso/medio/alto_alt.png`, 6 livelli) piacciono e si tengono; Claude li ha gia' sistemati (1 px trasparente per lato come gli originali, lv_04 piu' scuro da notte). Non ridisegnarli. Le varianti di albero, cespuglio, ciuffo e bidone restano in `proposte_v49/` come proposte; Andrea ha chiesto altre prove (G6). Tolti solo gli oggetti in piu' nei livelli (V9/G5).
- **G6 Altre prove grafiche, un oggetto per turno.** Nuova variante per livello di albero, cespuglio, ciuffo e bidone (dove il livello ha l'oggetto), con un'idea diversa dalla prima (la prima resta in `proposte_v49/<livello>/`): piu' vicina al tema del livello in `DIREZIONE_ARTISTICA.md`, stesse dimensioni dell'originale, base appoggiata all'ultima riga (niente oggetti che galleggiano), palette piccola e dithering. In `UFFICIO/Dipartimento Grafico/proposte_v49/prove_2/<livello>/obj_<nome>_alt.png` + `proposte_v49/prove_2/confronto_<nome>.png`. Sono proposte: NON in `GRAFICA/`, niente `.sglraw`, niente `livello.json`. **Cartelloni sponsor, auto e personaggi non si toccano** (li disegna solo Andrea).
- **G4 Conversione.** Quando Andrea cambia un PNG in `GRAFICA/`: `converti_oggetti_raw.py`. Finiti G1-G3 e G5 e senza PNG nuovi: una riga nel diario e ti fermi.

### @capo
- Una riga di registro solo quando un passo cambia stato o un gate viene eseguito. Se nulla e' cambiato: una riga nel diario e basta.

| Chi tocca adesso | (Claude 17/12) @developer V1, poi V8, poi V2-V6 e V7 (V9 tolto 18/12) · @developer-junior J1 poi J2 su ogni passo · @grafico G6 (altre prove grafiche, Andrea 18/12), poi G4 · @capo una riga solo quando cambia qualcosa |
|---|---|
| Stato | [~] | (Andrea 17/12) |

---

## RIEPILOGO CORRENTE — tenuto da Andrea/Claude, un solo blocco
Stato (17/12, Claude con Andrea): unico blocco aperto **V49** [~] (rivali con carattere, pausa e menu, gioco, tempi, resa; piattaforme Mac, Pi, browser provate da GitHub). **V48 [x]** chiuso da Andrea il 17/12. V47 [-] sostituito, il suo lavoro resta. Base legacy 08/11 e milestone "legacy 18/11" (guida, auto, voce dello sterzo) bloccate: si AGGIUNGE dietro una chiave, non si ritocca (ANDREA_REVIEW.md). ctest -j1 30/30 (17/12).
Tocca a (Claude 17/12): @developer V1 (pausa_menu), V8 (foto dei passaggi), poi V2-V6 e V7 (V9 tolto 18/12) · @developer-junior J1 ogni giorno, J2 su ogni passo, poi J3 e J4 · @grafico G6 (altre prove grafiche; palazzi G2 tenuti, G5 tolto), poi G4 · @capo una riga solo quando cambia qualcosa. Lo storico dei vecchi "Tocca a" e' in `UFFICIO/archivio_per_claude/RICHIESTA_TOCCA_A_FINO_08NOV.md` (non leggerlo).
