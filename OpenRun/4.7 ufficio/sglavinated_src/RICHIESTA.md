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

| Chi tocca adesso | (Claude 20/12) nessuno: V49 chiuso. Si lavora sul BLOCCO V51 qui sotto. |
|---|---|
| Stato | [x] | (Claude 20/12, chiesto da Andrea: V1-V8 fatti e review POSITIVE, J1-J4 fatti, ctest 36/36, G6 fatto; V9 e G5 tolti. Le chiavi rimaste spente aspettano Andrea, vedi V51 U6) |

## BLOCCO V51 — il gioco intero: giro completo, resa sul Pi, coerenza fra livelli e uscite @developer @developer-junior @grafico @capo

**Andrea 20/12:** "aggiorna i compiti degli agenti per il futuro", "piu' sul gioco nel complesso". V49 e' chiuso (lista completa, review POSITIVE). Ora si guarda il gioco **tutto insieme**: dal menu all'HIGH SCORES, su tutti i 6 livelli, sulle tre uscite, con tutto quello che e' entrato a dicembre. (Il nome "V50" e' gia' usato dal commit di Claude 08cb5d9 del 18/12: questo blocco e' V51.)

**Cosa e' entrato questa settimana (Claude con Andrea, PR #176-#185, tutte nel main, approvate da Andrea: NON si ritoccano, si misurano):**
- Personaggi piu' rari (Gianni nell'angolo, Gesu' nell'ovale), UFO che rapisce uno del pubblico vero (`ufo_rapisce`, solo se c'e' un gruppo davanti; raro e a sorpresa), contagiri pulito (#176).
- Urti invisibili: `game/auto_visibili.cpp` ridisegna le auto coperte dallo show; rivali dopo i bivi con `progressoTappa`; segnalini/UFO tagliati in galleria; agli incroci i rivali vedono l'auto di traverso, max 2 rivali in incidente insieme (#177, #178). Da 24 a 8 urti invisibili su ~240.
- Nuove pose dell'auto e font HUD di Andrea convertiti (#180). Cartelloni sponsor: `runner/sponsor_loader.cpp` legge anche i PNG con i colori giusti (#181).
- Palazzi con profondita' (`palazzi_profondi`: fianco del palazzo, luce secondo l'angolo di vista) e traffico coi colori del livello (`traffico_colori`, variante da hash di posizione: replay identico) (#182, #183).
- **lv_03_foglie di notte come via Monsignor Nogara (Udine)** (#184, #185): blocchi `"notte"` e `"viale"` nel suo `livello.json` (`game/notte.cpp`, `game/viale.cpp`, `render/notte.cpp`): spartitraffico con alberi e lampioni, carreggiata opposta coi fari, siepi basse miste, case con fianco piatto, distributore, capannone, castello di Udine nello skyline, rotatorie vere (`Road::impostaSpostamenti`, isola = ostacolo vero), strada di traverso dentro la rotatoria, fari e pozze di luce a 3 fasce con dither 2x2 (Andrea: le sfumature lisce sono "troppo moderne"). Togliere i due blocchi = vecchio lv_03. Sprite `obj_viale_*` disegnati da Claude (`TOOLS/disegna_viale_nogara.py`): Andrea puo' ridisegnarli.

**Regole del blocco (valgono per ogni passo, ANDREA_REVIEW.md ha la precedenza):**
1. **Additivo.** Novita' in file o funzioni nuove dietro una chiave nuova di `motore_nuovo/dati/config.json`; chiave spenta = stessi pixel e `gara` IDENTICO. Base legacy 08/11, legacy 18/11 e il lavoro di dicembre qui sopra non si rifanno ne' si tolgono.
2. **Solo 60 Hz.** Niente lavoro o prove a 50 Hz (il codice dell'opzione resta).
3. **Resa.** Pi 400 <= 12 ms per frame. Ogni passo di codice: `misura_pi` prima e dopo, tetto p99 +0,10 ms su ogni livello e su `gara`. Nessuna allocazione nel ciclo di gioco. Si alleggerisce solo con pixel e replay identici.
4. **Non si toccano:** HUD; `drawPlayerCar`, pose e auto del giocatore (D20); paletti (chiusi); cartelloni sponsor e `sponsor_loader` (solo Andrea); auto e personaggi si disegnano solo da Andrea; tracciati e tempi di tappa; `../pi/` e `.github/`.
5. **Niente script nuovi di controllo o di guardia, niente test ctest nuovi per ritocchi grafici, niente cartelle o documenti nuovi.** Prove e foto solo in `UFFICIO/Officina/Test area/v51_<passo>/`. Le prove una tantum restano modi di `prova_gate` o file in Test area.
6. **`config.json` e i `livello.json` del repo non si cambiano per provare.** Per accendere o spegnere una chiave si usa una copia dei dati in Test area (come i modi `carattere_gara` e `tempi`), mai il file del repo.
7. Nessuno aspetta l'ok di Andrea: una domanda va in ANDREA_REVIEW.md con un DEFAULT, e si prosegue.

**Il gioco oggi, in una riga per parte (per orientarsi):** avvio dal logo con PRESS START e copyright (niente LOADING) -> menu col logo di Andrea (`menu_decorato`) e demo -> START RACE (5 tappe con bivi, 4 percorsi SS/SD/DS/DD) o SINGLE RACE -> partenza 3-2-1 -> gara (traffico coi colori del livello, rivali con effetti e scia, incroci col pubblico, ponti cinema, citta' viva, fondi variabili, camera mobile, personaggi e UFO) -> arrivo e premiazione -> classifica -> nome -> HIGH SCORES. Livelli: lv_01 neon, lv_02 atomico, lv_03 foglie (notte, viale Nogara), lv_04 cromo, lv_05 spray (galleria), lv_06 desktop. Chiavi **spente** in attesa di Andrea: `pausa_menu`, `carattere_rivali`, `curva_pulita`, `guida_leggibile`, `cielo_musica`, `menu_radio`, `jingle_radio` (Andrea 18/12: no), `fondi_lastricato`, `fondi_guado`.

**Misura di riferimento (Claude 20/12, Linux x86, main af2fba1 dopo la PR #185, `misura_pi` 5 s, ms per frame):**

| pista | update | render | crt | media | p99 | max |
|---|---|---|---|---|---|---|
| lv_01_neon | 0,05 | 0,35 | 0,21 | 0,62 | 1,19 | 3,11 |
| lv_02_atomico | 0,04 | 0,32 | 0,19 | 0,55 | 0,79 | 1,46 |
| lv_03_foglie | 0,05 | **0,69** | 0,20 | 0,94 | 1,11 | 1,19 |
| lv_04_cromo | 0,05 | 0,44 | 0,20 | 0,69 | 1,00 | 1,08 |
| lv_05_spray | 0,06 | 0,35 | 0,20 | 0,61 | 0,74 | 0,80 |
| lv_06_desktop | 0,05 | 0,33 | 0,20 | 0,58 | 0,66 | 0,67 |
| gara_a_tappe | 0,04 | 0,37 | 0,20 | 0,61 | 0,72 | 1,89 |

Il render di lv_03 (notte + viale) costa il doppio degli altri livelli. Sul Pi 400 conta 4-5 volte di piu': c'e' margine, ma e' il primo posto da guardare. Quando Andrea porta `misure_pi400/<data>/riepilogo.txt` dal Pi, si lavora su quei numeri prima di tutto il resto.

### @developer (un passo per turno, in quest'ordine)
**ADESSO (Andrea 21/12): U4, gli urti invisibili in curva.** U1 e U2 fatti. **U3 e' CHIUSO [x]**: stessi pixel, ma il guadagno e' piccolo (circa 0,05 ms a frame su lv_03, misurato sul server col viale intero) dopo una ventina di giri. Attenzione: il merge 4b22673c aveva tolto `preparaViale()` da game.cpp e lv_03 era senza lampioni, alberi e rotatorie; rimesso da Claude il 21/12. Dopo un conflitto di merge si riguarda sempre il livello a schermo. Non si riapre senza i numeri del Pi portati da Andrea. Ordine: U4a, U4b, poi U5, U6, U7.
- **U1 Giro completo del gioco di oggi.** Con `config.json` com'e' sul main: `soak` sui 6 livelli e `gara` sui 4 percorsi. Cerca: crash, frame sopra 16,7 ms, replay non identico, rivali o traffico che spariscono, schermate che si bloccano fra menu, gara, risultati, nome e HIGH SCORES. **Fine:** in ULTIMO_TURNO una riga per livello (frame peggiore, funzione, esito). Un errore trovato: correzione piccola nel codice nuovo di dicembre (mai legacy), con `misura_pi` prima/dopo; se tocca il lavoro di dicembre in modo visibile, solo elenco e una riga in `PER_CLAUDE.md`.
- **U2 Quanto costa ogni novita' di dicembre.** `misura_pi` con ciascuna chiave accesa e spenta, una alla volta, su copia dei dati: `palazzi_profondi`, `traffico_colori`, `camera_mobile`, `fondi_variabili`, `citta_viva`, `ponti_cinema`, `uscita_ponte`, `effetti_rivali`, `scia_visibile`, `personaggi_fumetti`, `ufo_rapisce`, `coda_traffico`, `pubblico_incroci`; per lv_03 anche senza i blocchi `notte` e `viale` (copia del `livello.json`). **Fine:** tabella chiave x livello (differenza p99) in ULTIMO_TURNO.
- **[x] CHIUSO 21/12 — U3 Alleggerire la novita' piu' cara, una funzione per turno.** Parti da quella che U2 indica (oggi probabilmente `applicaNotte` / `disegnaFondoViale` in lv_03, o il fianco dei palazzi in `drawSprites`). Solo righe intere, niente lavoro dove non cambia nulla, tabelle precalcolate al caricamento. **Fine:** stessi pixel (hash del framebuffer uguale su 1000 frame) e `gara` IDENTICO, p99 piu' basso, numeri prima/dopo in ULTIMO_TURNO. Si ripete finche' ogni livello ha render <= 0,45 ms sul Mac/Linux o finche' Andrea porta i numeri del Pi.
- **U4 Urti invisibili, soprattutto in curva (Andrea 21/12: "appaiono ancora durante il percorso, specialmente nelle curve").** Misura di Claude col programma nuovo `misura_urti` (`motore_nuovo/test/misura_urti.cpp`, guida automatica imprecisa, 40 gare):

  | cosa succede | in curva | sul dritto |
  |---|---|---|
  | ciglio o testacoda (nessuna auto vicina) | 119 | 2 |
  | urto con traffico o rivale | 42 | 41 |
  | errore fra l'auto disegnata e dove l'urto la crede (mediana) | 25-31 px | 4-14 px |
  | botta senza che le carrozzerie si tocchino a schermo | 4 | 0 |

  Quindi due cause, due passi. Guida, velocita' e punti di contatto del ciglio non cambiano.
  - **U4a Ciglio e testacoda non devono sembrare un urto con un'auto. Chiave nuova `urti_leggibili`.** Oggi `Game::toccaCiglio()`, lo schianto di centrifuga e il testacoda (`game.cpp`) suonano `mixer_.suonaUrto(...)`, il suono della botta con un'altra auto: in curva si sente e si vede una botta e non c'e' niente. Accesa: per questi casi niente `suonaUrto` e niente scossa da urto (`urtoEffettoS_`). **Nessun suono nuovo (Andrea 21/12: "non usare nuovi suoni oltre ai miei")**: resta solo quello che il gioco suona gia' da se' (gomme, motore, musica). Il rallentamento, il rimbalzo e l'incidente al secondo tocco restano uguali. `suonaUrto` resta solo dove si colpisce davvero qualcosa. **Fine:** posizione, velocita' e tempi della gara uguali a chiave accesa e spenta (`gara`, 4 percorsi).
  - **U4b Il contatto dove l'auto si vede. Chiave nuova `urti_a_schermo`.** L'urto confronta `worldX` con `player_.x`, ma a schermo l'auto del giocatore sta a `160 + 0,035 * x` (`autoSchermoX_`) e l'altra auto a `projs_[k].screenX + proj * worldX` (`Renderer::drawSprites`), che in curva si sposta con la strada. Scrivi in un file nuovo `game/urti_schermo.cpp` **una sola funzione** che, data un'auto di `sprites_`, ritorna il `dx` corretto (distanza a schermo divisa per i pixel per unita' a quella profondita'); la posizione del centro strada si calcola da `road_` nell'update, non dal renderer dell'ultimo fotogramma, cosi' il replay resta identico. Usala nei punti che decidono il contatto con traffico e rivali: il blocco "Auto solide", `collisioneRivaleVicino()`, la ricerca dell'auto piu' vicina e il blocco "Fianco a fianco". Attenzione: quel blocco riporta `player_.x` accanto a `s.worldX`, quindi va convertito anche li', senza scatti dell'auto. Traffico e rivali che si scansano restano come sono. **Fine:** `misura_urti 10` a chiave accesa con "senza contatto" = 0 ed errore in curva <= 14 px, senza far passare le auto una dentro l'altra (urti con traffico e rivali non sotto la meta' di oggi).
  - **Prove per tutti e due:** compila con `cmake --build UFFICIO/Officina/build --target misura_urti`, lancia `./UFFICIO/Officina/build/misura_urti 10` (con `10 1` una riga per urto; dura circa un minuto). Chiave spenta = `gara` IDENTICO e stessi numeri di oggi. Le chiavi restano **spente** nel `config.json` del repo; per provarle si usa una copia dei dati (regola 6). Prima/dopo in ULTIMO_TURNO. Quando la review del junior e' POSITIVA, una riga in ANDREA_REVIEW.md: Andrea le prova sul Mac e decide se accenderle. Posizione e frequenza di personaggi e UFO non si cambiano.
- **U5 Rotatorie e viale di lv_03 con rivali e traffico.** In 3 gare che passano da lv_03: rivali e traffico attorno all'isola (strada spostata da `impostaSpostamenti`), sulla strada di traverso e sulla carreggiata opposta. Cerca auto disegnate sopra l'isola, auto che spariscono o saltano, rivali in incidente ripetuto, urti con l'isola non visibili. **Fine:** numeri e frame in ULTIMO_TURNO; un errore chiaro si corregge in `game/viale.cpp` con lv_01/02/04/05/06 identici.
- **U6 Schede delle chiavi spente, per Andrea.** Per ogni chiave spenta (elenco sopra, tranne `jingle_radio`): 2-4 foto accesa/spenta nello stesso punto in `Test area/v51_chiavi/<chiave>/`, `misura_pi` accesa/spenta, `gara` IDENTICO a chiave spenta. **Fine:** una riga per chiave in ULTIMO_TURNO (cosa fa, costo, dove guardare). Non accendere nessuna chiave nel `config.json` del repo: decide Andrea.
- **U7 Poi, sempre disponibile:** `misura_pi` su tutti i livelli dopo ogni commit di Andrea o Claude che tocca `src/` o `dati/`, e confronto con la tabella di riferimento qui sopra; se un p99 sale di piu' di 0,10 ms, una riga in `PER_CLAUDE.md` con commit e livello.

### @developer-junior
- **UJ1 ctest completo ogni giorno.** Primo turno della giornata: `sh UFFICIO/Officina/TOOL/run_tests.sh` (ctest -j1, oggi 36/36). `salvataggi/giocatore.json` cambiato dai test e' normale, non toccarlo. Una riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` con data, HEAD, risultato e test rossi.
- **UJ2 Review dei passi U1-U7.** In un solo turno tutti i passi del @developer non ancora rivisti: ricompila, prova dedicata, `misura_pi` prima/dopo, chiave spenta = `gara` IDENTICO, per U3 hash del framebuffer uguale. Una riga per passo in `REVIEW_V51.md` (POSITIVA / NEGATIVA con il motivo).
- **[x] FATTO 21/12 (Claude: lv_03, lv_04, lv_05, lv_06 immagine e audio IDENTICI) — UJ3 Il core RetroPie su tutti i livelli.** `prova_core_pari` oggi prova `gara`, lv_01 e lv_02. Aggiungi un argomento opzionale con il nome del livello (senza argomento = identico a oggi, il ctest non cambia) e lancialo a mano su lv_03, lv_04, lv_05, lv_06. **Fine:** esito per livello in `REVIEW_V51.md`; differenze solo elencate, il core non si corregge. Il permesso per `prova_core_pari` ora c'e': rilancialo sui 6 livelli solo dopo U4a e U4b.
- **UJ2 per U4a e U4b (Andrea 21/12, viene prima del resto).** `misura_urti 10` a chiave spenta (uguale a oggi) e accesa, `gara` IDENTICO a chiave spenta, `prova_core_pari` sui 6 livelli. Una riga con i numeri in `REVIEW_V51.md`.
- **UJ4 Tempi del giro intero dopo dicembre.** Modo `tempi` di `prova_gate` (3 stili: pulito, medio, disordinato) sui 4 percorsi, con le rotatorie di lv_03 e il traffico di oggi. **Fine:** margine a ogni checkpoint in `REVIEW_V51.md`, e se un percorso va in TIME UP, quale tappa. Serve ad Andrea per `tempo_extra_fattore` (V3 del 18/12 proponeva 0,9; oggi 0,8): non cambiarlo.
- **UJ5 Piattaforme dal Mac.** Build del core RetroPie (`cmake -S motore_nuovo -B UFFICIO/Officina/build_libretro -DBUILD_LIBRETRO=ON` e `cmake --build UFFICIO/Officina/build_libretro`), esito in `REVIEW_V51.md`. Il Pi lo prova GitHub ("Pi: provato da GitHub"). Non modificare `../pi/` ne' `.github/`.

### @grafico
- **UG1 Inventario delle grafiche di dicembre (sola lettura).** In `UFFICIO/out/grafico/REVIEW_V51.md`: `obj_viale_*` di lv_03, palazzi `_alt` gia' in gioco, pose dell'auto e font HUD nuovi di Andrea, sprite personaggi e UFO. Per ognuno: dimensioni, numero di colori, `.sglraw` presente e aggiornato (data PNG <= data raw), voce nel catalogo. Non rinominare, spostare o cancellare nulla in `GRAFICA/`.
- **UG2 Coerenza dei 6 livelli (sola lettura).** Usa le foto di U6/U1 o fai `prova_gate ... screenshot` sui 6 livelli. Confronta con `DIREZIONE_ARTISTICA.md`: per ogni livello, cosa stona (colori fuori palette, oggetti senza dithering, scala sbagliata, lv_03 di notte rispetto agli altri). Solo elenco con la proposta, una riga per punto. Niente oggetti nuovi nei livelli.
- **UG3 Conversione, quando Andrea cambia un PNG.** Oggetti: `converti_oggetti_raw.py`. Sponsor: `converti_sponsor_raw.py`. Pose dell'auto: `converti_pose_auto.py` (convertire i PNG di Andrea e' permesso: non si ridisegna, si converte). Personaggi/UFO: `converti_personaggi.py`, `converti_ufo.py`. Un PNG senza convertitore (per esempio `GRAFICA/ui/font/varianteB/font.png`): una riga in `PER_CLAUDE.md`. Senza PNG nuovi: una riga nel diario e ti fermi.
- Le prove G2/G6 di V49 restano proposte: non metterle in `GRAFICA/` e non farne di nuove se Andrea non le chiede.

### @capo
- Una riga di registro solo quando un passo cambia stato o un gate viene eseguito; se nulla e' cambiato, una riga nel diario e basta.
- Finito U6: una domanda D21 in ANDREA_REVIEW.md, "quali chiavi spente accendere?", con le righe di U6 e DEFAULT = tutte spente. Finito UJ4: domanda D22 su `tempo_extra_fattore` con i margini, DEFAULT = 0,8.

| Chi tocca adesso | (Claude 21/12) @developer **U4a, U4b**, poi U5, U6, U7 sempre · @developer-junior UJ1 ogni giorno, UJ2 su U4a e U4b appena pronti · @grafico UG3 quando Andrea cambia un PNG · @capo una riga solo quando cambia qualcosa, D21/D22 quando pronte |
|---|---|
| Stato | [x] | (Claude 29/12: lista finita, il lavoro prosegue in V52) |

---

## BLOCCO V52 — scontri fra rivali e render piu' veloce @developer @developer-junior @capo

**Andrea 29/12:** "controlla i next step per gli agenti che sono attivi, non sembrano fare molto, possono controllare gli scontri tra altri opponenti, e ottimizzazione velocita di render". V51 e' chiuso: la lista era finita e i turni dicevano solo "nessun passo dovuto". Qui ogni passo cambia codice o produce un numero nuovo.

**Regole del blocco (ANDREA_REVIEW.md ha la precedenza):**
1. **Un passo per turno, in ordine. Un passo e' tuo finche' non e' [fatto] nel tuo RIASSUNTO:** se il turno finisce a meta', scrivi li' dove riprendere. Nessun passo aspetta un altro ruolo o Andrea: se la review manca, vai al passo dopo.
2. **Novita' di gioco dietro una chiave** di `config.json`, spenta nel repo; chiave spenta = `gara` IDENTICO. **Render: niente chiave, stessi pixel**, provati con l'impronta di `misura_pi` (regola 4).
3. Non si toccano: HUD, `drawPlayerCar` e pose (D20), paletti, sponsor, tracciati, tempi, `../pi/`, `.github/`, suoni (nessuno nuovo). Solo 60 Hz. Nessuna allocazione nel ciclo di gioco. Niente test ctest nuovi, niente script nuovi.
4. **Come si misura il render.** `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v52_<passo>" 10`, tre volte prima e tre dopo, mai mentre gira `run_tests.sh`. Si confronta la colonna `render` (media) piu' bassa delle tre: il p99 sul Mac balla di alcuni ms quando il Mac e' occupato e non dice niente. L'ultima colonna, `impronta`, e' un numero che riassume tutti i fotogrammi: a parita' di secondi deve restare uguale, altrimenti i pixel sono cambiati.
5. **Una modifica di render resta solo se la media scende di almeno il 3% su un livello e non sale altrove.** Se no si rimette il codice com'era e si scrive in ULTIMO_TURNO cosa non ha funzionato, cosi' nessuno la riprova. Niente ritocchi da "una divisione in meno" e niente commenti lunghi nel codice: due righe bastano.
6. Prove e foto solo in `UFFICIO/Officina/Test area/v52_<passo>/`.

**Numeri di partenza (Claude 29/12, Linux x86, main 890f70a7):**

| pista | update | render | impronta (10 s, solo sullo stesso computer) |
|---|---|---|---|
| lv_01_neon | 0,04 | 0,27 | 32101d7e |
| lv_02_atomico | 0,04 | 0,26 | b232d465 |
| lv_03_foglie | 0,04 | **0,49** | 811b6d5e |
| lv_04_cromo | 0,04 | 0,31 | eecc9a63 |
| lv_05_spray | 0,04 | **0,37** | 34bf8852 |
| lv_06_desktop | 0,04 | 0,30 | e4bffa38 |
| gara_a_tappe | 0,04 | 0,32 | 1c3db925 |

Sul Mac i valori sono diversi: il primo turno di R1 rifa' la tabella li' e usa quella. Dove va il tempo (profilo su 8 s, in istruzioni di tutto il programma): `drawSprite` 25% su lv_03, 18% su lv_05, 15% su lv_01; `applicaNotte` 7-9% su lv_03; `drawSegmentTrapezoid` 4-6%; `drawSkyline` 3-4%; `drawFiancoPalazzo` 3% su lv_05. `crtSbava` e' la voce piu' grossa (33-45%) ma `misura_pi` la conta sempre, mentre nel gioco gira solo col filtro CRT acceso, e di base e' spento.

**Scontri fra rivali prima di S1 (chiave spenta, 40 gare):** si affiancavano senza alcun effetto e in 350 fotogrammi quello dietro tornava indietro di colpo, fino a 167 unita'. Risolto con S1 e S2.

### @developer
- **S1 e S2 [fatto] (Claude 29/12, chiesto da Andrea).** `game/urti_tra_rivali.cpp`, chiave `urti_tra_rivali`, **accesa** in `config.json`. Botta di fianco e tamponata leggera, solo scintille e senza fumo, circa una a gara (Andrea 29/12: "non enfatizzare troppo"), nessun KO, `r.urti` non si tocca; chi e' troppo vicino in fila alza il piede e non torna piu' indietro; al bivio conta il ramo. `misura_urti 10 0 0 0 1 1`: 0 una dentro l'altra in vista (2 fuori vista, 12 fotogrammi), 0 salti indietro, 112 incidenti. **Danni a tempo e fuori strada al 50% [fatto] (Claude 29/12):** `game/danno_a_tempo.cpp` e `fuori_strada_punta`, regole in `REGOLE_AUTO_GIOCATORE.md`: non cambiare durate e percentuali. Da qui non si rifa': la verifica dei casi rari e' in S4. Attenzione: `aggiornaRivali()` muove i rivali uno alla volta e in un frame si fanno ~400 unita', quindi le distanze fra due rivali si leggono con `davantiDi()`, non per differenza.
- **S3 [fatto] (Claude 29/12, chiesto da Andrea).** `urti_a_schermo` e `urti_leggibili` **accese** in `config.json`. Causa del raddoppio: la spinta di fianco divideva per 0,035 invece che per tutto lo spostamento a schermo (quasi 5 volte troppo), e 240 unita' contate dove le auto si vedono lasciavano meno strada libera di prima (ora `URTO_LARGHEZZA_VISTA` 180). `misura_urti 4 0 1 1`: 0 senza contatto, traffico 27 in 16 gare (22 a chiave spenta). Contatti nuovi sempre con `Game::dxUrto`. Rotatorie: regole in `REGOLE_AUTO_GIOCATORE.md`, non cambiare i valori.
- **R1 `drawSprite`: non passare sui pixel vuoti.** Al caricamento dello sprite calcola, per ogni riga, la prima e l'ultima colonna piena; nel disegno si parte e ci si ferma li'. Attenzione allo specchio e alla ricerca del texel pieno quando lo sprite e' rimpicciolito: la riga da considerare e' l'unione delle righe sorgente [ty0, ty1). **Fine:** regole 4 e 5.
- **R2 `drawSprite`: sprite coperti o minuscoli.** Conta (solo in una prova, non nel gioco) quanti pixel di sprite vengono poi coperti da altri e quanti sprite sono alti 1-2 pixel. Se i coperti sono piu' di un quarto, salta gli sprite del tutto nascosti dietro un palazzo vicino. Se sono pochi, scrivi il numero e chiudi il passo.
- **R3 `applicaNotte` su lv_03.** Le righe o i tratti fuori da ogni luce sono tutti uguali: una tabella per colore invece del conto pixel per pixel, e niente lavoro dove la luce non arriva. **Fine:** regole 4 e 5, e lv_03 riguardato a schermo (`prova_gate ... screenshot`).
- **R4 `drawFiancoPalazzo` e `drawSegmentTrapezoid`**, uno per turno. **Fine:** regole 4 e 5.
- **R5 `crtSbava`** (serve a chi gioca col filtro CRT): i canali rosso e blu si possono sommare insieme in un solo intero a 32 bit, senza cambiare un pixel. Qui il controllo e' un confronto fra vecchia e nuova funzione su un fotogramma, perche' l'impronta non comprende il filtro.
- **R6 Poi, sempre disponibile:** il fotogramma piu' caro. Da `frame_ms.csv` prendi il livello col `render` medio piu' alto e i suoi 5 fotogrammi peggiori, guarda cosa c'e' a schermo in quel punto e alleggerisci la funzione che pesa li'. Quando tre tentativi di fila non passano la regola 5, il render e' chiuso: scrivilo in ULTIMO_TURNO e passa a **S4**.
- **S4 Casi rari degli scontri**, uno per turno, da provare con la chiave accesa e correggere se sbagliati (tre affiancati, sette insieme, contro il bordo, dietro a uno fermo e davanti al giocatore: gia' provati da Claude): rivale che tampona il traffico mentre un altro lo affianca; contatto in uscita dalle rotatorie di lv_03; contatto in galleria (lv_02, lv_05).

### @developer-junior
- **J1 Prove: solo quando serve.** `run_tests.sh` una volta dopo ogni commit nuovo che tocca `motore_nuovo/`. Senza commit nuovi non si rilancia: passa al passo dopo.
- **J2 Review** dei passi S e R non ancora rivisti: ricompila, rifai i numeri della "Fine", impronta uguale per i passi R, `gara` IDENTICO a chiave spenta per i passi S, `prova_core_pari` sui 6 livelli per S1 e S3. Una riga in `UFFICIO/out/developer-junior/REVIEW_V52.md`, con POSITIVA o NEGATIVA e il motivo.
- **J3 `misura_urti`, parte rivali, piu' ricca** (`motore_nuovo/test/misura_urti.cpp`, funzione `correRivali`). Un conto per turno: (a) causa di ogni incidente dei rivali: incrocio, curva, traffico, giocatore; (b) rivali che passano attraverso il traffico (|dz| < 400, |dx| < 200); (c) rivali che saltano di lato di piu' di 60 unita' in un fotogramma; (d) quante volte un rivale fermo resta fermo piu' di 5 s; (e) distacco fra primo e ultimo al traguardo. **Fine:** la tabella in REVIEW_V52.md. Un numero strano diventa una riga nel tuo RIASSUNTO, e il @developer lo prende in S4.
- **J4 Tempi di gara coi rivali.** `misura_urti 10 0 0 0 1` a chiave spenta e accesa: la classifica d'arrivo deve restare varia (nessun rivale vince piu' di meta' delle 40 gare). Se serve, aggiungi il conto in J3.
- **J5 Peggior fotogramma.** Nel riassunto di `misura_pi.cpp` aggiungi, per ogni pista, numero e tempo dei 3 fotogrammi col `render` piu' alto: serve a R6.

### @capo
- Scrivi solo quando un passo cambia stato. Il tuo compito a ogni giro: controllare che @developer e @developer-junior abbiano un passo non fatto, e indicarlo per nome in `STATI_PROPOSTI.md`. "In attesa di Andrea" non e' uno stato di questo blocco.
- Le domande per Andrea vanno in `STATI_PROPOSTI.md`, sezione "Decisioni per Andrea": in ANDREA_REVIEW.md le porta Claude. D21 e D22 ci sono gia' (default: chiavi spente, 0,8) e non fermano nessuno.

| Chi tocca adesso | (Claude 29/12) @developer R1-R6, poi S4 · @developer-junior **J3**, J5, poi J1 e J2 appena c'e' un passo nuovo, J4 · @capo una riga solo quando cambia qualcosa |
|---|---|
| Stato | [x] | (Claude 30/12: i passi rimasti, R1-R6 e S4, J3-J5, proseguono in V53) |

## BLOCCO V52-G — catalogo e conversioni @grafico

Lista corta, separata: quando e' finita Claude o Andrea chiude solo questo blocco. Nessun disegno nuovo, nessun PNG cambiato, spostato o cancellato: li ritocca Andrea.
- **G1 Catalogo.** Voci mancanti in `GRAFICA/CATALOGO_GRAFICO.json` (elenco in `REVIEW_V51.md`, UG1): un gruppo per turno, nell'ordine `obj_viale_*` di lv_03, `sprite/pubblico/` (compresi `rapito_*`), personaggi e UFO, edifici dei 6 livelli, pose dell'auto (solo la voce). **Fine:** `check_catalogo_grafico.py` exit 0.
- **G2 Colori fuori palette.** Un livello per turno: i PNG di `GRAFICA/scenari/<livello>/` e poi `comuni/` contro il loro `palette.json`. **Fine:** una riga per PNG fuori palette in `UFFICIO/out/grafico/REVIEW_V52.md` (file, colore, quanti pixel, colore di palette piu' vicino). Non correggere: Andrea sta ancora decidendo i colori.
- **G3 Conversione** quando Andrea cambia un PNG, coi convertitori di sempre (`converti_oggetti_raw.py`, `converti_sponsor_raw.py`, `converti_pose_auto.py`, `converti_personaggi.py`, `converti_ufo.py`, `png_a_raw.py` per il pubblico). Non lanciare `disegna_*.py`: riscrivono i disegni di Andrea. Il font HUD si converte con `motore_nuovo/strumenti_py/font_a_header.py` e poi si ricompila: lo fa @developer.

| Chi tocca adesso | (Claude 29/12) @grafico **G1**, poi G2; G3 se c'e' un PNG nuovo |
|---|---|
| Stato | [x] | (Claude 30/12: la grafica la fa Andrea a mano, conversioni comprese) |

---

## BLOCCO V53 — la corsa regge in tutti i casi (una settimana, da soli) @developer @developer-junior @capo

**Andrea 30/12:** "vorrei mettere appunto gli operatori per i prossimi cicli a controllare appunto il tragitto e piu' che altro appunto le modalita' di gara che funzionino bene e la modalita' della corsa, che sia il motore che funzioni effettivamente bene tra tutte le casistiche"; "lascio andare loro indipendentemente, magari per un ciclo di una settimana". Tutto quello che c'e' oggi e' **legacy 4.7 del 30/12** (`ANDREA_REVIEW.md`, sezione 2): qui sotto c'e' la sola parte aperta.

**Regole (ANDREA_REVIEW.md ha la precedenza):**
1. **Un passo per turno, in ordine.** Nessun passo aspetta un altro ruolo, Claude o Andrea. Un passo a meta' si riprende al turno dopo (scrivilo nel RIASSUNTO).
2. **Aperto:** solo i passi C, D, E, A qui sotto. **Chiuso:** sterzo, curve, fuori strada, peso delle auto, danni, bivi, tempi, tracciati, tutta la grafica, HUD, menu, audio, `drawPlayerCar` e pose, `../pi/`, `.github/`. Un difetto li' = una riga in `REVIEW_V53.md`, nessun ritocco.
3. **Novita' di gioco dietro una chiave nuova** di `config.json`, spenta nel repo. Chiave spenta = `misura_gara corsa 4` con gli stessi numeri di prima. Per provarla accesa non si tocca `config.json`: si aggiunge `+nome_chiave` in fondo a `misura_gara`.
4. **Dove si salva.** Prove, foto e csv: solo in `UFFICIO/Officina/Test area/v53/`, una cartella per tutto il blocco, che si riscrive. Nessun'altra cartella nuova, nemmeno una per passo. Il primo argomento di `misura_pi` e `prova_gate` e' sempre quella cartella fra virgolette, mai un numero. `misura_gara` e `misura_urti` non scrivono file. Testi: solo diario, RIASSUNTO, ULTIMO_TURNO e `REVIEW_V53.md`.
5. Niente test ctest nuovi, niente script nuovi, nessun suono nuovo, solo 60 Hz, nessuna allocazione nel ciclo di gioco.

**Lo strumento: `misura_gara`** gioca gare intere da sola e dice cosa non torna (guida completa nelle prime righe di `motore_nuovo/test/misura_gara.cpp`). Prima si compila: `cmake --build UFFICIO/Officina/build --target misura_gara`, poi si lancia con `./UFFICIO/Officina/build/misura_gara ...` (qui sotto scritto corto; lo stesso per `misura_urti` e `misura_pi`). `4` = semi da 1 a 4, `21-24` = solo quei quattro. Alla fine: `Anomalie: nessuna`, oppure nome, quante volte e primo caso da rifare.

**Numeri di partenza (Claude 30/12, main con le PR 246-250):**

| comando | risultato |
|---|---|
| `misura_gara corsa 4` | nessuna anomalia. Guida pulita: 16 arrivi su 16, tempo SS 109 s, SD 119, DS 117, DD 106, restano almeno 21 s |
| `misura_gara singola 4` | nessuna anomalia. Guida pulita: arrivo in tutti e 6 i livelli, restano almeno 10 s |
| `misura_gara rivali 13-60` | 192 gare: 0 spariti, 0 comparsi di colpo, 0 rimasti indietro. Secondi per tappa col giocatore / altrove: lv_02 40,5 / 40,0 · lv_03 39,0 / 38,8 · lv_04 35,8 / 38,5 · lv_06 36,0 / 38,8 |
| `misura_gara fianco 9-24` | 803 prove: colpo nell'80%, mancate 17%, attraversate 27. Peggio: in curva 67%, di lato 650 68%, a meta' velocita' 75% |
| `misura_gara rientro 5000` | si torna in strada in 0,6 s ovunque |
| `misura_gara seconda 4` | 16 su 16 uguali |
| `misura_urti 10 0 0 0 1 1` | 40 gare: 0 rivali uno dentro l'altro, 0 salti indietro, 131 incidenti |

### @developer-junior — controlli (C)
Un controllo per turno, sempre con **semi mai usati** (segna nel RIASSUNTO l'ultimo seme di ogni comando; si parte da 101). Risultato in `UFFICIO/out/developer-junior/REVIEW_V53.md`: una riga per controllo, riscritta, con data, comando, numeri, e sotto l'elenco "Da correggere" col primo caso copiato dal programma.
- **C1 I 4 percorsi:** `misura_gara corsa 101-104`. Atteso: nessuna anomalia; pulita, tasti e distratta arrivano sempre.
- **C2 Le 6 corse singole:** `misura_gara singola 101-104`. Stesso atteso.
- **C3 Concorrenti:** `misura_gara rivali 101-112`. Atteso: 0, 0, 0; su ogni tappa i tempi "con il giocatore" e "altrove" distano meno di 4 s.
- **C4 Gara dopo gara:** `misura_gara seconda 101-104`, poi `misura_gara rientro 7000`. Atteso: tutte uguali, 0 "non torna".
- **C5 Il giro del gioco:** `ctest --test-dir UFFICIO/Officina/build -R gate_ciclo`, poi lo stesso con `gate_demo` e con `gate_pausa`. Menu, gara, classifica, nome, di nuovo menu; demo; pausa.
- **C6 Botta di fianco:** `misura_gara fianco 101-108`. Atteso: colpo almeno nel 78%, attraversate sotto il 5%.
- **C7 RetroPie:** `sh UFFICIO/Officina/TOOL/prova_core_pari.sh <livello> "UFFICIO/Officina/Test area/v53"`, un livello per turno, sei in tutto.
- **C8 Conti che mancano in `misura_urti`** (parte rivali, funzione `correRivali`), uno per turno: rivali che attraversano il traffico (|dz| < 400, |dx| < 200); salti di lato oltre 60 unita' in un fotogramma; rivali fermi oltre 5 s; quale rivale vince (nessuno oltre meta' delle 40 gare).
- **C9 Review** di ogni passo D ed E finito: rifai i numeri della "Fine", scrivi POSITIVA o NEGATIVA e il motivo.
- **C10 Sempre disponibile:** da capo C1, C2, C3, C6 a giro, coi quattro semi dopo. In cima a `REVIEW_V53.md` tieni la riga `Controlli a vuoto di fila: N`: +1 se non esce niente di nuovo, torna a 0 appena esce qualcosa. Arrivati a 6 si rifa' un controllo solo dopo un passo D o E nuovo; se non c'e', una riga nel diario e il turno finisce li', senza consumare richieste.
- `run_tests.sh` una volta dopo ogni commit che tocca `motore_nuovo/`, non di piu'.

### @developer
- **D0 Prima di tutto, gli errori di "Da correggere"** in `REVIEW_V53.md`, uno per turno. Rifai il caso (`misura_gara ... <seme> <guida> 1` stampa ogni anomalia), trova la causa, correggi in poche righe. Si corregge solo un errore vero: blocco, numero non valido, tappa o ramo sbagliato, rivale che sparisce o salta, qualcosa che resta dalla gara prima, classifica diversa dall'HUD. Se per correggerlo serve cambiare un numero della parte chiusa, non farlo: scrivi la causa e lascialo a Claude. **Fine:** l'anomalia non esce piu' e `misura_gara corsa 4 pulita` da' gli stessi tempi di prima (1 s al massimo).
- **D1 e D2 Botta di fianco: FATTI (Claude 30/12, chiesto da Andrea). Non toccare `botta_piena` finche' Andrea non l'ha provata.** `bottaPiena()` e' stata riscritta: la versione a margini larghi colpiva prima del contatto e dava circa 8 urti a gara a chi guidava pulito (`misura_gara corsa 4 pulita`, colonna urti). L'obiettivo 88% non era raggiungibile: le prove "mancate" sono quasi tutte auto che non arrivano a toccarsi. Conta la riga "Solo le prove in cui le auto si toccano davvero" in fondo a `misura_gara fianco`, insieme a zero urti in piu' nella colonna `urti` di `misura_gara corsa`.
- **D3 Comportamento dei concorrenti.** Andrea: "le loro modalita' di guida adesso vanno molto bene, pero' appunto possono essere ottimizzate". Si tolgono i difetti, non si cambia stile, velocita' o difficolta'. Si parte solo dai numeri strani di C8 (traffico attraversato, salti di lato, fermi troppo a lungo), uno per turno, chiave `rivali_attenti`, file nuovo `game/rivali_attenti.cpp`. **Fine:** quel conto scende almeno della meta' e in `misura_gara rivali 13-24 +rivali_attenti` i secondi per tappa cambiano meno di 1 s. Se C8 non trova niente di strano, il passo e' chiuso.
- **E Motore piu' leggero, stessi pixel.** Si misura con `misura_pi "UFFICIO/Officina/Test area/v53" 10`, tre volte prima e tre dopo, colonna `render` piu' bassa delle tre; la colonna `impronta` deve restare uguale. Una modifica resta solo se la media scende almeno del 3% su un livello e non sale altrove; se no si rimette com'era e si scrive cosa non ha funzionato. Un passo per turno: **E1** `drawSprite`, per ogni riga dello sprite partire dalla prima colonna piena e fermarsi all'ultima (attenzione allo specchio e agli sprite rimpiccioliti: vale l'unione delle righe [ty0, ty1)); **E2** `applicaNotte` su lv_03, una tabella per colore dove la luce non arriva; **E3** `drawFiancoPalazzo`; **E4** `drawSegmentTrapezoid`; **E5** il livello col `render` piu' alto. Dopo tre tentativi di fila senza guadagno il motore e' chiuso: scrivilo e passa oltre.
- **A1 Facoltativo, per ultimo: una sola prova di animazione** (Andrea: "una casistica, ma che sia una, e che sia appunto si possa tornare indietro e che lavori appunto su una specifica area di animazione e non vada a intaccare altre aree"). L'auto del giocatore che perde il controllo e finisce fuori in una curva molto forte, presa troppo veloce. Chiave `perdita_controllo`, spenta; tutto in `game/perdita_controllo.cpp` piu' una riga di lettura e una di chiamata. Solo le pose che ci sono gia' (le disegna Andrea), solo come l'auto si vede: velocita', posizione, urti, danni e altre animazioni restano identici. Niente auto che si ferma e niente testacoda da fermo: quello di prima e' stato tolto apposta. **Fine:** `misura_gara corsa 4 +perdita_controllo` identica a chiave spenta, 4 foto in `Test area/v53/`, un paragrafo in ULTIMO_TURNO. Poi basta: decide Andrea.

### @capo
- Scrivi solo quando un passo cambia stato. A ogni giro controlla che i due developer abbiano un passo non fatto e indicalo per nome in `STATI_PROPOSTI.md`. Domande per Andrea nella sezione "Decisioni per Andrea" di quel file, sempre con un DEFAULT.
- **Quando fermarsi.** Se `REVIEW_V53.md` dice `Controlli a vuoto di fila: 6` o piu', "Da correggere" e' vuoto e il @developer ha chiuso D1, D2, D3 ed E: scrivi in `STATI_PROPOSTI.md` cosa e' pronto da provare e crea il file `FINITO` (e' l'unico file permesso alla radice). Il ciclo si ferma da solo invece di girare a vuoto; riparte con `V3 Aggiorna e riavvia`.

| Chi tocca adesso | (Claude 01/01) nessuno: V53 chiuso, lista completa. Si aspetta un blocco nuovo di Andrea. |
|---|---|
| Stato | [x] | (Claude 01/01) C1-C7 senza anomalie, C8 misurato (resta il traffico attraversato dai rivali: 38 casi in 40 gare, 13 in vista, due tentativi peggiorativi annullati); D1-D2 fatti il 30/12; D3 fatto, `rivali_attenti` accesa; E1-E4 provati senza guadagno, motore chiuso; A1 non fatto: serve toccare le pose, che sono bloccate. **D0 RISOLTO, non cercarlo ancora:** il `gate_t1` exit 14 del 31/12 (tempo di 65 milioni di secondi) non era un errore del codice ma un pezzo compilato vecchio, `urti_tra_rivali.cpp.o` fatto col `game.h` di prima della PR 268. Compilando da zero: ctest 36/36. |

---

## BLOCCO V54 — motore piu' leggero, tre lavori precisi @developer @developer-junior @capo

**Andrea 01/01:** "ok dai suggerimenti per agenti per ottimizzazione in base al tuo report per prossimo ciclo". La galleria, la voce piu' pesante, l'ha gia' fatta Claude: **non toccarla**. Qui sotto c'e' la sola parte aperta, in ordine di priorita'.

**Regole (ANDREA_REVIEW.md ha la precedenza):**
1. **Un passo per turno, in ordine.** Nessun passo aspetta un altro ruolo, Claude o Andrea.
2. **Aperto:** solo i passi P e C qui sotto. **Chiuso:** galleria, strada, guida, urti, bivi, tempi, tracciati, grafica, HUD, menu, audio, paletti, sponsor, `drawPlayerCar` e pose, `../pi/`, `.github/`. Un difetto li' = una riga in `REVIEW_V54.md`, nessun ritocco.
3. **P1 e P2 non cambiano un pixel:** niente chiave, colonna `impronta` uguale prima e dopo su tutte le piste. **P3 cambia il gioco:** chiave nuova di `config.json`, spenta.
4. **Dove si salva.** Prove e csv solo in `UFFICIO/Officina/Test area/v54/`, che si riscrive. Testi: solo diario, RIASSUNTO, ULTIMO_TURNO e `UFFICIO/out/developer-junior/REVIEW_V54.md`.
5. Niente test ctest nuovi, niente script nuovi, nessun suono nuovo, solo 60 Hz, nessuna allocazione nel ciclo di gioco.

**Come si misura.** `./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/v54" 60`. **Sempre 60 secondi, mai 10:** il ponte arriva dopo 18 s e la galleria dopo 27-40 s, quindi le prove di V53 a 10 s non li vedevano, ne' nei tempi ne' nell'`impronta`. In fondo a `misura.txt` c'e' il `render` diviso per scena: si guarda la riga della scena su cui si lavora, non la media della pista. Il computer fa oscillare i tempi anche del 20%: tieni due programmi compilati, prima e dopo, lanciali **alternati, 5 volte ciascuno**, e confronta la media piu' bassa di ognuno.

**Gia' provati senza guadagno, non rifarli:** `drawSprite` con prima e ultima colonna piena per riga; `applicaNotte` con cache piu' grande; `drawFiancoPalazzo` con puntatori spostati fuori dal ciclo; `drawSegmentTrapezoid` con le soglie del bivio spostate fuori dal ciclo; galleria con la mappa dei pixel nascosti (i nascosti sono meno di un terzo e la mappa costa quanto fa risparmiare). Spostare una moltiplicazione fuori da un ciclo non basta piu': serve fare meno lavoro.

### @developer
- **P1 (priorita' alta) Mare sotto il ponte.** `drawTerraSospesa` in `render/renderer.cpp`. Ogni fetta dipinge righe larghe tutto lo schermo e le fette lontane cadono sulle stesse righe: molte vengono dipinte piu' volte e resta solo l'ultima. In `drawRoad`, prima del ciclo, segna per ogni riga dello schermo quale fetta la dipinge per ultima (un array fisso di `Framebuffer::HEIGHT` numeri, stesse condizioni `entrambiSospesi` e stessi limiti `a0..a1`), poi ogni fetta salta le righe che non sono sue. **Fine:** `impronta` uguale su tutte le piste e riga `ponte e rampe` piu' bassa almeno del 30% su lv_01, lv_04 e lv_06. Claude l'ha provato il 01/01 su PC cloud: circa la meta' del tempo (da 0,6-0,7 a 0,3-0,4 ms) con la stessa `impronta`. Se il risultato e' molto minore, c'e' un errore nella scelta delle righe.
- **P2 (priorita' media) Copia dello schermo solo quando serve.** `Game::fotoPrimaDelloShow()` in `game/auto_visibili.cpp` copia tutto lo schermo a ogni fotogramma, anche senza Gianni, Gesu' o UFO in vista. Va fatta solo quando uno di loro sta per essere disegnato, con la stessa condizione che usano `disegnaUfo()` e `disegnaShowPersonaggi()`. **Fine:** `impronta` uguale e una prova con l'auto ferma oltre 3 s (arriva il personaggio) e una col passaggio dell'UFO identiche a prima. Il guadagno sul PC e' piccolo (circa 0,01 ms) e `misura_pi` non lo distingue: non serve la soglia, basta che la copia non avvenga.
- **P3 (separato, non e' velocita') Rivali che attraversano il traffico.** 38 casi in 40 gare, 13 in vista (`misura_urti 10 0 0 0 1 1`; primo caso: seme 1, percorso DD, fotogramma 5864, rivale 2). Due tentativi in V53 hanno peggiorato i conti e sono stati annullati: leggi nel diario il perche' prima di iniziare. Chiave nuova `rivali_schivano`, spenta, file nuovo `game/rivali_schivano.cpp`. **Fine:** con la chiave accesa i casi scendono almeno della meta', i salti di lato restano a 0 e in `misura_gara rivali 13-24 +rivali_schivano` i secondi per tappa cambiano meno di 1 s; con la chiave spenta tutto identico. Massimo due tentativi, poi si scrive cosa non ha funzionato e il passo e' chiuso.
- **Dopo P3 basta.** Sprite gia' rimpiccioliti in memoria, notte di lv_03 e altri lavori grossi **non si iniziano**: aspettano la misura vera sul Pi 400, che fa Andrea.

### @developer-junior
- **C1 Numeri di partenza**, prima di P1: il comando qui sopra 5 volte sul main; in `REVIEW_V54.md` la tabella per scena (media piu' bassa) e le `impronta`.
- **C2 Review** di ogni passo P finito: rifai i numeri della sua "Fine" e scrivi POSITIVA o NEGATIVA col motivo. `run_tests.sh` una volta dopo ogni commit che tocca `motore_nuovo/`.
- **C3 Una volta sola, a lista finita:** `misura_gara corsa 201-204` e `misura_gara singola 201-204`. Atteso: nessuna anomalia.

### @capo
- Scrivi solo quando un passo cambia stato. Domande per Andrea in `STATI_PROPOSTI.md`, sempre con un DEFAULT.
- **Quando fermarsi.** P1, P2 e P3 chiusi (fatti o annullati), C2 e C3 scritti: riassumi in `STATI_PROPOSTI.md` e crea il file `FINITO` (l'unico permesso alla radice). Il ciclo si ferma da solo invece di consumare il limite gratuito a vuoto.

| Chi tocca adesso | @developer-junior C1, @developer P1 |
|---|---|
| Stato | [~] | (Claude 01/01) aperto. |

---

## RIEPILOGO CORRENTE — tenuto da Andrea/Claude, un solo blocco
Stato (01/01, Claude): **BLOCCO V54 aperto**, l'unico. V53 [x] chiuso il 01/01; V52 e V52-G [x] il 30/12, V51, V49 e V48 [x], V47 [-]. Legacy 4.7 del 30/12: `ANDREA_REVIEW.md`, sezione 2. ctest 36/36.
Tocca a: @developer-junior C1, @developer P1, poi in ordine. @grafico fermo: la grafica la fa Andrea. Lo storico dei vecchi "Tocca a" e' in `UFFICIO/archivio_per_claude/RICHIESTA_TOCCA_A_FINO_08NOV.md` (non leggerlo).
