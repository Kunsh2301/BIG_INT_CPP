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
            return std::make_pair(std::string(digits, '0'), std::string(digits, '9'));
        case InputPattern::OneOperands:
            return std::make_pair("1", "1");
        case InputPattern::EqualOperands:
            return std::make_pair(std::string(digits, '9'), std::string(digits, '9'));
        case InputPattern::UnequalOperandSizes:
            return std::make_pair(std::string(digits, '9'),
                                  std::string((digits + 1) / 2, '3'));
        }
        throw std::invalid_argument("Unsupported arithmetic assignment benchmark input pattern");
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
            BigInt result(lhs);
            operation(result, rhs);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    struct AdditionAssignment
    {
        void operator()(BigInt &lhs, const BigInt &rhs) const
        {
            lhs += rhs;
        }
    };

    struct SubtractionAssignment
    {
        void operator()(BigInt &lhs, const BigInt &rhs) const
        {
            lhs -= rhs;
        }
    };

    struct MultiplicationAssignment
    {
        void operator()(BigInt &lhs, const BigInt &rhs) const
        {
            lhs *= rhs;
        }
    };

    struct DivisionAssignment
    {
        void operator()(BigInt &lhs, const BigInt &rhs) const
        {
            lhs /= rhs;
        }
    };

    struct ModuloAssignment
    {
        void operator()(BigInt &lhs, const BigInt &rhs) const
        {
            lhs %= rhs;
        }
    };

    void BM_AdditionAssignment(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, AdditionAssignment());
    }

    void BM_SubtractionAssignment(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, SubtractionAssignment());
    }

    void BM_MultiplicationAssignment(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, MultiplicationAssignment());
    }

    void BM_DivisionAssignment(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, DivisionAssignment());
    }

    void BM_ModuloAssignment(benchmark::State &state, InputPattern pattern)
    {
        runBenchmark(state, pattern, ModuloAssignment());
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

    REGISTER_STANDARD_PATTERNS(BM_AdditionAssignment);
    REGISTER_STANDARD_PATTERNS(BM_SubtractionAssignment);
    REGISTER_STANDARD_PATTERNS(BM_MultiplicationAssignment);
    REGISTER_STANDARD_PATTERNS(BM_DivisionAssignment);
    REGISTER_STANDARD_PATTERNS(BM_ModuloAssignment);

#undef REGISTER_STANDARD_PATTERNS
}
