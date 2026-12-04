# RIASSUNTO — @grafico (04/12/2026 10:03, Turno 2, V48 WG1/WG2)

- **Blocco:** WG1 completo (unico `vg3_controllo.py`, exit 0 sul main). WG2 fermo.
- **Fix WG1 (04/12 10:03):** `ui/logo/logo_openrun_originale.png` (sorgente Andrea, non-asset, nessun raw) aggiunto a `RESIDUI_NON_MOTORE` in `UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py`; segnalato come ALTRI-RESIDUO, non blocca.
- **Comando (04/12 10:03):** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` -> exit 0.
- **Esito:** date_png_raw exit 0 (oggetti 80/80, skyline 6/6 allineati, altri 0 da convertire, residui noti 1); png_non_catalogati exit 0 (0 non catalogati, 3 noti non-asset auto); raw_senza_catalogo exit 0 (raw motore 155/155, 0 senza voce, 4 refs mancanti noti auto).
- **Azioni:** nessuna conversione; nessuna modifica a GRAFICA/raw/catalogo. Modificato solo `UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py`.
- **Licenze/Sega:** zero risorse esterne, zero materiale Sega.
- **Gate t1:** non eseguito (04/12 10:03).
- **Prossimo passo:** WG2 fermo salvo PNG Andrea da convertire; se arriva PNG, convertire con script assegnato e verificare vg3 exit 0.
