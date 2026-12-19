#!/usr/bin/env bash
# OpenRun: installatore per Raspberry Pi 400 con RetroPie.
#
# Una riga sola, dal terminale del Pi (F4 da EmulationStation, oppure ssh):
#   curl -sL https://raw.githubusercontent.com/andreauliana/OpenRun-Game/main/OpenRun/4.7%20ufficio/pi/install_retropie.sh | bash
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

# Aggiunge il sistema "Ports" a un es_systems.cfg di EmulationStation se manca.
# RetroPie lo crea solo quando si installa il primo port dal suo menu: senza,
# EmulationStation non mostra Ports anche se il file OpenRun.sh c'e'.
# Si aggiunge solo il blocco "ports" (lo stesso che scrive RetroPie-Setup);
# il file originale resta copiato accanto come .prima-di-openrun.
aggiungi_ports_a_es() {
    local conf="$1" sudo_cmd="$2"
    [ -f "$conf" ] || return 2
    grep -q "<name>ports</name>" "$conf" && return 0
    local tmp blocco
    tmp="$(mktemp)" || return 1
    blocco="  <system>\n    <name>ports</name>\n    <fullname>Ports</fullname>\n    <path>$PORTS</path>\n    <extension>.sh .SH</extension>\n    <command>bash %ROM%</command>\n    <platform>pc</platform>\n    <theme>ports</theme>\n  </system>"
    if grep -q "</systemList>" "$conf"; then
        # il blocco va prima dell'ultima riga con </systemList>
        awk -v b="$blocco" '{ r[NR] = $0; if ($0 ~ /<\/systemList>/) u = NR }
            END { for (i = 1; i <= NR; i++) { if (i == u) { sub(/<\/systemList>.*/, "", r[i]); if (r[i] !~ /^[ \t]*$/) print r[i]; print b; print "</systemList>" } else print r[i] } }' \
            "$conf" > "$tmp"
    elif grep -q "<systemList */>" "$conf"; then
        sed "s#<systemList */>#<systemList>\n$blocco\n</systemList>#" "$conf" > "$tmp"
    else
        rm -f "$tmp"; return 1
    fi
    grep -q "<name>ports</name>" "$tmp" && grep -q "</systemList>" "$tmp" || { rm -f "$tmp"; return 1; }
    [ -f "$conf.prima-di-openrun" ] || $sudo_cmd cp -p "$conf" "$conf.prima-di-openrun" || { rm -f "$tmp"; return 1; }
    $sudo_cmd cp "$tmp" "$conf" || { rm -f "$tmp"; return 1; }
    rm -f "$tmp"
    echo "    Aggiunto il sistema Ports a $conf (copia dell'originale: $conf.prima-di-openrun)"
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
BUILD="$SRC/UFFICIO/Officina/build_pi"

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
# Dal 19/12 la build del Pi sta in UFFICIO/Officina/build_pi (Andrea): la vecchia
# motore_nuovo/build_pi e' solo output generato, la togliamo per non lasciare doppioni.
rm -rf "$MOTORE/build_pi" "$MOTORE/build_misura"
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
{
    echo '#!/usr/bin/env bash'
    echo "# Creato da install_retropie.sh: avvia OpenRun. Messaggi dell'ultimo avvio in /dev/shm/openrun.log"
    printf 'SRC=%q\nBUILD=%q\n' "$SRC" "$BUILD"
    cat <<'EOF'
cd "$SRC" || exit 1
# Risoluzione: mentre si gioca si usa quella preferita dal monitor collegato (la prima
# della sua lista, cioe' quella vera dello schermo) a 60 Hz: gli altri modi passano dal
# riduttore del monitor, che puo' aggiungere bande (un 1440x900 su un 2560x1600 restava
# con bordi su tutti i lati). Solo sopra 2560x1600 (TV 4K) si prende il modo piu'
# grande fino a 2560x1600 con le stesse proporzioni. Serve quando il Pi e' impostato su
# un altro formato: per esempio 1680x720 su un monitor 16:10 resta in una fascia.
# Uscendo dal gioco il Pi torna com'era. Un modo scelto nel menu di avvio di RetroPie
# vale piu' di questo.
modo=""
if [ -z "${SDL_VIDEO_KMSDRM_MODEID:-}${SDL_VIDEO_KMSDRM_MODELINE:-}" ]; then
    for c in /sys/class/drm/card*-HDMI-A-*; do
        [ "$(cat "$c/status" 2>/dev/null)" = connected ] || continue
        pref="$(head -n 1 "$c/modes" 2>/dev/null)"
        case "$pref" in [1-9]*x[1-9]*) ;; *) continue ;; esac
        pw="${pref%%x*}"; ph="${pref#*x}"; ph="${ph%%[!0-9]*}"
        area=0
        while read -r m; do
            case "$m" in ""|*[!0-9x]*|x*|*x|*x*x*) continue ;; esac   # salta 1920x1080i e simili
            w="${m%%x*}"; h="${m#*x}"
            [ $((w * h)) -le $((2560 * 1600)) ] || continue
            [ $((w * h)) -gt "$area" ] || continue
            d=$((w * ph - h * pw))
            [ "${d#-}" -le $((h * pw / 33)) ] || continue   # stesse proporzioni (+-3%)
            modo="$m"; area=$((w * h))
        done < "$c/modes"
        # nessun modo piu' piccolo con le stesse proporzioni: resta il preferito
        case "$pref" in *[!0-9x]*) ;; *) [ -n "$modo" ] || modo="$pref" ;; esac
        [ -n "$modo" ] && break
    done
fi
if [ -n "$modo" ]; then
    export SDL_VIDEO_KMSDRM_MODELINE="$modo@60"
    echo "monitor: modo $modo a 60 Hz" >/dev/shm/openrun.log
else
    echo "monitor: modo del Pi, non cambiato" >/dev/shm/openrun.log
fi
exec "$BUILD/sglavinated_runner" --fullscreen --riempi --data "$SRC" >>/dev/shm/openrun.log 2>&1
EOF
} > "$LANCIATORE" || errore "non riesco a scrivere $LANCIATORE."
chmod +x "$LANCIATORE" || errore "non riesco a rendere eseguibile $LANCIATORE."
# Comando corto per giocare dal terminale, senza passare da EmulationStation
# (utile senza controller): ~/openrun
ln -sf "$LANCIATORE" "$HOME/openrun" || echo "    Avviso: non riesco a creare ~/openrun (si gioca lo stesso da Ports)."
# EmulationStation: la voce Ports deve esistere. Si usa il file personale di
# RetroPie se c'e' (vale al posto di quello di sistema), altrimenti quello di sistema.
ES_LOCALE="/opt/retropie/configs/all/emulationstation/es_systems.cfg"
ES_SISTEMA="/etc/emulationstation/es_systems.cfg"
if [ -f "$ES_LOCALE" ]; then
    aggiungi_ports_a_es "$ES_LOCALE" "" \
        || echo "    Avviso: non riesco ad aggiungere Ports a $ES_LOCALE. Usa ~/openrun dal terminale."
fi
if [ -f "$ES_SISTEMA" ]; then
    aggiungi_ports_a_es "$ES_SISTEMA" "sudo" \
        || echo "    Avviso: non riesco ad aggiungere Ports a $ES_SISTEMA. Usa ~/openrun dal terminale."
else
    echo "    Avviso: non trovo $ES_SISTEMA (EmulationStation di RetroPie?). Usa ~/openrun dal terminale."
fi

# 5. Come si gioca
cat <<'EOF'

5/5 Fatto: OpenRun e' nel menu Ports.

COME SI GIOCA (la tastiera funziona subito, non c'e' niente da configurare)
  Subito, da questo terminale:  ~/openrun   (Esc per uscire e tornare qui)
  Oppure dal menu: scrivi  emulationstation  e scegli Ports > OpenRun
     (Ports compare solo dopo aver riavviato EmulationStation)
     (se eri collegato con ssh: sul Pi Start > Quit > Restart EmulationStation).

COMANDI            PAD                                  TASTIERA
  Sterzare         stick sinistro o croce               frecce sinistra/destra
  Accelerare       B (in basso), R o R2, o su           freccia su, Z o Ctrl
  Frenare          A (a destra), L o L2, o giu'         freccia giu', X o Alt
  Pausa/conferma   Start                                Invio
  Brano dopo       Start + A                            R
  Filtro CRT       -                                    C
  USCIRE           Select + Start insieme               Esc
  (tasti come su un pad Super Nintendo; PlayStation: Croce accelera, Cerchio frena)

Uscendo dal gioco torni dove eri (terminale o EmulationStation).
Aggiornare: rilancia la stessa riga curl. Togliere: rm ~/RetroPie/roms/ports/OpenRun.sh ~/openrun
Se lo schermo resta nero: cat /dev/shm/openrun.log
EOF
}

main "$@"
