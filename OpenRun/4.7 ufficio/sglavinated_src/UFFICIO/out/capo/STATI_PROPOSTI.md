# STATI PROPOSTI — V51 (Turno 1, ora 1/12, 26/12/2026)

Fonte: TAPPE (tappa 1 chiusa storicamente; lavoro attivo V51 [~] in RICHIESTA_APERTA) · ANDREA_REVIEW (prec. ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte, capo no permesso edit) · DIREZIONE_ARTISTICA · CONTROLLO (26/12 08:20) · AGENTS 4.7 · SCAMBIO_RECENTE (CHK 26/12 07:30 gate_t1+SCREENSHOT P1 OK, non peer). Nessun gate/cambio stato nuovo oltre handoff grafico 08:18.

## Stati proposti (capo non approva)
- **V51 [~]** blocco unico aperto. CP-002/003/004 APERTI (storici), CP-008 CHIUSO. Nessun CP chiudibile (manca review/gate registrati nei dossier).
- **U4a/U4b**: POSITIVA junior 23/12 + conferma dev 22-23/12; chiavi `urti_leggibili`/`urti_a_schermo` **spente** nel repo.
- **U5**: esecuzione dev 10:25 (3 passaggi lv_03, e0, nessun fix) — **manca UJ2 review junior** (UJ2 copre run 09:15, non 10:25). Stato: da rivedere.
- **U6**: 10 chiavi misurate; ril.3 (misura_pi urti) confermato POSITIVO dev 07:58; **ril.1 pausa_menu** fix junior 07:40 (`TOOL/foto_chiavi.cpp`, `v51_chiavi` rigenerati) **attende conferma indipendente dev**. Ril.2 minore (determinismo, gate_gara).
- **U7**: no trigger (diff src/dati vuoto a 07:58 dev).
- **UG3**: grafico 08:18 ha convertito `motore_nuovo/dati/sprite_raw/sponsor/canna_bis_foglie.sglraw` (PNG Andrea, controlla_png_nuovi e1->e0, converti_sponsor_raw e0). `STATUS_GRAFICO_PER_CAPO.md` resta 08:00 (stale, non cita conversione) — da allineare dal grafico.
- **Gate auto**: gate_t1 + SCREENSHOT P1 OK (SCAMBIO 26/12 07:30, non peer). Capo non ha eseguito gate.

## Deleghe (ruoli AGENTS 4.7, percorsi consentiti)
1. **@developer** (`UFFICIO/out/developer/`, `motore_nuovo/src/`, `dati/*` assegnati, `UFFICIO/Officina/TOOL/**`): (A) conferma indipendente fix ril.1 pausa_menu in `UFFICIO/Officina/TOOL/foto_chiavi.cpp` (autore junior) e verifica `UFFICIO/Officina/Test area/v51_chiavi/pausa_menu_*`+riepilogo; una riga in `UFFICIO/out/developer/REVIEW_V51.md` (POSITIVA/NEGATIVA). (B) Se UJ2 trova errore chiaro su U5, correzione solo in `motore_nuovo/src/game/viale.cpp` con `misura_pi` prima/dopo, gate_t1 e0. (C) U7 al prossimo commit che tocca `src/` o `dati/`. (D) Pulire cartella spuria `1/` alla radice (nota operativa). Nessuna chiave accesa in `motore_nuovo/dati/config.json`; no sponsor/tracciati/tempi/HUD/drawPlayerCar/pose.
2. **@developer-junior** (`UFFICIO/out/developer-junior/`, `motore_nuovo/test/*.cpp`, `dati/tracciati/regole.json`, `UFFICIO/Officina/TOOL/**`): (A) UJ2 review U5 run dev 10:25 (log `UFFICIO/Officina/Test area/v51_u5/`): ricompila/prova dedicata, `misura_pi` prima/dopo se applicabile, gara IDENTICO a chiave spenta; una riga in `UFFICIO/out/developer-junior/REVIEW_V51.md` (POSITIVA/NEGATIVA+motivo). (B) UJ1 solo se cambia src/dati o torna errore skyline. Nessuna modifica a config/src/tracciati.
3. **@grafico** (`UFFICIO/out/grafico/`, `GRAFICA/**` solo con regole, `motore_nuovo/dati/sprite_raw/**` solo via tool, `UFFICIO/Dipartimento Grafico/**`): (A) Aggiornare `UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` per includere conversione 08:18 canna_bis_foglie. (B) UG1 inventario dic (sola lettura) poi UG2 coerenza 6 livelli. (C) UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.
4. **@capo**: nessun CP chiudibile; non esegue gate. Registra D21/D22 appena Andrea/Claude le scrivono in ANDREA_REVIEW. Una riga di registro solo a cambio stato/gate.

## Decisioni per Andrea (da registrare in ANDREA_REVIEW da Andrea/Claude — capo senza permesso)
- **D21 (proposta)**: "Quali chiavi spente accendere?" Evidenza: U6 10 chiavi, foto/misura in `UFFICIO/Officina/Test area/v51_chiavi/`, gara IDENTICO a chiave spenta; ril.3 misura urti confermato dev 07:58. **DEFAULT: tutte spente** (proseguire senza attivare). RISPOSTA DI ANDREA: (vuota).
- **D22 (proposta)**: "`tempo_extra_fattore`?" Evidenza: UJ4 17/12 tempi 4 percorsi, margine minimo +9.0s DS/DD disordinato, nessun TIME UP. **DEFAULT: 0,8** (non cambiare). RISPOSTA DI ANDREA: (vuota).

## Blocchi
- Capo non può editare `ANDREA_REVIEW.md` (riservato Andrea/Claude) né creare cartelle/file fuori perimetro; D21/D22 restano da registrare lì.
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- `1/` spuria alla radice sglavinated_src (da pulire, fuori perimetro capo).
- Nessun gate+review indipendenti registrati in dossier CP-002/003/004 → nessuna chiusura.
