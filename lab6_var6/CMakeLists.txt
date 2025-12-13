cmake_minimum_required(VERSION 3.14)

project(lab6_patterns LANGUAGES CXX)

# =========================
# C++ standard
# =========================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# =========================
# GoogleTest
# =========================
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

# =========================
# Library (core logic)
# =========================
add_library(lab6
    src/npc_factory.cpp
    src/dungeon_editor.cpp
    src/console_observer.cpp
    src/file_observer.cpp
)

target_include_directories(lab6 PUBLIC include)

# =========================
# Interactive editor
# =========================
add_executable(run_interactive
    src/main_interactive.cpp
)

target_link_libraries(run_interactive PRIVATE lab6)

# =========================
# Tests
# =========================
add_executable(run_tests
    tests/test_all.cpp
)

target_link_libraries(run_tests PRIVATE lab6 gtest gtest_main)

add_test(NAME all_tests COMMAND run_tests)
