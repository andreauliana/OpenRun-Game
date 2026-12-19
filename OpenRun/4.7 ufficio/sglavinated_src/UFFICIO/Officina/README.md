# Officina

Reparto di sviluppo del motore. Il @developer guida l'implementazione e la review del @developer-junior; il @developer-junior contribuisce a task delimitati e fa peer review quando assegnato.

Sorgenti attivi: `../../motore_nuovo/`. Strumenti di build attivi: `../../UFFICIO/OFFICINA/TOOL`. I sorgenti devono essere spostati in `ENGINE COMPILER/`; 

- [STATUS_OFFICINA.md](./STATUS_OFFICINA.md): handoff tecnico aggiornato per il Capo, con ultimo report e sintesi eventuale dei log precedenti.
- `TOOL/`: destinazione degli strumenti di sviluppo (in costruzione).
- `ENGINE COMPILER/`: destinazione dei sorgenti di prodotto (da spostare).
- `build/`: versione macOS (runner, ctest, gate, misura_pi), creata dal Mac. Output generato, non modificare a mano. Mai con `-DBUILD_LIBRETRO=ON`.
- `build_libretro/`: core libretro compilato sul Mac con `TOOL/build_libretro.sh` (file `.dylib`, solo per provarlo in RetroArch sul Mac). Non va sul Pi: il Pi ha un processore diverso.
- Raspberry Pi 400 / RetroPie: si compila sul Pi stesso, con gli script di `../../../pi/` (fuori da `sglavinated_src`). `install_retropie.sh` usa `motore_nuovo/build_pi` (gioco nei Ports), `compila_core_retroarch.sh` usa `motore_nuovo/build_libretro` (core per RetroArch), `misura_pi400.sh` usa `motore_nuovo/build_misura`.
- `Test area/`: log e prove generate; le fonti dei test restano per ora in `../../motore_nuovo/test/`.
