# STATI PROPOSTI — Capo (2026-12-26 T1, ora 0/12)

Base: TAPPE/ANDREA_REVIEW (prec. ass., D20 B chiusa; §7 "nessuna aperta" ma D21/D22 pronte)/DIREZIONE_ARTISTICA/CONTROLLO (26/12 07:37)/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE + handoff. Nessun gate ne' review tecnica eseguiti dal capo. Nessun CP chiudibile (CP-002/003/004 APERTI; CP-008 CHIUSO).

## Sintesi verifica (cambio da T8 25/12)
- Dev (`UFFICIO/out/developer/ULTIMO_TURNO.md` 25/12 18:52): invariato. U6 eseguito (foto_chiavi_esegui e0, gara SS/SD/DS/DD IDENTICO e0, misura_pi 1 e0) 10 chiavi in `v51_chiavi/*`; U7 p99 1.69-4.60 max 5.69. Nota: `misura_pi` ha creato `1/` alla radice (da pulire).
- Jr (`UFFICIO/out/developer-junior/ULTIMO_TURNO.md` 26/12 07:40): UJ2 U6 estensione — fix rilievo 1 bloccante in `TOOL/foto_chiavi.cpp` (`p.released` frame 801, `confrontaPausa()`); `cmake --build ... --target foto_chiavi` e0, `foto_chiavi_esegui` e0; `v51_chiavi/riepilogo.txt` rigenerato: `pausa_menu` diff=3895px frame=801/1200 identico_spento=SI con foto spenta/accesa+meta; altre 9 chiavi invariate. Rilievi 2/3 minori aperti (identico_spento=determinismo, coperto da gate_gara; manca misura_pi ON/OFF dedicata per urti_leggibili/urti_a_schermo). Fix autore=junior -> non auto-approvato, serve conferma indipendente @developer.
- Grafico (`UFFICIO/out/grafico/STATUS_GRAFICO_PER_CAPO.md` 26/12 07:36): UG3, controlla_png_nuovi_g4.py exit 0, 0 PNG nuovi, nessuna conversione.
- Auto gate SCAMBIO 25/12 20:49/20:51 GATE T1+SCREENSHOT P1 OK (non peer). Nessun CP chiudibile.

## Stati proposti (V51)
| Task | Responsabile | Revisore indipendente | Criterio completamento | Stato proposto | Blocco/nota |
|---|---|---|---|---|---|
| U4a/U4b urti leggibili/a schermo | @developer | @developer-junior | misura_urti ON contatto 0 err<=14px; core_pari 6lv IDENTICO chiavi spente; chiavi spente in repo | REVIEW POSITIVA (jr 23/12) | Chiavi spente. Scheda U6: urti_leggibili diff 12927px f402 ms 0.84/0.62; urti_a_schermo 0 diff 2700f ms 0.62/0.63; gara_identico_spento=SI. Manca misura_pi ON/OFF dedicata (rilievo 3). DEFAULT spente. |
| U5 rotatorie/viale lv_03 con rivali/traffico | @developer | @developer-junior | 3 gare passanti da lv_03, numeri/frame; errori chiari solo in `game/viale.cpp` con altri lv identici | ESEGUITO (run 10:25 e0) | ispezione visiva manca. **Serve UJ2 su run 10:25** (POS 09:19 copre solo run 09:15). |
| U6 chiavi spente (foto+misura+gara ID chiave spenta) | @developer | @developer-junior | foto on/off dove serve; misura_pi on/off; `gara` IDENTICO chiave spenta; nessuna chiave accesa in config repo | ESEGUITO+FIX TOOL (jr) | 10/10 chiavi con foto/diff; pausa_menu corretto (3895px f801). Ril.2 minore (determinismo, gate_gara copre). Ril.3 minore (misura_pi ON/OFF urti_*). **Serve conferma indipendente @developer sul fix pausa_menu e chiusura UJ2 U6.** |
| UJ2 U6 (run 18:52 + fix pausa_menu) | @developer-junior | @developer | verifica riepilogo/foto/p99/gara IDENTICO per 10 chiavi; riga in `REVIEW_V51.md` | IN ATTESA CONFERMA INDIP. | Rilievo 1 risolto da junior (autore fix) -> serve conferma @developer/review indipendente. Rilievi 2/3 minori documentati. |
| UJ2 U5 (run dev 10:25) | @developer-junior | @developer (solo se contro-modifica) | verifica numeri gara/percorso/urti del run 10:25; riga in `REVIEW_V51.md` | DA FARE | POS 09:19 copre solo run 09:15. |
| UJ1 ctest completo | @developer-junior | @developer (solo se contro-modifica) | ctest 36/36, HEAD e test rossi in `REVIEW_V51.md` | FATTO 25/12 08:35 (36/36) | rilanciare solo se cambia src/dati o torna errore skyline. |
| UJ4 tempi giro intero | @developer-junior | @developer | 3 stili x 4 percorsi, margini per checkpoint, TIME UP segnalati | COMPLETATO (25/12 17:19, 12/12 ARRIVO) | min +9.0s DS/DD disord., nessun TIME UP. Dati per D22 confermati. |
| UJ5 build core RetroPie Mac | @developer-junior | @developer (solo se contro-modifica) | cmake BUILD_LIBRETRO=ON + build exit 0 | FATTO 25/12 09:27 (e0/e0) | `../pi/` e `.github/` non toccati. |
| U7 misura regressioni | @developer | @developer-junior | misura_pi dopo commit src/dati; delta p99 <= +0.10ms o rumore giustificato | ESEGUITO 25/12 18:52 (1s) | p99 1.69-4.60 max 5.69 < rif 20/12. Prossima al prossimo commit src/dati. |
| UG1 inventario grafico dic (sola lettura) | @grafico | @developer-junior | lista asset dic con dim/colori/raw/catalogo in `REVIEW_V51.md` | DA AVVIARE | nessun tocco GRAFICA/catalogo. |
| UG2 coerenza 6 livelli | @grafico | @developer-junior | confronto DIREZIONE_ARTISTICA, elenco scostamenti/proposte | DA AVVIARE | dopo UG1/screenshot. |
| UG3 conversione PNG Andrea | @grafico | @developer-junior | solo se PNG nuovi; script esistente; raw aggiornato | NESSUN PNG NUOVO (26/12 07:36) | riattivare solo su PNG nuovi Andrea. |

## Deleghe (prossimo passo)
- @developer-junior: UJ2 review U5 (run dev 10:25, log `v51_u5/` del 25/12 10:25) — una riga in `REVIEW_V51.md`. Poi conferma indipendente del fix U6 pausa_menu (o lascia a @developer se non indipendente). UJ1 solo se cambia src/dati o torna errore skyline.
- @developer: conferma indipendente fix pausa_menu in `TOOL/foto_chiavi.cpp` (autore junior) + verifica `v51_chiavi/pausa_menu_*` e riepilogo; oppure segnala rilievo. Se UJ2 trova errore chiaro su U5, correzione solo in `game/viale.cpp` con misura prima/dopo. Pulire `1/` alla radice. Nessuna chiave accesa nel config repo.
- @grafico: UG1 inventario sola lettura asset dicembre in `UFFICIO/out/grafico/REVIEW_V51.md`, poi UG2. UG3 solo se Andrea cambia PNG. Nessuna scrittura in `GRAFICA/`, catalogo, src, livelli.

## Decisioni per Andrea/Claude (proposte, non approvazioni; capo non può scrivere ANDREA_REVIEW)
- D21 PRONTA DA REGISTRARE (U6 eseguito 25/12 18:52 + fix pausa_menu 26/12 07:40, 10 chiavi con foto): quali chiavi spente accendere? DEFAULT = tutte spente. Nota: `curva_pulita` audio-only (no diff pixel); U4a/U4b POSITIVA jr 23/12 ma chiavi restano spente. Schede in `UFFICIO/Officina/Test area/v51_chiavi/`.
- D22 PRONTA DA REGISTRARE (UJ4 25/12 17:19, 12/12 ARRIVO, min +9.0s DS/DD disordinato): `tempo_extra_fattore` 0,8 o 0,9? DEFAULT = 0,8.

## Blocchi
- Pi 400 misure assenti. `../pi/` fuori perimetro.
- Cartella spuria `1/` alla radice di sglavinated_src creata da `misura_pi` (segnalata dal dev): da rimuovere senza toccare altro.
- Chiavi V51 (`urti_leggibili`, `urti_a_schermo` e 8 chiavi U6) restano spente nel repo; D20/REGOLA BLOCCATA intoccati.
- CP-002/003/004 APERTI: nessun gate+review indipendenti registrati, nessun CP chiudibile.
- Capo senza permesso edit su `ANDREA_REVIEW.md`; D21/D22 da trascrivere da Andrea/Claude.
- §7 ANDREA_REVIEW dice "nessuna aperta" ma D21/D22 sono pronte da registrare (incoerenza da sanare lato Andrea/Claude).
