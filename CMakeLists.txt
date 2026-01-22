cmake_minimum_required(VERSION 3.16)
project(ChessRobot LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB PGNLIB_SOURCES
    ${CMAKE_SOURCE_DIR}/externals/PGNLib/src/PgnParser/*.cpp
)

add_executable(ChessRobot
    src/main.cpp
    src/Board.cpp
    src/Game.cpp
    src/Move.cpp
    src/Fonctions.cpp
    ${PGNLIB_SOURCES}
)
target_include_directories(ChessRobot PRIVATE includes externals/PGNLib/src/PgnParser)
target_compile_definitions(ChessRobot PRIVATE DEBUG) 
configure_file(
    ${CMAKE_SOURCE_DIR}/games/IzzetEnes35_vs_kazekiel_2025.12.21.pgn
    ${CMAKE_BINARY_DIR}/games/IzzetEnes35_vs_kazekiel_2025.12.21.pgn
    COPYONLY
)
