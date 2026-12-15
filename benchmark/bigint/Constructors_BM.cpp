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
        LeadingZeros,
        NegativeValue,
        ZeroValue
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
        case InputPattern::LeadingZeros:
            return std::string(digits / 2, '0') + std::string(digits - digits / 2, '9');
        case InputPattern::NegativeValue:
            return "-" + std::string(digits, '9');
        case InputPattern::ZeroValue:
            return "0";
        }
        throw std::invalid_argument("Unsupported constructor benchmark input pattern");
    }

    void BM_StringConstructor(benchmark::State &state, InputPattern pattern)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const std::string input = makeInput(digits, pattern);

        state.counters["digits"] = static_cast<double>(digits);
        state.counters["input_bytes"] = static_cast<double>(input.size());

        for (auto _ : state)
        {
            BigInt result(input);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    void BM_DefaultConstructor(benchmark::State &state)
    {
        for (auto _ : state)
        {
            BigInt result;
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

    void BM_LongLongConstructor(benchmark::State &state)
    {
        const long long input = 9223372036854775807LL;
        for (auto _ : state)
        {
            BigInt result(input);
            benchmark::DoNotOptimize(result);
        }
        state.SetItemsProcessed(state.iterations());
    }

#define REGISTER_STRING_PATTERNS(Pattern)                                                   \
    BENCHMARK_CAPTURE(BM_StringConstructor, Pattern, InputPattern::Pattern)                  \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond)

    REGISTER_STRING_PATTERNS(RandomDigits);
    REGISTER_STRING_PATTERNS(LeadingZeros);
    REGISTER_STRING_PATTERNS(NegativeValue);
    BENCHMARK_CAPTURE(BM_StringConstructor, ZeroValue, InputPattern::ZeroValue)
        ->Arg(1)->Unit(benchmark::kNanosecond);

    BENCHMARK(BM_DefaultConstructor)->Unit(benchmark::kNanosecond);
    BENCHMARK(BM_LongLongConstructor)->Unit(benchmark::kNanosecond);

#undef REGISTER_STRING_PATTERNS
}
