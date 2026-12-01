cmake_minimum_required(VERSION 3.20)
project(GumshoeRecomp C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(NESRECOMP_GAME_VERSION "1.5.3" CACHE STRING "Game release version")

set(NESRECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/nesrecomp" CACHE PATH "NESRecomp engine checkout")

set(NESRECOMP_ROM "" CACHE FILEPATH "ROM image to recompile (not distributed)")
set(NESRECOMP_CYCLE_SEEDS "${CMAKE_CURRENT_SOURCE_DIR}/cyc_seeds.txt" CACHE FILEPATH "Cycle coverage seeds")
set(NESRECOMP_HOST_COMPILER "" CACHE FILEPATH "Optional prebuilt host NESRecomp compiler")
if(NOT EXISTS "${NESRECOMP_ROM}")
    message(FATAL_ERROR "Set NESRECOMP_ROM to the original ROM image for this title")
endif()
include("${NESRECOMP_ROOT}/runner/cyc/project.cmake")
# Widescreen is the engine's mod (cyc_widescreen.h); this title supplies its
# projection (src/gumshoe_ws*.c, mods/widescreen_plugin.c) and its own
# options. The Zapper comes from the engine's cartridge database.
nesrecomp_add_cycle_game(GumshoeRecomp
    ROM "${NESRECOMP_ROM}"
    GAME_CONFIG "${CMAKE_CURRENT_SOURCE_DIR}/game.toml"
    RECOMPILER "${NESRECOMP_HOST_COMPILER}"
    SEED_FILE "${NESRECOMP_CYCLE_SEEDS}"
    PLAYERS 1
    GAME_ID "gumshoe"
    WIDESCREEN WIDESCREEN_OPTIONS "${CMAKE_CURRENT_SOURCE_DIR}/mods/widescreen_options.toml"
    BOXART "${CMAKE_CURRENT_SOURCE_DIR}/boxart.tga"
    HOST_EXTRAS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/gumshoe_ws.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/gumshoe_ws_world.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/gumshoe_ws_objects.c"
        "${CMAKE_CURRENT_SOURCE_DIR}/mods/widescreen_plugin.c")
target_include_directories(GumshoeRecomp PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
