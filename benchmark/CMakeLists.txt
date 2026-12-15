cmake_minimum_required(VERSION 3.10)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(BIG_INT_BENCHMARKS LANGUAGES CXX)

    set(CMAKE_CXX_STANDARD 11)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)

    add_library(BIG_INT_LIBRARY
        ../src/Constructors.cpp
        ../src/Arithmetic_operators.cpp
        ../src/Comparison_operators.cpp
        ../src/Arithmetic_assignment_operators.cpp
        ../src/IO_operators.cpp
        ../src/Unary_operators.cpp
    )
    target_include_directories(BIG_INT_LIBRARY PUBLIC ../include)
endif()

find_package(benchmark CONFIG REQUIRED)
find_package(boost_multiprecision CONFIG REQUIRED)

add_subdirectory(bigint)
add_subdirectory(comparison)
