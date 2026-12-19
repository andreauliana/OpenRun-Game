# Officina

Reparto di sviluppo del motore. Il @developer guida l'implementazione e la review del @developer-junior; il @developer-junior contribuisce a task delimitati e fa peer review quando assegnato.

Sorgenti attivi: `../../motore_nuovo/`. Strumenti di build attivi: `../../UFFICIO/OFFICINA/TOOL`. I sorgenti devono essere spostati in `ENGINE COMPILER/`; 

- [STATUS_OFFICINA.md](./STATUS_OFFICINA.md): handoff tecnico aggiornato per il Capo, con ultimo report e sintesi eventuale dei log precedenti.
- `TOOL/`: destinazione degli strumenti di sviluppo (in costruzione).
- `ENGINE COMPILER/`: destinazione dei sorgenti di prodotto (da spostare).
- `build/`: versione macOS (runner, ctest, gate, misura_pi), creata dal Mac. Output generato, non modificare a mano. Mai con `-DBUILD_LIBRETRO=ON`.
- `build_libretro/`: core libretro (RetroArch/RetroPie). Sul Mac lo crea `TOOL/build_libretro.sh` (file `.dylib`, solo per provarlo sul Mac); sul Pi lo crea `pi/compila_core_retroarch.sh` (file `.so`, quello vero per RetroPie). Ogni computer ha la sua, fuori da git.
- `build_pi/`: solo sul Pi 400, il gioco che parte dai Ports di RetroPie (`pi/install_retropie.sh`); la stessa cartella serve anche alla misura dei tempi (`pi/misura_pi400.sh`).
