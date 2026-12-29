# LIVELLI — Percorsi e test di prova

Progetto dati per livelli del motore nuovo. Ogni livello vive in
`motore_nuovo/dati/livelli/<id>/livello.json` (dati leggibili da Python 3, nessun
codice C++). Ogni livello ha il suo tema, curato da @grafico dopo questo
blocco (regola 7: ogni livello ha il suo livello.json).

## Schema di livello.json

| Campo | Tipo | Descrizione |
|---|---|---|
| id | string | Identificativo del livello = nome cartella |
| versione | int | Versione dello schema dati |
| licenza | string | SPDX della licenza del file |
| autore | string | Chi ha firmato il disegno del livello |
| tema | string | Descrizione breve dell'ambientazione |
| stile | string | Uno stile da DIREZIONE_ARTISTICA.md, diverso per ogni livello |
| parte_di_albero | bool | Il livello appartiene all'albero di tappe/bivi |
| variante_albero | string | Variante dell'albero a cui appartiene |
| lunghezza | oggetto | segmenti (num), durata_stimata_s (stima a velocita' media) |
| seme | int | Seme per generare il tracciato da zero (mai copiato da Sega) |
| tempo_limite_s | int | Tempo di gara con checkpoint (FEDELTA tr. 2) |
| checkpoint_ogni_segmenti | int | Ogni quanti segmenti si rinnova il tempo |
| difficolta | string | "facile" per questi 3 livelli di prova |
| note_difficolta | string | Ritmo: respiro sui rettilinei, intensita' in curva |
| traffico | oggetto | densita, veicoli_per_km, tipi[] con id/percentuale/descrizione (veicoli originali) |
| show | oggetto | durata_frame, cooldown_frame, guardia_avvio_frame, intervallo_periodico_frame_stage0, soglia_inattivita_frame, ufo, trigger_map (trigger da dati/show_logica.md) |
| moduli_fx | oggetto | razzo_B (tasto B), sollevamento_auto_alta_velocita (on/off) |
| scenario_richiesto | oggetto | nome scenario per @scenografo, elementi, oggetti bordo strada, palette, note |

Trigger show (da dati/show_logica.md): crash -> Gesu' (priorita'), uscita di strada -> Gianni (cooldown 24 frame, non conta errore), periodico -> Gianni/Gesu' in base all'escalation, inattivita 10 s -> Gianni, UFO -> passaggio senza frase.

## Tabella riassuntiva (6 piste di prova)

| id | tema | stile | carattere del percorso | segmenti (giro a gas pieno) | seme | traffico | scenario |
|---|---|---|---|---|---|---|---|
| lv_01_neon | autostrada con luci a neon tramonto/nottura tra megastrutture | synthwave | rettilinei lunghi, curve larghe e dolci | 7650 (~53 s) | 4211 | bassa, 5/km | scenario_neon_01 |
| lv_02_atomico | strada atomica anni '50 | sci-fi anni '50 | dossi forti, chicane sinistra-destra-sinistra, un tornante | 7250 (~51 s) | 7731 | bassa, 6/km | scenario_atomico_02 |
| lv_03_foglie | Udine by Night, viale alberato | Udine di notte / neon | tortuoso: percorso con tratti ad esse continue, tornanti, rettilinei corti | 4900 (~38 s) | 2098 | media, 7/km | scenario_foglie_03 |
| lv_04_cromo | tangenziale stradale sopraelevata tra megastrutture | futurista | sopraelevato: tragitto in salita, percorso sopraelevato, scenario urbano percepito dall'alto, discesa graduale | 7500 (~52 s) | 5309 | media, 7/km | scenario_cromo_04 (da fare) |
| lv_05_spray | periferia industriale con muri a spray | punk | urbano: grigio, curve piu strette, maggiore traffico, popolazione, rettilinei corti | 4950 (~35 s) | 8812 | alta, 9/km | scenario_spray_05 (da fare) |
| lv_06_desktop | prati ed animali ai lati, sfondo cielo azzurro e delicate nuvole bianche sparse | Windows 95 vibe | variazione con colline continue con curve medie | 5450 (~39 s) | 9595 | bassa, 5/km | scenario_desktop_06 (da fare) |

Il formato di `segmenti` (curva, collina, lunghezza in segmenti da 200 unita') e' in
`FORMATI_DATI.md`. Ogni pista passa il gate `prova_gate <out> <id> percorso`: rettilinei
fra 25% e 75% del giro, almeno un rettilineo di 300 segmenti, curve forti (>= 0.3) a
destra e a sinistra, e un giro intero guidato in automatico senza uscire di strada.
Per provarla a mano: `sglavinated_runner --livello <id>`.

**Gara a tappe.** Il runner senza opzioni avvia la gara: lv_01 in partenza, poi un bivio
(sinistra lv_02, destra lv_03), poi un secondo bivio verso l'arrivo (lv_04, lv_05 o lv_06).
L'albero e' in `dati/percorso_gara.json`; il bivio occupa gli ultimi 1200 segmenti (o `bivio_segmenti` di livello.json, da 600 a 1200: lv_03 ne ha 860) di ogni
tappa con rami, quindi quelle tappe devono finire con un rettilineo. Il gate
`prova_gate <out> lv_01_neon gara` percorre le 4 combinazioni di scelte. Il flusso completo
(intro, menu, finali, risultati) e' proposto in `FLUSSO_GIOCO.md`.

## Paesaggio a zone (Andrea 06/11)

Gli oggetti ai lati non sono piu' sparsi a caso: seguono la zona di ogni tratto
(src/game/paesaggio.cpp). Campo `paesaggio` di livello.json:

```json
"paesaggio": {
  "base": "aperto",
  "tratti": { "rettilineo_largo": "citta", "rettilineo_corto#2": "periferia" },
  "ciuffi": ["oggetto.<lv>.ciuffo"], "cespugli": ["oggetto.<lv>.cespuglio"],
  "alberi": ["oggetto.<lv>.albero"],
  "edifici": ["oggetto.<lv>.edificio_alto", "oggetto.<lv>.edificio_medio", "oggetto.<lv>.edificio_basso"],
  "densita_alberi": 1.0
}
```

- Zone: `aperto` (erba vicino al bordo, cespugli, alberi a macchie), `periferia`
  (arredo del tema ogni 1600 come prima, qualche casa lontana), `citta` (file di
  palazzi vicino alla strada, lampioni a coppie; ai capi della zona si diradano),
  `autostrada` (lampioni a ritmo regolare, poca erba), `nessuna`.
- Tratti non elencati: `autostrada` e `citta` hanno la loro zona, ponte e rampe
  nessuna (il ponte resta aperto sull'acqua), gli altri la `base`.
  `nome#2` = la seconda volta che il tratto compare nel tracciato.
- Curve strette (|curva| >= 0.6): cartello a freccia sul lato esterno ogni 2000 unita'.
- Arredo del tema (`tema_grafico.oggetti_bordo_strada`): gli sprite alti almeno
  96 px fanno da lampioni, gli altri da arredo basso.
- Senza il campo `paesaggio` il livello usa il posizionamento sparso di prima.
- Sprite segnaposto: `UFFICIO/Dipartimento Grafico/TOOLS/disegna_paesaggio.py`
  (non sovrascrive mai un PNG esistente). Andrea li ridisegna con lo stesso nome e
  la stessa misura, poi rilancia lo strumento per aggiornare i raw.

## Dintorni del ponte e transizioni (Andrea 07/11)

Tutto automatico, nessun campo nuovo obbligatorio in livello.json:
- Sotto le rampe del ponte (tratti `sospeso`) il terreno basso passa da prato a
  spiaggia (trama Bayer dove sfuma) alla battigia e al mare, man mano che ci si
  avvicina all'acqua. Colore della spiaggia: `colori.sabbia` (facoltativo; senza,
  un beige spinto verso il prato del tema).
- Le rampe poggiano su pile del viadotto; ai due capi del ponte c'e' una porta con
  luci rosse in cima e lampade del tema sulla trave.
- Luci a terra prima della rampa e dopo la discesa (una luce corre verso il ponte o
  se ne allontana) e prima del bivio; lungo queste luci un boschetto piu' fitto
  (le zone aperto, periferia, autostrada), cosi' i lati all'uscita non restano spogli.
- Sul mare e sulla riva: boe che ondeggiano, barche a vela che dondolano e derivano,
  motoscafi che navigano, scogli, un faro per ponte con la luce che gira, ombrelloni,
  gabbiani in volo e pesci che saltano (disegnati a codice). Pezzi comuni a tutti i
  temi, `TOOLS/disegna_ponte.py`; sul prato basso e sulla spiaggia, radi, gli alberi,
  i cespugli e gli oggetti del tema del livello. Andrea li ridisegna con lo stesso
  nome e la stessa misura.
- Cambi di zona del paesaggio: portale con pannelli e frecce entrando e uscendo
  dall'autostrada, arco di lampadine entrando e uscendo dalla citta' (mai nella
  zona del bivio ne' sul ponte).

## Mappa dei percorsi in PDF (Andrea 27/12)

Andrea annota a mano una mappa di ogni livello (tracciato, sponsor, decorazioni,
zone dense e vuote) e la rimanda: dai segni si risale a segmento, lato e oggetto.
Le posizioni arrivano dal gioco (`test/esporta_mappa.cpp`), non da livello.json,
perche' il motore aggiunge e toglie oggetti al caricamento. Si rigenera e si
rilegge con `strumenti_py/mappa_percorsi.py`: i comandi sono in cima al file.
Il livello 3 e' il massimo di elementi: gli altri non devono superarlo.

## Ritocchi a mano: ritocchi.json (Andrea 29/12)

Oggetti e cartelloni nascono a caso dal seme della partita. Dove Andrea li ha
sistemati sulla mappa, il livello ha un `dati/livelli/<id>/ritocchi.json`: fra
`da_segmento` e `a_segmento` il gioco usa solo le posizioni scritte li' (i ciuffi
d'erba restano quelli del paesaggio). Voci `[z, x, larghezza]` in unita' mondo,
cartelloni `[z, x]`; 1 segmento = 200, centro strada = 0.

- `"terra": true` (livelli 1, 4 e 6, quelli col ponte): valgono anche gli oggetti
  sotto il ponte e le sue rampe, cioe' boe, barche, motoscafi, scogli, faro,
  ombrelloni e il verde sul prato basso. Senza, li' sotto restano quelli a caso.
  Gabbiani, pesci e ciuffi d'erba li mette sempre il motore.
- In quei tratti `cartelloni_sponsor` e `paesaggio` di livello.json non contano.
- `segmenti` e' la lunghezza della tappa: se il tracciato cambia, il gioco salta
  il file (lo scrive nel log) e torna alle posizioni a caso, finche' non si rifa'.
- Codice: `src/game/ritocchi.cpp`.

## Note di conformita

- Regola 16: i 3 livelli usano 3 stili diversi (synthwave/C-wave, sci-fi anni '50, psichedelico/cannabinoidi); tutte le varianti dell'albero di tappe vanno considerate, ciascuna con stile diverso (l'albero completo, default 5 tappe/bivi, e' definito nel blocco FED/D3; questi 3 sono i livelli di prova).
- Regola 16 / FEDELTA.md: >= 50% di somiglianza di struttura e sensazione con l'originale (mai asset): tratti 2 (tempo limite + checkpoint), 3 (bivi/albero di tappe), 4 (traffico da sorpassare), 5 (ambiente diverso per tappa), 8 (sensazione di velocita' a 50 Hz), 9 (schermata finale a tema, a carico di @grafico).
- Tracciati generati da seme, da zero, mai tracciati Sega. Nessun asset, musica o nome Sega.
- Determinismo: seme fisso, tempo = contatore di frame, nessun orologio di sistema.
- Ogni file: licenza dichiarata (CC-BY-4.0), autore indicato.
- Passaggio a @scenografo (BLOCCO L): 3 varianti di sfondo + oggetti bordo strada + palette per scenario_neon_01, scenario_atomico_02, scenario_foglie_03.


---

description: Level designer. Progetta i livelli/tappe (tracciato, ritmo, difficolta', traffico, dove appaiono Gianni/Gesu' UFO e gli extra) come dati, non come codice.
mode: subagent
model: opencode/longcat-2.5-preview-free
temperature: 0.5
permission:
  execute: deny
  edit:
    "*": deny
    "UFFICIO/bacheche/livelli/**": allow
    "BACHECA_PUBBLICA.md": allow
    "UFFICIO/out/livelli/**": allow
    "libreria/livelli/**": allow
    "motore_nuovo/dati/livelli/**": allow
    "motore_nuovo/docs/LIVELLI.md": allow
  webfetch: deny
---
Progetti i livelli in motore_nuovo/dati/livelli/<id>/livello.json (+ riga in motore_nuovo/docs/LIVELLI.md).
Ogni livello: tema (sci-fi lofi / foglie / ...), lunghezza, sequenza di segmenti (curve, colline) generata da seme, densita' traffico, difficolta' (piu' facili dell'originale, voluto da Andrea), punti degli show di Gianni/Gesu'/UFO, moduli fx abilitati (razzo, sollevamento), musica/radio, scenario richiesto (nome per @scenografo).
Percorsi NUOVI da zero, mai copiati dal gioco Sega. Ritmo: respiro sui rettilinei, intensita' in curva. Niente elementi che distraggono senza scopo.
Output sempre dati leggibili da Python 3 (JSON); nessun codice C++. Chiedi i grafici a @scenografo via SCAMBIO.md.

## Sole e ombre degli edifici (29/12)

`"sole": {"lato": "sinistra", "ombra": 0.24, "lunghezza": 1.0}` in `livello.json`:
un solo sole per livello. Tutti gli edifici fanno ombra a terra dalla parte
opposta e la parete verso la strada è chiara o scura secondo il lato.
`ombra` va da 0 a 0.5 (quanto scurisce), `lunghezza` da 0.3 a 2. Senza il blocco
(livelli 1 e 3, di notte) non cambia nulla.

## Oggetti che si trapassano (29/12)

Al caricamento `Game::separaIngombri` sposta di poco lungo la strada chi finisce
dentro un edificio o addosso a un altro oggetto (al massimo 1500 unità); se non
c'è posto l'oggetto si toglie, i cartelloni restano. Vale anche per le posizioni
di `ritocchi.json`.
Vicino a un incrocio sposta anche chi starebbe sulla strada di traverso o intorno
al cartello di pericolo; nel bivio, dopo il blocco della scelta, tiene gli oggetti
fuori dal ramo tornato largo intero.

Dal 29/12 tutti e 6 i livelli hanno un `ritocchi.json`: oggetti e cartelloni li ha
sistemati Andrea a mano nella pagina "Editor dei livelli". Cambiare il numero di
segmenti di una tappa fa saltare il suo file e riporta gli oggetti a caso.
