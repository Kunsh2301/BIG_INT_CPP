#include "BigInt.hpp"

#include <benchmark/benchmark.h>
#include <boost/multiprecision/cpp_int.hpp>

#include <cstddef>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
    using boost::multiprecision::cpp_int;

    enum class ArithmeticOperation
    {
        Addition,
        Subtraction,
        Multiplication,
        Division,
        Modulo
    };

    enum class OperandPattern
    {
        MinimumDigits,
        MaximumDigits,
        RandomDigits,
        SparseDigits,
        DifferentOperandSizes
    };

    struct OperandStrings
    {
        std::string lhs;
        std::string rhs;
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

    OperandStrings makeOperands(std::size_t digits, OperandPattern pattern)
    {
        switch (pattern)
        {
        case OperandPattern::MinimumDigits:
            return OperandStrings{"9", "3"};
        case OperandPattern::MaximumDigits:
            return OperandStrings{std::string(digits, '9'), std::string(digits, '3')};
        case OperandPattern::RandomDigits:
        {
            std::mt19937 generator(static_cast<unsigned int>(digits));
            return OperandStrings{makeRandomDigits(digits, generator),
                                  makeRandomDigits(digits, generator)};
        }
        case OperandPattern::SparseDigits:
        {
            std::string lhs(digits, '0');
            std::string rhs(digits, '0');
            lhs.front() = '1';
            rhs.front() = '1';
            lhs.back() = '1';
            rhs.back() = '3';
            return OperandStrings{lhs, rhs};
        }
        case OperandPattern::DifferentOperandSizes:
        {
            std::size_t rhsDigits = digits / 4;
            if (rhsDigits == 0)
            {
                rhsDigits = 1;
            }
            return OperandStrings{std::string(digits, '9'), std::string(rhsDigits, '3')};
        }
        }
        throw std::invalid_argument("Unsupported comparison benchmark operand pattern");
    }

    template <typename Integer>
    Integer applyOperation(ArithmeticOperation operation, const Integer &lhs, const Integer &rhs)
    {
        switch (operation)
        {
        case ArithmeticOperation::Addition:
            return lhs + rhs;
        case ArithmeticOperation::Subtraction:
            return lhs - rhs;
        case ArithmeticOperation::Multiplication:
            return lhs * rhs;
        case ArithmeticOperation::Division:
            return lhs / rhs;
        case ArithmeticOperation::Modulo:
            return lhs % rhs;
        }
        throw std::invalid_argument("Unsupported arithmetic benchmark operation");
    }

    template <typename Integer>
    std::string toString(const Integer &value)
    {
        std::ostringstream stream;
        stream << value;
        return stream.str();
    }

    std::size_t logicalOperandBytes(const BigInt &, const BigInt &, const OperandStrings &input)
    {
        return (input.lhs.size() + input.rhs.size()) * sizeof(int);
    }

    std::size_t logicalOperandBytes(const cpp_int &lhs, const cpp_int &rhs, const OperandStrings &)
    {
        return (lhs.backend().size() * sizeof(*lhs.backend().limbs())) +
               (rhs.backend().size() * sizeof(*rhs.backend().limbs()));
    }

    bool matchesBoost(ArithmeticOperation operation, const OperandStrings &input)
    {
        const BigInt bigIntLhs(input.lhs);
        const BigInt bigIntRhs(input.rhs);
        const cpp_int boostLhs(input.lhs);
        const cpp_int boostRhs(input.rhs);

        const BigInt bigIntResult = applyOperation(operation, bigIntLhs, bigIntRhs);
        const cpp_int boostResult = applyOperation(operation, boostLhs, boostRhs);
        return toString(bigIntResult) == toString(boostResult);
    }

    const char *operationName(ArithmeticOperation operation)
    {
        switch (operation)
        {
        case ArithmeticOperation::Addition:
            return "addition";
        case ArithmeticOperation::Subtraction:
            return "subtraction";
        case ArithmeticOperation::Multiplication:
            return "multiplication";
        case ArithmeticOperation::Division:
            return "division";
        case ArithmeticOperation::Modulo:
            return "modulo";
        }
        throw std::invalid_argument("Unsupported arithmetic benchmark operation");
    }

    template <typename Integer>
    void runArithmeticBenchmark(benchmark::State &state,
                                ArithmeticOperation operation,
                                OperandPattern pattern)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const OperandStrings input = makeOperands(digits, pattern);
        const Integer lhs(input.lhs);
        const Integer rhs(input.rhs);

        state.counters["lhs_digits"] = static_cast<double>(input.lhs.size());
        state.counters["rhs_digits"] = static_cast<double>(input.rhs.size());
        state.counters["decimal_input_bytes"] =
            static_cast<double>(input.lhs.size() + input.rhs.size());
        state.counters["integer_wrapper_bytes"] = static_cast<double>(2 * sizeof(Integer));
        state.counters["logical_operand_payload_bytes"] =
            static_cast<double>(logicalOperandBytes(lhs, rhs, input));

        if (!matchesBoost(operation, input))
        {
            const std::string message = std::string("BigInt ") + operationName(operation) +
                                        " does not match Boost.Multiprecision";
            state.SkipWithError(message.c_str());
            return;
        }

        for (auto _ : state)
        {
            Integer result = applyOperation(operation, lhs, rhs);
            benchmark::DoNotOptimize(result);
            benchmark::ClobberMemory();
        }
        state.SetItemsProcessed(state.iterations());
    }

    template <typename Integer>
    void runConstructionBenchmark(benchmark::State &state, OperandPattern pattern)
    {
        const std::size_t digits = static_cast<std::size_t>(state.range(0));
        const OperandStrings input = makeOperands(digits, pattern);

        state.counters["decimal_input_bytes"] =
            static_cast<double>(input.lhs.size() + input.rhs.size());
        state.counters["integer_wrapper_bytes"] = static_cast<double>(2 * sizeof(Integer));

        const BigInt bigIntLhs(input.lhs);
        const BigInt bigIntRhs(input.rhs);
        const cpp_int boostLhs(input.lhs);
        const cpp_int boostRhs(input.rhs);
        if (toString(bigIntLhs) != toString(boostLhs) ||
            toString(bigIntRhs) != toString(boostRhs))
        {
            state.SkipWithError("BigInt construction does not match Boost.Multiprecision");
            return;
        }

        const Integer lhs(input.lhs);
        const Integer rhs(input.rhs);
        state.counters["logical_operand_payload_bytes"] =
            static_cast<double>(logicalOperandBytes(lhs, rhs, input));

        for (auto _ : state)
        {
            Integer lhs(input.lhs);
            Integer rhs(input.rhs);
            benchmark::DoNotOptimize(lhs);
            benchmark::DoNotOptimize(rhs);
            benchmark::ClobberMemory();
        }
        state.SetItemsProcessed(state.iterations() * 2);
    }

    void BM_BigIntArithmetic(benchmark::State &state,
                             ArithmeticOperation operation,
                             OperandPattern pattern)
    {
        runArithmeticBenchmark<BigInt>(state, operation, pattern);
    }

    void BM_BoostArithmetic(benchmark::State &state,
                            ArithmeticOperation operation,
                            OperandPattern pattern)
    {
        runArithmeticBenchmark<cpp_int>(state, operation, pattern);
    }

    void BM_BigIntConstruction(benchmark::State &state, OperandPattern pattern)
    {
        runConstructionBenchmark<BigInt>(state, pattern);
    }

    void BM_BoostConstruction(benchmark::State &state, OperandPattern pattern)
    {
        runConstructionBenchmark<cpp_int>(state, pattern);
    }

#define REGISTER_ARITHMETIC_PATTERNS(Benchmark, Operation)                                  \
    BENCHMARK_CAPTURE(Benchmark, Operation##_MinimumDigits,                                \
                      ArithmeticOperation::Operation, OperandPattern::MinimumDigits)      \
        ->Arg(1)->Unit(benchmark::kNanosecond)->Repetitions(5)->ReportAggregatesOnly(true); \
    BENCHMARK_CAPTURE(Benchmark, Operation##_MaximumDigits,                                \
                      ArithmeticOperation::Operation, OperandPattern::MaximumDigits)      \
        ->Arg(4096)->Unit(benchmark::kNanosecond)->Repetitions(5)->ReportAggregatesOnly(true); \
    BENCHMARK_CAPTURE(Benchmark, Operation##_RandomDigits,                                \
                      ArithmeticOperation::Operation, OperandPattern::RandomDigits)      \
        ->RangeMultiplier(8)->Range(1, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true);                                     \
    BENCHMARK_CAPTURE(Benchmark, Operation##_SparseDigits,                                \
                      ArithmeticOperation::Operation, OperandPattern::SparseDigits)      \
        ->RangeMultiplier(8)->Range(8, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true);                                     \
    BENCHMARK_CAPTURE(Benchmark, Operation##_DifferentOperandSizes,                       \
                      ArithmeticOperation::Operation, OperandPattern::DifferentOperandSizes) \
        ->RangeMultiplier(8)->Range(8, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true)

#define REGISTER_CONSTRUCTION_PATTERNS(Benchmark)                                          \
    BENCHMARK_CAPTURE(Benchmark, MinimumDigits, OperandPattern::MinimumDigits)             \
        ->Arg(1)->Unit(benchmark::kNanosecond)->Repetitions(5)->ReportAggregatesOnly(true); \
    BENCHMARK_CAPTURE(Benchmark, MaximumDigits, OperandPattern::MaximumDigits)             \
        ->Arg(4096)->Unit(benchmark::kNanosecond)->Repetitions(5)->ReportAggregatesOnly(true); \
    BENCHMARK_CAPTURE(Benchmark, RandomDigits, OperandPattern::RandomDigits)              \
        ->RangeMultiplier(8)->Range(1, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true);                                     \
    BENCHMARK_CAPTURE(Benchmark, SparseDigits, OperandPattern::SparseDigits)              \
        ->RangeMultiplier(8)->Range(8, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true);                                     \
    BENCHMARK_CAPTURE(Benchmark, DifferentOperandSizes, OperandPattern::DifferentOperandSizes) \
        ->RangeMultiplier(8)->Range(8, 4096)->Unit(benchmark::kNanosecond)                 \
        ->Repetitions(5)->ReportAggregatesOnly(true)

    REGISTER_ARITHMETIC_PATTERNS(BM_BigIntArithmetic, Addition);
    REGISTER_ARITHMETIC_PATTERNS(BM_BoostArithmetic, Addition);
    REGISTER_ARITHMETIC_PATTERNS(BM_BigIntArithmetic, Subtraction);
    REGISTER_ARITHMETIC_PATTERNS(BM_BoostArithmetic, Subtraction);
    REGISTER_ARITHMETIC_PATTERNS(BM_BigIntArithmetic, Multiplication);
    REGISTER_ARITHMETIC_PATTERNS(BM_BoostArithmetic, Multiplication);
    REGISTER_ARITHMETIC_PATTERNS(BM_BigIntArithmetic, Division);
    REGISTER_ARITHMETIC_PATTERNS(BM_BoostArithmetic, Division);
    REGISTER_ARITHMETIC_PATTERNS(BM_BigIntArithmetic, Modulo);
    REGISTER_ARITHMETIC_PATTERNS(BM_BoostArithmetic, Modulo);

    REGISTER_CONSTRUCTION_PATTERNS(BM_BigIntConstruction);
    REGISTER_CONSTRUCTION_PATTERNS(BM_BoostConstruction);

#undef REGISTER_ARITHMETIC_PATTERNS
#undef REGISTER_CONSTRUCTION_PATTERNS
}
