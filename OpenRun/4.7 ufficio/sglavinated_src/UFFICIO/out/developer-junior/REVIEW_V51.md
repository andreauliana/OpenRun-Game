# REVIEW V51 — @developer-junior

- 23/12/2026 09:15 UJ2 U4a/U4b POSITIVA (baseline OFF confermata): `./UFFICIO/Officina/build/misura_urti 10 0 0 0` exit 0 (OFF/OFF) — curva traffico 37 err 31px (2 senza contatto), rivale 5 err 25px (2 senza contatto), dritto traffico 16 err 14px rivale 25 err 4px, ciglio+testacoda curva 119. ON/ON 08:25: `misura_urti 10 0 1 1` exit 0 (0 senza contatto, err curva 1px). `prova_core_pari` default+lv_03/04/05/06 exit 0 IDENTICI chiavi spente (08:25). Gara IDENTICO a chiavi spente confermato da core_pari.
- 23/12/2026 08:58 UJ4 POSITIVA (misura): `prova_gate ... tempi SS/SD/DS/DD` tutti exit 0, 4/4 ARRIVO, nessun TIME UP. Margini min checkpoint: SS +9.4s, SD +9.4s, DS +9.0s (lv_03), DD +9.0s (lv_03) disordinato; pulito/medio >= +12.1s. gate_t1 non eseguito.
- 23/12/2026 08:41 UJ2 U6 parziale/POSITIVA codice: setter `impostaCarattereRivali` + estensione `foto_chiavi.cpp` OK; `prova_core_pari` default exit 0; fix `misura_pi.cpp` per `carattere_rivali` (build 0, misura 2s exit 0 p99 0.99). Foto nuove non generate (shell negato su `foto_chiavi`).
- 23/12/2026 08:02 UJ1: `sh UFFICIO/Officina/TOOL/run_tests.sh` exit 0, ctest 36/36 PASS (207.48 s) HEAD 5c8ce1de.
- 22/12/2026 12:05 UJ2 U5 POSITIVA: `prova_gate ... lv_03_foglie gara` exit 0. U6 parziale foto 5 chiavi.
- 22/12/2026 11:38 UJ5 POSITIVA: build libretro exit 0 (84/84). 21/12 UJ3 FATTO (Claude): core_pari lv_03-lv_06 IDENTICI.
