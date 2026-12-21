#!/usr/bin/env python3
"""Inventario UG1 V51: dimensioni, colori, raw aggiornato, voce catalogo."""
from __future__ import annotations
import json
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[3]
CAT = json.loads((ROOT / 'GRAFICA/CATALOGO_GRAFICO.json').read_text())

by_file = {}
for sec in ('sprite_auto', 'personaggi', 'sprite_ui', 'sponsor'):
    for e in CAT.get(sec, []):
        if e.get('file'): by_file[e['file']] = e
for lv in CAT.get('scenari', []):
    for o in lv.get('oggetti', []):
        if o.get('file'): by_file[o['file']] = o

POSE_RAW = {
    'auto_stop.png': 'motore_nuovo/dati/sprite_raw/giocatore/pose/auto_stop_dritta.sglraw',
}

def guess_raw(png_rel: str) -> str | None:
    p = Path(png_rel)
    name = p.name
    if png_rel.startswith('GRAFICA/scenari/') and '/oggetti/' in png_rel:
        parts = png_rel.split('/')
        lv = parts[2]
        stem = p.stem
        stem2 = stem[4:] if stem.startswith('obj_') else stem
        return f'motore_nuovo/dati/sprite_raw/scenari/{lv}/{stem2}.sglraw'
    if png_rel.startswith('GRAFICA/sprite/giocatore_pose/'):
        if name in POSE_RAW:
            return POSE_RAW[name]
        return f'motore_nuovo/dati/sprite_raw/giocatore/pose/{p.stem}.sglraw'
    return None

def info(png_rel: str):
    png = ROOT / png_rel
    row = {'png': png_rel}
    if not png.exists():
        row.update({'exists': False})
        return row
    im = Image.open(png).convert('RGBA')
    colors = len(set(im.get_flattened_data()))
    row.update({'exists': True, 'w': im.size[0], 'h': im.size[1], 'colors': colors})
    cat = by_file.get(png_rel)
    raw = (cat.get('raw') if cat else None) or guess_raw(png_rel)
    if raw:
        rp = ROOT / raw
        row['raw'] = raw
        row['raw_exists'] = rp.exists()
        if rp.exists():
            row['raw_ok'] = rp.stat().st_mtime >= png.stat().st_mtime
        else:
            row['raw_ok'] = False
    else:
        row['raw'] = '(nessuno)'
        row['raw_exists'] = False
        row['raw_ok'] = None
    row['catalog'] = png_rel in by_file
    return row

def fmt(r):
    if not r.get('exists'):
        return f"- MANCANTE `{r['png']}`"
    raw = r.get('raw','-')
    re = 'si' if r.get('raw_exists') else 'NO'
    if r.get('raw_ok') is True:
        rok = 'si'
    elif r.get('raw_ok') is False and r.get('raw_exists'):
        rok = 'NO (PNG piu recente del raw)'
    elif r.get('raw_ok') is False:
        rok = 'n/a'
    else:
        rok = 'n/a'
    cat = 'si' if r.get('catalog') else 'NO'
    return f"- `{r['png']}` | {r['w']}x{r['h']} | colori={r['colors']} | raw `{raw}` esiste={re} aggiornato={rok} | catalogo={cat}"

sections = []
viale = sorted((ROOT/'GRAFICA/scenari/lv_03_foglie/oggetti').glob('obj_viale_*'))
sections.append(('UG1.1 obj_viale_* (lv_03_foglie) - 17 PNG', [info(str(p.relative_to(ROOT))) for p in viale]))
alt = sorted((ROOT/'GRAFICA/scenari').glob('**/*_alt.png'))
sections.append(('UG1.2 palazzi _alt in GRAFICA (ricerca *_alt.png)', [info(str(p.relative_to(ROOT))) for p in alt] if alt else []))
ed = sorted((ROOT/'GRAFICA/scenari').glob('*/oggetti/obj_edificio_*.png'))
sections.append(('UG1.2b edifici/palazzi presenti (obj_edificio_*, 6 livelli)', [info(str(p.relative_to(ROOT))) for p in ed]))
pose = sorted((ROOT/'GRAFICA/sprite/giocatore_pose').glob('*.png'))
sections.append(('UG1.3 pose auto giocatore (GRAFICA/sprite/giocatore_pose)', [info(str(p.relative_to(ROOT))) for p in pose]))
font = [ROOT/'GRAFICA/ui/font/varianteB/font.png']
sections.append(('UG1.4 font HUD varianteB', [info(str(p.relative_to(ROOT))) for p in font]))
pers = [info(p) for p in ['GRAFICA/sprite/personaggi/gianni_pose_sorgente.png','GRAFICA/sprite/personaggi/gianni_8_pose_foglio.png','GRAFICA/sprite/personaggi/gesu_4_frame.png','GRAFICA/sprite/personaggi/ufo_2_frame.png']]
sections.append(('UG1.5 sprite personaggi e UFO', pers))

out = []
out.append('# REVIEW V51 - inventario grafico (UG1)')
out.append('Data: 2026-12-21 (Turno 1 @grafico). Sola lettura: nessun file in GRAFICA rinominato/spostato/cancellato.')
out.append('Gate: gate non eseguito (21/12/2026 09:12).')
out.append('')
for title, rows in sections:
    out.append(f'## {title}')
    if not rows:
        out.append('- (nessun file trovato)')
    else:
        for r in rows:
            out.append(fmt(r))
    out.append('')
out.append('## Note')
out.append('- `palazzi _alt`: nessun `*_alt.png` trovato sotto `GRAFICA/scenari/`. Gli edifici "palazzi" in gioco sono i 18 `obj_edificio_{alto,basso,medio}.png` (6 livelli), tutti con raw presente e aggiornato, ma SENZA voce nel catalogo (catalogo scenari non li elenca; stesso per altri obj_* scenario).')
out.append('- `obj_viale_*` (lv_03, dicembre): 17 PNG, 17 raw presenti in `motore_nuovo/dati/sprite_raw/scenari/lv_03_foglie/`, tutti aggiornati (PNG <= raw). NESSUNA voce in `GRAFICA/CATALOGO_GRAFICO.json` (lv_03 elenca solo oggetti pre-viale).')
out.append('- Pose auto giocatore: 18 PNG. 15 raw `auto_*` presenti e aggiornati (PNG <= raw) al momento della misura; 3 PNG `car-custom*.png` senza raw corrispondente. Nessuna voce catalogo. REGOLA BLOCCATA: non toccare `giocatore_pose/` ne\' `sprite_raw/giocatore/pose/` (diario 20/12 segnalava `auto_dx2_b`/`auto_dx4` piu\' recenti del raw ma conversione vietata).')
out.append('- `GRAFICA/ui/font/varianteB/font.png`: PNG+json+manifest presenti, nessun `.sglraw`, nessuna voce catalogo; asset UI senza pipeline sglraw.')
out.append('- Personaggi/UFO: 4 PNG sorgente presenti (gianni 2 fogli, gesu 4 frame, ufo 2 frame). Nessun raw dedicato, nessuna voce catalogo; fogli sorgente (gianni/gesu dimensioni grandi).')
out.append('- Licenze/provenienza: nessuna risorsa esterna aggiunta; materiale originale del progetto (Andrea/Claude), zero Sega. Verifica: ispezione locale file (dimensioni/colori/raw/catalogo).')
out.append('- UG2 (coerenza 6 livelli) non eseguito in questo turno: richiede foto U6/U1 o screenshot prova_gate; passo successivo.')
print('\n'.join(out))
