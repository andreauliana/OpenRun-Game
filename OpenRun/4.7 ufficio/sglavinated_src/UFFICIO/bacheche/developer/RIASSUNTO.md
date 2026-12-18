# RIASSUNTO developer (max 12 righe)
- Data/ora: 18/12/2026 14:18 (Turno 2, V49 V7 resa - ultimo passo della lista V49 del @developer).
- V49 fatti: V1 pausa_menu, V2 carattere_rivali, V3 tempi, V4 curva_pulita, V5 guida_leggibile, V6 cielo_musica, V8 foto, V9 scenografia (dati G5 nei 6 livello.json), V7 resa.
- V7: misura_pi 5 s con tutte le chiavi V49 accese vs spente - p99 spenta 0.93/0.91/0.94/1.00/0.95/0.91/gara 1.05 vs accesa 0.98/0.92/0.96/1.23/0.96/1.00/1.00 ms.
- lv_04 ripetuto: accesa 1.05/1.03 vs spenta 0.99 = scarto +0.04-0.06 (la prima run accesa 1.23 era jitter). Tutti gli scarti entro il tetto +0.10: nessuna chiave da alleggerire.
- Caricamenti (log CARICAMENTO, Mac): max livello 6.5 ms, init 18.4 ms, gara 16.9 ms - sotto 1 s, nessuna lettura doppia da togliere.
- Prova: 7 comandi `misura_pi ... 5` exit 0 (output in `UFFICIO/Officina/Test area/v49_resa/`). Gate non eseguito in questo turno.
- Chiavi V49 lasciate spente di serie in `motore_nuovo/dati/config.json` (le accende Andrea); config ripristinato dopo la misura.
- Lista V49 del @developer completata; restano le review/prove del @developer-junior (J1-J4).
- REGOLA BLOCCATA/D20, pose/auto giocatore, GRAFICA intoccati.
