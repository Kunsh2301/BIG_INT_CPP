#include "BigInt.hpp"
#include <gtest/gtest.h>

TEST(BigIntUnary, UnaryPlusAndMinus)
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

TEST(BigIntUnary, PrefixIncrementAndDecrement)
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

TEST(BigIntUnary, PostfixIncrementAndDecrement)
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

TEST(BigIntUnary, LargeIncrementAndDecrement)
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

TEST(BigIntUnary, RepeatedOperations)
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

TEST(BigIntUnary, SignBoundariesAndZeroStability)
{
    BigInt zero(0);
    const BigInt negativeZero("-0");

    EXPECT_TRUE((+negativeZero) == zero);
    EXPECT_TRUE((-negativeZero) == zero);
    EXPECT_TRUE((++zero) == BigInt("1"));
    EXPECT_TRUE((--BigInt("1")) == BigInt("0"));
}
