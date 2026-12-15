#include "BigInt.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
    enum class InputPattern
    {
        RandomDigits,
        MaximumCarryPropagation,
        MaximumBorrowPropagation,
        ZeroOperands,
        OneOperands,
        EqualOperands,
        UnequalOperandSizes
    };

    std::string makeRandomDigits(std::size_t digits, std::mt19937 &generator)
    {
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

    std::pair<std::string, std::string> makeOperands(std::size_t digits, InputPattern pattern)
    {
        switch (pattern)
        {
        case InputPattern::RandomDigits:
        {
            std::mt19937 generator(static_cast<unsigned int>(digits));
            return std::make_pair(makeRandomDigits(digits, generator),
                                  makeRandomDigits(digits, generator));
        }
        case InputPattern::MaximumCarryPropagation:
            return std::make_pair(std::string(digits, '9'), "1");
        case InputPattern::MaximumBorrowPropagation:
            return std::make_pair("1" + std::string(digits - 1, '0'), "1");
        case InputPattern::ZeroOperands:
            return std::make_pair(std::string(digits, '0'), std::string(digits, '9'));
        case InputPattern::OneOperands:
            return std::make_pair("1", "1");
        case InputPattern::EqualOperands:
            return std::make_pair(std::string(digits, '9'), std::string(digits, '9'));
        case InputPattern::UnequalOperandSizes:
            return std::make_pair(std::string(digits, '9'),
                                  std::string((digits + 1) / 2, '3'));
        }
        throw std::invalid_argument("Unsupported arithmetic benchmark input pattern");
    }

    template <typename Operation>
    void runBenchmark(benchmark::State &state, InputPattern pattern, Operation operation)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const std::pair<std::string, std::string> input = makeOperands(digits, pattern);
        const BigInt lhs(input.first);
        const BigInt rhs(input.second);

        state.counters["digits"] = static_cast<double>(digits);
        state.counters["lhs_digits"] = static_cast<double>(input.first.size());
        state.counters["rhs_digits"] = static_cast<double>(input.second.size());

        for (auto _ : state)
        {
            BigInt result = operation(lhs, rhs);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    struct Addition
    {
        BigInt operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs + rhs;
        }
    };

    struct Subtraction
    {
        BigInt operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs - rhs;
        }
    };

    struct Multiplication
    {
        BigInt operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs * rhs;
        }
    };

    struct Division
    {
        BigInt operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs / rhs;
        }
    };

    struct Modulo
    {
        BigInt operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs % rhs;
        }
    };

    void BM_Addition(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Addition());
    }

    void BM_Subtraction(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Subtraction());
    }

    void BM_Multiplication(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Multiplication());
    }

    void BM_Division(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Division());
    }

    void BM_Modulo(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Modulo());
    }

#define REGISTER_STANDARD_PATTERNS(Benchmark)                                                 \
    BENCHMARK_CAPTURE(Benchmark, RandomDigits, InputPattern::RandomDigits)                    \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);                  \
    BENCHMARK_CAPTURE(Benchmark, ZeroOperands, InputPattern::ZeroOperands)                    \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);                  \
    BENCHMARK_CAPTURE(Benchmark, OneOperands, InputPattern::OneOperands)->Arg(1)              \
        ->Unit(benchmark::kNanosecond);                                                       \
    BENCHMARK_CAPTURE(Benchmark, EqualOperands, InputPattern::EqualOperands)                  \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);                  \
    BENCHMARK_CAPTURE(Benchmark, UnequalOperandSizes, InputPattern::UnequalOperandSizes)      \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond)

    REGISTER_STANDARD_PATTERNS(BM_Addition);
    REGISTER_STANDARD_PATTERNS(BM_Subtraction);
    REGISTER_STANDARD_PATTERNS(BM_Multiplication);
    REGISTER_STANDARD_PATTERNS(BM_Division);
    REGISTER_STANDARD_PATTERNS(BM_Modulo);

#undef REGISTER_STANDARD_PATTERNS

    BENCHMARK_CAPTURE(BM_Addition, MaximumCarryPropagation,
                      InputPattern::MaximumCarryPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
    BENCHMARK_CAPTURE(BM_Subtraction, MaximumBorrowPropagation,
                      InputPattern::MaximumBorrowPropagation)
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond);
}
