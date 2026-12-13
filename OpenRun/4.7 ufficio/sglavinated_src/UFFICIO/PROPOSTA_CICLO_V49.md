# Proposta prossimo ciclo V49 (Claude, 13/12) — DA APPROVARE

Non e' in RICHIESTA.md: gli agenti non lo seguono finche' Andrea non dice ok.
Nessun file esistente e' stato cambiato. Regole di sempre: base legacy 08/11 e
milestone 18/11 bloccate, si AGGIUNGE soltanto (file nuovi, voci nuove);
`drawPlayerCar`, HUD, menu, cartelloni sponsor, paletti e font non si toccano.

Letto: `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md` (13/12 14:41),
`RICHIESTA.md` (V48 [~]), `ANDREA_REVIEW.md` (sezioni 2-5, D20),
`UFFICIO/out/developer/ULTIMO_TURNO.md`, `../strumenti/ciclo.sh`.

## Perche' un ciclo nuovo

V48 e' esaurito: W1, WJ1, WJ3, WG1 fatti; W3 soak e W4 caricamenti fatti; W2 non
sposta piu' niente (p99 sul Mac 0,65-1,23 ms contro 12 ms di soglia) e il resto
aspetta le misure vere del Pi 400, che oggi non ci sono. Dalle 14:15 developer e
junior girano a vuoto. Il prossimo ciclo torna su **grafica e gioco**.

## Blocchi additivi, in ordine di priorita'

### 1. V49-CIELO — la musica si vede nel cielo (@developer, junior WJ)
Il cuore dell'idea del progetto e' il visualizzatore della musica. Oggi c'e' solo lo
spettro nell'HUD. Si aggiunge un effetto **sopra l'orizzonte** che segue la musica:
per esempio le finestre dello skyline che si accendono sul battito e una fascia del
cielo che pulsa coi colori del tema del livello (palette e trama Bayer esistenti).
- File nuovi: `motore_nuovo/src/render/cielo_musica.h/.cpp`; una chiamata nuova in
  `Game::render` dopo il cielo; chiave nuova `cielo_musica` in `config.json` (on/off).
- Usa solo `InfoMusica` (gia' letta dal visualizzatore); niente esplosioni, niente
  sotto l'orizzonte, nessuna allocazione.
- **Fine (verificabile):** con `cielo_musica` spenta i pixel di `screenshot` sono
  identici a prima su 6 livelli; accesa, replay `gara` IDENTICO (lo stato di gioco
  non cambia); `misura_pi` p99 peggiora al massimo di 0,10 ms per livello (numeri
  prima/dopo in ULTIMO_TURNO); `ctest -j1` 28/28; `gate_t1.sh` exit 0; 6 screenshot
  (uno per livello) in `UFFICIO/Officina/Test area/v49_cielo/` per Andrea.

### 2. V49-PERSONAGGI — Gianni e Gesu' pronti per gli sprite di Andrea (@developer)
Il segnale "Fermo" (cubetti verde e blu + fumetto) e' nato come versione piccola da
espandere con gli sprite di Andrea. Si prepara il motore a riceverli, senza disegnarli.
- File nuovi: `render/personaggi_sprite.h/.cpp`; se esistono
  `GRAFICA/personaggi/gianni_*.png` e `gesu_*.png` (+ raw e voce di catalogo) si
  disegnano al posto dei cubetti, con la stessa comparsa a trama; se non esistono
  resta tutto com'e'.
- **Fine:** senza file nuovi, screenshot del segnale identico pixel per pixel; con un
  PNG di prova (solo nella Test area, poi cancellato) il personaggio compare e sparisce
  ripartendo; replay IDENTICO; `ctest -j1` 28/28. Una riga in ULTIMO_TURNO con
  dimensione e numero di fotogrammi che il motore si aspetta, da passare ad Andrea.

### 3. V49-CURVA — voce nuova del vocabolario: "Curva pulita" (@developer, junior WJ)
Una sola azione nuova, che premia la guida bella senza cambiare quella esistente:
una curva forte tenuta tutta vicino al pareggio (`Player::sterzoPieno`) senza ciglio,
fuori strada o sovrasterzo da' un suono breve nuovo e un piccolo premio.
- Codice solo nuovo (funzione e costanti `CURVA_PULITA_*` nuove); nessuna costante del
  vocabolario cambia; effetto audio nuovo, monofonico.
- **Fine:** con guida automatica del gate `gara` il conteggio delle curve pulite e'
  stampato ed e' uguale nei due giri (replay IDENTICO); in `curve`, `sterzo`, `crash`
  i tempi delle tappe non cambiano piu' del premio stesso; `ctest -j1` 28/28. Voce
  nuova proposta in ULTIMO_TURNO (Claude la mette nel vocabolario dopo l'ok).

### 4. V49-FANTASMA — sfida col proprio record in SINGLE RACE (@developer)
Il replay e' gia' deterministico: si salva l'input del giro migliore di ogni ROUTE e
si mostra un'auto "fantasma" trasparente (trama Bayer 50%) che lo ripete.
- File nuovi: `game/fantasma.h/.cpp`, salvataggio in `salvataggi/fantasma_<n>.bin`.
- **Fine:** il fantasma rifa' lo stesso tempo del record al frame; nessuna collisione
  col fantasma; spento = gioco identico; `misura_pi` +0,10 ms al massimo;
  `ctest -j1` 28/28. **Aspetta la scelta di Andrea sul menu** (vedi sotto): prima di
  quella risposta si fa solo il motore, senza voce di menu.

### Junior e grafico
- @developer-junior: WJ su ogni passo (ricompila, prova dedicata, una riga in
  `REVIEW_V49.md`), tutti i passi non rivisti in un turno.
- @grafico: nessun blocco nuovo; resta WG2 (converte solo quando Andrea cambia un PNG).

## Ottimizzazioni del flusso agenti (proposte, NON applicate)

1. **Grafico fuori dal giro quando non c'e' nulla.** Oggi ogni giro chiama il modello
   per scrivere "niente da convertire". Proposta: `AGENTI_ATTIVI="developer
   developer-junior"` e il grafico lo si accende solo quando Andrea consegna PNG nuovi.
   Un terzo di richieste in meno, nessuno script nuovo.
2. **Ogni blocco ha una fine raggiungibile senza Andrea.** V48 non poteva chiudersi
   perche' dipendeva dalle misure del Pi: gli agenti hanno girato a vuoto per ore.
   Le parti che aspettano Andrea vanno in un blocco a parte gia' `[-]`, cosi' quando
   i passi sono `[x]` il capo crea `FINITO` (gia' previsto da `ciclo.sh`) e il ciclo
   si ferma invece di consumare il limite gratuito.
3. **Nessun passo senza prova.** Un passo vale `[x]` solo se ULTIMO_TURNO riporta
   comando, exit code e numero prima/dopo (gia' chiesto dal prompt). Se manca, il capo
   lo lascia `[~]`; dopo due turni senza prova sullo stesso passo, una riga in
   `PER_CLAUDE.md` e si passa al passo dopo (niente ripetizioni a vuoto).
4. **Capo meno spesso.** Oggi lavora un giro su tre e riscrive soprattutto
   STATO_CORRENTE (che ha anche una sezione doppia). Proposta: un giro su cinque.
5. **Modello migliore al developer.** Con 9 modelli in panchina, il primo della lista
   al @developer (scrive codice); junior e capo sui modelli piu' leggeri.

## Scelte che spettano ad Andrea (separate)

- **A. Cielo musicale (blocco 1):** che cosa si muove nel cielo (finestre dello
  skyline, fascia di cielo, entrambe) e quanto forte. DEFAULT proposto: entrambe,
  leggere, accese di serie.
- **B. Personaggi (blocco 2):** quando e in che misura disegnerai Gianni e Gesu'.
  DEFAULT proposto: 32x48 px, 2 fotogrammi ciascuno.
- **C. Curva pulita (blocco 3):** premio in tempo (+0,3 s) o solo suono e scritta.
  DEFAULT proposto: solo suono, tempo invariato (non tocca il bilanciamento).
- **D. Fantasma (blocco 4):** il menu e' tuo. Serve una voce (es. GHOST ON/OFF nella
  scelta del percorso di SINGLE RACE) oppure si tiene spento finche' non decidi.
- **E. Pi 400:** quando riprendi la prova, `misure_pi400/<data>/riepilogo.txt` riapre
  W2 sui numeri veri; fino ad allora V48 resta chiuso per gli agenti.
- **F. Flusso:** ok o no ai punti 1-5 qui sopra (uno per uno).

## Fuori dal ciclo agenti
- Port Android (PR #145): seconda fase (tocco, pausa all'uscita dell'app) la fa
  Claude dopo la tua prova dell'APK sul telefono.
- Tag `v4.7-legacy`: lo crei tu dal link gia' dato (il ramo `legacy/v4.7` c'e').
