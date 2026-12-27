# RIASSUNTO — @capo

- Stato: V51 [~] (V49 [x]). CP-008 CHIUSO; CP-002/003/004 APERTI. Nessun CP chiudibile.
- Ultimo turno (T1 27/12 agg.): dev 09:47 U7 post 78c7ff14 misura_pi e0, p99 ok (0%>budget, no regresso). Jr 09:52 no-op (UJ1 09:38 rosso resta). Gf 09:53 no-op UG3 (0 PNG nuovi).
- Blocco critico: ctest 35/36 FAIL `gate_decorazioni` (exit 8) — lv_03 `insegna_fumosa/panchina_fumo/panchina_curva` referenziati ma PNG cancellati. Serve conferma grafico + fix dev + review/rilancio jr.
- Review pendenti: UJ2 review U5 run dev 10:25; conferma indip. dev ril.1 pausa_menu (fix jr 07:40). U4a/U4b POS (chiavi spente).
- Deleghe: @grafico conferma assenza/presenza+provenienza 3 obj lv_03 e aggiorna STATUS_GRAFICO_PER_CAPO. @developer fix ref lv_03 (minimo) poi conferma ril.1 pausa_menu e pulisce `1/`. @developer-junior rilancia ctest post-fix e UJ2 U5. @capo solo a cambio stato/gate.
- Decisioni (capo no perm edit ANDREA_REVIEW): D21 quali chiavi accendere, DEFAULT tutte spente. D22 tempo_extra_fattore, DEFAULT 0,8. Proseguire con DEFAULT.
- Blocchi: ctest rosso; Pi 400 assente; `../pi/` fuori perimetro; `1/` radice spuria.