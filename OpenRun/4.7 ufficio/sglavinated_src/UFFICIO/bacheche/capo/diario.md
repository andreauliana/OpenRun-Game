2026-12-17 Claude (Andrea 17/12): tolte 35 righe del capo 14-17/12, tutte "0 CP chiudibili, deleghe invariate"; il riassunto e' in REGISTRO_REVISIONI. V48 chiuso, nuovo blocco V49 in RICHIESTA.md. Regola nuova: se nulla e' cambiato, una riga sola qui e niente altro.
2026-12-18 T1(0/12)@capo: V49 [~] attivo; nessun ULTIMO_TURNO nuovo (dev 17/12 V48, jr 14/12 V48, gf 17/12 V48), nessun gate nuovo, nessun passo che cambia stato. CHK auto 16-17/12 non peer. Nessuna azione; mi fermo.
2026-12-18 T1(0/12)@capo: rilevati ULTIMO_TURNO nuovi dev V1+V8 e jr J1/J2 NEG V1/J3/J4; gf invariato. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(1/12)@capo: jr J2 V2 NEGATIVA (7 rilievi, prova gara+misura_pi chiave spenta exit 0); V1 resta NEG; V8 incompleto. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(2/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 09:15 V8, jr 10:10 V2 NEG, gf 17/12). 0 CP chiudibili. Mi fermo.
2026-12-18 T1(3/12)@capo: nuovi handoff dev 11:05 (V2 fix+core_pari ctest30/30, gara replay ID, misura_pi delta+0.08ms exit0) e jr 10:48 (core_pari PASS 3/3, J2 V2 re-review manca). V1 resta NEG. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(4/12)@capo: dev 11:43 V4 curva_pulita (g_t1 exit0, ct32/32, gara replay ID, misura_pi p99 0.93-1.13/0.89-1.07) ma worktree non committato; jr 11:57 J2 V4 NEG (no commit/trigger/misura_pi). V1/V2 senza re-review. 0 CP chiudibili.
2026-12-18 T1(5/12)@capo: dev V6 cielo_musica(13:12 ct33/33 g_t1 e0 misura_pi off/on) + V8 scene 6/6 e0; jr J2 V5/V6 NEG (no commit/misura_pi ON). gf G1-G3 fatto. 0 CP chiudibili.
2026-12-18 T1(6/12)@capo: nuovi dev V9 scenografia (13:58 ct34/34 g_t1 e0, manca dati G5/misura_pi+screenshot) e V7 resa misura_pi off/on e0 delta<=0.10; jr V9 NEG 13:58; gf G5 fatto 14:02. 0 CP chiudibili.
2026-12-18 T1(7/12)@capo: nuovo gf G4 15:30 (2 sponsor raw riallineati, exit0, GRAFICA/catalogo invariati) + CHK auto 14:59 gate_t1 OK. Nessun altro cambio stato. 0 CP chiudibili.
2026-12-18 T1(8/12)@capo: jr J2 16:01 HEAD5c140d5 (V1/3/5/6/7/8 POS, V2 PARZ, V4 PARZ/NEG trigger, V9 tolto) + gf G6 cespuglio 16:10. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(9/12)@capo: nuovo handoff gf G6 ciuffo 16:46 (albero/cespuglio/ciuffo fatti, resta bidone). Dev/jr invariati. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(10/12)@capo: nuovo handoff jr J1 17:08 (HEAD 8bc5923, ctest 34/34 exit 0); J2/V2/V4 invariati. Dev/gf invariati. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-18 T1(11/12)@capo: nuovo handoff jr J1 17:33 (ctest 34/34 exit 0, prova_curva_pulita.cpp non in CMakeLists -> delega dev). Dev/gf invariati. Aggiornati STATI_PROPOSTI/STATO/REGISTRO. 0 CP chiudibili.
2026-12-18 T1(12/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (jr 17:44 J2 invariato, dev 14:18 V7, gf 16:46 G6). 0 CP chiudibili. Mi fermo.
2026-12-18 T1(13/12)@capo: jr 18:15 turno vuoto (attesa dev V2), CHK auto 17:50 gate_t1 OK (non peer). Nessun cambio stato V2/V4. 0 CP chiudibili. StatI_PROPOSTI aggiornati.
2026-12-18 T2(2/12)@capo: nuovo jr 18:32 (turno vuoto) + REVIEW_V49 18:22: V4 POSITIVA (trigger 17:26, gate_t1 jr 18:12 exit0 componenti OK). V2 resta PARZ (numeri). Aggiornati STATI_PROPOSTI/STATO/REGISTRO. 0 CP.
2026-12-18 T2(3/12)@capo: nuovo jr 18:58 J2 V2 contatori (prova_gate carattere exit0 + smoke exit0, prova_gate.cpp). V2 PARZ (mancano 3 gare numeri+setter). Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP.
2026-12-18 T2(4/12)@capo: jr 19:05 turno vuoto (attesa dev V2), gate_t1 jr 19:00 exit 0 (6/6+gara+freq). Nessun cambio stato V2. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP.
2026-12-19 T1(0/12)@capo: nuovo jr J1 01:18 (ctest 34/34 exit 0, HEAD 598fbec, gate_t1 non rieseguito). V2 PARZ invariato. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-19 T1(1/12)@capo: jr ULTIMO_TURNO 01:38 + gate_t1 01:43 exit 0 (GATE T1: TUTTO OK). Nessun cambio stato V2/dev/gf. Aggiornati STATI_PROPOSTI/STATO/REGISTRO/RIASSUNTO. 0 CP chiudibili.
2026-12-19 T4(6/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 18/12 14:18 V7, jr 19/12 01:38+gate 01:43 e0, gf 18/12 16:46 G6). V2 PARZ invariato. 0 CP chiudibili. Mi fermo.
2026-12-19 T4(6/12)@capo: rieseguito, nessun cambio (dev/jr/gf/gate invariati). V2 PARZ attesa numeri dev. 0 CP. Mi fermo.
2026-12-19 T4(7/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 18/12 V7, jr 19/12 01:38+gate 01:43, gf 18/12 G6). V2 PARZ. 0 CP. Mi fermo.
2026-12-19 T1(0/12)@capo: nessun cambio stato (jr 02:20 turno vuoto, dev/gf/gate invariati). V2 PARZ attesa numeri dev. 0 CP chiudibili. Mi fermo.
2026-12-19 T1(2/12)@capo: nuovo jr 16:01 (ctest 34/34 + gate_t1 exit 0, HEAD 22cf68c); J2 V2 chiusa POS (carattere_gara 3 gare). Aggiornati STATI_PROPOSTI/STATO/REGISTRO. 0 CP.
2026-12-19 T1(3/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 18/12 V7, jr 19/12 16:01, gf 18/12 G6). 0 CP chiudibili. Mi fermo.
2026-12-19 T1(0/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 18/12 V7, jr 19/12 16:01, gf 18/12 G6). 0 CP chiudibili. Mi fermo.
2026-12-19 T1(0/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev V7 18/12, jr J1 19/12 16:01, gf G6 18/12). 0 CP chiudibili. Mi fermo.
2026-12-19 T1(1/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev V7 18/12, jr 16:01/16:35 nessun passo, gf G6 18/12). 0 CP chiudibili. Mi fermo.
2026-12-20 T6@capo: nuovo dev 03:40 CMake registra curva_pulita/carattere_rivali ctest36/36 e0; jr J1 03:40 verifica diff e0. CHK6 auto gate e0. Aggiornati STATI_PROPOSTI/STATO/REGISTRO. 0 CP.
2026-12-20 T6@capo: scritto RIEPILOGO_MATTINA in UFFICIO/Checkpoint Revision/ (no root). Nessun cambio stato/gate da capo. 0 CP chiudibili. Mi fermo.
2026-12-20 T1@capo: nuovo dev gate 03:58 exit0 e CHK7 auto 04:01 gate_t1 OK (non peer); jr 03:49 nessun passo nuovo. Nessun cambio stato passi/CP. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO. 0 CP chiudibili.
2026-12-20 T1@capo: nuovi handoff dev 08:58 (fix build drawRaggioUfo HEAD220703c, gate_t1 exit0, ctest 36/36 exit0) e jr 09:10 (J1 ctest 36/36 exit0, review fix POS). Nessun passo V49 nuovo. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO. 0 CP chiudibili.
2026-12-20 T1@capo: dev 09:30 ULTIMO_TURNO nuovo ma nessun passo/gate/cambio stato (solo build ok, no gate). jr/gf/CHK invariati. 0 CP chiudibili. Mi fermo.
2026-12-20 T1@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev 09:38 solo gate e0, jr 09:10 J1+review POS, gf 18/12 G6). V49 [~], 0 CP chiudibili. Mi fermo.
2026-12-22 T1(0/12)@capo: V51[~] dev09:11 U6 parz+U7 ok,jr08:48 U4b NEG/6lv core_pari ID; CHK1 auto09:04 no peer. 0CP. Aggiorno stati/deleghe.
2026-12-22 T1(0/12)@capo: V51[~] cambio stato: jr10:35 UJ2 U4b POSITIVA (ON contatto0 err0-1px; OFF 16/29px; urti 139/37). dev10:22 conferma. U6 bloccato sandbox. 0CP. Aggiornati STATI/STATO/REGISTRO/RIASSUNTO.
2026-12-22 T1(1/12)@capo: nuovi handoff dev11:15 gate_t1 exit0 (TUTTO OK) + jr11:00 UJ2 U7 POSITIVA (spike host). U6/UJ5 bloccati. 0CP. Aggiornati STATI/STATO/REGISTRO/RIASSUNTO.
2026-12-22 T1(2/12)@capo: nuovi handoff dev11:41 U6 parziale (2/8: cielo_musica+pausa_menu exit0; mancano menu_radio/fondi_*/misura_pi per chiave) e jr11:38 UJ5 FATTO (cmake diretto exit0, script negato). 0CP. Aggiorno stati.