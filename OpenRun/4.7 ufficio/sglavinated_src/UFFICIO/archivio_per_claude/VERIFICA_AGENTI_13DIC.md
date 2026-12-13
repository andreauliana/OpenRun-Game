# Verifica del lavoro degli agenti, 1-13 dicembre 2026 (Claude, 13/12 sera)

Chiesta da Andrea il 13/12: "verifica tutto il lavoro degli agenti e aggiorna le risorse", poi "clear up e revisione per prossimo ciclo ottimizzato".
Main controllato: `8022dba` (dopo la PR #147), ultimo commit degli agenti `5e2e5cd` (13/12 18:22, "OpenCode Nuovo - controlla").
Il ciclo era fermo (limite gratuito): nessun agente lanciato per questa verifica.

## Verdetto

- **Il lavoro degli agenti si tiene tutto.** Dal 1/12 il codice cambiato dagli agenti e' solo V48 W1 (mappa pad) e V48 W2 (micro-ottimizzazioni "resa identica").
- **Resa identica provata:** `misura_pi` con l'hash di ogni frame, codice del 1/12 (`cef243c`) contro quello di oggi, stessi dati: **37.800 frame identici su 37.800** (6 livelli + gara a tappe, 90 s ciascuno), sia il framebuffer di gioco sia l'immagine col filtro CRT.
- **Test:** build Linux Release pulita (0 avvisi), `ctest -j1` **28/28** (87 s).
- **Regole:** `drawPlayerCar` e `drawHud` identici al 1/12 (stesso testo, carattere per carattere). Font, `game/`, audio, ANDREA_REVIEW, REGOLE_AUTO_GIOCATORE, DIREZIONE_ARTISTICA: nessun cambio degli agenti (i cambi in `game/` sono della demo di Claude, PR #141).
- **Una infrazione formale, senza effetto:** i paletti (`drawRoadsideMarkers`) erano "chiusi, non si ritoccano" (27/11), ma il 2/12 e il 3/12 gli agenti ci hanno messo micro-ottimizzazioni. La resa e' identica (prova sopra), quindi si tengono; ma la regola va ripetuta nel prossimo blocco.
- **Velocita':** sul Linux del cloud la media per frame e' scesa del 10-25% circa sui livelli 2-6 rispetto al 1/12 (parte e' la PR #143 di Claude sulla galleria lv_05). p99 sotto 3,2 ms ovunque, budget 16,7 ms.

## Commit degli agenti dal 1/12

| Commit | Data | Codice toccato | Cosa cambia | Esito |
|---|---|---|---|---|
| 9382bd6 | 02/12 14:23 | crt.cpp, renderer.cpp/.h, main.cpp, libretro, prova_gate.cpp | W2: canali CRT estratti una volta, resti piloni/luci al confine, prato solo ai lati della carreggiata, tabella colonne skyline riusata, paletti/sprite hoist. W1: runner SDL A/B scambiati (gas = B SNES), core Select+Start = esci. WJ2: prova di equivalenza CRT nel gate `crt`. | Tenuto. W1 poi rifinito da Claude (PR #137/#138, provato da Andrea sul Pi). |
| 6dc47dd, dd76c22 | 03/12 | renderer.cpp | W2: tabelle Bayer per riga (spiaggia, schiuma, cambio tema), luce di galleria spezzata accesa/spenta | Tenuto (identico) |
| bbefb7d | 03/12 | renderer.cpp | W2 sui **paletti**: colori palette letti una volta | Tenuto, ma tocca un'area chiusa |
| bbc4b0c, 94dae55, 9ce41f0, 2c4b2b0 | 03/12 | renderer.cpp | W2: hoist in sprite, piloni, pannelli freccia, cuspide bivio, lampade, pile | Tenuto (identico) |
| 1a2386f | 03/12 | renderer.cpp | W2: tabella 256 colori per lampada (maschera &255 della Palette: nessuna lettura fuori) | Tenuto (identico) |
| e1de3d2 | 04/12 06:03 | renderer.cpp | W2: ombra del testo 1x1 (gia' verificata il 4/12) | Tenuto |
| e3de1dd, 9fd4e5c, 742aa44 | 04/12 | — | `giocatore.json` rinominato `.gate_bak` da una prova in corso durante il commit; l'ultimo (742aa44) e' rimasto: oggi in git c'e' solo `giocatore.json.gate_bak` | Da sistemare a mano (vedi Pulizia) |
| 070f9cf, 742aa44, a33ca48 | 04/12 | renderer.cpp | W2: imbocco galleria, trapezi, oggetti a terra, sprite | Tenuto (identico) |
| ee6e2c9 | 13/12 12:54 | crt, partenza, premiazione, renderer, visualizzatore, libretro | W2 vari + stick sinistro su/giu' nel core (= runner). Verificato da Claude il 13/12 mattina | Tenuto |
| d43bddd | 13/12 14:00 | — | Messo in git `sglavinated_src/out/misura_pi/` (CSV da 870 KB, rigenerabile) | Da togliere da git (vedi Pulizia) |
| 3c853a8 | 13/12 18:14 | renderer.cpp | W2: `scalaSprite` calcolata una volta in drawOggettoTerra (faro) | Tenuto (identico) |
| a8e3a9f, 8e3fa21, 5e2e5cd e i commit senza codice | 03-13/12 | — | Solo diari, ULTIMO_TURNO, SCAMBIO (checkpoint automatici), modelli in `.opencode/agents` | Normale |

Nota: nel commit 9382bd6 cambiano anche gli skyline di lv_01, lv_02, lv_06 (PNG e `.sglraw`). Il diario del @grafico dice "nessuna conversione" in tutti i turni di quei giorni, quindi sono di Andrea, non degli agenti.

## Schede che dicono "fatto" senza prova nel repo

Non le ho modificate: le segnalo.
- **W3 "chiuso"** (diario developer 13/12 13:24): nel soak lv_02 ha un frame da 22,66 ms, sopra i 16,7 ms. La fine di W3 dice "nessun frame sopra 16,7 ms". Il picco non si e' ripetuto (rumore del sistema, probabile), ma W3 e' chiuso su una misura che non rispetta la sua soglia. Log solo sul Mac (`Test area/*.log` e' in .gitignore).
- **W4 "chiuso"** (13/12 14:10): numeri solo nel diario; nessuna review del junior.
- **WJ2:** REVIEW_V48 copre solo il passo dev del 13/12 14:25. W3, W4 e i passi dev 12/12 20:16, 13/12 09:42 e 12:05 non hanno una riga di review.
- **ULTIMO_TURNO developer:** "p99 prima 2,55 ms, dopo 1,05 ms" su un hoist di una riga: e' rumore di misura, non un guadagno (lo dice anche la riga stessa). Non va letto come miglioramento.
- **STATO_CORRENTE** citava `UFFICIO/Officina/Test area/gate_t1.log`: file escluso da git, non verificabile da GitHub. Al suo posto vale il ctest 28/28 rifatto da Claude.
- **CP-002, CP-003, CP-004** "APERTI" da ottobre senza nessun passo: nessuno li puo' chiudere (serve review indipendente). Da chiudere o archiviare con Andrea.

## Pulizia: proposte (nessun file cancellato in questa PR)

Da fare solo con l'ok di Andrea. Su Mac un `git rm` toglie il file anche dalla cartella locale al prossimo sync.
1. `salvataggi/giocatore.json.gate_bak` -> rinominarlo `giocatore.json` (e' il salvataggio vero, finito col nome della prova). Meglio farlo a mano sul Mac a ciclo fermo, perche' li' il gioco ha gia' un `giocatore.json` suo.
2. `sglavinated_src/out/misura_pi/` (870 KB, rigenerabile in meno di 1 s): toglierlo da git. In questa PR c'e' solo la riga in `.gitignore` per non rimetterlo.
3. `UFFICIO/Officina/Test area/dj_t3e_head_renderer.cpp` (200 KB): vecchia copia di renderer.cpp di un turno di prova, nessuno la usa.
4. `SCAMBIO.md` (170 KB): quasi tutto blocchi CHECKPOINT automatici uguali ("TUTTO OK"). Spostare i blocchi fino al 30/11 in `archivio_per_claude/`, lasciando solo dicembre.
5. `UFFICIO/archivio_per_claude/fuori_posto/` (3 vecchi RIEPILOGO_MATTINA del capo, 21-27/11): si possono togliere.
6. `.locale_pronto_ollama`: file vuoto in git ma gia' nel .gitignore (marcatore della modalita' locale). Toglierlo da git solo se la modalita' Ollama non si usa piu'.
7. `UFFICIO/out/developer-junior/REVIEW_V47.md`: blocco V47 sostituito il 27/11; si puo' spostare in archivio.

## Per il prossimo ciclo (osservazioni, la lista dei blocchi la prepara l'altro thread)

- V48 e' finito nei fatti: W1, W3, W4, WJ1, WJ3, WG1 fatti; W2 non ha piu' niente da guadagnare senza i numeri veri del Pi 400 (p99 Mac/Linux 1-3 ms). Dal 13/12 14:15 developer e junior girano a vuoto e consumano crediti.
- Il @grafico fa decine di turni identici ("vg3 exit 0, niente da convertire"): nel prossimo ciclo va acceso solo quando Andrea cambia un PNG.
- I checkpoint automatici in SCAMBIO.md ripetono lo stesso blocco ogni turno: conviene scriverli solo quando qualcosa cambia.
- Un frame-hash nel `misura_pi` (come quello usato qui) darebbe agli agenti la prova "resa identica" fra prima e dopo, invece della sola dichiarazione nei commenti.
