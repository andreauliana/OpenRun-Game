# OpenRun su Android (blocco nuovo, 13/12)

Solo file nuovi: il motore, il runner desktop e il codice approvato non cambiano.

| File | Cosa fa |
|---|---|
| `../src/runner_android/main_android.cpp` | Runner Android: copia i dati, schermo intero, touch, pad |
| `app/jni/CMakeLists.txt` | Compila `libmain.so` con il nucleo (CMakeLists del motore usato com'è) e SDL2 |
| `app/build.gradle` | APK: mette `motore_nuovo/dati` e `GRAFICA/sponsor` dentro l'APK con l'elenco dei file |
| `app/src/main/...` | Manifest (orizzontale, schermo intero), attività, icona dal logo |
| `prepara_sdl.sh` | Scarica SDL2 2.32.10 in `terzeparti/` (non va su GitHub) |
| `../../../../.github/workflows/android_apk.yml` | Costruisce l'APK su GitHub |

## Avere l'APK

GitHub lo costruisce da solo quando cambiano questi file. Per il gioco aggiornato
dopo altre modifiche: GitHub > Actions > "APK Android" > Run workflow.
Dal telefono: pagina Releases del repository > "OpenRun Android (anteprima)" >
scarica il file `.apk` > aprilo (Android chiede di permettere l'installazione
da quella app, una volta sola).

Firma: `app/openrun-prova.keystore` (password `android`) e' una chiave di prova pubblica,
uguale per tutte le build, cosi' l'APK nuovo si installa sopra il vecchio e tiene i record.
Per il Play Store serve un'altra chiave, privata.

## Comandi touch (prima versione)

- terzo sinistro dello schermo: volante, il dito a destra o a sinistra del centro sterza (analogico);
- centro: tocco in alto = su, in basso = giù, in mezzo = Start;
- terzo destro: in alto gas, in basso freno;
- tasto Indietro di Android = Start (pausa). Si esce con ESCI dal menu.

Un pad Bluetooth funziona come sul Mac (stessa mappa di tasti).

## Al primo avvio

I dati (circa 8 MB) si copiano nella memoria interna dell'app. Con un APK nuovo
si ricopiano solo se sono cambiati; `config.json` e `salvataggi/` restano.

## Compilare in locale (facoltativo)

Serve Android Studio (o SDK + NDK + Gradle 8.11). Poi:
`sh prepara_sdl.sh` e `gradle -p . assembleDebug` da questa cartella.
