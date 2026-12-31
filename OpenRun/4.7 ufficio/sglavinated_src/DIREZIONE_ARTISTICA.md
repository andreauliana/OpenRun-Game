# Direzione artistica — OpenRun (documento di Andrea 21/11)

## Mood
Sci-fi, retro, lo-fi, hip hop, jungle, urban, Pixel-Art, retro-game, pop culture, dreamy, alterated, absurd, psychedelic.
Inspirations: 'OutRun', 2YK, Road Race, GTA, City-Pop, London, Japan, India, Italy.

## Regole
| Cosa | Regola |
|---|---|
| Stile | ispirarsi al genere e atmosfera, OutRun, Road Race, GTA, retro-game |
| Personaggi | Gianni, Gesu', UFO. Restano e verranno inseriti da Andrea, da importare nel asset C++ |
| Palette | max 16 colori per sprite; gradienti, colori con toni vivi e accesi su fondali tendenzialmente piu scuri (a parte eccezzioni dovute al tema del livello), palette definite internamente |
| Scenari | 1) Neon, 2) Atomico, 3) Udine, 4) Cromo, 5) Spray, 6) Desktop |
| Tracciati percorsi stradali | generati da zero (seed), un tema per percorso |
| Musica | tracker .xm file di Andrea: Menu.xm (per il menu), MainRace.xm (gioco principale), Final-Level.xm (usata nei 3 livelli finali del percorso) |

## Riferimento di metodo
Gioco corsa automobilistica con contenuti liberi, compilato in C++, con animazioni fedeli alla estetica e architettura retro di riferimento come Sega Mega Drive o Nintendo SNES.

## Temi livelli (da `motore_nuovo/dati/livelli/*/livello.json`)
Ogni livello ha un suo stile dichiarato in livello.json (`stile`):
| ID livello | Note creative |
|---|---|
| lv_01_neon | USA, Neon Lights, Buildings, Heroin, shining metals, industrial, futuristic, gradients, colori: 'pastello' |
| lv_02_atomico | robots, AI, computers, hi-tech, Internet Servers, cloned hybrids, wiring cables, cromature, atomic age, buildings, steampunk, stars & planets, engines, colori: toni grigi e accenti 'rubin red' |
| lv_03_foglie | **Udine**: viale alberato, notte, palazzi dai colori neon, verdi accesi, colori: Udine inspired, and dark sky |
| lv_04_cromo | Sunset, Visual grids, neon lights, Pin ups, videogame culture, toni verdi-blue, grunge texture, industrial, colori brillanti su sfondo scuro notturno |
| lv_05_spray | Urban Megalopoli, London inspired, Public Transport (tube or trains), Busy life in a big City with many different random people and cultures, donne nude ai lati della strada, cloudy, fog, industrial, delfini, colori: bevel grigio, red, blue, white |
| lv_06_desktop | Blue sky, green fields surroundings, wild animals, Nature, birds, folder symbols and operating system icons, long dark and coloured connecting cables, motheboard circuits, Internet Culture, meme, colori: rosa shoking, azzurro, lime green, pink |

## 6 Banner di Sponsor (cartelloni ai lati strada)
Tutti creati da zero, nessun marchio esistente. Grafica in `/GRAFICA/sponsor/` (catalogo `CATALOGO_SPONSOR.json`). Sono elencati in `livello.json` (`tema_grafico.sponsor`).

| Sponsor | Settore | Slogan |
|---|---|---|
| CURVE PERICOLOSE | intimo |  |
| BRINIS UDINE | ricambi motorini |  |
| PISTON HIGH | motoristico | |
| CANNA-BIS | ironico |  |
| SLOW DOWN | ricambi auto | Pastiglie per freni molto rilassati |
| ERBA MEDICA | doppio senso |  |
| GREEN BOX | servizi |  |


## Regole grafiche fisse (Andrea, ottobre-novembre)
- 'Retro', Pixel art, con animazioni moderne; palette definita, dithering: Floyd-Steinberg, Atkinson, Error Diffusion, Dot Raster, Bayer al posto di colori aggiuntivi.
- L'auto del giocatore la disegna solo Andrea (pose in `sprite/giocatore_pose/`).
- Gioco in lingua inglese.