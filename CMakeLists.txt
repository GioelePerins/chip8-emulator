
cmake_minimum_required(VERSION 3.20)

project(CHIP8Emulator
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# cJSON
add_library(cjson STATIC
    external/cJSON/cJSON.c
)

target_include_directories(cjson PUBLIC
    external/cJSON
)

# SDL2
find_package(SDL2 REQUIRED)

# Emulator executable
add_executable(chip8
    src/main.c
    src/chip8.c
    src/display.c
    src/input.c
    src/audio.c
    src/config.c
    src/disassembler.c
    src/rom.c
)

target_link_libraries(chip8 PRIVATE
    cjson
    SDL2::SDL2
)


