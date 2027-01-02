# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.10)
project(sglavinated LANGUAGES C CXX)
include(CTest)

# Default Release: il gioco e i test girano a piena velocita'.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Tipo di build" FORCE)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Player tracker: libxmp-lite 4.6.0 (MIT, terzeparti/libxmp-lite), compilato
# qui dentro: niente Homebrew ne' pacchetti. Legge .xm/.mod/.s3m (IT tolto).
# ---------------------------------------------------------------------------
file(GLOB XMP_LITE_SRC CONFIGURE_DEPENDS
    terzeparti/libxmp-lite/src/*.c terzeparti/libxmp-lite/src/loaders/*.c)
add_library(xmp_lite STATIC ${XMP_LITE_SRC})
set_target_properties(xmp_lite PROPERTIES C_STANDARD 99 POSITION_INDEPENDENT_CODE ON)
target_include_directories(xmp_lite PUBLIC terzeparti/libxmp-lite/include)
target_compile_definitions(xmp_lite PUBLIC LIBXMP_CORE_PLAYER LIBXMP_CORE_DISABLE_IT LIBXMP_STATIC)
if(NOT MSVC)
    target_compile_options(xmp_lite PRIVATE -w) # codice esterno: niente warning nel log
    find_library(LIBM m)
    if(LIBM)
        target_link_libraries(xmp_lite PUBLIC ${LIBM})
    endif()
endif()

# ---------------------------------------------------------------------------
# Target: sglavinated_core — nucleo C++17 indipendente dalla piattaforma.
# Nessuna dipendenza da SDL: librerie standard + libxmp-lite (inclusa).
# ---------------------------------------------------------------------------
add_library(sglavinated_core
    src/core/frame_counter.h
    src/core/rng.h
    src/core/state.h
    src/core/json_mini.h
    src/core/replay.h
    src/core/replay.cpp
    src/road/road_segment.h
    src/road/road.h
    src/road/road.cpp
    src/road/camera_mobile.cpp
    src/game/pubblico_incroci.cpp
    src/game/citta_viva.cpp
    src/game/auto_visibili.cpp
    src/game/urti_schermo.cpp
    src/game/bordo_strada.cpp
    src/game/effetti_rivali.cpp
    src/game/rivali_sfida.cpp
    src/game/urti_rivali.cpp
    src/game/urti_tra_rivali.cpp
    src/game/rivali_attenti.cpp
    src/game/rivali_schivano.cpp
    src/game/rivali_nervosi.cpp
    src/game/fisica_rivali.cpp
    src/game/bivi_realistici.cpp
    src/game/danno_a_tempo.cpp
    src/game/scia_visibile.cpp
    src/game/guado.cpp
    src/game/notte.cpp
    src/game/viale.cpp
    src/game/passaggio_tappa.cpp
    src/game/ritocchi.cpp
    src/game/ingombri.cpp
    src/render/fondi_variabili.cpp
    src/render/ponti_cinema.cpp
    src/render/uscita_ponte.cpp
    src/render/notte.cpp
    src/render/sole.cpp
    src/render/toni.h
    src/render/toni.cpp
    src/render/framebuffer.h
    src/render/framebuffer.cpp
    src/render/palette.h
    src/render/palette.cpp
    src/render/sprite.h
    src/render/renderer.h
    src/render/renderer.cpp
    src/render/sprite_raw.h
    src/render/sprite_raw.cpp
    src/render/font_mini.h
    src/render/visualizzatore.h
    src/render/visualizzatore.cpp
    src/render/cielo_musica.h
    src/render/cielo_musica.cpp
    src/render/crt.h
    src/render/crt.cpp
    src/render/premiazione.h
    src/render/premiazione.cpp
    src/render/partenza.h
    src/render/partenza.cpp
    src/render/lettering.cpp
    src/render/font_corsivo.h
    src/render/segnale_personaggi.h
    src/render/segnale_personaggi.cpp
    src/render/scena_personaggi.h
    src/render/scena_personaggi.cpp
    src/render/menu_decorato.h
    src/render/menu_decorato.cpp
    src/input/pad.h
    src/audio/mixer.h
    src/audio/mixer.cpp
    src/player/player.h
    src/player/player.cpp
    src/game/game.h
    src/game/game.cpp
    src/game/fasi.h
    src/game/fasi.cpp
    src/game/demo.cpp
    src/game/pausa_menu.h
    src/game/pausa_menu.cpp
    src/game/carattere_rivali.h
    src/game/carattere_rivali.cpp
    src/game/curva_pulita.h
    src/game/curva_pulita.cpp
    src/game/guida_leggibile.h
    src/game/curve_impegnative.h
    src/game/guida_leggibile.cpp
    src/game/scenografia.h
    src/game/scenografia.cpp
    src/game/salvataggi.h
    src/game/salvataggi.cpp
    src/game/paesaggio.h
    src/game/paesaggio.cpp
    # ---------------------------------------------------------------------------
    # Modulo gameplay (blocco D): interfaccia verso il nucleo (show.h).
    # Scritto da @grafico in src/gameplay/; @developer lo collega al ciclo di gioco
    # e lo aggiunge alla build del core (CMakeLists.txt).
    # ---------------------------------------------------------------------------
    src/gameplay/escalation.h
    src/gameplay/frasi.h
    src/gameplay/frasi.cpp
    src/gameplay/personaggi.h
    src/gameplay/show.h
    src/gameplay/show.cpp
    src/gameplay/ufo.h
    # Disegno show (blocco D/P3): scena personaggio/fumetto/UFO in px, zero SDL.
    src/gameplay/disegno_show.h
    src/gameplay/disegno_show.cpp
    # Testi fumetti da dati/frasi.json (letto una volta in init).
    src/gameplay/testi_frasi.h
    src/gameplay/testi_frasi.cpp
)

# Corsivo di Andrea (START, PAUSE, WINNER): a ogni compilazione il PNG
# GRAFICA/ui/font/corsivo/corsivo.png aggiorna src/render/font_corsivo.h, solo se
# e' cambiato. Senza python3 resta l'header di prima.
find_program(PYTHON3_CORSIVO python3)
if(PYTHON3_CORSIVO)
    add_custom_target(corsivo COMMAND ${PYTHON3_CORSIVO} ${CMAKE_CURRENT_SOURCE_DIR}/strumenti_py/corsivo_a_header.py VERBATIM)
    add_dependencies(sglavinated_core corsivo)
endif()

target_include_directories(sglavinated_core PRIVATE src)
target_link_libraries(sglavinated_core PUBLIC xmp_lite)
# GCC 8 (Raspberry Pi OS Buster): std::filesystem sta in una libreria a parte,
# libstdc++fs. Dal GCC 9 in poi (e con clang del Mac) non serve.
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9)
    target_link_libraries(sglavinated_core PUBLIC stdc++fs)
endif()

# ---------------------------------------------------------------------------
# Target: sglavinated_runner — runner desktop/terminal con SDL2 (solo test).
# Richiede SDL2 (video + audio). Non e' parte del core.
# ---------------------------------------------------------------------------
# ---------------------------------------------------------------------------
# Target: openrun (solo build web, Emscripten): lo stesso runner SDL2 compilato
# per il browser. Si usa con web/build_web.sh, che prepara la cartella da
# copiare sul sito (404.html + openrun/). Dettagli in web/LEGGIMI.md.
# ---------------------------------------------------------------------------
if(EMSCRIPTEN)
    add_executable(openrun src/runner/main.cpp src/runner/sponsor_loader.cpp)
    target_include_directories(openrun PRIVATE src)
    target_link_libraries(openrun PRIVATE sglavinated_core)
    target_compile_options(openrun PRIVATE "SHELL:-sUSE_SDL=2")
    # Dati del gioco nel pacchetto openrun.data, allo stesso percorso del desktop
    # (/sglavinated_src/motore_nuovo/dati). Fuori i documenti e il brano non usato.
    # Il percorso del repo ha uno spazio ("4.7 ufficio"): si passa da un link
    # nella cartella di build, cosi' il percorso sulla riga di comando e' relativo.
    file(CREATE_LINK "${CMAKE_CURRENT_SOURCE_DIR}/dati" "${CMAKE_CURRENT_BINARY_DIR}/dati_web" SYMBOLIC)
    set(SGL_DATI_WEB "dati_web@/sglavinated_src/motore_nuovo/dati")
    target_link_options(openrun PRIVATE
        "SHELL:-sUSE_SDL=2"
        "SHELL:-sASYNCIFY"
        "SHELL:-sSTACK_SIZE=8MB"          # Game vive sullo stack di main()
        "SHELL:-sALLOW_MEMORY_GROWTH=1"
        "SHELL:-sENVIRONMENT=web"
        "SHELL:-sEXPORTED_RUNTIME_METHODS=FS"
        "-lidbfs.js"
        "SHELL:--preload-file ${SGL_DATI_WEB}"
        "SHELL:--exclude-file *.md")
    set_target_properties(openrun PROPERTIES SUFFIX ".js")
endif()

find_package(SDL2 QUIET)
# SDL2 vecchie (2.0.9/2.0.10 di Debian Buster e di RetroPie sul Pi) danno solo
# variabili, senza i target SDL2::SDL2: si crea il target da pkg-config o dalle variabili.
if(NOT TARGET SDL2::SDL2)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(SDL2_PC QUIET IMPORTED_TARGET sdl2)
    endif()
    if(TARGET PkgConfig::SDL2_PC)
        add_library(SDL2::SDL2 INTERFACE IMPORTED)
        set_target_properties(SDL2::SDL2 PROPERTIES INTERFACE_LINK_LIBRARIES PkgConfig::SDL2_PC)
        set(SDL2_FOUND TRUE)
    elseif(SDL2_FOUND AND SDL2_LIBRARIES)
        string(STRIP "${SDL2_LIBRARIES}" SGL_SDL2_LIBS)
        add_library(SDL2::SDL2 INTERFACE IMPORTED)
        set_target_properties(SDL2::SDL2 PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${SDL2_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${SGL_SDL2_LIBS}")
    else()
        set(SDL2_FOUND FALSE)
    endif()
    if(TARGET SDL2::SDL2)
        message(STATUS "SDL2 senza target CMake (versione vecchia): uso pkg-config/variabili.")
    endif()
endif()
find_package(SDL2_image CONFIG QUIET) # PNG (cartelloni sponsor) nel runner di test; target SDL2_image::SDL2_image
if(NOT TARGET SDL2_image::SDL2_image AND NOT TARGET SDL2::SDL2_image)
    find_package(PkgConfig QUIET)
    if(PkgConfig_FOUND)
        pkg_check_modules(SDL2_IMAGE QUIET IMPORTED_TARGET SDL2_image)
    endif()
endif()
if(SDL2_FOUND)
    add_executable(sglavinated_runner
        src/runner/main.cpp
        src/runner/sponsor_loader.cpp
    )
    target_include_directories(sglavinated_runner PRIVATE src)
    target_link_libraries(sglavinated_runner PRIVATE sglavinated_core SDL2::SDL2)
    if(TARGET SDL2::SDL2main) # serve su Windows/Mac; le SDL2 vecchie su Linux non lo hanno
        target_link_libraries(sglavinated_runner PRIVATE SDL2::SDL2main)
    endif()
    if(TARGET SDL2_image::SDL2_image)
        target_link_libraries(sglavinated_runner PRIVATE SDL2_image::SDL2_image)
        target_compile_definitions(sglavinated_runner PRIVATE SGL_HAVE_SDL2_IMAGE)
        message(STATUS "SDL2_image trovata: caricamento PNG degli sponsor abilitato.")
    elseif(TARGET SDL2::SDL2_image)
        target_link_libraries(sglavinated_runner PRIVATE SDL2::SDL2_image)
        target_compile_definitions(sglavinated_runner PRIVATE SGL_HAVE_SDL2_IMAGE)
        message(STATUS "SDL2_image trovata: caricamento PNG degli sponsor abilitato.")
    elseif(TARGET PkgConfig::SDL2_IMAGE)
        target_link_libraries(sglavinated_runner PRIVATE PkgConfig::SDL2_IMAGE)
        target_compile_definitions(sglavinated_runner PRIVATE SGL_HAVE_SDL2_IMAGE)
        message(STATUS "SDL2_image trovata via pkg-config: caricamento PNG degli sponsor abilitato.")
    else()
        message(STATUS "SDL2_image non trovata: target runner compilato senza decodifica PNG "
                       "(cartelloni sponsor caricati dai file raw in dati/sprite_raw/sponsor).")
    endif()
else()
    message(STATUS "SDL2 non trovata: target sglavinated_runner escluso. "
                   "Installare libsdl2-dev (o brew install sdl2) e rilanciare cmake.")
endif()

# ---------------------------------------------------------------------------
# Target: sglavinated_libretro — core libretro per RetroArch/RetroPie.
# Header ufficiale in src/libretro/libretro.h (libretro-common, licenza MIT).
# cmake -DBUILD_LIBRETRO=ON .. && make sglavinated_libretro
# ---------------------------------------------------------------------------
option(BUILD_LIBRETRO "Compila il core libretro" OFF)
if(BUILD_LIBRETRO)
    # Il core e' una libreria condivisa: il nucleo statico va compilato con -fPIC.
    set_target_properties(sglavinated_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
    add_library(sglavinated_libretro MODULE
        src/libretro/libretro.h
        src/libretro/sglavinated_libretro.cpp
    )
    target_include_directories(sglavinated_libretro PRIVATE src)
    target_link_libraries(sglavinated_libretro PRIVATE sglavinated_core)
    if(APPLE)
        set(SGL_LIBRETRO_SUFFIX "_libretro.dylib")
    elseif(WIN32)
        set(SGL_LIBRETRO_SUFFIX "_libretro.dll")
    else()
        set(SGL_LIBRETRO_SUFFIX "_libretro.so")
    endif()
    # Nome file: sglavinated_libretro.so (Linux/Pi), .dylib (Mac).
    set_target_properties(sglavinated_libretro PROPERTIES
        PREFIX "" OUTPUT_NAME "sglavinated" SUFFIX "${SGL_LIBRETRO_SUFFIX}")
    message(STATUS "Core libretro abilitato: sglavinated${SGL_LIBRETRO_SUFFIX}")
endif()

# ---------------------------------------------------------------------------
# Target: misura_pi — misura dei tempi per frame (update/render/CRT) sulle 6
# piste e sulla gara a tappe, guida automatica, niente SDL. Pensato per il
# Pi 400 (pi/misura_pi400.sh). Solo misura: nessun test ctest collegato.
# ---------------------------------------------------------------------------
add_executable(misura_pi test/misura_pi.cpp src/runner/sponsor_loader.cpp)
target_include_directories(misura_pi PRIVATE src)
target_link_libraries(misura_pi PRIVATE sglavinated_core)

# V48-W2: target di esecuzione (oltre a quello di compilazione). Negli ambienti
# dove l'avvio diretto di un binario non e' consentito, la misura si lancia con
# `cmake --build UFFICIO/Officina/build --target misura_pi_esegui`. Stesso
# programma, stessa cwd della radice (i dati sono a percorsi relativi); nessun
# argomento cambia la simulazione. Output in UFFICIO/Officina/Test area/.
add_custom_target(misura_pi_esegui
    COMMAND $<TARGET_FILE:misura_pi>
            "${CMAKE_SOURCE_DIR}/../UFFICIO/Officina/Test area/v48_w2_misura" 5
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/.."
    COMMENT "V48-W2: misura_pi, 5 s per pista (6 livelli + gara)"
)

# ---------------------------------------------------------------------------
# Target: esporta_mappa — scrive in JSON dove il gioco mette davvero strada,
# sponsor e decorazioni nelle 6 tappe della gara. Lo usa
# strumenti_py/mappa_percorsi.py per il PDF da annotare. Nessun test ctest.
# ---------------------------------------------------------------------------
add_executable(esporta_mappa test/esporta_mappa.cpp src/runner/sponsor_loader.cpp)
target_include_directories(esporta_mappa PRIVATE src)
target_link_libraries(esporta_mappa PRIVATE sglavinated_core)

# ---------------------------------------------------------------------------
# Target: misura_urti — cosa si vede a schermo a ogni urto del giocatore
# (Andrea 21/12: urti invisibili in curva). Solo misura: nessun test ctest.
# ---------------------------------------------------------------------------
add_executable(misura_urti test/misura_urti.cpp)
target_include_directories(misura_urti PRIVATE src)
target_link_libraries(misura_urti PRIVATE sglavinated_core)

# ---------------------------------------------------------------------------
# Target: misura_gara — gare intere con guidatori diversi: percorsi, corsa
# singola, concorrenti, botta di fianco (Andrea 30/12). Solo misura: nessun
# test ctest, si lancia a mano.
# ---------------------------------------------------------------------------
add_executable(misura_gara test/misura_gara.cpp)
target_include_directories(misura_gara PRIVATE src)
target_link_libraries(misura_gara PRIVATE sglavinated_core)

# ---------------------------------------------------------------------------
# Target: foto_chiavi (V51 U6) — foto accesa/spenta delle chiavi che non hanno
# un modo in prova_gate: due partite identiche (stesso seme e input), una con
# la chiave spenta e una accesa, e salva la coppia di frame con la differenza
# massima in UFFICIO/Officina/Test area/v51_chiavi/<chiave>/. Sorgente in
# UFFICIO/Officina/TOOL/ (area dell'Officina). Solo foto: nessun test ctest.
# ---------------------------------------------------------------------------
add_executable(foto_chiavi "${CMAKE_CURRENT_SOURCE_DIR}/../UFFICIO/Officina/TOOL/foto_chiavi.cpp")
target_include_directories(foto_chiavi PRIVATE src)
target_link_libraries(foto_chiavi PRIVATE sglavinated_core)
add_custom_target(foto_chiavi_esegui
    COMMAND $<TARGET_FILE:foto_chiavi> "${CMAKE_SOURCE_DIR}/../UFFICIO/Officina/Test area/v51_chiavi"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/.."
    COMMENT "V51 U6: foto accesa/spenta delle chiavi (6000 frame per gara + menu)"
)

# ---------------------------------------------------------------------------
# Target: prova_gate — test automatico del gate Tappa 1 (blocco P1e/H).
# Guida da solo 10 s e salva 3 screenshot (partenza/curva/fuori-strada) in
# UFFICIO/Officina/Test area/ con velocita' e posizione nel log.
# Il file sorgente motore_nuovo/test/prova_gate.cpp e' mantenuto dal team di sviluppo.
# Core-only: nessun SDL, output PPM puro senza librerie esterne.
# Il target si attiva solo quando prova_gate.cpp esiste.
# ---------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/prova_gate.cpp")
    add_executable(prova_gate test/prova_gate.cpp)
    target_include_directories(prova_gate PRIVATE src)
    target_link_libraries(prova_gate PRIVATE sglavinated_core)

    if(BUILD_TESTING)
        set(GATE_TEST_OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/test-results")
        foreach(level lv_01_neon lv_02_atomico lv_03_foglie lv_04_cromo lv_05_spray lv_06_desktop)
            add_test(
                NAME gate_smoke_${level}
                COMMAND prova_gate "${GATE_TEST_OUTPUT}/${level}" ${level}
            )
            add_test(
                NAME gate_percorso_${level}
                COMMAND prova_gate "${GATE_TEST_OUTPUT}/percorso_${level}" ${level} percorso
            )
            set_tests_properties(gate_smoke_${level} gate_percorso_${level} PROPERTIES
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
            )
        endforeach()

        # FORK1 (25/10): bivio_uscita, bivio_bordi, tema_transizione. DECO1 (26/10): decorazioni.
        # R2 (27/10): ciclo (Splash -> Menu -> Gara -> FineTempo -> Risultati -> Menu).
        foreach(mode accelerazione crash sterzo curve gara urto bivio_uscita bivio_centro bivio_bordi tema_transizione decorazioni ciclo traffico corsie tratti demo pausa personaggi rivale_fuori cielo scenografia)
            add_test(
                NAME gate_${mode}
                COMMAND prova_gate "${GATE_TEST_OUTPUT}/${mode}" lv_01_neon ${mode}
            )
            set_tests_properties(gate_${mode} PROPERTIES
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
            )
        endforeach()
    endif()
endif()

# ---------------------------------------------------------------------------
# Target: prova_core_pari — V49 J3 (U2-PARI): il core libretro deve dare lo
# stesso gioco del motore diretto (immagine e audio) a parita' di tasti.
# Registrazione richiesta dalla review J2 e documentata nel file del test.
# ---------------------------------------------------------------------------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/prova_core_pari.cpp")
    add_executable(prova_core_pari test/prova_core_pari.cpp
                                   src/libretro/sglavinated_libretro.cpp)
    target_include_directories(prova_core_pari PRIVATE src)
    target_link_libraries(prova_core_pari PRIVATE sglavinated_core)
    if(BUILD_TESTING)
        add_test(NAME core_pari COMMAND prova_core_pari)
        set_tests_properties(core_pari PROPERTIES
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
        )
    endif()
endif()

# ---------------------------------------------------------------------------
# Target: prova_curva_pulita / prova_carattere_rivali — V49 J2: prove scritte
# dal @developer-junior per V4 (curva_pulita) e V2 (carattere_rivali).
# Registrazione in CMakeLists affidata al @developer (REVIEW_V49 del junior).
# add_dependencies: i wrapper (run_tests.sh, gate_t1.sh) compilano solo
# prova_gate, cosi' i binari ci sono anche in una build dir nuova.
# ---------------------------------------------------------------------------
foreach(prova_extra curva_pulita carattere_rivali)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/prova_${prova_extra}.cpp")
        add_executable(prova_${prova_extra} test/prova_${prova_extra}.cpp)
        target_include_directories(prova_${prova_extra} PRIVATE src)
        target_link_libraries(prova_${prova_extra} PRIVATE sglavinated_core)
        if(BUILD_TESTING)
            add_test(NAME ${prova_extra} COMMAND prova_${prova_extra})
            set_tests_properties(${prova_extra} PROPERTIES
                WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/.."
            )
            if(TARGET prova_gate)
                add_dependencies(prova_gate prova_${prova_extra})
            endif()
        endif()
    endif()
endforeach()
