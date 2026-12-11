#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>
#include <sstream>
#include <string>

namespace
{
    using boost::multiprecision::cpp_int;

    std::string toString(const BigInt &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }

    std::string toString(const cpp_int &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }
}

TEST(BigInt_Unary, Unary_Plus_And_Minus)
{
    const BigInt zero(0);
    const BigInt positive("123");
    const BigInt negative("-123");

    EXPECT_TRUE((+zero) == zero);
    EXPECT_TRUE((+positive) == positive);
    EXPECT_TRUE((+negative) == negative);
    EXPECT_TRUE((-zero) == zero);
    EXPECT_TRUE((-positive) == negative);
    EXPECT_TRUE((-negative) == positive);
}

TEST(BigInt_Unary, Prefix_Increment_And_Decrement)
{
    BigInt value(0);
    EXPECT_TRUE((++value) == BigInt("1"));
    EXPECT_TRUE(value == BigInt("1"));

    value = BigInt("1");
    EXPECT_TRUE((--value) == BigInt("0"));
    EXPECT_TRUE(value == BigInt("0"));

    value = BigInt("-1");
    EXPECT_TRUE((++value) == BigInt("0"));
    EXPECT_TRUE(value == BigInt("0"));

    value = BigInt("0");
    EXPECT_TRUE((--value) == BigInt("-1"));
    EXPECT_TRUE(value == BigInt("-1"));
}

TEST(BigInt_Unary, Postfix_Increment_And_Decrement)
{
    BigInt value("5");
    BigInt oldValue = value++;
    EXPECT_TRUE(oldValue == BigInt("5"));
    EXPECT_TRUE(value == BigInt("6"));

    value = BigInt("-5");
    oldValue = value--;
    EXPECT_TRUE(oldValue == BigInt("-5"));
    EXPECT_TRUE(value == BigInt("-6"));

    value = BigInt("0");
    oldValue = value++;
    EXPECT_TRUE(oldValue == BigInt("0"));
    EXPECT_TRUE(value == BigInt("1"));

    value = BigInt("0");
    oldValue = value--;
    EXPECT_TRUE(oldValue == BigInt("0"));
    EXPECT_TRUE(value == BigInt("-1"));
}

TEST(BigInt_Unary, Large_Increment_And_Decrement)
{
    BigInt value("999999999999999999");
    EXPECT_TRUE((++value) == BigInt("1000000000000000000"));

    value = BigInt("1000000000000000000");
    EXPECT_TRUE((--value) == BigInt("999999999999999999"));

    value = BigInt("-999999999999999999");
    EXPECT_TRUE((++value) == BigInt("-999999999999999998"));

    value = BigInt("-999999999999999999");
    EXPECT_TRUE((--value) == BigInt("-1000000000000000000"));
}

TEST(BigInt_Unary, Repeated_Operations)
{
    BigInt value("7");
    ++(++value);
    EXPECT_TRUE(value == BigInt("9"));

    value = BigInt("9");
    --(--value);
    EXPECT_TRUE(value == BigInt("7"));

    value = BigInt("2");
    value++;
    value++;
    EXPECT_TRUE(value == BigInt("4"));

    value = BigInt("-2");
    value--;
    value--;
    EXPECT_TRUE(value == BigInt("-4"));
}

TEST(BigInt_Unary, Sign_Boundaries_And_Zero_Stability)
{
    BigInt zero(0);
    const BigInt negativeZero("-0");

    EXPECT_TRUE((+negativeZero) == zero);
    EXPECT_TRUE((-negativeZero) == zero);
    EXPECT_TRUE((++zero) == BigInt("1"));
    EXPECT_TRUE((--BigInt("1")) == BigInt("0"));
}

TEST(BigInt_Unary, Differential_Boost_Multiprecision)
{
    const std::string values[] = {
        "-999999999999999999999999999999",
        "-1",
        "0",
        "1",
        "999999999999999999999999999999"};

    for (const std::string &value : values)
    {
        const BigInt original(value);
        const cpp_int boostOriginal(value);

        SCOPED_TRACE("value: " + value);
        EXPECT_EQ(toString(+original), toString(+boostOriginal));
        EXPECT_EQ(toString(-original), toString(-boostOriginal));

        BigInt prefixIncrement(value);
        cpp_int boostPrefixIncrement(value);
        EXPECT_EQ(toString(++prefixIncrement),
                  toString(++boostPrefixIncrement));

        BigInt prefixDecrement(value);
        cpp_int boostPrefixDecrement(value);
        EXPECT_EQ(toString(--prefixDecrement),
                  toString(--boostPrefixDecrement));

        BigInt postfixIncrement(value);
        cpp_int boostPostfixIncrement(value);
        EXPECT_EQ(toString(postfixIncrement++),
                  toString(boostPostfixIncrement++));

        BigInt postfixDecrement(value);
        cpp_int boostPostfixDecrement(value);
        EXPECT_EQ(toString(postfixDecrement--),
                  toString(boostPostfixDecrement--));
    }
}
