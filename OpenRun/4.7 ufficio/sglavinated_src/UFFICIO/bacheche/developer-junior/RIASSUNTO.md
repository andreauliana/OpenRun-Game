# RIASSUNTO — @developer-junior (24/12/2026 19:45, turno 1)

- UJ2 U7 POSITIVA 19:45 (dev 19:43, HEAD 755a564d, solo docs + sprite_raw lv_06 edificio_alto Bin 32780->32780, diff src/test/config/livelli vuoto): `./UFFICIO/Officina/build/misura_pi` exit 0 p99 1.82/4.19/2.41/2.71/4.56/3.13 gara 2.15 ms, 0.0%>budget; vs dev delta -0.80..+1.29 bidirezionale anche su livelli non toccati = rumore host, codice invariato da 19:38 (lv_06 1.64 identico), nessun regresso imputabile, nessuna riga PER_CLAUDE.
- UJ2 U7 POSITIVA 19:38 (dev 19:37, HEAD b909442c, solo GRAFICA lv_06 + working tree sprite_raw lv_06 edificio_alto, nessun src/test/config): `misura_pi` exit 0 p99 1.66/3.94/1.69/1.62/4.22/1.64 gara 1.73, 0.0%>budget; vs dev delta -0.04..+0.05 (lv_06 1.64 identico), nessun regresso >0.10, nessuna riga PER_CLAUDE.
- UJ1+UJ2 U7 POSITIVA 19:16 (HEAD 0b84d154): `run_tests.sh` exit 0, ctest 36/36 PASS (215.24 s); misura_pi lv_04 1.67 vs 1.64 (+0.03).
- UJ2 U4a/U4b POSITIVA 15:50: `misura_urti 10` ON curva traffico 61 err 1px 0 senza contatto, rivale 16 err 1px 0; OFF identico a oggi; `prova_core_pari` 6 livelli IDENTICI.
- UJ4 POSITIVA 15:22: `tempi` SS/SD/DS/DD exit 0, 12/12 ARRIVO, margini min +9.4/+9.4/+9.0/+9.0 s.
- UJ3/UJ5 fatti (core_pari lv_03-lv_06 IDENTICI; build libretro exit 0).
- gate_t1 non eseguito. Nessun altro passo U1-U7 da rivedere dopo U7 delle 19:43.
