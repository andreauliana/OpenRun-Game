#!/bin/sh
# START PROCESS BRAINS: preflight, avvia il ciclo degli agenti in background e mostra il cruscotto dal vivo (vivo.sh).
# Uso: sh comandi/v3.sh start
BASE="${V3_BASE:-$(cd "$(dirname "$0")/.." && pwd)}"
if ! command -v opencode >/dev/null 2>&1; then echo "ERRORE: opencode non installato/non nel PATH. Non parto."; exit 1; fi
if ! (cd "$BASE/sglavinated_src" && opencode models >/dev/null 2>&1); then echo "ERRORE: opencode non carica la configurazione (opencode.json). Non parto, per non lasciare gli agenti senza limiti di cartella. Mandami l'output di: cd \"$BASE/sglavinated_src\" && opencode models"; exit 1; fi
# prova reale: OpenCode deve trovare l'agente capo e il modello deve rispondere
P="$BASE/sglavinated_src"; OC_STANDALONE=0
# OpenCode 2: passo sempre il modello dell'agente con --model (altrimenti puo' usare il predefinito, crouton-alpha, bloccato in UE).
mod_capo() { grep -m1 '^model:' "$P/.opencode/agents/capo.md" | sed 's/^model: *//'; }
if [ -f "$P/.ciclo.pid" ]; then
  C_PID="$(cat "$P/.ciclo.pid")"
  case "$C_PID" in
    ''|*[!0-9]*) ;;
    *)
      C_CMD="$(ps -p "$C_PID" -o command= 2>/dev/null)"
      case "$C_CMD" in *"$BASE/strumenti/ciclo.sh"*) echo "[brains] il ciclo di questa build e gia attivo (pid $C_PID): mostro solo il cruscotto."; exec sh "$BASE/strumenti/vivo.sh" ;; esac
      ;;
  esac
fi
# prova: chiede una parola al capo con il suo modello. Buona (0) solo se OpenCode risponde senza errori.
# Se il servizio di OpenCode non trova l'agente (es. cartella clonata di nuovo), riprovo con --standalone.
prova() {
  M="$(mod_capo)"; FL=""; [ "$OC_STANDALONE" -eq 1 ] && FL="--standalone"
  T="$(cd "$P" && opencode run $FL --model "$M" --agent capo "Rispondi solo con la parola PRONTO." 2>&1 < /dev/null)"; RC=$?
  if [ "$OC_STANDALONE" -eq 0 ] && echo "$T" | grep -qi "agent not found"; then
    echo "[brains] il servizio di OpenCode non trova il capo: uso --standalone"
    OC_STANDALONE=1; prova; return
  fi
  # "not available in your country": il modello non funziona qui, lo escludo per sempre (strumenti/panchina_esclusi.txt).
  if echo "$T" | grep -qiE "not available in your (country|region|location)"; then
    grep -qxF "$M" "$BASE/strumenti/panchina_esclusi.txt" 2>/dev/null || echo "$M" >> "$BASE/strumenti/panchina_esclusi.txt"
  fi
  echo "$T" | grep -qiE "usage limit|rate limit" && LIMITE=1
  [ "$RC" -eq 0 ] && ! echo "$T" | grep -qiE "usage limit|rate limit|unavailable|not available|not found"
}
# L'errore vero e' in fondo: prima OpenCode ripete "> capo · modello" a ogni tentativo.
errore() { E="$(echo "$T" | grep -i error | tail -1 | cut -c1-160)"; echo "${E:-nessuna risposta (uscita $RC)}"; }
# Se il modello del capo non risponde, per qualsiasi errore, provo gli altri della panchina (come fa il ciclo).
# Se e' un "rate limit" su tutti, aspetto 5 minuti e riprovo (fino a 24 volte) invece di rinunciare.
T=""; RC=1; LIMITE=0; CUR="$(mod_capo)"; PRONTO=0
for i in $(seq 1 24); do
  LIMITE=0; RATE=0
  if prova; then PRONTO=1; break; fi
  echo "[brains] $CUR non risponde: $(errore)"
  echo "$T" | grep -qi "rate limit" && RATE=1
  while read -r m; do
    [ -n "$m" ] && [ "$m" != "$CUR" ] || continue
    case "$m" in '#'*) continue ;; esac
    grep -qxF "$m" "$BASE/strumenti/panchina_esclusi.txt" 2>/dev/null && continue
    V3_BASE="$BASE" sh "$BASE/strumenti/set_model.sh" capo "$m" >/dev/null
    if prova; then echo "[brains] il capo passa a $m"; PRONTO=1; break; fi
    echo "[brains] anche $m non risponde: $(errore)"
  done < "$BASE/strumenti/panchina.txt"
  [ "$PRONTO" -eq 1 ] && break
  V3_BASE="$BASE" sh "$BASE/strumenti/set_model.sh" capo "$CUR" >/dev/null
  # Riserva locale (Ollama o llama.cpp): se e' pronta si parte in locale (nessun credito) invece di rinunciare.
  if [ "$LIMITE" -eq 1 ] && [ "${RISERVA_LOCALE:-1}" = 1 ] && V3_BASE="$BASE" sh "$BASE/strumenti/modo_locale.sh" disponibile && V3_BASE="$BASE" sh "$BASE/strumenti/modo_locale.sh" entra; then
    if prova; then PRONTO=1; echo "[brains] LIMITE RAGGIUNTO sui modelli free: parto con la riserva locale (torno ai free dopo ${RISERVA_ORE:-6} ore)"; break; fi
    echo "[brains] anche la riserva locale non risponde: $(errore)"; V3_BASE="$BASE" sh "$BASE/strumenti/modo_locale.sh" esci >/dev/null 2>&1
  fi
  [ "$RATE" -eq 1 ] && [ "$i" -lt 24 ] || break
  echo "[brains] limite di richieste raggiunto, attendo 5 minuti ($i/24) - $(date +%H:%M)"; sleep 300
done
if [ "$PRONTO" -ne 1 ]; then
  if [ "$LIMITE" -eq 1 ]; then echo "LIMITE RAGGIUNTO: nessun modello della panchina (strumenti/panchina.txt) risponde e i crediti gratuiti di OpenCode sono finiti. Non parto: riprova piu' tardi (o domani), oppure prepara la riserva locale: sh strumenti/modo_locale.sh prepara" >&2
  else echo "ERRORE: OpenCode non esegue l'agente 'capo' con nessun modello della panchina. Non parto. Mandami le righe [brains] qui sopra." >&2; fi
  exit 1
fi
export OC_STANDALONE
echo "OK OpenCode esegue l'agente capo (standalone=$OC_STANDALONE)"
sh "$BASE/strumenti/verifica.sh" | tail -15
LOG="$BASE/sglavinated_src/notte.log"
echo "[brains] avvio $(date)" >> "$LOG"
export MAX_CICLI="${MAX_CICLI:-1000}"
if command -v caffeinate >/dev/null 2>&1; then
  caffeinate -i sh "$BASE/strumenti/ciclo.sh" >> "$LOG" 2>&1 &
else
  sh "$BASE/strumenti/ciclo.sh" >> "$LOG" 2>&1 &
fi
echo "[brains] ciclo avviato in background (pid $!). Ctrl+C chiude solo il cruscotto: il ciclo continua. Per fermarlo: touch sglavinated_src/STOP"
sleep 2
exec sh "$BASE/strumenti/vivo.sh"
