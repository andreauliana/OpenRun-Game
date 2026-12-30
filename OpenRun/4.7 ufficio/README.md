# OpenRun v4.7 — Alpha Edition (review 21/11)

Progetto di grafica e sviluppo gioco tramite AI di andreauliana.com in progresso v4.7 con architettura 'Ufficio' con 4 ruoli.

```text
sglavinated_src/
├── ANDREA_REVIEW.md        decisioni di Andrea (precedenza su tutto)
├── RICHIESTA.md            blocchi di lavoro aperti per gli agenti (oggi: V53)
├── DIREZIONE_ARTISTICA.md  mood, temi dei livelli, sponsor, regole grafiche
├── REGOLE_AUTO_GIOCATORE.md  guida e auto (bloccate)
├── LEGACY.md               elenco di tutto quello che c'e' nel gioco
├── AGENTS.md · VISIONE.md · TAPPE.md · SCAMBIO.md
├── GRAFICA/                originali grafici del gioco (PNG da ridisegnare) + catalogo
├── motore_nuovo/           il gioco: codice C++, dati, test (musica: dati/audio/musica/*.xm)
└── UFFICIO/
    ├── Dipartimento Grafico/
    │   ├── TOOLS/          convertitori PNG -> raw
    │   └── INVENTARIO_ASSET.md
    ├── Officina/
    │   ├── TOOL/
    │   ├── build/
    │   └── Test area/
    ├── bacheche/           diario e riassunto di ogni agente
    ├── out/                ultimo turno e review di ogni agente
    ├── Checkpoint Revision/  dossier del capo
    └── archivio_per_claude/  note vecchie e file fuori posto
```

Regola: gli agenti non creano cartelle nuove fuori da `UFFICIO/` e `motore_nuovo/`.

Progetti audio: .xm in motore_nuovo/dati/audio/musica 

## Avvio
```
cd "$HOME/<percorso folder>"
sh comandi/v3.sh start
```

Stato e stop: `sh comandi/v3.sh stato` e `sh comandi/v3.sh stop`. Pannello su http://localhost:8090 (la v4 usa la 8089).
I nomi interni `V3` (`comandi/v3.sh`, `V3_BASE`) restano per compatibilita': i comandi come v4.
Il motore va ricompilato al primo avvio (le cartelle `build*` non sono nel repo): `cd sglavinated_src && sh UFFICIO/Officina/TOOL/gate_t1.sh`.
Sul Pi 400 con RetroPie, una riga dal terminale del Pi: `curl -sL https://raw.githubusercontent.com/andreauliana/OpenRun-Game/main/OpenRun/4.7%20ufficio/pi/install_retropie.sh | bash` (dettagli e comandi in `pi/LEGGIMI.md`).

## Aggiornare le grafiche
Dopo aver ridisegnato i PNG in `sglavinated_src/GRAFICA/` (stesso nome, stessa misura), dal Terminale del Mac si copia tutto il blocco:
```
cd ~/Documents/GitHub/OpenRun-Game/"OpenRun/4.7 ufficio/sglavinated_src"
python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_oggetti_raw.py"
python3 motore_nuovo/strumenti_py/png_a_raw.py
python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_pose_auto.py"
```
Nell'ordine converte: oggetti, palazzi e sfondi dei livelli, rivali con traffico, pubblico e sponsor, auto del giocatore. Si puo' lanciare tutte le volte che serve: quello che non e' cambiato resta uguale.

Poi si chiude e si riapre il gioco (non serve ricompilare) e si carica tutto con GitHub Desktop: i PNG e anche i file `.sglraw`, che sono quelli letti dal gioco.

- Per lo sfondo si ritocca `skyline.png`, l'unico file: in gara si vede identico, pixel per pixel. Il puntinato (dithering) fa parte del disegno.
- Se manca Pillow (`No module named 'PIL'`), una volta sola: `python3 -m pip install Pillow`.
- I colori di ogni livello sono in `GRAFICA/scenari/<livello>/palette.json` (oggetti comuni, come quelli del ponte: `GRAFICA/scenari/comuni/palette.json`), le misure dei disegni in `UFFICIO/Dipartimento Grafico/GUIDA_GRAFICA_ANDREA.md`.

### Le 3 regole d'oro
1. Un foglio, uno scrittore.
2. Solo Andrea e Claude promuovono a [x]; H e P1 vogliono l'ok di Andrea.
3. Uno script rosso rimanda il passo al @developer, senza chiamare altri modelli.

## Dove sono le cose
- `sglavinated_src/` — regole e richieste: `ANDREA_REVIEW.md` (decisioni di Andrea, precedenza su tutto), `LEGACY.md` (tutto quello che c'e' nel gioco, voce per voce), `RICHIESTA.md` (lavoro degli agenti), `DIREZIONE_ARTISTICA.md`, `REGOLE_AUTO_GIOCATORE.md`, `AGENTS.md`, `TAPPE.md` (v4.6 chiusa, piano v4.7), `VISIONE.md`, `SCAMBIO.md`.
- `sglavinated_src/.opencode/agents/` — definizioni dei ruoli.
- `sglavinated_src/motore_nuovo/` — il motore e il gioco in C++17 (src, dati, docs, test, strumenti_py). E' la "ENGINE COMPILER" dell'ufficio: resta qui perche' tutti i percorsi dei dati partono da `motore_nuovo/`.
- `sglavinated_src/GRAFICA/` — gli originali grafici in uso (PNG da ridisegnare, stesso nome e misura) e `CATALOGO_GRAFICO.json`. Per livello: `scenari/<livello>/skyline.png` e `scenari/<livello>/oggetti/obj_*.png`.
- `sglavinated_src/UFFICIO/Dipartimento Grafico/` — `TOOLS/` (convertitori e script del grafico), `INVENTARIO_ASSET.md` (cosa usa il gioco, riferimento legacy 16/11).
- `sglavinated_src/motore_nuovo/dati/audio/musica/` — la musica: i progetti tracker `.xm` (si aprono con MilkyTracker o OpenMPT), scelti in `dati/audio/playlist.json`.
- `sglavinated_src/UFFICIO/Officina/` — `TOOL/` (gate e build), `Test area/` (log e screenshot dei test, ignorati da git), `build/`.
- `sglavinated_src/UFFICIO/bacheche/<ruolo>/` e `UFFICIO/out/<ruolo>/` — diario e consegne di ogni agente; `UFFICIO/Checkpoint Revision/` — dossier del capo; `UFFICIO/archivio_per_claude/` — note vecchie e file fuori posto.

## Cosa non e' stato copiato
- `outrun_src/`: ROM Sega.
- Cartelle `build*`, `log_agenti/`, log in radice, la copia duplicata `.opencode/agent/`, `__pycache__`.
- Dalle uscite del vecchio debugger: i file `.ppm` e le cartelle del soak (si rigenerano col gate).

## Decisioni v4.5 (default scelti, cambiabili)
1. Il lavoro dei ruoli precedenti e' stato tolto il 08/11 (resta nella storia di git).
2. La panchina modelli e' in `strumenti/panchina.txt`.
3. Il @capo lavora al primo giro e poi ogni terzo giro (3, 6, 9...).
4. Ruoli 4.6: @capo, @developer, @developer-junior, @grafico (stessi nomi in AGENTS.md, `.opencode/agents/`, `UFFICIO/bacheche/`, `UFFICIO/out/` e negli script). Il ciclo base fa girare @developer, @developer-junior e @grafico (per escludere il grafico: `AGENTI_ATTIVI="developer developer-junior"`). Il @ si usa solo davanti al nome di un ruolo: negli header `## BLOCCO` di RICHIESTA.md e' il tag che gli script leggono per scegliere chi lavora.
5. Un file, un ruolo: `frasi.json` e `CREDITI.md` li scrive solo il @grafico.
6. `RICHIESTA.md` e' aggiornato solo nei nomi dei ruoli e nei percorsi.

## Riserva locale con Ollama o llama.cpp (lavoro minimo, zero crediti)
Quando i crediti gratuiti di OpenCode finiscono su tutta la panchina, il ciclo non si ferma: tutti i ruoli passano al modello locale Qwen3 4B Instruct (contesto 16k, 4 thread). E' la versione senza "ragionamento": su CPU Intel Qwen3.5 pensava per minuti anche per rispondere una parola. In locale gira **un agente alla volta** e dopo ogni turno c'e' una **pausa di 10 minuti**, cosi' il Mac non va a mille. Dopo 6 ore si riprova con i modelli free e il server locale si spegne.

Motore: **Ollama** se e' installato (modello `ollama/openrun-locale`), altrimenti **llama.cpp** (`locale/openrun-locale`). Per scegliere: `LOCALE_MOTORE=ollama` oppure `LOCALE_MOTORE=llamacpp`.

Preparazione (una volta sola):
1. Ollama: `curl -fsSL https://ollama.com/install.sh | sh` (funziona anche su macOS 12 Intel, senza l'app). Oppure llama.cpp: `brew install llama.cpp`, o compilato a mano (sotto).
2. `sh strumenti/modo_locale.sh prepara` (scarica circa 2,5 GB; accende da solo `ollama serve` se non e' gia' acceso; log in `sglavinated_src/locale.log`).
3. `sh strumenti/modo_locale.sh stato` deve dire "riserva locale: pronta".

Comandi utili:
- `sh strumenti/modo_locale.sh entra fisso`: solo locale, finche' non lanci `esci`.
- `sh strumenti/modo_locale.sh esci`: torna ai modelli free di prima e spegne il server (solo se l'ha acceso lo script).
- Variabili: `RIPOSO_LOCALE` (secondi di pausa, default 600), `RISERVA_ORE` (default 6), `RISERVA_LOCALE=0` per disattivare la riserva, `LOCALE_CTX` (default 16384), `LOCALE_THREAD` (default 4).
- Piu' qualita' (e piu' calore): `LOCALE_OLLAMA=qwen3.5:9b LOCALE_CTX=32768 sh strumenti/modo_locale.sh prepara` (con llama.cpp: `LOCALE_HF=unsloth/Qwen3.5-9B-GGUF:Q4_K_M`).

llama.cpp compilato a mano (Mac vecchi dove brew fallisce; servono cmake e gli strumenti Xcode, gli stessi del gioco):
```
cd ~/Documents && git clone --depth 1 https://github.com/ggml-org/llama.cpp
cd llama.cpp && cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j 4 --target llama-server
```
Lo script trova da solo `~/Documents/llama.cpp/build/bin/llama-server` (altrimenti `LLAMA_SERVER=/percorso/llama-server`).

In `opencode.json` i provider locali hanno `timeout`, `headerTimeout` e `chunkTimeout` a 1 ora: su CPU il modello legge il prompt di OpenCode (circa 10.000 token) in 5-6 minuti senza mandare niente, e il timeout normale lo interrompeva a 3 minuti. Su un Mac Intel il modello gira sul processore: e' lento, per questo restano la pausa e un solo agente alla volta. Il modello locale e' molto piu' debole dei free: va bene per passi piccoli, diario, test e documenti, non per modifiche C++ grandi.

## Pulizia del 18/11/2026
Tolti gli script doppi o fermi (`strumenti/giro.sh`, `strumenti/recap.sh`, `strumenti/avvia.command`), le uscite di test finite in git (`UFFICIO/out/debugger/`), tre script usa-e-getta del grafico e le review di blocchi chiusi: restano nella storia di git. I blocchi chiusi di `RICHIESTA.md` e le righe vecchie del registro del capo sono in `UFFICIO/archivio_per_claude/`. Il ciclo si avvia sempre con `sh comandi/v3.sh start`; il riepilogo per Claude e' `sglavinated_src/PACCHETTO_PER_CLAUDE_APP.md`, rigenerato dal ciclo (non piu' in git).
