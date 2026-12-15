add_executable(BIG_INT_BENCHMARKS
    Arithmetic_operators_BM.cpp
    Arithmetic_assignment_operators_BM.cpp
    Comparison_operators_BM.cpp
    Constructors_BM.cpp
    IO_operators_BM.cpp
    Unary_operators_BM.cpp
)
target_link_libraries(BIG_INT_BENCHMARKS PRIVATE
    BIG_INT_LIBRARY
    benchmark::benchmark_main
)
