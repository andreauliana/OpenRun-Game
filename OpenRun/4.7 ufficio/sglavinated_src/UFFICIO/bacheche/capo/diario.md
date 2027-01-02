2026-12-28 T4(8/12)@capo: dev03:48 verifica U4a/U4b (misura_urti 3 OFF/ON: U4b err 1px no-contatto0; gara OFF 4/4 IDENTICO e0) ma manca ancora gara ON/OFF urti_a_schermo esplicita. Jr03:26/gf invariati. 0CP.
2026-12-28 T5(9/12)@capo: riepilogo mattina scritto in UFFICIO/out/capo/STATI_PROPOSTI.md (root RIEPILOGO_MATTINA.md vietata). Nessun cambio stato/gate/CP. V51[~].
2026-12-28 T1(10/12)@capo: gf ULTIMO_TURNO 03:59 no-op (0 PNG,UG3) ma stato invariato; dev03:48/jr03:26/gate invariati. Nessun passo che cambia stato. V51[~] 0CP. Mi fermo.
2026-12-28 T1(0/12)@capo: dev22:55 U7 regresso p99 confermato 6/7 (+0.10 vs a0ec0628,assoluti ok max5.04ms/60s 0%>budget); jr22:51 UJ1 36/36 HEAD 05f06aff + UJ2 U7 POS replay ID. U4b gara ON/OFF manca. 0CP.
2026-12-28 T1(1/12)@capo: nuovi ULTIMO_TURNO dev23:29/jr23:36 no-op (U7 non dovuto HEAD 05f06aff, UJ1 rerun 36/36) + CHK auto04:09 gate_t1+P1 OK no peer; nessun cambio stato. V51[~] 0CP. Mi fermo.
2026-12-28 T1(2/12)@capo: dev23:47 U6 parz urti_leg/urti_schermo misura5s e0(no foto/garaON); jr23:36 UJ1 36/36; gf23:28 no-op. 0CP. Aggiornati STATI/REG/STATO_CORRENTE.
2026-12-29 T2(2/12)@capo: dev00:12 U7 misura5s e0 p99<=3.38 no reg evidente; jr00:04 UJ1 36/36; gf00:16 UG3 0PNG. CHK auto 00:12 gate_t1+P1 OK no peer. 0CP chiudibili. Aggiornati STATI/REG/STATO_CORRENTE.
2026-12-29 T2(2/12)b@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo da ultimo turno (dev00:12,jr00:04,gf00:16,auto00:12). V51[~] 0CP. Mi fermo.
2026-12-29 T3@capo: nuovi handoff dev01:40(no-op,U7 p99 0.94-1.28/gara1.10 calo vs 5a520d0) jr01:26(UJ1 36/36 b6cbccc5) gf01:37(UG3 0PNG). Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO. 0CP chiudibili.
2026-12-29 T2(3/12)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo da T3 (dev01:40,jr01:26,gf01:43 no-op). V51[~] 0CP chiudibili. Mi fermo.
2026-12-29 T4@capo: nuovi handoff dev02:05 U7 cb410a8c misura non affidabile(sovrapposta ctest) jr02:02 UJ1 36/36 f3dde2e6 gate_ciclo non riprodotto gf01:53 UG3 0PNG. Aggiornati STATI_PROPOSTI/STATO_CORRENTE. 0CP.
2026-12-29 T4b@capo: dev02:09 U7 r5/r6 macchina scarica conferma regresso p99 +0.11..+0.46ms vs b6cbccc5 su 7/7 piste (lv03 1.74); jr02:02/gf02:07 no-op. V51[~] 0CP. Aggiorno stati.
2026-12-29 T5@capo: dev02:35 U6 pausa_menu scheda parziale (misura off/on e0,shot off; manca foto ON+garaON, spec U6). U7 regresso confermato. 0CP chiudibili. Aggiornati STATI/REG/STATO_CORRENTE.
2026-12-31 T1(0/168)@capo: V53 riallineato. Dev31/12 D3 tentativo nudge revertito (peggio), no netto. Jr C10 vuoto=6 fermo fino nuovo D/E. D1/2 fatti (D2 nota C9, no ritocco). 0CP.
2026-12-31 T2(0/168)@capo: nuovo dev12:41 D3 leva non sicura dichiarata(no fix)->prossimo E1. Jr/gf invariati, vuoto=6 fermo. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO. 0CP.
2026-12-31 T3(0/168)@capo: nuovo dev13:04 E3 drawFiancoPalazzo tentato+revert (no -3%,impronta=) netto invariato, prossimo E4. Jr vuoto=6 fermo, gf no-op. 0CP.
2026-12-31 T4(0/168)@capo: dev13:20 E chiuso (E1-E4 no-gain,revert) A1 bloccato REGOLA BLOCCATA drawPlayerCar. Vuoto=6, no errori veri fissabili => condizione stop V53 soddisfatta. FINITO creato. 0CP.
2026-12-31 T5(0/168)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev13:20,jr19:55,gf02:42). V53 fermo, FINITO presente. 0CP. Mi fermo.
2026-12-31 T1(0/168)b@capo: nessun cambio (dev13:20 jr19:55 gf28/12, no gate/CP nuovo). V53 fermo, FINITO presente (ricreato). 0CP. Mi fermo.
2026-12-31 T4c@capo: riepilogo mattina in STATI_PROPOSTI.md (root vietato). V53 fermo; decisioni aperte D21/D22 + A1 deroga REGOLA BLOCCATA.
2026-12-31 T1@capo(ora0/168 riesame): gate auto 22:21 exit14 FALLITO gara DD 65726096s => D0 errore vero; stop V53 revocato, FINITO assente. Aggiornati STATI_PROPOSTI/STATO_CORRENTE/REGISTRO. Delega D0 a developer.
2026-12-31 T1b@capo: dev22:45 D0 riprodotto (prova_gate exit14, frameGara_ corrotto ~3.29e9, 0 a init) causa non isolata, nessun fix. D0 resta a dev; jr fermo. 0CP.
2027-01-01 T2(ora3/168)@capo: dev23:22 nuovo handoff D0 (corruzione frameGara_ in aggiornaRivali frame0 countdown, init ok) causa non isolata,no fix,no gate. Jr/gf invariati. 0CP.
2027-01-01 T2b(ora3/168)@capo: dev02:25 nuovo ULTIMO_TURNO: DBG rimossi(diff vuoto), prova_gate gara exit0 x2, gate_t1 01/01 02:25 exit0 TUTTO OK (DD 128.1s 1/8 replay IDENTICO). D0 non riprodotto, causa non isolata, no fix. Serve review jr. 0CP.
2027-01-01 T3(ora4/168)@capo: nuovo dev03:05 D3 C8 traffico (rivali_attenti,chiave off) build exit0,corsa4 pulita exit0 tempi ok; misura_urti ON traffico 40 non dimezzato(ma misura sospetta). D0 review jr ancora mancante. 0CP.
2027-01-01 T4(ora0/168 sched)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev03:05,jr19:55,gf28/12,gate02:25). V53[~] D0 review jr + D3 attesa C8. 0CP. Mi fermo.
2027-01-01 T1(ora0/168 V54)@capo: dev10:56 nuovo ULTIMO_TURNO ma su V53 D3(non V54). RICHIESTA_APERTA=V54 attivo. Delego C1 jr+P1 dev. 0CP.
2027-01-01 T2(ora1/168 V54)@capo: dev P2/P3+jr C1/C2 nuovi. P1 NEG(-30% no,impronta=),P2 POS nota,P3 NEG chiuso 2tent(config false). C3 attende P1 chiuso/annullato. 0CP.
2027-01-01 T1(turno1 V54)@capo: dev11:52 P1 micro-fix early-out+misura_pi 1run e0 impronte= ponte 0.541/0.518/0.523 (no -30%). P1 aperto; DEFAULT annullare. C3 dopo P1 chiuso. 0CP.
2027-01-01 T1 V54 agg@capo: dev12:08 P1 micro-clean 1run e0 ponte 0.567/0.500/0.568 no -30% (impronte=). DEFAULT P1 annullato; delego jr C3 dopo chiusura P1. 0CP.
2027-01-01 T1 V54 agg2@capo: nuovi dev12:24+jr12:20 C2 NEG P1(0.544/0.510/0.539,no -30%,impronte=). P1 DEFAULT annullato; dev dichiari, poi jr C3, poi FINITO. 0CP.
2027-01-02 T1 V54 agg3@capo: dev09:55 P1 annullato(36/36); jr10:08 C3 corsa/singola 201-204 exit0 anomalie nessuna. V54 chiuso, FINITO creato. 0CP.
2027-01-02 T1 V54 riepilogo@capo: scritto RIEPILOGO_MATTINA in UFFICIO/bacheche/capo/ (root vietato). V54 chiuso, D21/D22 aperte, nessun task aperto. 0CP.
2027-01-02 T1(ora0/168)@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso FINITO presente. 0CP. Mi fermo.
2027-01-02 T1(turno1)@capo: nessun nuovo ULTIMO_TURNO/gate/cambio stato (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso, FINITO assente su root ma nessun cambio stato; mi fermo per regola no-change.
2027-01-02 T1(ora0/168)c@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso, 0CP. Mi fermo.
2027-01-02 T1(ora0/168)d@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso,FINITO root assente ma no-change. Mi fermo.
2027-01-02 T1(ora0/168)e@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso lato agenti, FINITO root assente; no-change => stop.
2027-01-02 T1(ora0/168)f@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12,gate01/01). V54 chiuso, FINITO presente. 0CP. Mi fermo.
2027-01-02 T1(ora0/168)g@capo: nessun ULTIMO_TURNO/gate/cambio stato nuovo (dev09:55,jr10:08,gf28/12). V54 chiuso, FINITO root assente ma no-change; 0CP. Mi fermo.