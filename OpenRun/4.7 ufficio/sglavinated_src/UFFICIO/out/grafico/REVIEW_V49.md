# REVIEW V49 — @grafico

## G1 | Inventario oggetti (sola lettura) | 18/12/2026

Fonte: `UFFICIO/Dipartimento Grafico/TOOLS/inventario_oggetti_v49.py` (sola lettura, nessuna modifica a `GRAFICA/`).
Totale PNG oggetti: 85 (13 in `comuni/`, 72 nei 6 livelli). `.sglraw` atteso = stesso nome senza `obj_`, in `motore_nuovo/dati/sprite_raw/scenari/<livello>/`.

### comuni
| oggetto | dimensioni | .sglraw |
|---|---|---|
| barca.png | 64x64 | si |
| boa.png | 16x32 | si |
| faro.png | 32x128 | si |
| freccia_cresta_dx.png | 32x40 | si |
| freccia_cresta_sx.png | 32x40 | si |
| freccia_curva_dx.png | 32x40 | si |
| freccia_curva_sx.png | 32x40 | si |
| guardrail.png | 48x32 | si |
| luce_galleria.png | 16x8 | si |
| motoscafo.png | 64x32 | si |
| ombrellone.png | 32x32 | si |
| parete_galleria.png | 32x32 | si |
| scoglio.png | 48x24 | si |

### lv_01_neon
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_bidone.png | 32x32 | si |
| obj_cassetta.png | 32x32 | si |
| obj_cespuglio.png | 40x24 | si |
| obj_ciuffo.png | 24x12 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_lampione.png | 48x128 | si |
| obj_palina.png | 32x32 | si |
| obj_palo_neon.png | 32x128 | si |

### lv_02_atomico
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_bancone_drive_in.png | 32x32 | si |
| obj_cespuglio.png | 40x24 | si |
| obj_ciuffo.png | 24x12 | si |
| obj_cupola.png | 32x32 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_freccia.png | 32x32 | si |
| obj_panchina_cromata.png | 32x32 | si |
| obj_segnale_atomico.png | 32x32 | si |
| obj_torre_razzo.png | 64x144 | si |

### lv_03_foglie
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_cespuglio.png | 40x24 | si |
| obj_ciuffo.png | 24x12 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_foglia_gigante.png | 32x32 | si |
| obj_fungo_psico.png | 32x32 | si |
| obj_insegna_fumosa.png | 32x32 | si |
| obj_panchina_curva.png | 32x32 | si |
| obj_panchina_fumo.png | 32x32 | si |

### lv_04_cromo
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_cespuglio.png | 40x24 | si |
| obj_ciuffo.png | 24x12 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_guard_rail_cromo.png | 48x32 | si |
| obj_lampione_lama.png | 40x128 | si |
| obj_pilone_cromo.png | 48x144 | si |
| obj_robot_servizio.png | 48x32 | si |

### lv_05_spray
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_albero_bk.png | 48x96 | NO (riserva) |
| obj_bidone.png | 48x32 | si |
| obj_cassonetto.png | 48x32 | si |
| obj_cassonetto_bk.png | 48x32 | NO (riserva) |
| obj_cespuglio.png | 40x24 | si |
| obj_cespuglio_og.png | 40x24 | NO (riserva) |
| obj_ciuffo.png | 24x12 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_serranda_spray.png | 48x32 | si |
| obj_transenna.png | 48x32 | si |

### lv_06_desktop
| oggetto | dimensioni | .sglraw |
|---|---|---|
| obj_albero.png | 48x96 | si |
| obj_albero_fiori.png | 48x96 | si |
| obj_albero_pino.png | 48x96 | si |
| obj_bidone.png | 48x32 | NO |
| obj_case_computer.png | 48x32 | si |
| obj_cespuglio.png | 40x24 | si |
| obj_cespuglio_bk.png | 40x24 | NO (riserva) |
| obj_cespuglio_fiori.png | 40x24 | si |
| obj_ciuffo.png | 24x12 | si |
| obj_delfino_cartone.png | 48x32 | si |
| obj_edificio_alto.png | 64x128 | si |
| obj_edificio_basso.png | 96x64 | si |
| obj_edificio_medio.png | 64x96 | si |
| obj_icona_cartella.png | 48x32 | si |
| obj_pali_cavi.png | 56x128 | si |

### PNG identici byte per byte fra livelli
- `lv_01_neon/obj_albero.png` = `lv_02_atomico/obj_albero.png` (sha256 59e378e415ed): voluto da Andrea.
- `lv_05_spray/obj_bidone.png` = `lv_06_desktop/obj_bidone.png` (sha256 fd3f4fc862e8): lv_06 non ha il raw, lv_05 si.

### Copie di riserva (_bk, _og), senza .sglraw
- `lv_05_spray/obj_albero_bk.png` (48x96)
- `lv_05_spray/obj_cassonetto_bk.png` (48x32)
- `lv_05_spray/obj_cespuglio_og.png` (40x24)
- `lv_06_desktop/obj_cespuglio_bk.png` (40x24)

Nota: gli stessi nomi in livelli diversi sono voluti (ogni livello ha la sua versione). Nessuna modifica fatta a `GRAFICA/`.

## G3 | Ottimizzazioni (sola lettura) | 18/12/2026

Fonte: `UFFICIO/Dipartimento Grafico/TOOLS/ottimizzazioni_v49.py` (nuovo, sola lettura). Totale: 171 PNG in `GRAFICA/`, 155 `.sglraw` in `motore_nuovo/dati/sprite_raw/`.
La base legacy 08/11 e' approvata: qui solo segnalazioni, **nessun file toccato**. Per gli asset gia' in gioco un ritaglio sposta l'allineamento, quindi serve l'ok di Andrea e una nuova conversione raw.

### 1. PNG piu' grandi del necessario (bordi trasparenti)
Proposta: ritagliare solo con margine >4 px per lato, e solo dopo l'ok di Andrea. Casi che valgono la pena:
| file | oggi | contenuto | proposta |
|---|---|---|---|
| lv_02/obj_torre_razzo.png | 64x144 | 24x140 | ritagliare (40 px di larghezza vuota) |
| lv_01/obj_lampione.png | 48x128 | 20x120 | ritagliare |
| lv_01/obj_palo_neon.png | 32x128 | 12x124 | ritagliare |
| lv_04/obj_lampione_lama.png | 40x128 | 20x124 | ritagliare |
| lv_06/obj_pali_cavi.png | 56x128 | 40x128 | ritagliare |
| lv_04/obj_pilone_cromo.png | 48x144 | 40x144 | ritagliare |
| lv_01/obj_palina.png | 32x32 | 9x26 | ritagliare |
| lv_04/obj_robot_servizio.png | 48x32 | 21x25 | ritagliare |
| lv_05/obj_transenna.png | 48x32 | 33x11 | ritagliare |
| lv_02/obj_panchina_cromata.png | 32x32 | 25x11 | ritagliare |
| sprite/giocatore/fumo_1.png | 16x16 | 6x6 | ritagliare (fumo_2 11x10, fumo_3 13x12) |
| ui/logo/logo_openrun_originale.png | 460x303 | 396x240 | originale del logo, decidere se tenerlo |

Non vale il ritaglio: gli `obj_edificio_*` (margine simmetrico di 1 px), gli oggetti con 1-2 px di margine, e le pose `auto_*`/`car-custom*` (REGOLA BLOCCATA, solo segnalazione: 1-4 px di margine; `auto_stop*` ha solo ~3 righe di pixel accesi su 30).

### 2. Colori fuori palette (>16 colori o saturi puri)
Nota: il controllo e' rumoroso sui materiali approvati (skyline, cartelloni sponsor, auto e pose di Andrea) che non si ritoccano. Proposta: nessuna modifica adesso; se Andrea rifa' un PNG, partire da una palette ridotta.
- Oltre 16 colori: lv_01/obj_edificio_alto 124, lv_03/obj_edificio_alto 34, lv_05/obj_cassonetto 17; skyline 61-494; cartelloni sponsor 17-248; pose auto 222-250; logo originale 643.
- Saturi puri degni di nota: lv_06 albero/albero_pino/cespuglio(+_bk)/cespuglio_fiori/ciuffo/pali_cavi con (0,255,0), (255,0,0), (255,255,0), (0,0,255); lv_01 lampione e palo_neon (0,255,255), (255,0,255); lv_02 torre_razzo (0,255,120), (255,255,0); lv_04 oggetti con (0,216,255); lv_05 edifici (255,200,0).
- Il resto (freccie comuni, guardrail, barca, motoscafo, ombrellone, pubblico, traffico) e' materiale di base approvato.

### 3. PNG presenti ma non usati dal catalogo
Proposta: decidere caso per caso con Andrea; niente e' stato toccato.
- `skyline_trama.png` in tutti i 6 livelli: non elencato. Verificare se il motore lo carica fuori catalogo; altrimenti toglierlo o catalogarlo.
- `sprite/giocatore_pose/car-custom.png`, `car-custom-dx.png`, `car-custom-sx.png`: REGOLA BLOCCATA, solo segnalazione.
- `ui/logo/logo_openrun_originale.png`: originale del logo; tenerlo come sorgente o toglierlo.
- `lv_06_desktop/oggetti/obj_bidone.png`: identico a lv_05 e senza raw; o si converte o si toglie.
- Copie di riserva: `lv_05/obj_albero_bk`, `lv_05/obj_cassonetto_bk`, `lv_05/obj_cespuglio_og`, `lv_06/obj_cespuglio_bk`.

### 4. Voci di catalogo che puntano a file mancanti
Proposta: Andrea decide se creare i file o togliere le voci; il catalogo lo tocca solo il Grafico ma su sua indicazione.
- `font.antonio` -> `GRAFICA/font/antonio/Antonio-Bold.ttf` (non esiste).
- `auto.giocatore.posa.sx1`, `auto.giocatore.posa.sx3`, `auto.giocatore.stop.sx1`, `auto.giocatore.stop.sx3` -> PNG mancanti (REGOLA BLOCCATA, solo segnalazione).

### 5. .sglraw senza PNG
- Nessuno: tutti i 155 raw hanno in catalogo il PNG sorgente; `skyline.sglraw` corrisponde a `GRAFICA/scenari/<livello>/skyline.png` (fuori da `oggetti/`).

## G5 | Livelli belli da attraversare | 18/12/2026

Foto V8 lette: i 40 `.ppm` di `UFFICIO/Officina/Test area/v49_scene/` convertiti in PNG con `UFFICIO/Dipartimento Grafico/TOOLS/ppm_a_png_v49.py` (sola lettura degli originali, uscita in `proposte_v49/scene_png/`). Ho guardato tutte le foto con un segmento nel nome. Le `p1_*` non hanno segmento e non le uso per le posizioni.

### Schema proposto per il campo `scenografia` di V9
```json
"scenografia": [
  {"segmento": 3628, "lato": "destro", "oggetto": "obj_albero.png",
   "quantita": 3, "passo_segmenti": 28, "distanza": 950}
]
```
- `segmento` = quello della foto; `passo_segmenti` = distanza fra un oggetto e il successivo; `distanza` = laterale in px (sempre >= 901, fuori dalla portata dell'auto); `scala` opzionale (default 1.0).
- Solo oggetti di scenario `obj_*` presenti nel livello (G1) e con `.sglraw`. Mai cartelloni sponsor, auto o personaggi.
- Quando Andrea approva una variante G2, si puo' usare al suo posto nelle stesse posizioni; la variante non e' un asset approvato e V9 deve leggere solo `obj_*` di `GRAFICA/`.

### lv_01_neon
| foto / segmento | lato | proposta |
|---|---|---|
| bivio s3628 | destro | campo d'erba quasi vuoto: 3 `obj_albero.png` (passo 28, distanza 950), 2 `obj_cespuglio.png` (passo 40, 930), 6 `obj_ciuffo.png` (passo 12, 910) |
| ponte_uscita s3141 -> curva s3170 | destro | prato vuoto oltre il ponte: 2 `obj_edificio_basso.png` (passo 60, 1100) lontani e 4 `obj_ciuffo.png` (passo 15, 910); niente oggetti alti vicino alla corda della curva |
| incrocio s1456 | entrambi | zona gia' densa e leggibile: al massimo 2 `obj_bidone.png` agli angoli lontani (distanza 920), opzionale |
| entrata_citta s1300 | entrambi | gia' piena: nessuna aggiunta |

### lv_02_atomico
| foto / segmento | lato | proposta |
|---|---|---|
| entrata_citta s1720 | sinistro e destro | la torre-razzo e' il simbolo del livello ma qui non si vede: 3 `obj_torre_razzo.png` (passo 70, 1000) in fondo ai lati, alternate 2 `obj_ciuffo.png` (passo 15, 910) |
| incrocio s1877 | entrambi | angoli ampi: 2 `obj_panchina_cromata.png` (distanza 920) e 2 `obj_segnale_atomico.png` (passo 30) |
| ponte / curva | - | nessuna foto con segmento: niente proposte finche' V8 non le rifa' |

### lv_03_foglie
| foto / segmento | lato | proposta |
|---|---|---|
| incrocio s2050 | sinistro | citta' fitta ma l'identita' "foglie" e' solo nello skyline: 4 `obj_cespuglio.png` (passo 20, 910) e 2 `obj_foglia_gigante.png` (passo 50, 940), fuori dal passaggio pedonale |
| entrata_citta s1940 | destro | gia' piena: solo 4 `obj_ciuffo.png` (passo 10, 910) a bordo strada |

### lv_04_cromo
| foto / segmento | lato | proposta |
|---|---|---|
| curva dopo ponte s4476 | sinistro | la fila di lampioni si interrompe: 2 `obj_pilone_cromo.png` (passo 45, 1050) e 3 `obj_guard_rail_cromo.png` (passo 8, 905) per continuare il bordo |
| ponte_uscita s3140 | destro | marciapiede vuoto: 2 `obj_robot_servizio.png` (passo 35, 920), senza coprire i lampioni |
| entrata_citta s0 | entrambi | gia' piena di `obj_lampione_lama.png`: nessuna aggiunta |

### lv_05_spray
| foto / segmento | lato | proposta |
|---|---|---|
| incrocio s633 | destro | zona pedonale ampia ma vuota ai lati: 2 `obj_cassonetto.png` (distanza 915), 3 `obj_ciuffo.png` (passo 10, 910), 1 `obj_serranda_spray.png` (930) |
| entrata_citta s0 | entrambi | gia' piena: nessuna aggiunta |
| ponte / bivio | - | nessuna foto con segmento |

### lv_06_desktop
| foto / segmento | lato | proposta |
|---|---|---|
| entrata_citta s1300 | destro | lato quasi vuoto: 2 `obj_pali_cavi.png` (passo 40, 1000), 1 `obj_icona_cartella.png` (segmento 1310, 930), 5 `obj_cespuglio_fiori.png` (passo 10, 910) |
| incrocio s1456 | entrambi | angoli: 2 `obj_cespuglio_fiori.png` (910) e 1 `obj_case_computer.png` (920). NON usare `obj_bidone.png`: a lv_06 non ha `.sglraw` (G1) |
| curva dopo ponte s4460 | sinistro | gia' buona: solo 3 `obj_ciuffo.png` (passo 12, 910) |

### Priorita' per V9
1. lv_01 bivio s3628 (destro) e lv_06 entrata_citta s1300 (destro): le zone piu' vuote viste.
2. lv_01 ponte_uscita e lv_04 curva dopo ponte: il passaggio dopo il ponte deve restare "cinematografico", quindi oggetti bassi o lontani.
3. Incroci: solo ritocchi leggeri agli angoli, il traffico e i pedoni gia' riempiono la scena.

Gate non eseguito (18/12/2026).
