# Guida grafica per Andrea: quali PNG disegnare

Regola d'oro: **stesso nome, stessa misura, PNG RGBA con fondo trasparente**.
Metti il tuo file al posto di quello esistente, poi dalla cartella `sglavinated_src` lancia:

    python3 motore_nuovo/strumenti_py/png_a_raw.py

e rilancia il gioco. (Se un tipo di file non viene convertito da quello script, chiedi a Claude.)
Tutti i percorsi qui sotto partono da `GRAFICA/`.
Stile: palette piccola (max 16 colori per sprite) + dithering (Bayer, Atkinson, halftone), pixel art.
Gli agenti non sovrascrivono mai un tuo PNG.

## Il corsivo (START, PAUSE, WINNER)

Si ritocca in `GRAFICA/ui/font/corsivo/corsivo.png`, accanto alla font dell'HUD: bianco su nero, 1 pixel = 1 quadretto, una parola ogni 8 righe, alta 5 pixel.
Non c'e' uno script da lanciare: si salva il PNG, si ricompila e il gioco e' aggiornato. Le lettere si possono allargare o spostare; quelle vicine non devono toccarsi, nemmeno in diagonale, se no l'onda di WINNER le conta come una sola.
Le misure a schermo (START 6 volte, PAUSE e WINNER 3) stanno nel codice.

## Palette dei livelli

Ogni livello ha la sua palette in `scenari/<livello>/palette.json`: 12 colori con un nome e il valore `rgb`, piu' `trasparente`.
E' il riferimento per disegnare o ritoccare la grafica di quel livello, per Andrea e per gli agenti: si parte da questi colori e per le sfumature si usa il dithering.

- **Oggetti comuni:** gli oggetti di `scenari/comuni/oggetti/` (faro, barche, boa, scoglio, ombrellone, frecce di curva, guardrail, galleria) compaiono in tutti i livelli e hanno la loro `scenari/comuni/palette.json`. Quella palette non ha colori propri: ogni voce ha lo stesso nome e lo stesso `rgb` di una voce delle palette dei livelli o dei loro sfondi. Se si cambia un colore in un livello, il comando qui sotto lo cambia anche li'.
- **Pubblico:** la gente ai bordi (`sprite/pubblico/`) usa la stessa palette `comuni`: la legge `TOOLS/disegna_pubblico.py`, che ridisegna le persone (per cambiare solo un colore non serve lanciarlo).
- **Sfondo e oggetti insieme:** le palette partono dai colori dello `skyline.png` e ci accordano quelli degli oggetti. I neri sono tinti (blu, prugna, verde), mai 0,0,0, e gli accenti non sono mai saturi puri (255,0,255 ecc.).
- **Pochi colori, usati ovunque:** sfondo e oggetti di un livello usano solo quei 12 colori, senza due toni quasi uguali (per esempio lime e giallo). I livelli 1, 4, 5 e 6 hanno valori vicini a quelli del Mega Drive, i livelli 2 e 3 e gli sfondi di 5 e 6 quelli di prima (Andrea 29/12): lo stesso nome puo' quindi avere due valori. Una sfumatura si fa a trama con due colori della palette, non con un colore nuovo.
- **Livello 1, un tono in piu':** `ombra_palazzi` sta solo nello `skyline.png`, sul lato in ombra dei palazzi, a meta' fra il blu del cielo e il grigio dei muri (Andrea 29/12).
- **Livelli 5 e 6, sfondo a parte:** `skyline.png` e cielo usano `palette_sfondo.json`, nella stessa cartella; oggetti, erba e cordoli usano `palette.json`. Si cambiano allo stesso modo.
- **Si puo' cambiare:** per aggiustare un colore si modifica il suo `rgb`, per variare si sostituisce una voce. Restano 13 voci (12 colori; `lv_01_neon` e `comuni` ne hanno 13), nomi diversi, `trasparente` per ultima.
- **Il gioco non legge questo file:** i colori cambiati arrivano in gara con il comando qui sotto. Erba, cielo e cordoli stanno in `motore_nuovo/dati/livelli/<livello>/livello.json`, voce `colori`, con valori della palette (solo `erba_alt`, la striscia scura del prato, e' la stessa erba piu' scura).

### Cambiare un colore

1. Apri `GRAFICA/scenari/<livello>/palette.json` e cambia il valore `rgb` del colore. Vanno bene i tre numeri (`[47, 220, 245]`) o il codice di Coolors tra virgolette (`"2FDCF5"`).
2. Dalla cartella `sglavinated_src` lancia:

       python3 "UFFICIO/Dipartimento Grafico/TOOLS/applica_palette.py"

3. Ricompila e avvia il gioco.

Il comando sostituisce il colore vecchio con quello nuovo in oggetti, sfondo, erba, cielo e cordoli, e nei colori dei finali. Non ridisegna niente: i ritocchi fatti a mano restano.
Un colore con lo stesso nome e lo stesso valore cambia in tutti i livelli che lo usano, negli oggetti comuni, nel pubblico e negli sponsor. Per cambiarlo solo in quel livello aggiungi `--solo-qui`.
Con `--prova` dice cosa cambierebbe, senza scrivere niente. Per tornare indietro rimetti il valore di prima e rilancia.
`GRAFICA/scenari/palette_nei_disegni.json` lo aggiorna il comando: non va modificato a mano.
Restano fuori auto, traffico, rivali, HUD e luci di notte, che non usano queste palette.

Per vedere o variare una palette su Coolors (massimo 10 colori per pagina, quindi due link; poi si riporta il valore in `palette.json`):

| Palette | | |
|---|---|---|
| `lv_01_neon` | [colori 1-7](https://coolors.co/000034-17173f-343474-47475e-b3b4de-f4f1ff-34ceff) | [colori 8-13](https://coolors.co/ce34ac-ce3434-ffce57-57ffce-005734-26264a) |
| `lv_02_atomico` | [colori 1-6](https://coolors.co/2e1c28-5e4040-a06060-755775-bd712e-24452e) | [colori 7-12](https://coolors.co/4f9468-86d6c0-d9c38a-fbe8b0-f79a52-f0647c) |
| `lv_03_foglie` | [colori 1-6](https://coolors.co/0f0a19-2b1840-3a4358-7f8490-f4f1ff-8e5cc4) | [colori 7-12](https://coolors.co/d93cb8-b2e85c-27583a-93503a-f79a52-d6293a) |
| `lv_04_cromo` | [colori 1-6](https://coolors.co/000034-343474-343457-340057-5734ac-7457ff) | [colori 7-12](https://coolors.co/005774-00acce-34ceff-7f8490-b3b4de-f4f1ff) |
| `lv_05_spray` | [colori 1-6](https://coolors.co/2b2b33-575774-7f8490-bdc1ca-f4f1ff-907457) | [colori 7-12](https://coolors.co/ac9074-34ac57-ffce57-ce3434-3474ce-ce34ac) |
| `lv_05_spray/sfondo` | [colori 1-8](https://coolors.co/2b2b33-5a5a66-7f8490-bdc1ca-f4f1ff-7a6a55-745734-907457) | [colori 9-15](https://coolors.co/a89d86-2fae4e-27583a-ffcf4a-d6293a-2f7fc6-d93cb8) |
| `lv_06_desktop` | [colori 1-6](https://coolors.co/003434-345790-0074ce-3490ff-7f8490-bdc1ca) | [colori 7-12](https://coolors.co/f4f1ff-007457-34ac57-90ff57-ff3490-ffacce) |
| `lv_06_desktop/sfondo` | [colori 1-6](https://coolors.co/122b30-406080-1978d5-3f95ea-7f8490-bdc1ca) | [colori 7-12](https://coolors.co/f4f1ff-13754f-2fae4e-94ea3e-ea3e94-ffa0d3) |
| `comuni` | [colori 1-7](https://coolors.co/000034-343457-7f8490-bdc1ca-f4f1ff-fbe8b0-a89d86) | [colori 8-13](https://coolors.co/93503a-ce3434-ffce57-3474ce-34ceff-34ac57) |

## 1. Auto del giocatore (pose disegnate da Andrea, decisione 06/11)

Colori: 15 in tutto piu' il trasparente, gli stessi per tutte le pose e per gli stop (Andrea 29/12). Nomi e valori sono in `sprite/giocatore_pose/palette.json`; `applica_palette.py` non li tocca.

Cartella: `sprite/giocatore_pose/`. Auto vista **da dietro e un po' dall'alto** (tre quarti), come le referenze.
Tutte le pose hanno la **stessa misura del PNG della dritta** (oggi 42x25: i margini vuoti vengono tagliati da soli).
Il gioco le ingrandisce a scala intera fino a circa 52 px di larghezza (la tua rossa oggi e' x2).

| File | Cosa disegnare | Obbligatoria |
|---|---|---|
| `auto_dritta.png` | auto dritta (c'e' gia': la tua rossa) | si' |
| `auto_sx1.png` ... `auto_sx4.png` | curva a sinistra, da appena girata (1) a sterzo pieno (4): si vede sempre di piu' il fianco destro e il muso va a sinistra | consigliate |
| `auto_dx1.png` ... `auto_dx4.png` | curva a destra | no (se mancano il gioco specchia le sx) |
| `auto_salita.png`, `auto_discesa.png` | dritta in salita / in discesa | no |

Se una posa manca il gioco usa la piu' vicina e inclina un po' l'auto. Dopo aver salvato i PNG lancia
`python3 "UFFICIO/Dipartimento Grafico/TOOLS/converti_pose_auto.py"`.
Il motore aggiunge da solo: ombra, sollevamento in velocita', rotazione nel ribaltamento, scodata, fumo e scintille.
Le pose `auto_sx1..sx4.png` che trovi ora sono segnaposto generati da `TOOLS/genera_pose_sterzo.py` partendo dalla tua dritta: la parte alta scivola verso l'interno della curva, compare il fianco destro e la ruota anteriore sinistra sterzata. Servono a provare la sensazione di curva; ridisegnale sopra a mano (stesso nome, stessa misura) e lo script non le tocchera' piu'. Se cambi la dritta e vuoi rigenerarle: `python3 "UFFICIO/Dipartimento Grafico/TOOLS/genera_pose_sterzo.py" --sovrascrivi`, poi `converti_pose_auto.py`.

Fanali e stop sono nel tuo disegno. Lo stop acceso in frenata e' un PNG a parte, `auto_stop.png`: stessa misura della posa dritta, solo i pixel dei fanali accesi, tutto il resto trasparente. Il gioco lo sovrappone quando freni. Per le altre pose: `auto_stop_sx1.png` ecc. (facoltativi; senza, quella posa frena senza stop accesi). La prima versione l'ha fatta Claude dai tuoi fanali: ridisegnala pure. Le ammaccature le aggiunge il motore (puntini scuri e graffi chiari), non vanno disegnate.

## 2. Il resto che si vede gia' in gioco

| Cosa | Dove | Misura |
|---|---|---|
| Rivali (7 colori) | `sprite/rivali/auto_rivale_<colore>_retro.png` | 48x24 |
| Traffico (4 veicoli) | `sprite/traffico/traffico_<nome>_retro.png` | quella del file attuale (34-42 x 22-32) |
| Pubblico all'arrivo | `sprite/pubblico/pubblico_<a/b>_<giu/su>.png` | 40x26 |
| Cartelloni sponsor | `sponsor/<sponsor>/cartellone.png` (uno solo per sponsor; colori in `sponsor/palette.json`) | 128x64 |
| Parapetto del ponte / guardrail | `scenari/comuni/oggetti/parapetto.png` / `guardrail.png` | 32x48 / 48x32 |
| Skyline e oggetti di ogni livello | il file indicato in `CATALOGO_GRAFICO.json` (campo `file`) della voce `scenario.<livello>.skyline` o dell'oggetto | quella del file attuale (skyline 256x128) |

Per sapere quale PNG diventa quale sprite nel gioco: in `CATALOGO_GRAFICO.json` ogni voce ha `file` (il tuo PNG)
e, quando c'e', `raw` (il file che legge il motore).
