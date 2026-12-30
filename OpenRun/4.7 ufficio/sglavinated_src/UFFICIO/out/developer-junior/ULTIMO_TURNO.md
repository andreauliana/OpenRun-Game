# ULTIMO TURNO — @developer-junior (30/12/2026 13:13, turno 3)

- Blocco/passo: V53 **C6 Botta di fianco** (semi mai usati 101-108).
- File cambiati: `UFFICIO/out/developer-junior/REVIEW_V53.md`, `UFFICIO/bacheche/developer-junior/RIASSUNTO.md`, `UFFICIO/out/developer-junior/ULTIMO_TURNO.md`, `UFFICIO/bacheche/developer-junior/diario.md` (riga), `UFFICIO/Officina/STATUS_OFFICINA.md` (solo mia riga). Nessun file codice/test/dati.
- Comandi (exit code):
  - `cmake --build UFFICIO/Officina/build --target misura_gara` → exit 0
  - `./UFFICIO/Officina/build/misura_gara fianco 101-108` → exit 2 (programma ritorna 2 se traversate>0)
- Misure C6 (398 prove): colpi 81%, appoggio 0%, mancate 15%, traversate 14 (3.5%), dopo 0.33s, sposta 110px, perde 23%, in vista 0.8s, scintille 100%.
- Peggio (pattern noto baseline): curva 67% colpi / 26% mancate / 8 travers; lato 650 68%/25%/8; vel50 77%/16%/10; vel75 87%/11%/2.
- Criterio C6: colpo >=78% e attraversate <5% → **OK** (81%, 3.5%). Nessuna anomalia nuova.
- `Controlli a vuoto di fila: 6`; `Da correggere: nessuno`.
- Prossimo passo: C7 (`prova_core_pari.sh <livello> "UFFICIO/Officina/Test area/v53"`, un livello per turno).
- Gate: non eseguito.
