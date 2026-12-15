cmake_minimum_required(VERSION 3.10)
project(BIG_INT LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BIG_INT_BUILD_TESTS "Build and register the BigInt tests" ON)
option(BIG_INT_BUILD_BENCHMARKS "Build BigInt benchmarks" ON)

add_library(BIG_INT_LIBRARY
    src/Constructors.cpp
    src/Arithmetic_operators.cpp
    src/Comparison_operators.cpp
    src/Arithmetic_assignment_operators.cpp
    src/IO_operators.cpp
    src/Unary_operators.cpp
)

target_include_directories(BIG_INT_LIBRARY PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(BIG_INT main.cpp)
target_link_libraries(BIG_INT PRIVATE BIG_INT_LIBRARY)

if(BIG_INT_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(BIG_INT_BUILD_BENCHMARKS)
    add_subdirectory(benchmark)
endif()
