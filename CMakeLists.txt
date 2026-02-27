cmake_minimum_required(VERSION 3.20)
project(ChessEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Compiler flags ────────────────────────────────────────────────────────────
if(MSVC)
    add_compile_options(/O2 /W4)
else()
    add_compile_options(-O2 -Wall -Wextra -Wpedantic)
endif()

# ── Shared include path ───────────────────────────────────────────────────────
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# ── Core sources (Terminal 1) ─────────────────────────────────────────────────
set(CORE_SOURCES
    src/board.cpp
    src/movegen.cpp
)

# ── AI sources (Terminal 2) ───────────────────────────────────────────────────
set(AI_SOURCES
    src/evaluation.cpp
    src/search.cpp
)

# ── T1 Milestone: Perft-only build (no SFML, no AI needed) ───────────────────
add_executable(Perft
    src/main.cpp
    ${CORE_SOURCES}
)

# ── T2 Milestone: Mate-in-1 test (no SFML needed) ────────────────────────────
add_executable(MateTest
    src/mate_test.cpp
    ${CORE_SOURCES}
    ${AI_SOURCES}
)
# MSYS2/MinGW on Windows needs -static to avoid dynamic runtime link issues.
if(MINGW)
    target_link_options(MateTest PRIVATE -static)
endif()

# ── Full engine build (Terminal 2 + Terminal 3 sources added here at integration)
# If SFML is not found automatically, point CMake to your install:
#   cmake -DSFML_DIR="C:/SFML-2.6/lib/cmake/SFML" ..
find_package(SFML 2.5 COMPONENTS graphics window system QUIET)

if(SFML_FOUND)
    add_executable(ChessEngine
        src/main.cpp
        ${CORE_SOURCES}
        src/evaluation.cpp
        src/search.cpp
        src/gui.cpp
        src/game.cpp
    )
    target_link_libraries(ChessEngine PRIVATE
        sfml-graphics
        sfml-window
        sfml-system
    )
    target_compile_definitions(ChessEngine PRIVATE CHESS_WITH_GUI)
    # Windows: copy SFML DLLs next to the executable after build
    if(WIN32)
        add_custom_command(TARGET ChessEngine POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:ChessEngine>
                $<TARGET_FILE_DIR:ChessEngine>
            COMMAND_EXPAND_LISTS
        )
    endif()
    # Copy assets/ next to the executable
    if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
        add_custom_command(TARGET ChessEngine POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/assets"
                "$<TARGET_FILE_DIR:ChessEngine>/assets"
        )
    endif()
else()
    message(STATUS "SFML not found — only Perft target will be built.")
    message(STATUS "Install via MSYS2: pacman -S mingw-w64-ucrt-x86_64-sfml")
endif()
