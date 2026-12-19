# OpenRun 4.7 — regole  

Queste regole si applicano agli agenti OpenCode avviati da `sglavinated_src/`. Le decisioni riservate ad Andrea restano ad Andrea. Gli agenti non leggono né modificano `../../OutRun/`, l'area personale `../`, l'area esterna a questa folder 'sglavinated_src', o i comandi riservati al utente Andrea senza autorizzazione esplicita.

## Gerarchia

```text
sglavinated_src/
├── GRAFICA/                         # originali grafici usati dal gioco (PNG + catalogo), dal 16/11
│   ├── scenari/<livello>/           # skyline.png + oggetti/obj_*.png; scenari/comuni/oggetti/
│   ├── sprite/  sponsor/  ui/  font/
│   └── CATALOGO_GRAFICO.json
├── UFFICIO/                         # coordinamento del Capo
│   ├── Dipartimento Grafico/        # Area di lavoro per @grafico
│   │   ├── TOOLS/                   # strumenti creativi @grafico
│   │   └── INVENTARIO_ASSET.md      # cosa usa il gioco (riferimento legacy 16/11)
│   └── Officina/                    # @developer + @developer-junior
│       ├── TOOL/                    # strumenti di sviluppo
│       ├── ENGINE COMPILER/         # destinazione dei sorgenti di prodotto
│       ├── build/                   # output generato, mai modificato a mano
│       └── Test area/               # test, log e prove
└── UFFICIO/Checkpoint Revision/     # revisioni aggregate, scrittura del Capo
```

`4.7 ufficio/` e i suoi `comandi/` restano l'area di Claude e revisione 'esterna' AI, fuori dal perimetro operativo degli agenti OpenCode.

## Migrazione

La struttura 4.7 è attiva per ruoli, review, checkpoint e output di build/test. CMake e gli strumenti esistenti usano `motore_nuovo/` e `GRAFICA/`; gli script di build/test (`gate_t1.sh`, `run_tests.sh`, `check_sdl_init.sh`) stanno in `UFFICIO/Officina/TOOL/`. 
**Cartelle:** si scrive solo dentro `UFFICIO/` (la tua bacheca `UFFICIO/bacheche/<ruolo>/`, le tue uscite `UFFICIO/out/<ruolo>/`, Officina, Dipartimento Grafico) e in `motore_nuovo/` quando il blocco lo chiede. Vietato creare cartelle nuove o file alla radice di `sglavinated_src/`; niente file .md in `motore_nuovo/test/`.
**Grafica (legacy):** `GRAFICA/` contiene solo gli originali che il gioco usa (elenco: `UFFICIO/Dipartimento Grafico/INVENTARIO_ASSET.md`). Ogni PNG usato ha il suo `.sglraw` in `motore_nuovo/dati/sprite_raw/` e una voce aggiornata in `CATALOGO_GRAFICO.json`, se ci sono nuove proposte grafiche alternative allora tenere organizzate. Vietato rimettere varianti, anteprime o bozze non caricate dal gioco. La musica sta in `motore_nuovo/dati/audio/musica/*.xm` e la tocca solo Andrea, c'e solo un effetto sonoro al momento di 'jingle vocale'.

**Chi scrive dove (Andrea 08/11, permessi in `.opencode/agents/`):**
| Ruolo | Scrive | Legge |
|---|---|---|
| @grafico | `GRAFICA/**` (originali e catalogo), `UFFICIO/Dipartimento Grafico/**` (TOOLS, inventario), `motore_nuovo/dati/sprite_raw/**` (solo con `png_a_raw.py`), `dati/ui`, `dati/testi`, `frasi.json`, anteprime in `UFFICIO/Officina/Test area/grafico/` | tutto |
| @developer | `motore_nuovo/src/**`, CMake, `dati/livelli`, `dati/tracciati`, `config.json` e gli altri dati di gioco, `strumenti_py/`, `UFFICIO/Officina/TOOL/**` | tutto, `GRAFICA/` compresa (mai modificarla) |
| @developer-junior | test `motore_nuovo/test/*.cpp`, `dati/tracciati/regole.json`, `UFFICIO/Officina/TOOL/**` | tutto |
| @capo | `UFFICIO/Checkpoint Revision/**`, `UFFICIO/out/capo/STATI_PROPOSTI.md` | tutto |
Ognuno scrive anche la propria bacheca e il proprio `UFFICIO/out/<ruolo>/`. L'Officina legge `GRAFICA/` e la converte, ma **non la sovrascrive**; il grafico **non tocca** codice, livelli e tracciati. Se serve un cambio nell'altro reparto: una riga in `PER_CLAUDE.md` o nel RIASSUNTO. `ANDREA_REVIEW.md` e `RICHIESTA.md` li scrivono solo Andrea e Claude.

Dal 16/11 `GRAFICA/` e' l'unica copia degli originali grafici (prima `UFFICIO/Dipartimento Grafico/Libreria/assets_originali/`). Non creare copie parallele nelle cartelle di destinazione e non considerare vuote le nuove cartelle come fonti di produzione. I log e gli artefatti generati dal gate vanno invece in `UFFICIO/Officina/build/` e `UFFICIO/Officina/Test area/`.

## Ruoli

| Ruolo | Responsabilità | Scrittura |
|---|---|---|
| @capo | Assegna task, responsabile, revisore, percorsi e criteri; aggrega esiti; gestisce checkpoint e documenti per Andrea. Non scrive codice/asset e non sostituisce la review tecnica. | `UFFICIO/Checkpoint Revision/`, documenti di coordinamento assegnati |
| @grafico | Produce, cura e cataloga asset; verifica provenienza/licenza; integra la ricerca di risorse libere. È l'unico ruolo che aggiorna `GRAFICA/`. | Percorsi grafici assegnati; in fase 1 `GRAFICA/`, `libreria/` e dati UI/testo assegnati |
| @developer | Guida codice C++, integrazione, CMake e build multipiattaforma; rivede il lavoro del @developer-junior quando designato. | Codice e configurazione assegnati; in fase 1 i percorsi attivi sotto `motore_nuovo/` e `UFFICIO/Officina/TOOL/` |
| @developer-junior | Contribuisce a codice, test, strumenti e diagnosi delle task; rivede il lavoro del @developer quando designato. | Solo percorsi del task; in fase 1 test in `motore_nuovo/test/` e codice assegnato |

Agenti e modelli sono intercambiabili: le responsabilità seguono il ruolo assegnato, non l'agente. Il perimetro statico OpenCode è una allowlist di base; il Capo specifica nel task i percorsi scrivibili. Nessun agente amplia autonomamente il proprio accesso.

## Regole di scrittura e permessi

- Default: scrittura negata. Ogni task indica responsabile, revisore indipendente, percorsi scrivibili e criteri di completamento.
- Capo scrive in `UFFICIO/Checkpoint Revision/`; gli altri ruoli non modificano né cancellano checkpoint o revisioni aggregate.
- @grafico è l'unico scrittore di `GRAFICA/`. Gli @developer lo leggono e lo usano senza copiarlo o alterarlo; le richieste di modifica tornano al Grafico.
- Gli sviluppatori scrivono solo il codice, i test e gli strumenti assegnati. Il Grafico e il Capo leggono i materiali pertinenti, ma non scrivono codice di prodotto.
- `build/` e gli output in `Test area/` sono generati: nessuno li modifica manualmente. Gli @developer possono eseguire build e test consentiti; il revisore legge diff, log ed esiti.
- Nessun ruolo cancella file o modifica aree fuori dal proprio incarico. Le allowlist OpenCode negano le scritture fuori dai percorsi del ruolo.
- L'accesso web del Grafico richiede approvazione della richiesta. Non scaricare né pubblicare risorse non verificate o non approvate.

## Review e checkpoint

1. Ogni consegna registra file modificati, scopo, test e comando eseguito, esito misurabile, problemi residui e provenienza/licenza per materiale esterno.
2. La review tecnica è peer review: @developer rivede il @developer-junior; il @developer-junior rivede il @developer se assegnato. L'autore non è il proprio unico revisore e non approva la release.
3. Il Grafico verifica formato, catalogo, provenienza e licenza prima di mettere un file in `GRAFICA/`.
4. Il Capo verifica completezza delle review, prove, esiti e decisioni di Andrea; non si autovaluta come revisore tecnico né dichiara una build verificata senza prova registrata.
5. Review negativa o incompleta: il Capo registra i rilievi nel checkpoint, assegna la correzione all'autore e richiede una nuova review indipendente. Se il revisore autorizzato non è disponibile, il checkpoint resta in attesa.
6. All'avvio il Capo usa `UFFICIO/Checkpoint Revision/STATO_CORRENTE.md` come riferimento sintetico, quindi consulta il `REGISTRO_REVISIONI.md` e il solo dossier attivo necessario. Per i task grafici consulta `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md`; per codice/build/test consulta `UFFICIO/Officina/STATUS_OFFICINA.md`. Se il checkpoint coinvolge entrambi i reparti, legge entrambi gli status.
7. Il Capo assegna ID progressivi `CP-NNN`, usa `UFFICIO/Checkpoint Revision/TEMPLATE_CHECKPOINT.md` e aggiorna dossier, registro append-only e stato corrente nella stessa operazione. Le prove estese restano nei log originali: registrare comando, exit code, misure e link relativo, senza duplicarle.
8. Gli stati e le condizioni di chiusura sono definiti in `UFFICIO/Checkpoint Revision/README.md`. `PRONTO PER ANDREA` richiede review indipendenti positive; `CHIUSO` richiede la decisione di Andrea o una motivazione esplicita per cui non è necessaria.
9. Per lavori grafici il Capo legge `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md`, lo cita nel dossier e assegna comunque una review indipendente. È l'unico handoff corrente del Grafico, non una prova di approvazione.
10. Per lavori di sviluppo, build o test il Capo legge `UFFICIO/Officina/STATUS_OFFICINA.md`, cita data/report e log sorgente nel dossier e assegna comunque una review indipendente. È l'unico handoff tecnico corrente, non una peer review né una prova di approvazione.
11. `ANDREA_REVIEW.md` è la fonte unica corrente per feedback e decisioni di Andrea. Il Capo cita nel checkpoint gli ID pertinenti senza duplicare il contenuto.

## Vincoli di progetto

- Motore C++17 deterministico: tempo a contatore di frame, RNG con seed, core indipendente da SDL.
- Raspberry Pi 400 con RetroPie a 50 fps e 320x224.
- Nessun materiale Sega (ROM, sprite, musica, tracciati, palette o codice 68000). Codice/risorse esterni solo con licenza compatibile, fonte e attribuzione registrate.
- La musica segue `motore_nuovo/dati/audio/playlist.json`;
- Quota open almeno 50%. Per verificare il catalogo e la quota, usare gli strumenti esistenti sotto `motore_nuovo/strumenti_py/` solo se assegnati.
- Non cancellare file, non creare copie di sorgenti e non modificare documenti storici in `archivio_v4/`.
- Documenti (Andrea 05/11): nessun documento nuovo. Ogni ruolo scrive solo una riga di diario, il proprio RIASSUNTO, `UFFICIO/out/<ruolo>/ULTIMO_TURNO.md` riscritto (Grafico: `STATUS_GRAFICO_PER_CAPO.md`; Capo: `STATI_PROPOSTI.md` e `UFFICIO/Checkpoint Revision/`) e `REVIEW_<BLOCCO>.md` solo se il blocco chiede una review. Le direzioni stanno solo nella riga "Tocca a" di `RICHIESTA.md`. `UFFICIO/archivio_per_claude/` non si legge.

## Build e test

Dalla radice `sglavinated_src/`, usare un comando semplice:

- `sh UFFICIO/Officina/TOOL/gate_t1.sh` — smoke test e replay deterministico sui tre livelli.
- `sh UFFICIO/Officina/TOOL/gate_t1.sh soak` — smoke test più 30.000 frame.

Il gate configura e compila il sorgente ancora in `motore_nuovo/`; build, log, screenshot e altri output sono collocati in `UFFICIO/Officina/build/` e `UFFICIO/Officina/Test area/`. Riportare l'exit code e le righe misurate del log; non dedurre il successo dal codice o dal solo avvio della build. Un errore torna all'autore per la correzione.
`UFFICIO/Officina/build/` e' solo per i test macOS (runner, ctest, gate, misura): non configurarla con `-DBUILD_LIBRETRO=ON`. Il core RetroPie si compila con `TOOL/build_libretro.sh` in `UFFICIO/Officina/build_libretro/`; sul Pi gli script di `pi/` usano `UFFICIO/Officina/build_pi`, `build_misura` e `build_libretro` (cartelle del Pi, fuori da git).

## Memoria operativa

I materiali v4.5 in `UFFICIO/bacheche/collaudatore/`, `UFFICIO/bacheche/ricercatore/`, `UFFICIO/bacheche/sviluppatore/`, `UFFICIO/bacheche/grafico/`, `UFFICIO/out/collaudatore/`, `UFFICIO/out/sviluppatore/`, `UFFICIO/out/grafico/` e `UFFICIO/out/ricercatore/` sono stati archiviati in `archivio_v4/bacheche/` e `archivio_v4/out/` il 19 ottobre 2026 ( 4.7). Questi percorsi sono storici e non assegnano permessi attuali. `archivio_v4/` è un archivio congelato. Non cancellare o modificare i documenti storici. I nuovi ruoli usano i propri percorsi di consegna (`UFFICIO/bacheche/<ruolo>/`, `UFFICIO/out/<ruolo>/`): `capo`, `developer`, `developer-junior`, `grafico`. `RICHIESTA.md` e `SCAMBIO.md` restano documenti gestiti da Andrea e Claude; gli agenti non li modificano.
