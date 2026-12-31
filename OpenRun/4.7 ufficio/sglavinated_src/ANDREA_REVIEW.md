# Andrea — legacy, vocabolario di gioco e raggio d'azione (v4.7)

Unico documento di Andrea che gli agenti leggono. **Precedenza assoluta**.Lo storico (decisioni D1-D19, feedback di ottobre) e' in `UFFICIO/archivio_per_claude/ANDREA_REVIEW_storico_fino_08nov.md`: **non leggerlo**.

## 1. Cosa leggere all'avvio del turno

1. Questo file.
2. `DIREZIONE_ARTISTICA.md` — documento di Andrea: mood, stili dei 6 livelli (neon, atomico, foglie, cromo, spray, desktop), sponsor finti, regole grafiche. Riferimento per ogni lavoro grafico, di scenario, di nomi e di temi.
3. `AGENTS.md` — cartelle e chi scrive dove.
4. `RICHIESTA_APERTA.md` — il vostro blocco (dal 30/12: solo V53).
5. La vostra bacheca (`RIASSUNTO.md`, `DIARIO_RECENTE.md`).

Se il tuo lavoro tocca guida, rivali, urti, tempi o fluidita': `REGOLE_AUTO_GIOCATORE.md` (numeri di guida e urti; in fondo il **riferimento di guida** dello studio del 18/11: metro della fisicita', non da copiare). Solo se il blocco lo chiede: `motore_nuovo/dati/tracciati/INDICE_TRACCIATI.md` (tracciati), `UFFICIO/Dipartimento Grafico/INVENTARIO_ASSET.md` (quali PNG e raw usa il gioco, dal 16/11), `CATALOGO_GRAFICO.json`.

## 2. Base legacy 08/11 — NON si tocca

Andrea 08/11: "segna tutto come ok per me". Tutto quello che c'e' oggi nel gioco e' approvato. Si migliora solo **aggiungendo** con un blocco nuovo di RICHIESTA; non si rifa', non si "sistema", non si toglie.

- **Auto del giocatore e guida**: pose disegnate da Andrea (sprite unico per posa + variante con gli stop accesi), sterzo, peso, curve, sovrasterzo/controsterzo/testacoda, partenza coi giri e pattinamento, sollevamento leggero alla punta (niente razzo), fuori strada, ciglio, incidenti, tempi delle tappe. Numeri in `REGOLE_AUTO_GIOCATORE.md`.
- **Guida e partenza riviste da Andrea l'11/11** ("una sportiva incollata all'asfalto; in curva si corregge, ruote che pattinano, controsterzo"; "tenendo il gas al conto alla rovescia gli altri restavano tutti dietro"): la derapata dell'08/11 e' sostituita dal sovrasterzo, l'auto ha peso, la partenza dipende dai giri. **Non tornare indietro** ai valori o al codice di prima (`DERAPATA_*` non esiste piu').
- **HUD** (`dati/ui/hud.json`, `drawHudDati`), spettro audio, **premiazione**, **musica e reazioni della musica**.
- **Audio di oggi = standard** (urti, sportellate, paletti, stridio, clacson, bip della partenza, musica che reagisce): **non si creano suoni nuovi** (Andrea 21/12: "Cerca di non usare nuovi suoni oltre ai miei", sostituisce il vecchio "si possono solo aggiungere"). Si usano i suoi. Eccezione chiesta da lui: lo stridio delle gomme, "troppo alto, come pitch, e non e' reale", rifatto piu' basso o sostituito da una registrazione libera. Altra eccezione, 31/12: clacson e conto alla rovescia abbassati, urto e paletto ("sembra plastica") sostituiti con registrazioni libere.
- **Tracciati**: ok (Andrea 08/11). Niente curve tolte, niente tratti spostati, niente tempi cambiati. Indice: `motore_nuovo/dati/tracciati/INDICE_TRACCIATI.md`.
- **Ponte aperto** passaggio stradale graduale e cinematografico, mare, riva, sabbia, barche, gabbiani, granchi, faro, animazioni limitate leggere di pochi frame @grafico; **galleria** di lv_02 e lv_05 (neon, luci intermittenti, graffito "OPEN RUN" ascii dentro, imbocco); ingresso graduale nelle citta'.
- **Incroci a 90 gradi in citta'** (lv_05, tratto `citta`, campo `incroci` in `tratti.json`): un incrocio a meta' tratto: strada perpendicolare, marciapiedi, strisce pedonali, pubblico in chill, linee di stop, semafori in azione, auto che passano regolarmente (Claude e Andrea 08/11 notte). 11/11: un incrocio anche nella citta' degli altri livelli (campo `incroci` di `livello.json`) e un cartello triangolare di pericolo a destra prima di ognuno. Traffico comune in scala 1.9 a scalare in base a prospettiva e posizione.
- **Partenza** (griglia, pubblico, 3-2-1-START).
- **Menu**: logo ufficiale di Andrea "OPEN RUN" (`GRAFICA/ui/logo/logo_openrun.png`) + le voci.
- **Cartelloni sponsor** (`GRAFICA/sponsor/`): **li tocca solo Andrea**. Il 09/11 ha fatto ripristinare gli originali; nessun agente li ridisegna, rigenera o ritocca (ne' PNG ne' raw). Se Andrea cambia un PNG, si converte in raw e basta.
- **Pulizia grafica 16/11 (legacy, v4.7)**: gli originali grafici stanno in **`GRAFICA/`** (alla radice di `sglavinated_src/`, prima `UFFICIO/Dipartimento Grafico/Libreria/assets_originali/`); per livello `GRAFICA/scenari/<livello>/skyline.png` e `oggetti/obj_*.png`. Tolti gli asset e le cartelle che il gioco non usava.
- **Grafica di Andrea**: auto player, logo OpenRun, sfondi dei livelli e oggetti li ridisegna lui. Se un suo PNG cambia, lo si converte (`png_a_raw.py` o lo script indicato nel catalogo).

### Legacy 4.7 del 30/12 — il punto fermo di oggi

Andrea 30/12: "da oggi in poi segniamo un po' un mark, diciamo, un milestone, e segnaliamo tutto quello che e' fatto, diciamo, come legacy, e teniamo invece una percentuale, diciamo, di operativita' aperta per gli agenti su queste prossime cose molto ben definite". Sul main il punto e' il commit `706be67c` (tag `legacy-4.7-30dic`). Finito, provato e **non si tocca** (ne' valori, ne' codice, ne' chiavi: restano accese o spente come sono):

| Area | Cosa e' finito | Chiavi e nomi |
|---|---|---|
| Guida | sterzo, curve che chiedono di alzare il piede, peso, sovrasterzo, fuori strada al 50%, ciglio, partenza; testacoda tolto; senza gas ci si ferma in pochi secondi | `curve_impegnative`, `rilascio_realistico`, `fuori_strada_punta`, `testacoda` (spenta), `STEER_*`, `CURVA_*`, `CENTRIFUGA_*`, `PAREGGIO_*`, `SOVRA_*`, `SOLLEVAMENTO_*` |
| Urti e danni | dove si toccano le auto, tre stati di danno per 30 s, auto pesanti che non volano, scontri leggeri fra rivali | `urti_rivali`, `botta_piena`, `urti_leggibili`, `urti_a_schermo`, `urti_tra_rivali`, `danno_a_tempo`, `danno_*_s`, `auto_pesanti`, `rivale_fuori`, `RIVALE_INCIDENTE_*`, `VOLA_SPINTA` |
| Bivi e concorrenti | scelta del ramo, solo frecce ai lati, nessuno sparisce, tempi e posizione veri anche su altre strade | `bivi_realistici`, `game/bivi_realistici.cpp`, `SCELTA_*`, `RIENTRO_*`, `MEZZO_RAMO`, `RIVALE_INNESTO_*`, `RIVALE_TRAFFICO_LONTANO`, `asfaltoUnito` |
| Percorso | tracciati, rotatorie, incroci, ponte, gallerie, tempi delle tappe (`tempo_limite_s`, `tempo_extra_fattore`) | l'editor dei livelli lo usa solo Andrea |
| Grafica | livelli, palette, sfondi, oggetti, sponsor, pose, pubblico, UFO, HUD, menu, scritte, transizioni, lontananza | la fa Andrea a mano, conversioni comprese |
| Suono | musica ed effetti di oggi | nessun suono nuovo |

Elenco completo, voce per voce (dove si vede, chiave, PR): `LEGACY.md`. Lo tiene Claude per Andrea; gli agenti non lo leggono a ogni turno.

**Aperto per gli agenti, e solo questo:** il **BLOCCO V53** di `RICHIESTA.md` (controllo di percorso e modalita' di gara, motore in tutti i casi, botta di fianco, difetti dei concorrenti, motore piu' leggero a pixel identici, una prova di animazione facoltativa). Le novita' stanno dietro una chiave nuova, spenta. Un difetto nella parte legacy si scrive in `REVIEW_V53.md`, non si ritocca; fanno eccezione gli errori veri elencati in V53, passo D0.

## 3. Vocabolario di gioco (azioni definite e testate)

Queste azioni sono il linguaggio del gioco. **Restano come sono.** Una novita' chiesta da Andrea si aggiunge come voce nuova, senza cambiare le voci esistenti.

| Azione | Cosa succede | Dove |
|---|---|---|
| Accelerare / frenare | velocita' fino alla punta; in frenata gli stop si accendono | player, `auto_stop_*` |
| Sterzare | pieno da 1/4 della punta, cala appena alla punta; risponde subito anche forte (11/11 sera) | `STEER_*`, `INERZIA_STERZO_*` |
| Curva | spinge verso l'esterno col quadrato della velocita'; il carico sale in ~1 s e in uscita resta lo slancio; si tiene sterzando dentro, e tenerla costa un po' di velocita' (gomme che stridono piano) | `CURVA_SPINTA_V2`, `INERZIA_SPINTA_*`, `CURVA_ATTRITO` |
| Sovrasterzo | oltre il limite di aderenza, sterzo forte dentro + gas: la coda parte, il muso punta dentro, fumo, stridio, perde velocita' | `PRESA_*`, `SOVRA_*` |
| Controsterzo | sterzare dalla parte opposta al muso riprende la coda; alzare il gas o sterzo al centro la fanno rientrare piano | `SOVRA_RECUPERO` |
| Coda non ripresa | l'auto scivola larga verso il ciglio, senza fermarsi. Il testacoda e' tolto (Andrea 30/12, chiave `testacoda` spenta) | `SOVRA_LARGA_*` |
| Punta in rettilineo | dopo 1 s l'auto si stacca di 3 px, ombra piu' scura | `SOLLEVAMENTO_*` |
| Dosso | piccolo salto, atterraggio con sospensioni e polvere | `SALTO_*` |
| Fuori strada | rallenta fino a meta' della punta e trema, li' si puo' guidare (Andrea 29/12); incidente dopo 2 s solo sopra il 55% | `fuori_strada_punta`, `OFFROAD_*`, `RIENTRO_S` |
| Pareggio (18/11) | ogni curva ha la sua velocita' giusta: a sterzo pieno vicino al limite le gomme stridono piano, oltre si scivola fuori anche sterzando | `PAREGGIO_*`, `Player::sterzoPieno` |
| Ciglio | (dal 31/12 il tocco arriva col paletto) primo tocco rallenta, rimbalza verso la strada e si ricorda, il secondo forte e' incidente (rimbalzo: Andrea 18/11) | `toccaCiglio`, `CIGLIO_RIMBALZO` |
| Centrifuga (18/11) | curva veloce con lo sterzo mollato: l'auto scivola fuori con fumo e stridio, il muso resta girato dentro; arrivare al bordo cosi' sopra il 55% della punta e' incidente | `CENTRIFUGA_*` |
| Tamponare il traffico | botta forte, l'auto rimbalza, clacson | `URTO_*_TRAFFICO` |
| Sportellata a un rivale | sterzando verso l'auto vicina lo scarto e' secco; vale anche su muso e coda del rivale; piu' lo scarto e' veloce piu' viene spostato (11/11 sera) | `AFFIANCATA_DX`, `SPORTELLATA_*`, `URTO_SPINTA_RIVALE` |
| Sportellate ripetute | memoria dei colpi: a 3.5 sopra il 40% l'auto rotola e fa incidente | `colpiMemoria_` |
| Incidente | rotola sull'asfalto senza volare (Andrea 30/12, `auto_pesanti`), riparte da fermo nello stesso punto | game.cpp |
| Danni al rivale | tre stadi (Andrea 29/12): punta al 92%, 85% e 77%, fumo sempre piu' fitto (nero al terzo); dopo 30 s torna veloce, senza mai fermarsi | `danno_a_tempo`, `game/danno_a_tempo.cpp` |
| Paletti | si abbattono passandoci sopra all'altezza dell'auto, volano sull'erba (si vedono, 18/11); dal 31/12 frenano l'auto finche' dura l'urto e chi insiste passa oltre | `urti_bordo`, `abbattiPali`, `PALO_X`, `PALO_AUTO_Z` |
| Rivali (18/11) | si disegnano sul ramo che prendono davvero; chi non era in vista entra solo da lontano o da dietro; sbagliano le curve forti secondo carattere (vanno larghi, perdono velocita', a volte incidente); incidente anche prendendo in pieno un'auto dell'incrocio o tamponando il traffico (saltano, girano, si fermano a bordo strada e ripartono) | `aggiornaRivali`, `RIVALE_ERRORE_*`, `RIVALE_INCIDENTE_*` |
| Cartelloni, palazzi, alberi, lampioni | solidi dal 31/12: presi forte e di fronte incidente, piano o di striscio botta e si scivola verso la strada; cespugli e siepi frenano | `urti_bordo`, `game/bordo_strada.cpp` |
| Incrocio | semaforo regolare: le auto di lato passano regolarmente. Prenderne una: sopra meta' punta incidente, sotto botta di traffico. Anche i rivali ci possono sbattere rallentando | `aggiornaIncroci`, `urtoIncrocio` |
| Pausa | Start da solo sul pad, o Invio (anche del tastierino): tutto fermo, scritta PAUSE (lettering di Andrea 30/12, `render/lettering.cpp`), musica ovattata; Start di nuovo riprende | `Game::update` |
| Bivio | si sceglie il ramo, la tappa dopo cambia tema gradualmente in 2.5 s | road, `percorso_gara.json` |
| Checkpoint | (Andrea 11/11) cartelli a portale con le frecce sinistra/destra prima del bivio (niente nomi dei tragitti: restano interni), zebratura a V e cuspide dove i rami si staccano; a fine tappa portale CHECKPOINT con linea di check e due note; oltre la linea il terreno e' gia' della tappa scelta; nel livello nuovo solo cielo e skyline in dissolvenza, oggetti che entrano gradualmente (edifici per ultimi) | `Road::calcolaDintorni` (portali 5-7), `drawPortale`, `sfoltisciIngressoTappa` |
| Tempo | `tempo_limite_s` per livello, +80% al cambio tappa | livello.json, config.json |
| Menu e classifiche | voci START RACE / SINGLE RACE / EXIT, copyright fisso in basso a destra; niente trasparenze: fondo viola scuro retinato a due toni e bordo in rilievo (mai tinta piatta), scritte senza ombra, stesso spazio sopra e sotto (Andrea 29/12) | toni `TONO_*` e `finestraPiena` in `render/menu_decorato.h`, `game/fasi.cpp` |
| Partenza | auto ferme in griglia, gruppi di supporto ai lati che chiacchierano; la dissolvenza si apre a scatti in 2,1 s, si guarda il livello per mezzo secondo senza scritte (30/12), poi GET READY, 3-2-1 con semaforo e bip, START (lettering di Andrea 30/12, `render/lettering.cpp`): musica dall'inizio, tutti partono insieme, ogni rivale col suo spunto (solo runner e libretro, i gate partono subito). In griglia il gas fa salire i giri (contagiri): giri giusti = partenza pulita, gas a fondo = ruote che pattinano, niente gas = motore seduto. Primi 3 s aderenza limitata per tutti (11/11) | `render/partenza.*`, `Game::preparaPartenza`, `avviaLancio`, `GIRI_*`, `LANCIO_*`, `PATTINA_*` |
| Fermo | fermi in gara per 3 s: arrivano Gianni o Gesu' col fumetto (disegni di Andrea, 18-19/12, al posto dei cubetti) | `personaggi_fumetti`, `Game::aggiornaSegnale` |
| Arrivo | frenata, pubblico, premiazione per tema e posizione; al primo posto WINNER nel corsivo di Andrea (30/12), che entra in dissolvenza | `premiazione.*`, `render/lettering.cpp` |
| Consulto finale | FINAL CHECK coi tempi che girano, poi classifica (senza colonna ROUTE, Andrea 09/11) e verdetto: WINNER! col trofeo o YOU FINISHED Nth | `RisultatiFase::disegnaArrivo` |
| Fine gara (11/11) | Uguale con arrivo e tempo scaduto: (classifica) -> Enter your name, fino a 6 lettere A-Z e '.', gia' scritto PLAYER (START subito = si prosegue col nome generico), SU/GIU' lettera, A avanti, B indietro, START fatto -> HIGH SCORES (record salvati, posti vuoti da classifica_finta.json) con la sola voce MAIN MENU (31/12: corsa e percorso si scelgono solo nel menu principale). Menu: RACE SERIES prima, SINGLE RACE con percorso a scelta (SINISTRA/DESTRA), mostrato solo come ROUTE 1..6: i nomi interni dei livelli non si mostrano mai a chi gioca Punti: km + tempo rimasto + tappe + bonus per la posizione d'arrivo (`punteggio.json`), solo in HIGH SCORES, con due tabelle separate (gara a tappe, corsa singola). Classifica d'arrivo: titolo TOURNAMENT RESULTS (RACE RESULTS in corsa singola), piccolo e con aria; niente POINTS; WINNER! col grassetto. Colore d'accento unico della UI: verde lime (`ACCENTO` in fasi.cpp), il resto bianco e grigi. Font (11/11 sera): Born2bSporty per i testi in grassetto (titoli, WINNER!, conto alla rovescia; minuscole nelle frasi; nome e tempo in classifica restano col font principale, il grassetto li' e' troppo grande), evidenza a velo bianco trasparente, ombra del testo trasparente (non nero pieno) | `RisultatiFase`, `MenuFase`, `Renderer::drawTesto/drawTitolo`, `render/partenza.cpp` |

### Parole dei test (non sono azioni di gioco)

Prove automatiche di `prova_gate` (`UFFICIO/Officina/build/prova_gate <out> <livello> <modo>`). Ognuna gioca da sola due volte con lo stesso seme e controlla che i due giri siano identici e che il frame resti nei tempi.
- **smoke**: la prova piu' rapida (500 frame, circa 8 s): il gioco parte, l'auto si muove, niente crash, tempo di frame misurato. Il nome viene dall'elettronica: accendi e guardi se esce fumo. E' il primo controllo dopo ogni modifica.
- **soak**: come smoke ma lunghissima (30000 frame, circa 8 minuti): cerca problemi che escono solo col tempo.
- **percorso**, **gara**: un giro intero con guida automatica; tutte le tappe e i bivi arrivano in fondo.
- **curve**, **sterzo**, **accelerazione**, **crash**, **urto**: controllano una voce del vocabolario qui sopra (le curve si tengono, lo sterzo risponde, l'incidente riparte, la sportellata non ribalta).
- **screenshot**: salva immagini per guardarle; nessun giudizio automatico.

## 4. Il vostro raggio d'azione (v4.7)

- **Solo il BLOCCO V53** di `RICHIESTA.md` (dal 30/12), vedi "Legacy 4.7 del 30/12" nella sezione 2.
- Numeri e costanti del vocabolario sono in sola lettura.
- Passi piccoli: dopo ogni passo di codice `ctest` verde e `gate_t1.sh` exit 0. Niente test nuovi per ritocchi grafici.

## 5. Regole fisse

- **Risoluzione 320x224, fissa.** Il runner la ingrandisce a scala intera (resa dei pixel pulita anche su un CRT da 15"). Non si cambia.
- **Fluidita' prima di tutto:** 60 Hz costanti (opzione 50 Hz), Pi 400 <= 12 ms/frame, niente allocazioni nel ciclo di gioco. Ogni effetto o animazione nuova si misura; se fa calare il frame, si semplifica.
- **Portabile e leggero:** solo C++17 + SDL2 + libxmp-lite + PNG. macOS oggi; Raspberry Pi 400 / RetroPie (core libretro e runner SDL2); poi browser, Windows XP/98. Repo sotto i 20-25 MB (senza build e log).
- **Grafica:** palette piccola condivisa + dithering (Bayer, Atkinson, halftone), dettagli in `DIREZIONE_ARTISTICA.md`. Visualizzatore solo sopra l'orizzonte, niente esplosioni nello spettro.
- **Testi a schermo in english.** Marchi e nomi inventati.
- **Cartelle:** si scrive solo dentro `UFFICIO/` e in `motore_nuovo/` quando il blocco lo chiede. Niente cartelle nuove, niente file alla radice, niente documenti nuovi. Screenshot e log solo in `UFFICIO/Officina/Test area/`.

## 6. Niente aggiunte inventate

Andrea 30/12: "bisogna essere coerenti a questo tipo di architettura che ti ho definito [...] non possiamo inventarci appunto delle animazioni"; "non vorrei che [...] ci fossero [...] aggiunte di cose a caso che non so dove siano". Vale per gli agenti e per Claude.

- **Nessuna animazione, effetto, suono, scritta o meccanica nuova** che Andrea non abbia chiesto, nemmeno piccola e nemmeno dietro una chiave spenta. Un'idea si scrive in una riga nel RIASSUNTO e aspetta lui.
- Quello che chiede si fa coi mezzi che il gioco ha gia': i pochi toni fissi di `render/toni.h` (Color FAQ e 512 colori del Mega Drive), la dissolvenza di `render/dissolvenza.h`, il retino a puntini regolari, il lampeggio secco, i colori della palette del livello.
- Il lavoro gia' scritto nel blocco aperto va avanti senza aspettare.

## 7. Decisioni aperte

Due, aperte da Claude il 29/12. Nessuna ferma il lavoro: gli agenti proseguono col DEFAULT.

## D21 | V51 U6 | developer | [APERTA]
Domanda: quali chiavi spente accendere? `pausa_menu`, `carattere_rivali`, `curva_pulita`, `guida_leggibile`, `cielo_musica`, `menu_radio`, `fondi_lastricato`, `fondi_guado`.
Opzioni: A) nessuna B) l'elenco di quelle che ti piacciono dopo averle provate
DEFAULT usato nel frattempo: A. (`urti_leggibili` e `urti_a_schermo` accese da Claude il 29/12, per gli urti invisibili segnalati da Andrea.)
RISPOSTA DI ANDREA:

## D22 | V51 UJ4 | developer-junior | [APERTA]
Domanda: `tempo_extra_fattore`, quanto tempo si aggiunge a ogni tappa?
Opzioni: A) 0,8 com'e' oggi B) 0,9, piu' facile
DEFAULT usato nel frattempo: A. Nelle prove del 27/12 nessuno resta senza tempo: il margine piu' stretto a un checkpoint e' 9 secondi, con guida disordinata.
RISPOSTA DI ANDREA:

## D20 | V47 V9 | developer | [CHIUSA 27/11]
Domanda: tenere o annullare le ottimizzazioni di `Renderer::drawPlayerCar` (commit 8ab971a e c146cb5 del 26/11: limiti dello schermo calcolati una volta e scrittura diretta nel framebuffer, al posto di `fb_.put` per pixel)?
Opzioni: A) revert B) tenerle
DEFAULT usato nel frattempo: revert in preparazione.
RISPOSTA DI ANDREA (27/11): **B, si tengono.** Stessi pixel, replay identico, rendering piu' leggero. Nessun revert.
Vale **solo** per quei due commit: `drawPlayerCar`, pose e auto del giocatore restano REGOLA BLOCCATA (sezione 2). Da qui in poi nessun agente ci scrive piu', nemmeno per ottimizzare.

Formato per una nuova voce:
```
## D<numero> | <blocco> | <agente> | [APERTA]
Domanda:
Opzioni: A) ... B) ...
DEFAULT usato nel frattempo:
RISPOSTA DI ANDREA:
```
