# Legacy di OpenRun — tutto quello che c'e' nel gioco

Aggiornato il 01/01/2027. Chi lo tiene aggiornato: Claude. Chi decide: Andrea.
Gli agenti non lo leggono a ogni turno: a loro basta la sezione 2 di `ANDREA_REVIEW.md`.

**Come si legge**
- **Nel gioco**: Andrea ha unito la PR, quindi e' approvato e fa parte della legacy.
- **Spento**: il codice c'e', ma giocando non si vede e non si sente.
- **Chiave**: riga di `motore_nuovo/dati/config.json`. `true` accende, `false` spegne. Se la chiave non c'e', e' indicato il file.
- **PR**: numero su GitHub, `https://github.com/andreauliana/OpenRun-Game/pull/<numero>`.

**La regola (Andrea 30/12: "non possiamo inventarci appunto delle animazioni")**
1. Nessuna animazione, effetto, suono o scritta senza una richiesta di Andrea. Un'idea in piu' si propone a parole, non si costruisce.
2. Ogni aggiunta usa i mezzi che il gioco ha gia': pochi toni fissi per colore (`render/toni.h`, dalla Color FAQ di Poynton e dai 512 colori del Mega Drive), dissolvenza un canale alla volta (`render/dissolvenza.h`), retino a puntini regolari, lampeggio secco, colori della palette del livello.
3. Ogni PR che aggiunge, cambia o toglie qualcosa che si vede o si sente aggiorna qui la sua riga, nella stessa PR.

---

## 1. Aspettano l'ok di Andrea

Sono le PR aperte: https://github.com/andreauliana/OpenRun-Game/pulls. Ogni PR porta gia' la sua riga in questo elenco: quando Andrea la unisce, l'elenco e' giusto da solo.

## 2. Nate da Claude o dagli agenti

Cose per cui non risulta una richiesta di Andrea, cercata in tutte le PR, nei blocchi degli agenti e nei file del motore.

| Cosa | Che fine ha fatto | PR |
|---|---|---|
| **Sorpasso al pelo**: +0,5 s e un suono passando vicino a un'auto (blocco V47 dell'08/11) | **tolto il 30/12**. Per un errore non scattava mai: 0 volte in 80 gare simulate. Toglierlo non cambia niente | 90 |
| **Scia**: dopo 1 s dietro un'auto si va fino al 2% piu' veloci (stesso blocco) | resta: il 13/12 Andrea ha chiesto di sentirla | 90, 152 |
| **Due note** passando sotto il portale CHECKPOINT | restano: Andrea aveva chiesto il portale, le note le ha aggiunte Claude. Si tolgono da `suonaCheckpoint` | 103 |
| **Suono del paletto** che vola (blocco MIG1, 09/11) | resta: il volo l'ha chiesto Andrea, il suono no. Il 31/12 Andrea ha chiesto di cambiarlo: ora e' un palo di metallo vero | 90 |

---

## 3. Nel gioco

### Avvio, menu e demo
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Logo di Andrea | schermata iniziale e menu | `GRAFICA/ui/logo/` | 142, 238, 240 |
| PRESS START a lampeggio secco, © 2026 AU DESIGN | schermata iniziale, demo | `game/fasi.cpp` | 233, 238 |
| Menu START RACE, SINGLE RACE, EXIT | menu | `game/fasi.cpp` | 99, 238 |
| Finestre viola scuro retinate, senza trasparenze | menu, classifiche | `render/menu_decorato.h` | 238, 240 |
| Anteprima del percorso, solo su SINGLE RACE | menu | `menu_decorato` | 153 |
| Demo guidata da sola dopo 30 s senza toccare niente | menu | `game/demo.cpp` | 141 |

### Partenza
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Griglia con pubblico, semaforo, 3-2-1-START e bip | inizio gara | `render/partenza.cpp` | 84, 92 |
| Mezzo secondo per guardare il livello, poi GET READY | inizio gara | `PARTENZA_SCENA_S` | 237, 253 |
| START nel corsivo di Andrea | dopo il 3-2-1 | `GRAFICA/ui/font/corsivo/` | 252 |
| Giri del motore prima del via, ruote che pattinano | inizio gara | `GIRI_*`, `PATTINA_*` | 97 |

### Guida
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Auto con le pose di Andrea, capelli al vento, stop accesi in frenata | sempre | `GRAFICA/sprite/giocatore_pose/` | 117, 129, 180, 232 |
| Sovrasterzo, controsterzo, fumo e stridio | curve veloci | `SOVRA_*`, `PRESA_*` | 97, 114 |
| Centrifuga: con lo sterzo mollato si scivola fuori | curve | `CENTRIFUGA_*` | 118, 119 |
| Curve che non si correggono da sole, si alza il piede | curve e rampe del ponte | `curve_impegnative` | 244, 246 |
| Senza gas l'auto si ferma in pochi secondi; a tempo scaduto scivola a lungo come prima | sempre, TIME UP | `rilascio_realistico` | 261 |
| Fuori strada al 50% della velocita' | erba | `fuori_strada_punta` | 229 |
| Cambio a 3 marce, volante e stick analogici | sempre | `player.*` | 114, 126 |
| Salti sui dossi, auto staccata di 3 px alla punta | dossi, rettilinei | `SALTO_*`, `SOLLEVAMENTO_*` | 67 |
| Orizzonte che segue salite, discese e curve | sempre | `camera_mobile` | 101, 152 |
| Sterzo dritto quando inizia una gara nuova | inizio gara | `game/game.cpp` | 251 |

### Urti e danni
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Tre stati di danno, con fumo sempre piu' fitto | auto dei rivali | `urti_rivali` | 215, 216 |
| Il danno passa dopo 30 s, anche al giocatore | in gara | `danno_a_tempo`, `danno_giocatore_s`, `danno_rivali_s` | 229 |
| Botta di fianco | accanto a un rivale | `game/urti_rivali.cpp` | 78, 106, 249 |
| Chi prende la botta rallenta subito e scivola indietro restando a schermo circa un secondo; il colpo parte solo a contatto, sterzando addosso | accanto a un rivale | `botta_piena` | 255, 256, 266 |
| Rivale spinto fuori strada | sportellata sul bordo | `rivale_fuori` | 152 |
| Botte leggere fra rivali | in gara | `urti_tra_rivali` | 226, 229 |
| Scintille, fumo e polvere dei rivali | urti | `effetti_rivali` | 152 |
| Auto che rotolano senza volare | incidenti | `auto_pesanti` | 248, 250 |
| Suono della botta a ogni incidente | incidenti | `botto_incidente` | 152 |
| Contatto contato dove le auto si toccano a schermo | urti | `urti_a_schermo`, `urti_leggibili` | 245 |
| Paletti che saltano e cadono sull'erba | bordo strada | `abbattiPali` | 90, 118 |
| Il paletto frena l'auto finche' dura l'urto; chi insiste passa oltre; fuori strada palazzi, alberi e cartelli sono solidi | bordo strada | `urti_bordo`, `game/bordo_strada.cpp` | 268 |
| Ogni paletto preso toglie altra velocita'; rimbalzo leggero e rientro piano; ribaltamento al terzo tocco ravvicinato | bordo strada | `paletti_graduali`, `game/bordo_strada.cpp` | 277 |

### Traffico e rivali
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Rivali disegnati da Andrea, frecce colorate e nomi | in gara | `GRAFICA/sprite/` | 47, 57, 190 |
| Caratteri dei rivali: aggressivo, prudente, vendicativo, distratto | in gara | `RIV_CAR_*` | 90 |
| Rivali che sbagliano le curve e fanno incidenti | in gara | `RIVALE_ERRORE_*` | 118 |
| Traffico nei colori del livello | in gara | `traffico_colori` | 182, 183 |
| Coda di auto agli incroci | citta' | `coda_traffico` | 152 |
| Scelta, tempi e posizione dei rivali ai bivi | bivi | `bivi_realistici` | 247 |
| Rivali mai piu' veloci di un giocatore pulito a tutto gas, anche quando rincorrono | in gara | `rivali_realistici` | 266 |
| Tre rivali su sette ondeggiano se li tallini | in gara | `rivali_nervosi` | 266 |
| Rivali senza salti di lato improvvisi | in gara | `rivali_attenti` | 272 |
| Rivali con motore, freni, sterzo e tenuta in curva del giocatore; sorpassi senza scatti, tempi corsi davvero | in gara | `fisica_rivali` | 278 |

### Strada e percorso
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Bivio con portali, zebratura e frecce ai lati (senza LEFT e RIGHT) | fine tappa | `drawPortale` | 103, 247 |
| Portale CHECKPOINT e linea di check | fine tappa | `render/renderer.cpp` | 103 |
| Livello nuovo che si vede arrivare | cambio tappa | `game/passaggio_tappa.cpp` | 235 |
| Ponte con mare, riva, barche, faro e ombrelloni | lv_01, lv_04, lv_06 | `livello.json` | 51, 52, 68 |
| Piccoli sobbalzi sui giunti del ponte | lv_01, lv_04, lv_06 | `PONTE_GIUNTO_M` | 67 |
| Ponte sospeso con cavi, torri e luci | lv_01, lv_04, lv_06 | `ponti_cinema` | 152, 153, 155 |
| Uscita dal ponte con cespugli, paletti e barriera | lv_01, lv_04, lv_06 | `uscita_ponte` | 154, 155, 227 |
| Gallerie con neon e graffito OPEN RUN | lv_02, lv_05 | `livello.json` | 81, 83, 98 |
| Incroci con semafori, strisce e cartello di pericolo | citta' | `incroci` in `livello.json` | 83, 102 |
| Un incrocio in piu' e fumo dai gruppi di persone | citta' | `citta_viva` | 152 |
| Bande dell'asfalto e paletti senza tremolio alla punta | sempre | `bande_lunghe`, `pali_variabili` | 151 |
| Cordoli nei colori del livello, senza bianco | bordo strada | `cordoli` | 166, 175 |
| Cemento sul ponte | ponti | `fondi_variabili` | 152 |

### Livelli
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Sfondi, oggetti e palette di Andrea, 12 colori a livello | tutti | `GRAFICA/scenari/<livello>/` | 200-206, 231, 232, 239 |
| Insegna OR (Open Run) su un palazzo dello sfondo, disegno di Andrea | lv_04 | `GRAFICA/scenari/lv_04_cromo/skyline.png` | 255 |
| Posizioni scelte da Andrea nell'editor | tutti | `dati/livelli/<livello>/ritocchi.json` | 222, 224, 230, 241 |
| Oggetti a zone: campagna, periferia, citta', autostrada | tutti | `game/paesaggio.cpp` | 62 |
| Oggetti che non si toccano e non si trapassano | tutti | `game/ingombri.cpp` | 174, 189, 222 |
| Palazzi con il fianco, ombre da un solo sole | tutti, sole non di notte | `palazzi_profondi`, `render/sole.cpp` | 182, 183, 222 |
| Udine by Night: notte, lampioni, fari | lv_03 | blocco `notte` in `livello.json` | 184, 208 |
| Viale, rotatorie, castello con l'angelo, cartello UDINE | lv_03 | blocco `viale` in `livello.json` | 185, 187, 191, 214, 245 |
| Sponsor, due per livello | cartelloni | `GRAFICA/sponsor/` | 88, 210 |

### Personaggi e pubblico
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Gianni e Gesu' con i fumetti in italiano | da fermi, dopo un incidente, fuori strada | `personaggi_fumetti`, `fumetti_italiano` | 167, 168, 172, 173, 176 |
| UFO che rapisce uno del pubblico, a sorpresa | gruppi di pubblico | `ufo_rapisce` | 176, 220 |
| Un personaggio alla volta, mai sopra le auto | in gara | `game/auto_visibili.cpp` | 177, 228 |
| Pubblico alla partenza e agli incroci | griglia, citta' | `pubblico_incroci` | 84, 152, 211, 213 |

### HUD
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Tre gruppi in alto, spettro della radio (linea di base a trama bianca, fissa, senza ombra) | in gara | `dati/ui/hud.json` | 69, 75, 269, 270 |
| Contagiri pulito | in gara | `contagiri_pulito` | 176 |
| POS che si accende dopo un sorpasso | in gara | `SORPASSO_S` | 47 |
| PAUSE nel corsivo di Andrea | in pausa | `GRAFICA/ui/font/corsivo/` | 252 |
| Font Born2bSporty per titoli e numeri grandi, font di Andrea per il resto | ovunque | `render/font_*.h` | 87, 180, 207 |

### Arrivo e classifiche
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Premiazione a tema del livello, secondo la posizione | traguardo | `render/premiazione.cpp` | 70, 218 |
| WINNER in corsivo, entra in dissolvenza, con un'onda di luce ogni 2 s | consegna della coppa | `render/premiazione.cpp` | 252 |
| FINAL CHECK e classifica | dopo il traguardo | `RisultatiFase` | 84, 86 |
| Nome fino a 6 lettere, HIGH SCORES in due tabelle | fine gara | `salvataggi/`, `punteggio.json` | 99, 105, 107, 108 |

### Suoni
| Cosa | Quando si sente | Chiave o file | PR |
|---|---|---|---|
| Musica di Andrea | menu, gara, ultima tappa | `dati/audio/musica/` | 44, 112, 124 |
| Motore, registrazione di un'auto sportiva | sempre | `dati/audio/motore/` | 109 |
| Musica che reagisce: cala, si ovatta | urti, fuori strada, pausa | `Mixer::scuotiMusica` | 71 |
| Stridio delle gomme e pattinata, registrazioni libere | curve, partenza | `stridio.wav`, `pattinata.wav` | 191 |
| Voce "wicked" di Andrea | sgommata tenuta al limite | `voce_wicked_chiara` | 120, 121, 152 |
| Urti, registrazioni libere | urti, incidenti | `botta.wav` | 44, 265 |
| Clacson e bip della partenza, abbassati il 31/12 | traffico, partenza | `CLACSON_*`, `BIP_*` in `audio/mixer.cpp` | 44, 84, 265 |
| Paletto abbattuto, registrazione libera | paletti | `paletto.wav` | 90, 265 |
| Soffio della scia | dopo 1 s dietro un'auto | `scia_visibile` | 152, 153 |

### Resa
| Cosa | Dove si vede | Chiave o file | PR |
|---|---|---|---|
| Dissolvenza un canale alla volta, come Sonic | inizio e fine gara, sfondo al cambio tappa | `render/dissolvenza.h`, `game/fasi.cpp` | 233, 234, 236 |
| Transizioni piu' lente, a scatti visibili (da 0,7 a 2,1 s) | apertura della gara, dall'arrivo alla classifica, ritorno al menu | `game/fasi.cpp`, `render/partenza.h` | 253 |
| Oggetti lontani in due toni piu' tenui (beta) | tutti, non lv_03 | `lontananza_tenue` | 243 |
| Ombre a tre toni fissi | palazzi, cordoli | `render/toni.h` | 243 |
| Sfondo che scorre piano in curva | curve | `game/game.cpp` | 242 |
| Filtro da vecchio televisore, spento di base | tasto C | `filtro_crt` | 48 |

### Piattaforme
Mac e Raspberry Pi 400 con RetroPie (PR 128, 132-140), browser con classifica online (109, 110), Android di prova (145).

---

## 4. Spento: nel codice, ma non si vede

| Cosa | Chiave | Da dove viene | PR |
|---|---|---|---|
| CONTINUE e MENU nella pausa | `pausa_menu` | blocco V49 degli agenti: decide Andrea (D21) | 156 |
| Secondo tipo di caratteri dei rivali | `carattere_rivali` | come sopra | 156, 157 |
| Due note dopo una curva fatta bene | `curva_pulita` | come sopra | 156 |
| Aiuti di lettura della guida | `guida_leggibile` | come sopra | 156 |
| Cielo che pulsa con la musica | `cielo_musica` | come sopra | 156 |
| Scelta del brano nel menu | `menu_radio` | chiesta il 13/12, poi spenta | 152, 154 |
| Jingle fra i brani | `jingle_radio` | chiesto il 13/12, tolto il 18/12 | 152, 166 |
| Lastricato e tratto allagato | `fondi_lastricato`, `fondi_guado` | spenti da Andrea il 14/12 | 152, 153 |
| Testacoda | `testacoda` | tolto da Andrea il 30/12 | 248, 250 |

## 5. Tolto: non si rimette

| Cosa | Tolto il | PR |
|---|---|---|
| Parapetti del ponte | 06/11 | 60, 76 |
| Righe d'aria ai lati quando si e' in scia | 14/12 | 153 |
| Cubetti verde e blu da fermi: ora ci sono Gianni e Gesu' | 18/12 | 167 |
| Bande bianche ai lati | 19/12 | 175 |
| Rivale fermo per i troppi danni | 29/12 | 216 |
| Scritta SHOW ON | 29/12 | 225 |
| Schermata LOADING e trasparenze del menu | 29/12 | 238 |
| Scritte LEFT e RIGHT al bivio | 30/12 | 247 |
| Sorpasso al pelo | 30/12 | 254 |
