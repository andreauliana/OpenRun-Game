#!/bin/sh
# SPDX-License-Identifier: MIT
# UJ3 (V51): lancia prova_core_pari su un livello, tramite wrapper.
# I binari in build/ si eseguono solo dai wrapper assegnati (README Officina).
# Uso: sh UFFICIO/Officina/TOOL/prova_core_pari.sh <livello> [cartella_out]
set -u
cd "$(dirname "$0")/../../.." || exit 9
LIVELLO="${1:-}"
OUT="${2:-UFFICIO/Officina/Test area/v51_uj3_core}"
if [ -z "$LIVELLO" ]; then
  echo "Uso: sh UFFICIO/Officina/TOOL/prova_core_pari.sh <livello> [cartella_out]"
  exit 2
fi
mkdir -p "$OUT" || exit 10
exec "UFFICIO/Officina/build/prova_core_pari" "$OUT" "$LIVELLO"
