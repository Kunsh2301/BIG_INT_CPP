add_executable(BIG_INT_COMPARISON_BENCHMARKS
    Arithmetic_comparison_BM.cpp
)
target_link_libraries(BIG_INT_COMPARISON_BENCHMARKS PRIVATE
    BIG_INT_LIBRARY
    benchmark::benchmark_main
    Boost::multiprecision
)
