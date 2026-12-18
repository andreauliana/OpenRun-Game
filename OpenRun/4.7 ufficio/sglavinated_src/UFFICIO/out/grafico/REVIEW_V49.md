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
