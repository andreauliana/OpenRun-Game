# OpenRun sul Raspberry Pi 400 (RetroPie, menu Ports)

Aggiunge solo il file `~/RetroPie/roms/ports/OpenRun.sh`: emulatori, SDL2 di RetroPie e configurazioni restano come sono
(lo script installa solo i pacchetti che mancano, senza aggiornare quelli presenti).

## Installare o aggiornare: una riga

1. Sul Pi apri il terminale: **F4** da EmulationStation (oppure `ssh pi@retropie.local` dal Mac).
2. Scrivi e premi Invio:

   `curl -sL https://raw.githubusercontent.com/andreauliana/OpenRun-Game/main/OpenRun/4.7%20ufficio/pi/install_retropie.sh | bash`

Lo script (`install_retropie.sh`, in questa cartella `pi/`) scarica l'ultima `main` (la versione del Mac) in `~/OpenRun-Game`,
la compila (5-15 minuti la prima volta), aggiunge OpenRun a Ports e alla fine stampa come si gioca.
Per aggiornare si rilancia la stessa riga: i salvataggi del Pi restano. Se c'e' un problema si ferma con una riga **ERRORE:**.

## Come si gioca

1. Torna a EmulationStation: scrivi `emulationstation` (se eri uscito con F4), oppure Start > Quit > Restart EmulationStation.
2. Scegli **Ports** > **OpenRun**. Uscendo dal gioco torni da solo a EmulationStation.
3. Senza controller non serve configurare niente: il gioco legge la tastiera da solo. Puoi anche saltare EmulationStation
   e lanciarlo dal terminale con `~/openrun` (Esc per uscire).

| Azione | Pad | Tastiera |
|---|---|---|
| Sterzare | stick sinistro o croce | frecce sinistra/destra |
| Accelerare | B (tasto in basso), R o R2, o stick/croce su | freccia su, Z o Ctrl |
| Frenare | A (tasto a destra), L o L2, o stick/croce giu' | freccia giu', X o Alt |
| Pausa / conferma | Start | Invio |
| Brano successivo | Start + A | R |
| Filtro CRT | - | C |
| **Uscire** | **Select + Start insieme** | **Esc** |

Tasti come su un pad Super Nintendo (anche Retrolink e cloni USB); su un pad PlayStation Croce accelera e Cerchio frena.
L'immagine si ingrandisce fino ai bordi dello schermo mantenendo le proporzioni (opzione `--riempi` nel lanciatore; `--stira` la allarga a tutto lo schermo).
Schermo nero o ritorno subito al menu: dal terminale `cat /dev/shm/openrun.log`.
Se in EmulationStation mancava il sistema **Ports**, lo script lo aggiunge (copia dell'originale in `es_systems.cfg.prima-di-openrun`): compare dopo aver riavviato EmulationStation.
Togliere il gioco: `rm ~/RetroPie/roms/ports/OpenRun.sh ~/openrun` (e se vuoi `rm -rf ~/OpenRun-Game`).

## Seconda strada: core libretro dentro RetroArch

Build separata (cartella `build_libretro`, niente SDL). Prima installa il gioco con la riga sopra, poi:

`sh ~/OpenRun-Game/OpenRun/"4.7 ufficio"/pi/compila_core_retroarch.sh`

- Nel menu **Ports** compare "Sglavinated RetroArch".
- Pad: croce o stick per sterzare, tasto in basso (B) o grilletto destro per accelerare, grilletto sinistro per frenare, Start + tasto destro (A) per il brano successivo.
- Uscita: Hotkey + Start (di solito Select + Start).
- Prova a mano: `/opt/retropie/emulators/retroarch/bin/retroarch -L sglavinated_src/UFFICIO/Officina/build_libretro/sglavinated_libretro.so sglavinated_src/motore_nuovo/dati/percorso_gara.json`
- Non ci sono salvataggi di stato; i cartelloni sponsor PNG ci sono solo nella versione Ports normale.

## Build di misura (prestazioni sul Pi 400)

Serve a sapere se il gioco regge i 60 fps sul Pi vero. Non installa nulla in **Ports** e non cambia il gioco.

| Passo | Comando |
|---|---|
| 1. Pacchetti (una volta) | `sudo apt update && sudo apt install -y build-essential cmake pkg-config libsdl2-dev libsdl2-image-dev` |
| 2. Dal **terminale del desktop** del Pi (non da SSH) | `sh "<cartella del repo>/OpenRun/4.7 ufficio/pi/misura_pi400.sh"` |
| Prova veloce (20 s per pista invece di 60) | `sh ".../pi/misura_pi400.sh" 20` |

- Dura circa 10 minuti con 60 s per pista: 7 prove senza finestra (6 piste + gara a tappe) e 2 gare a schermo intero (CRT spento e acceso). Il gioco guida da solo: non toccare niente. Esc interrompe la gara a schermo.
- Risultato: `misure_pi400/<data_ora>/riepilogo.txt` (temperatura, frequenza, limitazioni di alimentazione, ms per frame). Mandalo a Claude oppure fai commit della cartella con GitHub Desktop (i file grandi `.csv`/`.log` restano fuori da git).
- Da SSH lo script fa solo le prove senza finestra. Da console senza desktop: `SDL_VIDEODRIVER=kmsdrm sh .../pi/misura_pi400.sh`.
- A mano: `./UFFICIO/Officina/build_pi/misura_pi out/misura 60` (dalla cartella `sglavinated_src`) e `./UFFICIO/Officina/build_pi/sglavinated_runner --subito --pilota-auto --misura-secondi 60`.
- Come leggerlo: nel nucleo media e p99 sotto ~10 ms vanno bene; nel runner "tick logici al s" vicino a 60 e "giri lenti" vicino allo 0% vogliono dire niente scatti. `get_throttled` diverso da `0x0` = alimentatore debole o Pi troppo caldo, e la misura va ripetuta.

## Versione di prova coi limiti del Mega Drive (1 gennaio 2027)

Sta nel ramo `claude/prova-limiti-megadrive`, in una cartella separata dal gioco installato:

```
git clone --depth 1 -b claude/prova-limiti-megadrive https://github.com/andreauliana/OpenRun-Game ~/OpenRun-prova
SDL_VIDEODRIVER=kmsdrm sh ~/OpenRun-prova/"OpenRun/4.7 ufficio"/pi/misura_pi400.sh 20
```

Il riepilogo riporta anche il tempo di caricamento dei disegni nei due formati: a 16 colori
(mezzo byte per pixel) e a 4 byte per pixel. I colori a schermo sono gli stessi del gioco.
Per vedere le 512 tinte della console: `"colori_megadrive": true` in
`sglavinated_src/motore_nuovo/dati/config.json`.
Dopo aver riconvertito un disegno: `python3 motore_nuovo/strumenti_py/raw_a_16_colori.py`.
Per togliere la prova: cancellare la cartella `~/OpenRun-prova`.
