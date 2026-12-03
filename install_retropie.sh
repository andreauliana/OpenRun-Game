#!/usr/bin/env bash
# OpenRun: installatore per Raspberry Pi 400 con RetroPie.
#
# Una riga sola, dal terminale del Pi (F4 da EmulationStation, oppure ssh):
#   curl -sL https://raw.githubusercontent.com/andreauliana/OpenRun-Game/main/install_retropie.sh | bash
#
# Cosa fa:
#   1. installa con apt solo i pacchetti che mancano, senza aggiornare quelli presenti
#      (RetroPie ha la sua SDL2 e resta com'e');
#   2. scarica da GitHub l'ultima versione di main (la stessa che gira sul Mac) in ~/OpenRun-Game,
#      o la aggiorna se c'e' gia', tenendo i salvataggi del Pi;
#   3. compila il gioco;
#   4. scrive un solo file: ~/RetroPie/roms/ports/OpenRun.sh (voce "OpenRun" nel menu Ports).
# Non tocca emulatori, configurazioni di RetroPie o altri file. Per aggiornare: rilancia la stessa riga.

set -u

REPO_URL="https://github.com/andreauliana/OpenRun-Game"
DEST="${OPENRUN_DIR:-$HOME/OpenRun-Game}"
PORTS="$HOME/RetroPie/roms/ports"
LANCIATORE="$PORTS/OpenRun.sh"

errore() {
    echo
    echo "ERRORE: $1"
    [ $# -gt 1 ] && echo "        $2"
    echo "Installazione interrotta."
    exit 1
}

# Tutto dentro main(): con "curl | bash" bash legge lo script intero prima di partire,
# cosi' apt o sudo non possono "mangiarsi" le righe successive.
main() {
[ "$(id -u)" -ne 0 ] || errore "non lanciarlo con sudo o come root." \
    "Usa la riga normale: la password la chiede lo script solo quando serve."
[ -d "$HOME/RetroPie" ] || errore "non trovo la cartella ~/RetroPie." \
    "Questo installatore e' per un Pi con RetroPie (utente pi)."

# Una cartella ~/OpenRun-Game copiata a mano (non scaricata con git) non si tocca.
if [ -e "$DEST" ] && [ ! -d "$DEST/.git" ]; then
    echo "Avviso: $DEST esiste ma non e' una copia scaricata da GitHub: la lascio com'e'."
    DEST="$HOME/OpenRun-Game-github"
    echo "        Uso $DEST"
fi
SRC="$DEST/OpenRun/4.7 ufficio/sglavinated_src"
MOTORE="$SRC/motore_nuovo"
BUILD="$MOTORE/build_pi"

# 1. Pacchetti
echo "1/5 Controllo i pacchetti necessari"
manca() { for p in "$@"; do dpkg -s "$p" >/dev/null 2>&1 || printf '%s ' "$p"; done; }
MANCANTI="$(manca git cmake g++ make pkg-config libsdl2-dev)"
if [ -n "$MANCANTI" ]; then
    echo "    Installo: $MANCANTI(chiede la password del Pi, di solito: raspberry)"
    sudo apt-get update || errore "apt-get update non riuscito." "Il Pi e' collegato a internet?"
    # shellcheck disable=SC2086  # lista di pacchetti separati da spazi
    sudo apt-get install -y --no-upgrade $MANCANTI || errore "installazione di $MANCANTI non riuscita."
else
    echo "    Tutto presente."
fi
# SDL2_image e' facoltativa (solo cartelloni sponsor PNG): se apt non riesce
# senza cambiare la SDL2 di RetroPie, si va avanti senza.
if [ -n "$(manca libsdl2-image-dev)" ]; then
    sudo apt-get install -y --no-upgrade libsdl2-image-dev \
        || echo "    Avviso: SDL2_image non installata. Il gioco parte lo stesso, senza cartelloni PNG."
fi

# 2. Ultima versione da GitHub
echo
echo "2/5 Scarico l'ultima versione del gioco (main)"
if [ -d "$DEST/.git" ]; then
    # I salvataggi (classifica, nome) sono nel repo: li tengo da parte e li rimetto dopo.
    TMP_SALV="$(mktemp -d)"
    [ -d "$SRC/salvataggi" ] && cp -a "$SRC/salvataggi/." "$TMP_SALV/"
    git -C "$DEST" checkout -q -- . 2>/dev/null
    git -C "$DEST" pull --ff-only -q origin main \
        || errore "aggiornamento da GitHub non riuscito." \
                  "Il Pi e' collegato a internet? Se continua: rm -rf \"$DEST\" e rilancia la riga."
    mkdir -p "$SRC/salvataggi" && cp -a "$TMP_SALV/." "$SRC/salvataggi/"
    rm -rf "$TMP_SALV"
else
    git clone --depth 1 -q "$REPO_URL" "$DEST" \
        || errore "download da GitHub non riuscito." "Il Pi e' collegato a internet?"
fi
[ -f "$MOTORE/CMakeLists.txt" ] || errore "nel download manca $MOTORE/CMakeLists.txt."
echo "    Versione: $(git -C "$DEST" log -1 --format='%h del %cd' --date=short)"

# 3. Compilazione
echo
echo "3/5 Compilo il gioco (5-15 minuti la prima volta, poi meno)"
# Forma "cd build && cmake sorgente" e "-- -j2": vanno anche con cmake vecchi (< 3.13).
mkdir -p "$BUILD" || errore "non riesco a creare $BUILD."
(cd "$BUILD" && cmake "$MOTORE" -DCMAKE_BUILD_TYPE=Release >/dev/null) \
    || errore "cmake non e' riuscito a preparare la compilazione." \
              "Se dice che manca SDL2: sudo apt-get install libsdl2-dev"
# -j2: due processi soli, per non scaldare troppo il Pi 400.
cmake --build "$BUILD" --target sglavinated_runner -- -j2 \
    || errore "la compilazione si e' fermata (vedi le righe sopra)." \
              "Se e' finita la memoria, rilancia la riga: riparte da dove era arrivato."
[ -x "$BUILD/sglavinated_runner" ] || errore "manca $BUILD/sglavinated_runner dopo la compilazione."

# 4. Voce nel menu Ports
echo
echo "4/5 Aggiungo OpenRun al menu Ports"
mkdir -p "$PORTS" || errore "non riesco a creare $PORTS."
rm -f "$PORTS/Sglavinated Really Open.sh"   # nome vecchio, sostituito da OpenRun.sh
cat > "$LANCIATORE" <<EOF || errore "non riesco a scrivere $LANCIATORE."
#!/usr/bin/env bash
# Creato da install_retropie.sh: avvia OpenRun. Messaggi dell'ultimo avvio in /dev/shm/openrun.log
cd "$SRC" || exit 1
exec "$BUILD/sglavinated_runner" --fullscreen --data "$SRC" >/dev/shm/openrun.log 2>&1
EOF
chmod +x "$LANCIATORE" || errore "non riesco a rendere eseguibile $LANCIATORE."
# Comando corto per giocare dal terminale, senza passare da EmulationStation
# (utile senza controller): ~/openrun
ln -sf "$LANCIATORE" "$HOME/openrun" || echo "    Avviso: non riesco a creare ~/openrun (si gioca lo stesso da Ports)."

# 5. Come si gioca
cat <<'EOF'

5/5 Fatto: OpenRun e' nel menu Ports.

COME SI GIOCA (la tastiera funziona subito, non c'e' niente da configurare)
  Subito, da questo terminale:  ~/openrun   (Esc per uscire e tornare qui)
  Oppure dal menu: scrivi  emulationstation  e scegli Ports > OpenRun
     (se eri collegato con ssh: sul Pi Start > Quit > Restart EmulationStation).

COMANDI            PAD                                  TASTIERA
  Sterzare         stick sinistro o croce               frecce sinistra/destra
  Accelerare       grilletto destro (R2), B, o su       freccia su, Z o Ctrl
  Frenare          grilletto sinistro (L2), A, o giu'   freccia giu', X o Alt
  Pausa/conferma   Start                                Invio
  Brano dopo       Start + A                            R
  Filtro CRT       -                                    C
  USCIRE           Select + Start insieme               Esc
  (se A e B sembrano invertiti dipende dal pad: grilletti e stick vanno sempre)

Uscendo dal gioco torni dove eri (terminale o EmulationStation).
Aggiornare: rilancia la stessa riga curl. Togliere: rm ~/RetroPie/roms/ports/OpenRun.sh ~/openrun
Se lo schermo resta nero: cat /dev/shm/openrun.log
EOF
}

main "$@"
