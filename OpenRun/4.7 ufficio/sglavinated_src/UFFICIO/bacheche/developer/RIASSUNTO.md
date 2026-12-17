# RIASSUNTO developer (max 12 righe)
- Data/ora: 17/12/2026 09:40 (Turno 1, V48 W2).
- W2 sul Mac con `misura_pi` (sbloccato 13/12), 6 livelli + gara, 5 s: p99 1.39-2.28 ms su 5 livelli + gara.
- lv_01_neon p99 5.42 al primo run, ma ri-run 10 s: p99 1.45 max 1.75, 0% oltre budget; i 3 frame spike gonfiano update+render+crt insieme = jitter OS, non funzione.
- Funzioni (media): update 0.09, render 0.51, crt 0.29 ms -> nessuna funzione indicata pesante, nessuna micro-ottimizzazione (regola del blocco).
- W2 resta in attesa di `misure_pi400/<data>/riepilogo.txt` dal Pi 400 di Andrea; p99 Mac senza peggiorare.
- W1/W3/W4 fatti. Checkpoint run.sh fuori perimetro (@developer non scrive ../run.sh / ../strumenti/verifica.sh) -> @capo/Andrea.
- Nessuna modifica codice/test/dati. REGOLA BLOCCATA/D20, pose/auto giocatore, GRAFICA intoccati.
- Gate: non eseguito in questo turno. Ultimo gate verde 14/12/2026 09:04, exit 0.
