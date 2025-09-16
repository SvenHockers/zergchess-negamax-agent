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

# Source files
set(SOURCES
    src/main.cpp
    src/core/base_types.cpp
    src/core/coordinate.cpp
    src/core/move.cpp
    src/core/game_state.cpp
    src/core/parser.cpp
    src/core/cli_interface.cpp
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
