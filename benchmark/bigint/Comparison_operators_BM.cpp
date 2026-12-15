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
        case InputPattern::ZeroOperands:
            return std::make_pair("0", std::string(digits, '9'));
        case InputPattern::OneOperands:
            return std::make_pair("1", "1");
        case InputPattern::EqualOperands:
            return std::make_pair(std::string(digits, '9'), std::string(digits, '9'));
        case InputPattern::UnequalOperandSizes:
            return std::make_pair(std::string(digits, '9'),
                                  std::string((digits + 1) / 2, '3'));
        }
        throw std::invalid_argument("Unsupported comparison benchmark input pattern");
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
            bool result = operation(lhs, rhs);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    struct Equality
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs == rhs;
        }
    };

    struct Inequality
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs != rhs;
        }
    };

    struct LessThan
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs < rhs;
        }
    };

    struct GreaterThan
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs > rhs;
        }
    };

    struct LessThanOrEqual
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs <= rhs;
        }
    };

    struct GreaterThanOrEqual
    {
        bool operator()(const BigInt &lhs, const BigInt &rhs) const
        {
            return lhs >= rhs;
        }
    };

    void BM_Equality(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Equality());
    }

    void BM_Inequality(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, Inequality());
    }

    void BM_LessThan(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, LessThan());
    }

    void BM_GreaterThan(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, GreaterThan());
    }

    void BM_LessThanOrEqual(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, LessThanOrEqual());
    }

    void BM_GreaterThanOrEqual(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, GreaterThanOrEqual());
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

    REGISTER_STANDARD_PATTERNS(BM_Equality);
    REGISTER_STANDARD_PATTERNS(BM_Inequality);
    REGISTER_STANDARD_PATTERNS(BM_LessThan);
    REGISTER_STANDARD_PATTERNS(BM_GreaterThan);
    REGISTER_STANDARD_PATTERNS(BM_LessThanOrEqual);
    REGISTER_STANDARD_PATTERNS(BM_GreaterThanOrEqual);

#undef REGISTER_STANDARD_PATTERNS
}
