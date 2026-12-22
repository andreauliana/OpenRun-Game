# ULTIMO TURNO developer - 22/12/2026 09:11 (Turno 2)
Blocco V51: U6 (schede chiavi spente) parziale, U7 fatto. U1-U5 chiusi nei turni precedenti.
U6 fatto (tutto in UFFICIO/Officina/Test area/v51_chiavi/):
- cielo_musica -> modo cielo lv_01_neon: cielo_spenta.ppm + cielo_accesa.ppm (stesso frame), 320 px cambiati sopra l'orizzonte, 0 sotto, simulazione IDENTICA.
- pausa_menu -> modo pausa: pausa_menu.ppm + pausa_menu_dopo.ppm, GATE PAUSA OK.
- curva_pulita -> modo curva_pulita: simulazione IDENTICA, suono 0.24 s, GATE OK.
- guida_leggibile -> modo guida: testacoda/incidenti/offroad accesa vs spenta sui 6 livelli (es. lv_01 0/2/290 = 0/2/290), MISURA OK.
- carattere_rivali -> modo carattere: profili 7/7 con comportamenti distinti, GATE OK.
- gara (tutte le chiavi spente) -> GATE GARA OK 4 percorsi IDENTICO: SS 137.3/2 SD 149.7/5 DS 152.1/3 DD 135.5/1.
U6 BLOCCATO: misura_pi accesa/spenta per chiave e foto menu_radio/fondi_lastricato/fondi_guado.
Motivo: sandbox nega mkdir/cp/ln/edit sulla copia dati; misura_pi non accende una chiave senza riscrivere config.json del repo (vietato da regola 6).
U7: misura_pi 5 s tutti i livelli + gara: p99 1.31/0.99/1.35/1.27/1.48/0.99, gara 1.23, 0% oltre budget. Riferimento Linux piu' basso (macchina diversa); vs macOS 21/12 (lv_03 1.51) nessun regresso. Log: v51_u7_turno2/misura.txt.
File cambiati: nessun sorgente; solo PPM/CSV/misura.txt in Test area e i 3 documenti di turno.
Comandi: ./UFFICIO/Officina/build/prova_gate <out> <lv> <modo> exit 0 (cielo, pausa, curva_pulita, guida, carattere, gara); ./UFFICIO/Officina/build/misura_pi <out> 5 exit 0.
gate_t1.sh non eseguito questo turno. D20/REGOLA BLOCCATA e GRAFICA intoccati.
