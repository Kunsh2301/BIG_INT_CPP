#include "BigInt.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <random>
#include <stdexcept>
#include <string>

namespace
{
    enum class InputPattern
    {
        RandomDigits,
        ZeroValue,
        OneValue,
        MaximumCarryPropagation,
        MaximumBorrowPropagation
    };

    std::string makeInput(std::size_t digits, InputPattern pattern)
    {
        switch (pattern)
        {
        case InputPattern::RandomDigits:
        {
            std::mt19937 generator(static_cast<unsigned int>(digits));
            std::uniform_int_distribution<int> leadingDigit(1, 9);
            std::uniform_int_distribution<int> digit(0, 9);
            std::string value(digits, '0');
            value[0] = static_cast<char>('0' + leadingDigit(generator));
            for (std::size_t i = 1; i < digits; ++i)
            {
                value[i] = static_cast<char>('0' + digit(generator));
            }
            return value;
        }
        case InputPattern::ZeroValue:
            return "0";
        case InputPattern::OneValue:
            return "1";
        case InputPattern::MaximumCarryPropagation:
            return std::string(digits, '9');
        case InputPattern::MaximumBorrowPropagation:
            return "1" + std::string(digits - 1, '0');
        }
        throw std::invalid_argument("Unsupported unary benchmark input pattern");
    }

    template <typename Operation>
    void runBenchmark(benchmark::State &state, InputPattern pattern, Operation operation)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const BigInt input(makeInput(digits, pattern));

        state.counters["digits"] = static_cast<double>(digits);

        for (auto _ : state)
        {
            BigInt result = operation(input);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    struct UnaryPlus
    {
        BigInt operator()(const BigInt &value) const
        {
            return +value;
        }
    };

    struct UnaryMinus
    {
        BigInt operator()(const BigInt &value) const
        {
            return -value;
        }
    };

    template <typename Operation>
    void runIncrementDecrementBenchmark(benchmark::State &state,
                                        InputPattern pattern,
                                        Operation operation)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const BigInt input(makeInput(digits, pattern));

        state.counters["digits"] = static_cast<double>(digits);

        for (auto _ : state)
        {
            BigInt value(input);
            BigInt result = operation(value);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    struct PrefixIncrement
    {
        BigInt operator()(BigInt &value) const
        {
            return ++value;
        }
    };

    struct PrefixDecrement
    {
        BigInt operator()(BigInt &value) const
        {
            return --value;
        }
    };

    struct PostfixIncrement
    {
        BigInt operator()(BigInt &value) const
        {
            return value++;
        }
    };

    struct PostfixDecrement
    {
        BigInt operator()(BigInt &value) const
        {
            return value--;
        }
    };

    void BM_UnaryPlus(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, UnaryPlus());
    }

    void BM_UnaryMinus(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, UnaryMinus());
    }

    void BM_PrefixIncrement(benchmark::State &state, InputPattern pattern)
    {
        runIncrementDecrementBenchmark(state, pattern, PrefixIncrement());
    }

    void BM_PrefixDecrement(benchmark::State &state, InputPattern pattern)
    {
        runIncrementDecrementBenchmark(state, pattern, PrefixDecrement());
    }

    void BM_PostfixIncrement(benchmark::State &state, InputPattern pattern)
    {
        runIncrementDecrementBenchmark(state, pattern, PostfixIncrement());
    }

    void BM_PostfixDecrement(benchmark::State &state, InputPattern pattern)
    {
        runIncrementDecrementBenchmark(state, pattern, PostfixDecrement());
    }

#define REGISTER_STANDARD_PATTERNS(Benchmark)                                                 \
    BENCHMARK_CAPTURE(Benchmark, RandomDigits, InputPattern::RandomDigits)                    \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);                  \
    BENCHMARK_CAPTURE(Benchmark, ZeroValue, InputPattern::ZeroValue)->Arg(1)                  \
        ->Unit(benchmark::kNanosecond);                                                       \
    BENCHMARK_CAPTURE(Benchmark, OneValue, InputPattern::OneValue)->Arg(1)                    \
        ->Unit(benchmark::kNanosecond)

    REGISTER_STANDARD_PATTERNS(BM_UnaryPlus);
    REGISTER_STANDARD_PATTERNS(BM_UnaryMinus);
    REGISTER_STANDARD_PATTERNS(BM_PrefixIncrement);
    REGISTER_STANDARD_PATTERNS(BM_PrefixDecrement);
    REGISTER_STANDARD_PATTERNS(BM_PostfixIncrement);
    REGISTER_STANDARD_PATTERNS(BM_PostfixDecrement);

#undef REGISTER_STANDARD_PATTERNS

    BENCHMARK_CAPTURE(BM_PrefixIncrement, MaximumCarryPropagation,
                      InputPattern::MaximumCarryPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
    BENCHMARK_CAPTURE(BM_PrefixDecrement, MaximumBorrowPropagation,
                      InputPattern::MaximumBorrowPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
    BENCHMARK_CAPTURE(BM_PostfixIncrement, MaximumCarryPropagation,
                      InputPattern::MaximumCarryPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
    BENCHMARK_CAPTURE(BM_PostfixDecrement, MaximumBorrowPropagation,
                      InputPattern::MaximumBorrowPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
}
