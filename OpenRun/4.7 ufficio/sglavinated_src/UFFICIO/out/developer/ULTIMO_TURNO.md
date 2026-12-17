# ULTIMO TURNO — developer
- Data/ora: 17/12/2026 09:40 (Turno 1, V48 W2).
- Blocco/passo: V48 W2 (Pi 400 sotto i 12 ms) — misura sul Mac con `misura_pi`, nessuna funzione pesante.
- File cambiati (produzione): nessuno (misura). Solo bacheca/out developer + riga STATUS_OFFICINA.
- Comandi ed exit code (exit 0):
  cmake --build UFFICIO/Officina/build --target misura_pi
  ./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/misura_w2" 5
  ./UFFICIO/Officina/build/misura_pi "UFFICIO/Officina/Test area/misura_w2b" 10 lv_01_neon
- Misure (5 s, 6 livelli + gara): p99 1.39-2.28 ms su 5 livelli + gara; lv_01_neon p99 5.42 max 25.37 (0.4% frame oltre budget).
- lv_01_neon ri-misurato 10 s: p99 1.45 max 1.75 0% oltre budget; frame 265-266 e 286 gonfiano update+render+crt insieme = jitter OS, non funzione di gioco.
- Funzioni (media): update 0.09, render 0.51, crt 0.29 ms -> nessuna funzione pesante da ottimizzare, p99 Mac sotto 12 ms.
- W2 resta aperto solo per `misure_pi400/<data>/riepilogo.txt` del Pi 400 (Andrea): nessun file trovato.
- Gate: non eseguito in questo turno. Ultimo gate verde 14/12/2026 09:04, exit 0.
