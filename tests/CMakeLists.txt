cmake_minimum_required(VERSION 3.10)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(BIG_INT_TESTS LANGUAGES CXX)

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
    enable_testing()
endif()

find_package(GTest CONFIG REQUIRED)
find_package(boost_multiprecision CONFIG REQUIRED)

add_executable(BIG_INT_TESTS
    Constructors_test.cpp
    Comparison_operators_test.cpp
    Arithmetic_operators_test.cpp
    Arithmetic_assignment_operators_test.cpp
    IO_operators_test.cpp
    Unary_operators_test.cpp
)
target_link_libraries(BIG_INT_TESTS PRIVATE
    BIG_INT_LIBRARY
    GTest::gtest_main
    Boost::multiprecision
)

add_test(NAME BIG_INT_TESTS COMMAND BIG_INT_TESTS)
