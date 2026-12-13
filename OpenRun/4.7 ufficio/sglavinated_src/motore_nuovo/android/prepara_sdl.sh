#!/bin/sh
# Scarica i sorgenti di SDL2 (licenza zlib) in android/terzeparti/SDL2.
# Servono alla build Android: la parte C si compila con l'NDK, la parte Java
# (org.libsdl.app) entra nell'APK. Uso: sh prepara_sdl.sh
set -e
VERSIONE="2.32.10"
QUI="$(cd "$(dirname "$0")" && pwd)"
DEST="$QUI/terzeparti/SDL2"
if [ -f "$DEST/VERSIONE_SCARICATA" ] && [ "$(cat "$DEST/VERSIONE_SCARICATA")" = "$VERSIONE" ]; then
    echo "SDL2 $VERSIONE gia' presente in $DEST"
    exit 0
fi
rm -rf "$DEST"
mkdir -p "$QUI/terzeparti"
TMP="$QUI/terzeparti/sdl.tar.gz"
curl -fsSL -o "$TMP" "https://github.com/libsdl-org/SDL/releases/download/release-$VERSIONE/SDL2-$VERSIONE.tar.gz"
tar -xzf "$TMP" -C "$QUI/terzeparti"
mv "$QUI/terzeparti/SDL2-$VERSIONE" "$DEST"
rm -f "$TMP"
echo "$VERSIONE" > "$DEST/VERSIONE_SCARICATA"
echo "SDL2 $VERSIONE pronta in $DEST"
