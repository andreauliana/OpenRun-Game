# Stato corrente — OpenRun 4.7

> **Claude 20/12 (con Andrea):** V49 [x], blocco attivo **V51 [~]**. Base legacy 08/11 + lavoro dic PR#176-185 bloccati: additivo dietro chiavi. 60 Hz solo.
> Aggiornato: 2026-12-27 (T2 capo). Fonti: TAPPE/ANDREA_REVIEW(prec.ass., D20 B chiusa; D21/D22 pronte, capo no perm edit)/DIREZIONE_ARTISTICA/CONTROLLO/AGENTS/RICHIESTA_APERTA V51/SCAMBIO_RECENTE+handoff. Auto gate 27/12 11:23 GATE T1+SCREENSHOT P1 OK (non peer).

| Campo | Stato |
|---|---|
| Fase | v4.7: **V51 [~]** (V49 [x]). |
| Ultimo checkpoint | **CP-008 CHIUSO** (01/12). CP-002/003/004 APERTI. Nessun CP con gate+review registrati, nessuno chiudibile. |
| Stato attività | Dev 27/12 11:07 U4b misura_urti (no mod src): build exit 0; OFF 40gare rivale curva 5urti 2 senza contatto err25px, traffico 37/2 err31px; ON urti_a_schermo 40gare rivale 16/0 err1px, traffico 61/0 err1px (criterio 0 contatto, err<=14px OK). Mancano gara IDENTICO 4 percorsi on/off e misura_urti con urti_leggibili=ON. Dev 10:48 U6 parziale fondi_guado/lastricato ON 2s p99<=1.72ms e0 (no foto/gara). Jr 27/12 10:22 UJ1: run_tests.sh exit 8 (HEAD afe26dae) ctest 35/36 FAIL `gate_decorazioni` (lv_03 `insegna_fumosa`/`panchina_fumo`/`panchina_curva` PNG assenti). Gf 27/12 11:05 UG3 check: controlla_png_nuovi_g4.py exit 0 (197 PNG,183 sglraw,0 nuovi). STATUS_GRAFICO_PER_CAPO stale (08:00). |
| Sorgenti attivi | `motore_nuovo/`, `GRAFICA/`, `UFFICIO/Officina/TOOL/`. Scrittura solo `UFFICIO/` e `motore_nuovo/` se richiesto. |
| Ruoli | @capo, @developer, @developer-junior, @grafico (AGENTS.md). |
| Review | U4a/U4b POS jr 23/12; **U4b nuova prova dev 11:07 da revieware (UJ2) dopo prove complete**. U5 POS jr su run 09:15; **serve UJ2 review U5 run dev 10:25**. U7 POS jr (24/12) + misure dev 27/12 no reg. U6 ril.1 pausa_menu (fix jr 07:40) **serve conferma ind. dev**; ril.3 chiuso; U6 schede parziali. UJ1 27/12 10:22 35/36 FAIL gate_decorazioni. Autori/revisori distinti. |
| Build/test | Dev 27/12 11:07: misura_urti OFF/ON exit 0. Dev 27/12 10:48: misura_pi ON 2s x2 e0. Jr 27/12 10:22: run_tests.sh exit 8 (35/36). Gf 27/12 11:05: controlla_png_nuovi_g4 exit 0. Auto gate 27/12 11:23 gate_t1+SCREENSHOT P1 OK (SCAMBIO, non peer). Capo non ha eseguito gate. |
| Limite prova | macOS/headless; Pi 400 misure assenti; 60 Hz solo; `../pi/` fuori sglavinated_src. |

## Handoff
- Grafico: `UFFICIO/out/grafico/ULTIMO_TURNO.md` (27/12 11:05, UG3 check 0 PNG). `STATUS_GRAFICO_PER_CAPO.md` stale (08:00).
- Developer: `UFFICIO/out/developer/ULTIMO_TURNO.md` (27/12 11:07, U4b misura_urti prova) + `REVIEW_V51.md`.
- Developer-junior: `UFFICIO/out/developer-junior/ULTIMO_TURNO.md` (27/12 10:22, UJ1 35/36 FAIL) + `REVIEW_V51.md`.
- Officina: `UFFICIO/Officina/STATUS_OFFICINA.md` (fare fede ai singoli ULTIMO_TURNO).

## Prossime azioni
1. @grafico: confermare assenza/presenza in GRAFICA di `insegna_fumosa/panchina_fumo/panchina_curva` (lv_03) e provenienza; aggiornare `STATUS_GRAFICO_PER_CAPO.md`; poi UG1/UG2. UG3 solo se PNG nuovi.
2. @developer: completare U4b (gara IDENTICO 4 percorsi on/off + misura_urti con urti_leggibili=ON, chiavi repo spente) e riportare numeri; poi fix ref lv_03 dopo conferma grafico (sblocca ctest); conferma ind. ril.1 pausa_menu; completare U6 (foto+gara IDENTICO+riga consolidata). U7 al prossimo commit src/dati. Nessuna chiave accesa nel config repo.
3. @developer-junior: UJ2 su U4b quando prove complete; dopo fix dev rilanciare `run_tests.sh` (target 36/36) e review indip.; poi UJ2 review U5 run dev 10:25; UJ2 U6 quando completo.
4. @capo: nessun CP chiudibile. D21/D22 pronte da registrare in ANDREA_REVIEW da Andrea/Claude (capo no perm). D21 DEFAULT tutte spente; D22 DEFAULT 0,8.

## Blocchi / decisioni
- **ctest rosso** gate_decorazioni (35/36, exit 8) blocca verifica verde. **D20 B chiusa.** D21/D22 PRONTE (capo no perm edit): D21 DEFAULT tutte spente; D22 DEFAULT 0,8.
- **U4a/U4b**: prova U4b parziale positiva (misura_urti ON ok), mancano gara IDENTICO+urti_leggibili ON. Chiavi `urti_leggibili`/`urti_a_schermo` restano **spente** nel repo.
- Pi 400 misure assenti. `../pi/` fuori perimetro. CP-002/003/004 APERTI. Cartella spuria `1/` alla radice.

Cronologia: `REGISTRO_REVISIONI.md`.