# RIASSUNTO developer (max 12 righe)
- Data/ora: 23/12/2026, Turno 2 (10:23).
- U6 carattere_rivali: ultimo pezzo chiuso (misura accesa/spenta). ON lv_05 5 s exit 0: p99 1.07 media 0.88 vs OFF 1.05/0.88 -> costo nullo; foto gia' in Test area/v51_chiavi/carattere_rivali.
- U7 dopo il commit 472dbde8 (23/12 09:46, src game.cpp/h + test + sprite lv_05): misura_pi 5 s 7 piste exit 0 due volte (v51_u7_misura).
- U7 p99 ms run2: lv_01 1.02 lv_02 0.99 lv_03 1.25 lv_04 1.22 lv_05 1.05 lv_06 0.96 gara 1.23; 0% frame oltre budget.
- U7 lettura: vs tabella Linux +0.11..+0.65 su 6 piste, ma stesso host 08:56 era piu' alto ovunque (lv_02 7.97) = offset macchina, nessun regresso -> nessuna riga PER_CLAUDE.
- Gate: `gate_t1.sh` eseguito questo turno (23/12/2026) exit 0 GATE T1: TUTTO OK; gara 4 percorsi IDENTICO SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1; log UFFICIO/Officina/Test area/gate_t1.log.
- U4a/U4b in codice con review junior POSITIVA; U5 chiuso.
- Nessuna chiave accesa in config.json; D20/REGOLA BLOCCATA e GRAFICA intoccati.
- Prossimo passo: nessun passo developer aperto in V51; U7 si ripete al prossimo commit src/dati. Attendo D21/D22.
