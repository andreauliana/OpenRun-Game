# RIASSUNTO developer (max 12 righe)
- Data/ora: 23/12/2026, Turno 1 (08:56).
- V51 U4a/U4b: gia' in codice (chiavi `urti_leggibili`/`urti_a_schermo` spente) e review junior POSITIVA (23/12); nessuna modifica.
- V51 U5: gara 4 percorsi lv_03 OK e replay IDENTICO (07:56). Residuo screenshot lv_03 risolto (08:48): `centroStrada()` in `motore_nuovo/test/prova_gate.cpp` riconosce grigi asfalto tinta notte; screenshot lv_03 exit 0.
- V51 U6: foto accesa/spenta chiavi visibili fatte (08:30, Test area/v51_chiavi). Resta al junior: aggiungere `carattere_rivali` alla lista di `misura_pi` e misura accesa/spenta.
- U7 (questo turno): misura_pi 5 s 7 piste exit 0 (`UFFICIO/Officina/Test area/v51_u7_misura/`). p99 ms: lv_01 1.59, lv_02 7.97, lv_03 5.13, lv_04 1.46, lv_05 1.93, lv_06 1.24, gara 1.57 (0%>budget). Picchi host su lv_02/lv_03 (media 1.35/1.73) rispetto a 08:30; nessun regresso funzionale osservato.
- Stato repo: modifiche uncommitted presenti in src/test/dati/sprite_raw e bacheche (non mie); nessuna modifica codice/dati fatta questo turno.
- Gate: ultimo `gate_t1.sh` exit 0 (23/12/2026 08:27, log `UFFICIO/Officina/Test area/gate_t1.log`). Questo turno gate non eseguito.
- Nessuna chiave accesa in `config.json`; D20/REGOLA BLOCCATA e GRAFICA intoccati.
- Prossimo passo: attendere decisione Andrea/Claude su chiavi U4a/U4b (D21) o U6; U7 al prossimo commit src/dati. Se il junior chiede fix, intervenire solo su codice consentito.