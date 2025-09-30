cmake_minimum_required(VERSION 3.10)
project(ZergChess)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set compiler flags
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /utf-8")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()

# Include directories
include_directories(src)
include_directories(src/core)
include_directories(src/botOld)

# Source files
set(SOURCES
        src/main.cpp
        src/core/base_types.cpp
        src/core/coordinate.cpp
        src/core/move.cpp
        src/core/game_state.cpp
        src/core/parser.cpp
        src/core/cli.cpp
        src/core/game.cpp
        src/core/game.h
        src/core/game.h
        src/core/game.cpp
        src/core/game.cpp
        src/core/game.h
        src/core/bitboard.h
        src/core/attack_bb.cpp
        src/core/attack_bb.h
        src/bot/bot.cpp
        src/bot/bot.h
        src/bot/structs.h
        src/bot/evaluation/sumOfPiecesEvaluation.cpp
        src/bot/tables/hashing/zobrist.cpp
        src/bot/tables/hashing/zobrist.h
        src/bot/tables/hashing/rand.cpp
        src/bot/evaluation/exponentionalLandscapeEvaluation.cpp
        src/bot/search/negamax_with_tt.cpp
        src/bot/search/negamax_with_tt.h
        src/bot/tables/opening_book.cpp
        src/bot/tables/opening_book.h
        src/bot/tables/transposition_table.h
        src/bot/search/negamax.cpp
        src/bot/search/ordering.cpp
        src/bot/search/negamax.h
        src/bot/movegen/movegen.cpp
        src/bot/movegen/movegen.h
        src/bot/movegen/bitboards.cpp
        src/bot/movegen/bitboards.h
        src/bot/evaluation/whitedefence.cpp
)

# Create executable
add_executable(zergchess ${SOURCES})

# Set output directory
set_target_properties(zergchess PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Optional: Set as startup project in Visual Studio
if(WIN32)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT zergchess)
endif()
