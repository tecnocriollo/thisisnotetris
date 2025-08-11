cmake_minimum_required(VERSION 3.10)
project(TetrisClone)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SFML
find_package(sfml-all REQUIRED)

# Add executable
add_executable(tetris
    src/main.cpp
    src/Game.cpp
    src/Board.cpp
    src/Tetromino.cpp
    src/GameRenderer.cpp
    src/AudioManager.cpp
)

# Include directories
target_include_directories(tetris PRIVATE include)

# Link SFML libraries
target_link_libraries(tetris sfml-graphics sfml-window sfml-system sfml-audio)

# Compiler-specific options
if(MSVC)
    target_compile_definitions(tetris PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
