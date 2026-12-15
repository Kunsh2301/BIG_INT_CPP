#include "BigInt.hpp"

#include <benchmark/benchmark.h>

#include <cstddef>
#include <random>
#include <sstream>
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
        throw std::invalid_argument("Unsupported I/O benchmark input pattern");
    }

    void BM_OutputOperator(benchmark::State &state, InputPattern pattern)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const BigInt value(makeInput(digits, pattern));

        state.counters["digits"] = static_cast<double>(digits);

        for (auto _ : state)
        {
            std::ostringstream output;
            output << value;
            benchmark::DoNotOptimize(output.str());
        }
        state.SetItemsProcessed(state.iterations());
    }

    void BM_InputOperator(benchmark::State &state, InputPattern pattern)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const std::string input = makeInput(digits, pattern);

        state.counters["digits"] = static_cast<double>(digits);
        state.counters["input_bytes"] = static_cast<double>(input.size());

        for (auto _ : state)
        {
            std::istringstream stream(input);
            BigInt value;
            stream >> value;
            benchmark::DoNotOptimize(value);
        }
        state.SetItemsProcessed(state.iterations());
    }

#define REGISTER_IO_PATTERNS(Benchmark, Pattern)                                             \
    BENCHMARK_CAPTURE(Benchmark, Pattern, InputPattern::Pattern)                              \
        ->RangeMultiplier(4)->Range(16, 1024)->Unit(benchmark::kNanosecond)

    REGISTER_IO_PATTERNS(BM_OutputOperator, RandomDigits);
    REGISTER_IO_PATTERNS(BM_OutputOperator, LeadingZeros);
    REGISTER_IO_PATTERNS(BM_OutputOperator, NegativeValue);
    BENCHMARK_CAPTURE(BM_OutputOperator, ZeroValue, InputPattern::ZeroValue)
        ->Arg(1)->Unit(benchmark::kNanosecond);

    REGISTER_IO_PATTERNS(BM_InputOperator, RandomDigits);
    REGISTER_IO_PATTERNS(BM_InputOperator, LeadingZeros);
    REGISTER_IO_PATTERNS(BM_InputOperator, NegativeValue);
    BENCHMARK_CAPTURE(BM_InputOperator, ZeroValue, InputPattern::ZeroValue)
        ->Arg(1)->Unit(benchmark::kNanosecond);

#undef REGISTER_IO_PATTERNS
}
