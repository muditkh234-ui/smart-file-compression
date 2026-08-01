cmake_minimum_required(VERSION 3.16)

project(SmartFileCompression
    VERSION 0.1.0
    DESCRIPTION "A Huffman-coding based file compression utility"
    LANGUAGES CXX
)

# --- Global compiler settings -----------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Default to a Release build if the user didn't ask for one
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# --- Subdirectories -----------------------------------------------------
add_subdirectory(src)

# Tests are opt-in: only built if Google Test can be found/fetched.
# (Wired up properly in Milestone 16 - left as a toggle for now.)
option(BUILD_TESTS "Build the test suite" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
