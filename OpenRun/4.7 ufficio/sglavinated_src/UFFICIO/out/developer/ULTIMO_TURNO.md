# ULTIMO_TURNO developer (max 15 righe)
- Data/ora: 27/12/2026 11:34 (Turno 2) — HEAD 5f5827aa.
- Blocco/passo: V51 U4a prova ON (urti_leggibili) via copia/patch temporanea config; confronto con OFF 11:26.
- File cambiati (persistenti): solo `UFFICIO/bacheche/developer/diario.md`, `UFFICIO/bacheche/developer/RIASSUNTO.md`, `UFFICIO/out/developer/ULTIMO_TURNO.md`. Nessuna modifica permanente a `motore_nuovo/src/`, `motore_nuovo/dati/` o `config.json` (patch temporanea urti_leggibili=true poi ripristinata nello stesso turno).
- Comando: `./UFFICIO/Officina/build/prova_gate "UFFICIO/Officina/Test area/v51_u4a_on" lv_01_neon gara` (exit 0, 27/12/2026).
- Esito: GATE GARA OK (urti_leggibili=ON). SS 137.3s pos2/8 inc1 sovr0, SD 149.7s pos5/8 inc1 sovr1, DS 152.1s pos3/8 inc1 sovr0, DD 135.5s pos1/8 inc0 sovr0, replay IDENTICO 4/4.
- Confronto OFF (11:26, stesso HEAD): identico su tempi/posizioni/incidenti/sovrapposizioni/replay. Criterio U4a soddisfatto (gara uguale ON/OFF).
- U4b gia' misurato 11:07 (misura_urti ON: senza contatto 0, err curva 1px). U5/U6 chiusi.
- gate_t1.sh: non eseguito.
- Next: U6 schede restanti misura ON/OFF per altre chiavi; UJ2 review U4a/U4b; D21/D22 capo. U7 solo se nuovo commit su src/dati.
