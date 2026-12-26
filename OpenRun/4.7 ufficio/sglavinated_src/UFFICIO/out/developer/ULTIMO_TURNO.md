# ULTIMO TURNO developer (max 15 righe)
- Blocco/passo: V51 U6 estensione — chiusura: review indipendente della modifica `motore_nuovo/test/misura_pi.cpp` del junior + `misura_pi` ON/OFF per `urti_leggibili` e `urti_a_schermo`; 26/12/2026 07:58.
- File cambiati: nessun src/config/dati. Aggiornato `UFFICIO/out/developer/REVIEW_V51.md` (esito POSITIVO); output misura in `UFFICIO/Officina/Test area/v51_u6_misura_urti/`.
- Comandi: `cmake --build UFFICIO/Officina/build --target misura_pi` exit 0; `misura_pi "<out>" 5` (OFF) e `misura_pi "<out>" 5 "" <chiave>` (ON) exit 0.
- Esito `urti_leggibili` (5 s): OFF p99 lv01 1.11 lv02 1.16 lv03 1.52 lv04 1.48 lv05 1.32 lv06 1.29 gara 1.28 ms; ON 1.20/1.15/1.46/1.43/1.47/1.22/1.41 ms → 0.0% >budget, update mean 0.08-0.09 identico.
- Esito `urti_a_schermo` (5 s): OFF p99 1.18/1.20/1.50/1.44/1.29/1.25/1.29; ON 1.21/1.24/1.51/1.60/1.32/1.23/1.20 ms → 0.0% >budget.
- Rumore: lv_05 `urti_leggibili` 8 s OFF/ON 1.46/1.56 (+0.10, in tetto, host throttling 171); lv_04 `urti_a_schermo` 8 s 1.38/1.38; gara `urti_leggibili` 8 s 1.23/1.24 (+0.01).
- U7: diff d0bff77a..HEAD su `motore_nuovo/src` e `motore_nuovo/dati` vuoto → nessun trigger. gate non eseguito.
- Nessuna modifica config/src/dati; GRAFICA/sponsor/tracciati/tempi/REGOLA BLOCCATA intoccati.
