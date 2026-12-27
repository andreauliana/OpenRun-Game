# RIASSUNTO — @capo

- Stato: V51 [~] (V49 [x]). CP-008 CHIUSO; CP-002/003/004 APERTI. Nessun CP chiudibile.
- Ultimo turno (T2 27/12): dev 11:07 U4b misura_urti prova (no mod src) ON 0 senza contatto err 1px curva, OFF baseline; mancano gara IDENTICO 4 percorsi on/off + urti_leggibili ON. Gf 11:05 UG3 check e0 0 PNG.
- Handoff precedenti: dev 10:48 U6 parziale (fondi_guado/lastricato ON 2s p99<=1.72 e0, mancano foto/gara/riga consolidata). Jr 10:22 UJ1 ctest 35/36 FAIL gate_decorazioni (HEAD afe26dae). Auto gate 11:23 OK (non peer).
- Blocco critico: ctest 35/36 FAIL `gate_decorazioni` (exit 8) — lv_03 `insegna_fumosa/panchina_fumo/panchina_curva` referenziati ma PNG assenti. Serve conferma grafico + fix dev (solo dati lv_03) + review/rilancio jr.
- Review pendenti: UJ2 U4b dopo prove complete; UJ2 review U5 run dev 10:25; conferma indip. dev ril.1 pausa_menu (fix jr 07:40). U4a/U4b POS 23/12.
- Deleghe: @developer completa U4b prove poi fix ref lv_03; @developer-junior UJ2 U4b/U5 e rilancio ctest post-fix; @grafico conferma assenza/presenza+provenienza 3 obj lv_03 e aggiorna STATUS_GRAFICO_PER_CAPO.
- Decisioni (capo no perm edit ANDREA_REVIEW): D21 quali chiavi accendere, DEFAULT tutte spente. D22 tempo_extra_fattore, DEFAULT 0,8. Proseguire con DEFAULT.
- Blocchi: ctest rosso; Pi 400 assente; `../pi/` fuori perimetro; `1/` radice spuria.