cmake_minimum_required(VERSION 3.14)
project(cheap8 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.32.4
    GIT_SHALLOW TRUE
)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL2)

set(SOURCES
    src/cheap8.c
    src/interpreter.c
)

add_executable(cheap8 ${SOURCES})
set_target_properties(cheap8 PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}")

target_include_directories(cheap8 PRIVATE include)

target_compile_options(cheap8 PRIVATE
    -Wall
    -Wextra
    $<$<CONFIG:Release>:-O2>
    $<$<CONFIG:Debug>:-g -O0>
)

target_link_libraries(cheap8 PRIVATE SDL2::SDL2main SDL2::SDL2)
