# Effetti campionati

- `voce_sterzo.wav`: jingle vocale dello sterzo (Andrea 18/11, "steer-wicked").
  Suona insieme allo stridio delle gomme quando si sterza forte in curva,
  al massimo una volta per curva e solo nel 15% delle occasioni, come evento
  raro (vedi `VOCE_STERZO_*` in `src/game/game.cpp`).
  Formato leggero per il Pi: mono, 8 bit, 11025 Hz (~25 KB). Fade in/out
  sono quelli di Andrea nel file: la conversione toglie solo il silenzio.
  Monofonico: se la voce sta gia' suonando non riparte e non si sovrappone.

Per sostituirlo con un'altra voce, stesso nome, convertita cosi':

    ffmpeg -i originale.wav -af "areverse,silenceremove=start_periods=1:start_threshold=-60dB,areverse,silenceremove=start_periods=1:start_threshold=-60dB,lowpass=f=5000" -ar 11025 -ac 1 -c:a pcm_u8 voce_sterzo.wav

Il gioco legge anche WAV a 16 bit, quindi va bene anche senza convertire.

- `stridio.wav`: stridio delle gomme (Andrea 21/12: quello di prima era troppo
  alto e finto). Registrazione vera di un'auto: Freesound 71739, "Chrysler LHS
  tire squeal 04" di audible-edge, licenza CC0 (https://freesound.org/s/71739/).
  Tratto da 10.6 a 13.9 s, rallentato a 0.6 (tono da circa 940 a 565 Hz), acuti tagliati a 2200 Hz,
  volume pareggiato, coda sfumata nell'inizio: gira in continuo senza scatti.
  Mono, 16 bit, 22050 Hz, 5 s. Volume: `STRIDIO_CAMPIONE_VOLUME` in
  `src/audio/mixer.cpp`. Senza il file il gioco usa uno stridio di sintesi.
- `pattinata.wav`: gomme che bruciano quando le ruote pattinano (partenza e
  ripartenza da fermi). Registrazione vera: Freesound 628044, "palenie_opon" di
  monosfera, licenza CC0 (https://freesound.org/s/628044/). Tratto da 3 a 8 s,
  rallentato a 0.8, acuti tagliati a 2500 Hz, in giro continuo. Mono, 16 bit,
  22050 Hz, 5.7 s. Andrea ha scelto di usare tutti e due i suoni (21/12).
  Senza il file, chi pattina usa `stridio.wav`.
- `botta.wav`: urto con un'altra auto e incidenti (Andrea 31/12: quello di
  sintesi sembrava plastica). Due registrazioni vere sovrapposte, CC0: colpo su
  una portiera, Freesound 340539 di mickyman5000 (https://freesound.org/s/340539/),
  e lamiera, Freesound 321482 "Metal Hit 2" di dslrguide (https://freesound.org/s/321482/).
  Acuti tagliati a 5000 Hz. Mono, 16 bit, 22050 Hz, 0,55 s. Volume: `BOTTA_VOLUME`.
- `paletto.wav`: paletto abbattuto (Andrea 31/12). Palo di metallo, Freesound
  57918 "metal pole" di denalwa (https://freesound.org/s/57918/), rallentato a
  0,8, con sotto un po' della portiera di sopra. CC0. Mono, 16 bit, 22050 Hz,
  0,4 s. Volume: `PALETTO_VOLUME`.
  Senza questi due file il gioco usa i suoni di sintesi. Per cambiarli basta un
  altro WAV mono con lo stesso nome; l'urto si sente per 0,6 s al massimo.
