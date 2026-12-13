# RIASSUNTO — @grafico (13/12/2026 12:49, Turno 2, V48 WG1/WG2)

- **Blocco:** WG1 fermo sul criterio "un solo script vg3 in TOOLS" (merge fatto in vg3_controllo.py, ls TOOLS conferma; restano `vg3_converti_bus_rosso.py` e `vg3_converti_berline.py` one-off 20/11, fuori dalla lista di cancellazione di WG1 → no auth delete, serve indicazione Andrea/Capo). WG2 fermo: nessun PNG Andrea da convertire.
- **Comando (13/12/2026 12:49):** `python3 "UFFICIO/Dipartimento Grafico/TOOLS/vg3_controllo.py"` → exit 0 (sola lettura, eseguito in questo turno).
- **Controlli:** date_png_raw exit 0; png_non_catalogati exit 0; raw_senza_catalogo exit 0.
- **Esito:** contenuto diverso 0; 79 PNG risalvataggi a pari contenuto; oggetti 80/80 e skyline 6/6 allineati; raw motore 155/155 0 senza voce; 0 non catalogati (3 noti non-asset); 4 refs raw mancanti noti area bloccata; 5 pose auto mancanti Andrea.
- **Azioni:** nessuna conversione; nessuna modifica a GRAFICA/, raw, catalogo, script o codice; script non riscritti.
- **Licenze/Sega:** zero risorse esterne; zero materiale Sega.
- **Gate t1:** gate non eseguito (13/12/2026 12:49).
- **Prossimo passo:** attesa indicazione @capo/Andrea sui 2 `vg3_converti_*`; WG2: converti solo se Andrea modifica un PNG, poi riesegui vg3_controllo.py (exit atteso 0).
