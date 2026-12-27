# Guida grafica per Andrea: quali PNG disegnare

Regola d'oro: **stesso nome, stessa misura, PNG RGBA con fondo trasparente**.
Metti il tuo file al posto di quello esistente, poi dalla cartella `sglavinated_src` lancia:

    python3 motore_nuovo/strumenti_py/png_a_raw.py

e rilancia il gioco. (Se un tipo di file non viene convertito da quello script, chiedi a Claude.)
Tutti i percorsi qui sotto partono da `GRAFICA/`.
Stile: palette piccola (max 16 colori per sprite) + dithering (Bayer, Atkinson, halftone), pixel art.
Gli agenti non sovrascrivono mai un tuo PNG.

## Palette dei livelli

Ogni livello ha la sua palette in `scenari/<livello>/palette.json`: 15 colori con un nome e il valore `rgb`, piu' `trasparente`.
E' il riferimento per disegnare o ritoccare la grafica di quel livello, per Andrea e per gli agenti: si parte da questi colori e per le sfumature si usa il dithering.

- **Oggetti comuni:** gli oggetti di `scenari/comuni/oggetti/` (faro, barche, boa, scoglio, ombrellone, frecce di curva, guardrail, galleria) compaiono in tutti i livelli e hanno la loro `scenari/comuni/palette.json`. Quella palette non ha colori propri: ogni voce ha lo stesso nome e lo stesso `rgb` di una voce delle palette dei livelli. Se si cambia un colore in un livello, va cambiato anche li'. Un livello puo' prendere da li' i colori che non sono suoi: segnaletica, legno, metallo, mare.
- **Sfondo e oggetti insieme:** le palette partono dai colori dello `skyline.png` e ci accordano quelli degli oggetti. I neri sono tinti (blu, prugna, verde), mai 0,0,0, e gli accenti non sono mai saturi puri (255,0,255 ecc.).
- **Si puo' cambiare:** per aggiustare un colore si modifica il suo `rgb`, per variare si sostituisce una voce. Restano 16 voci, nomi diversi, `trasparente` per ultima.
- **Non ricolora il gioco:** il gioco non legge questo file. Un colore cambiato qui si vede in gara solo dopo aver ritoccato e convertito i PNG. Erba, cielo e cordoli stanno in `motore_nuovo/dati/livelli/<livello>/livello.json`, voce `colori`.

Per vedere o variare una palette su Coolors (massimo 10 colori per pagina, quindi due link; poi si riporta il valore in `palette.json`):

| Palette | | |
|---|---|---|
| `lv_01_neon` | [colori 1-8](https://coolors.co/0b0d21-17173f-2d2a6e-3c3c50-b3b4de-f4f1ff-24e8f0-8a3ffc) | [colori 9-15](https://coolors.co/f22cc0-ff8be0-e8274f-ffcf4a-d9f24f-6df2a0-0e5c4a) |
| `lv_02_atomico` | [colori 1-8](https://coolors.co/2e1c28-5e4040-a06060-a86428-806080-24452e-4f9468-92c98a) | [colori 9-15](https://coolors.co/86d6c0-fbe8b0-f79a52-f0647c-a8324c-c8c8d0-708aa8) |
| `lv_03_foglie` | [colori 1-8](https://coolors.co/0f0a19-2b1840-3a4358-9aa0b0-8e5cc4-d93cb8-ff9adf-b2e85c) | [colori 9-15](https://coolors.co/3fa34d-27583a-12301f-5f5048-93503a-d3a27f-f5b04a) |
| `lv_04_cromo` | [colori 1-8](https://coolors.co/120f33-282850-4a5068-402040-6040a0-6060a0-8462e6-10303f) | [colori 9-15](https://coolors.co/1f5a70-1aa6c9-2fdcf5-d6cc9a-8f90ab-c4c7dc-eaf3ff) |
| `lv_05_spray` | [colori 1-8](https://coolors.co/2b2b33-2f241e-5a5a66-8d8d9f-bebec6-f5f3ee-7a6a55-a89d86) | [colori 9-15](https://coolors.co/465434-a3b368-ebdf6a-f7bf2f-d6293a-2f7fc6-c43fb4) |
| `lv_06_desktop` | [colori 1-8](https://coolors.co/122b30-406080-156abe-3f95ea-7f8490-bdc1ca-e6e8ee-ffffff) | [colori 9-15](https://coolors.co/13754f-2fae4e-94ea3e-ea3e94-c42fc0-ff7ac0-ffc2e0) |
| `comuni` | [colori 1-8](https://coolors.co/0b0d21-3a4358-7f8490-bebec6-f5f3ee-fbe8b0-a89d86-93503a) | [colori 9-15](https://coolors.co/d6293a-a8324c-ffcf4a-f5b04a-2f7fc6-2d2a6e-2fdcf5) |

## 1. Auto del giocatore (pose disegnate da Andrea, decisione 06/11)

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
