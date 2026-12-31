# Riepilogo mattina — V53 (31/12/2026, T4)

> Nota: scritto qui (percorso consentito). `RIEPILOGO_MATTINA.md` in radice non creato (regola AGENTS/istruzioni capo).

## Cosa fatto per blocco/agente
- **V53 (blocco unico, legacy 4.7 30/12 non toccato)**
  - **@developer (31/12 13:20):** D0 verificato (nessun errore fissabile; D2 bloccato da prova Andrea, C8 solo info D3). D3 "rivali incrocio/traffico" tentato (evitaTrafficoRivale/rivali_attenti) = PEGGIO, revertato. E (E1-E4) tentato per alleggerire drawRivali (E3 drawFiancoPalazzo) = nessun gain, impronta misura_pi identica, revert+rebuild. A1 (gomme su asfalto) NON fatto: richiede hook in drawPlayerCar/risolviPosa (REGOLA BLOCCATA). Build post-revert exit 0.
  - **@developer-junior (30/12 19:55):** C10/C2 misura singola semi 125-128 (72/72 arrivi, nessuna anomalia). 6 controlli a vuoto consecutivi => fermo (stop fino a nuovo D/E). Nessun file codice/test/dati.
  - **@grafico (28/12 02:42):** UG3 check PNG nuovi (191 PNG, 183 sglraw, 0 nuovi) = no-op, nessuna conversione.
  - **@capo (31/12 T1-T4):** coordinamento/registrazione; nessun CP chiudibile (002/003/004 APERTI, no gate+review indipendente). Condizione stop V53 soddisfatta; FINITO creato.

## Cosa non funziona / blocchi
- **D2 (botta_piena) FATTO ma non provato da Andrea:** review C9 (30/12) NEGATIVA su "si vede prima" (in vista 1.1s < 1.2s; curva 0.9s, vel50 0.8s), foto mancanti; colpi 82%, traversate 2.8%. Nessun ritocco finche' Andrea non prova (vincolo).
- **D3 leva non sicura:** evitare traffico incrocio peggiora (traffico 42 vs 38 baseline, salti lato max 218) => revert; C8 resta info, non fixato.
- **A1 bloccato:** gomme su asfalto richiede tocco in drawPlayerCar/risolviPosa = REGOLA BLOCCATA; serve deroga/indicazione Andrea.
- **E (leggerezza) senza margine misurabile:** E1-E4 no-gain, impronta identica. Nessuna prova su Pi 400 reale (macOS/headless, 60 Hz).
- **Qualita' prove:** gate_t1 non rieseguito nell'ultimo turno dev; auto-gate 31/12 09:27 OK ma non peer-review. Review indipendenti nuove assenti.

## Decisioni aperte (ANDREA_REVIEW.md) — 3 piu' importanti
1. **D21 [APERTA, DEFAULT A] — quali chiavi spente accendere?** (`pausa_menu`,`carattere_rivali`,`curva_pulita`,`guida_leggibile`,`cielo_musica`,`menu_radio`,`fondi_lastricato`,`fondi_guado`). Blocca: nessun lavoro, ma definisce feature opzionali attivabili. Serve scelta Andrea (A=nessuna / B=elenco).
2. **D22 [APERTA, DEFAULT A] — `tempo_extra_fattore` tappe.** A=0,8 (oggi) / B=0,9 piu' facile. Blocca: nessun lavoro (margine >=9s nelle prove 27/12). Serve preferenza Andrea.
3. **A1 (blocco legacy-regola, da decidere Andrea) — gomme su asfalto.** Unica voce V53 rimasta "migliorabile" ma ferma su REGOLA BLOCCATA (drawPlayerCar/risolviPosa). Serve: deroga esplicita Andrea oppure via alternativa consentita; senza decisione resta non fatto.

## Prossimo passo consigliato
- **Andrea:** (1) provare D2 botta_piena su macchina e dare esito (ok/ritocco); (2) rispondere D21 e D22; (3) decidere su A1 (deroga REGOLA BLOCCATA o no). 
- **Team:** fermo (FINITO). Riattivare solo su indicazione Andrea; se D2 bocciato, unico fix mirato al colpo frontale/visibilita' con review indipendente + gate_t1.
