"""Controllo di sola lettura per G4: PNG in GRAFICA/ piu' recenti del raw piu' recente.

Non scrive nulla. Stampa i PNG con mtime successivo al .sglraw piu' recente
e l'esito. Se non ci sono PNG nuovi, G4 non ha conversioni da fare.
"""
from pathlib import Path

root = Path(__file__).resolve().parents[3]
grafica = root / "GRAFICA"
rawdir = root / "motore_nuovo" / "dati" / "sprite_raw"

pngs = [(p, p.stat().st_mtime) for p in grafica.rglob("*.png")]
raws = [(p, p.stat().st_mtime) for p in rawdir.rglob("*.sglraw")]

newest_png = max(pngs, key=lambda t: t[1])
newest_raw = max(raws, key=lambda t: t[1])

cutoff = newest_raw[1]
sospetti = sorted((p for p, m in pngs if m > cutoff), key=lambda p: p.stat().st_mtime)

print(f"PNG totali: {len(pngs)}; sglraw totali: {len(raws)}")
print("PNG piu' recente:", newest_png[0].relative_to(root), newest_png[1])
print("sglraw piu' recente:", newest_raw[0].relative_to(root), newest_raw[1])
print("PNG dopo il raw piu' recente:", len(sospetti))
for p in sospetti:
    print("  SOSPETTO:", p.relative_to(root), p.stat().st_mtime)

if sospetti:
    print("ESITO: PNG nuovi da valutare per G4")
    raise SystemExit(1)
print("ESITO: nessun PNG nuovo, G4 non ha conversioni da fare")
