cmake_minimum_required(VERSION 3.14)
project(lab6)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_library(lab6
    src/npc_factory.cpp
    src/fight_resolver.cpp
    src/dungeon_editor.cpp
    src/console_observer.cpp
    src/file_observer.cpp
)

target_include_directories(lab6 PUBLIC include)

add_executable(run_tests tests/test_all.cpp)
target_link_libraries(run_tests lab6 gtest gtest_main)

add_executable(run_console src/main_console.cpp)
target_link_libraries(run_console lab6)

add_executable(run_log src/main_log.cpp)
target_link_libraries(run_log lab6)

