cmake_minimum_required(VERSION 3.16)
project(MatchingEngine CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Warnings - keep these on, they catch real bugs early
add_compile_options(-Wall -Wextra -Wpedantic)

# Debug build by default; build with -DCMAKE_BUILD_TYPE=Release for benchmarking later
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

include_directories(include)

# Core library: everything except main(), so tests can link against it too
add_library(engine_lib
    src/order.cpp
    src/order_book.cpp
)

# The actual executable
add_executable(matching_engine src/main.cpp)
target_link_libraries(matching_engine PRIVATE engine_lib)

# Tests
add_subdirectory(tests)
