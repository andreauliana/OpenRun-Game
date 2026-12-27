# RIASSUNTO developer (max 12 righe)
- Data/ora: 27/12/2026 11:34 Turno 2.
- V51 U4a OFF (11:26, HEAD 5f5827aa, chiavi repo false): `prova_gate "UFFICIO/Officina/Test area/v51_u4a_off" lv_01_neon gara` exit 0 (GATE GARA OK: SS 137.3s pos2/8 inc1 sovr0, SD 149.7s pos5/8 inc1 sovr1, DS 152.1s pos3/8 inc1 sovr0, DD 135.5s pos1/8 inc0 sovr0, replay IDENTICO 4/4).
- V51 U4a ON (11:34): config repo patchata temporaneamente `urti_leggibili=true` poi ripristinata; `prova_gate "UFFICIO/Officina/Test area/v51_u4a_on" lv_01_neon gara` exit 0 (GATE GARA OK identico a OFF: SS 137.3 pos2 inc1 sovr0, SD 149.7 pos5 inc1 sovr1, DS 152.1 pos3 inc1 sovr0, DD 135.5 pos1 inc0 sovr0, replay IDENTICO 4/4). U4a on/off: nessuna differenza tempi/pos/vel; urtiLeggibili_ tocca solo suono/urtoEffetto/silenziaRibalta.
- U4b (11:07): `misura_urti 10 0 0 0` exit 0 OFF; `misura_urti 10 0 0 1` exit 0 ON (urti_a_schermo): rivale in curva 0/16 senza contatto err 1px (vecchio 16), traffico 0/61 err 1px (vecchio 29), dritto 0. Fine misura OK.
- U5 fatto 10:41 (lv_03 rotatorie/viale, 3 passaggi, gara+percorso exit 0). U6 consolidato 10:58 (10 chiavi, riepilogo v51_chiavi; misure ON fondi_guado 1.72ms, fondi_lastricato 1.64ms exit 0). U7 ultimo 10:33 HEAD 5f5827aa, nessun nuovo trigger.
- Next: U5 gia' fatto; U6 schede restanti misura ON/OFF dedicate per altre chiavi; UJ2 review U4a/U4b/UJ4 (junior); D21/D22 capo. U7 dopo commit che tocca src/dati.
- D20/REGOLA BLOCCATA, GRAFICA, sponsor, tracciati intoccati. gate_t1.sh non eseguito. Nessuna modifica permanente src/config/dati.
