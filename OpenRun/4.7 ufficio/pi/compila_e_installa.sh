#!/bin/sh
# Sostituito da install_retropie.sh in questa cartella pi/ (scarica l'ultima main,
# compila, aggiunge OpenRun al menu Ports e spiega come si gioca).
# Questo file resta solo per chi lancia ancora il vecchio comando.
exec bash "$(cd "$(dirname "$0")" && pwd)/install_retropie.sh" "$@"
