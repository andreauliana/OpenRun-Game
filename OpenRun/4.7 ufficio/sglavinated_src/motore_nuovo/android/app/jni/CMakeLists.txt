# Libreria nativa dell'APK (libmain.so): runner Android + nucleo del gioco.
# Il nucleo si prende dal CMakeLists del motore cosi' com'e' (EXCLUDE_FROM_ALL:
# si compila solo cio' che serve a libmain), SDL2 dai sorgenti di prepara_sdl.sh.
cmake_minimum_required(VERSION 3.16)
project(openrun_android C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Il nucleo statico finisce dentro libmain.so: serve codice rilocabile.
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

get_filename_component(SGL_MOTORE "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(SGL_SDL2_DIR "${SGL_MOTORE}/android/terzeparti/SDL2" CACHE PATH "Sorgenti SDL2 (prepara_sdl.sh)")
if(NOT EXISTS "${SGL_SDL2_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "SDL2 non trovata in ${SGL_SDL2_DIR}: lanciare android/prepara_sdl.sh")
endif()

# SDL2 come libreria condivisa (libSDL2.so, caricata da SDLActivity).
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory("${SGL_SDL2_DIR}" sdl2 EXCLUDE_FROM_ALL)

# Nucleo del gioco: stesso CMakeLists di Mac, Linux e Pi (non modificato).
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
add_subdirectory("${SGL_MOTORE}" motore EXCLUDE_FROM_ALL)

add_library(main SHARED
    "${SGL_MOTORE}/src/runner_android/main_android.cpp"
    "${SGL_MOTORE}/src/runner/sponsor_loader.cpp")
target_include_directories(main PRIVATE "${SGL_MOTORE}/src")
target_link_libraries(main PRIVATE sglavinated_core SDL2::SDL2)
if(ANDROID)
    target_link_libraries(main PRIVATE android log)
    # Pagine da 16 KB (telefoni Android 15+): allineamento delle librerie.
    target_link_options(main PRIVATE "-Wl,-z,max-page-size=16384")
endif()
