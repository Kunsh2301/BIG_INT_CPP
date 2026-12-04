#include "BigInt.hpp"
#include <gtest/gtest.h>
#include <stdexcept>

TEST(BigIntArithmeticAssignment, ZeroIdentityAndSelfAssignment)
{
    BigInt a(0);
    const BigInt zero(0);
    const BigInt one("1");
    const BigInt ten("10");
    const BigInt negativeOne("-1");

    a += zero;
    EXPECT_TRUE(a == zero);

    a = one;
    a += zero;
    EXPECT_TRUE(a == one);

    a = ten;
    a -= zero;
    EXPECT_TRUE(a == ten);

    a = one;
    a *= zero;
    EXPECT_TRUE(a == zero);

    a = zero;
    a /= one;
    EXPECT_TRUE(a == zero);

    a = one;
    a %= one;
    EXPECT_TRUE(a == zero);

    a = negativeOne;
    a += zero;
    EXPECT_TRUE(a == negativeOne);
}

TEST(BigIntArithmeticAssignment, SmallPositiveAndNegativeValues)
{
    BigInt a("12");
    const BigInt b("7");
    const BigInt c("-5");
    const BigInt d("-3");

    a += b;
    EXPECT_TRUE(a == BigInt("19"));

    a = BigInt("12");
    a -= b;
    EXPECT_TRUE(a == BigInt("5"));

    a = BigInt("12");
    a *= b;
    EXPECT_TRUE(a == BigInt("84"));

    a = BigInt("12");
    a /= b;
    EXPECT_TRUE(a == BigInt("1"));

    a = BigInt("12");
    a %= b;
    EXPECT_TRUE(a == BigInt("5"));

    a = c;
    a += d;
    EXPECT_TRUE(a == BigInt("-8"));

    a = c;
    a -= d;
    EXPECT_TRUE(a == BigInt("-2"));

    a = c;
    a *= BigInt("3");
    EXPECT_TRUE(a == BigInt("-15"));

    a = BigInt("-15");
    a /= BigInt("3");
    EXPECT_TRUE(a == BigInt("-5"));

    a = BigInt("-15");
    a %= BigInt("4");
    EXPECT_TRUE(a == BigInt("-3"));
}

TEST(BigIntArithmeticAssignment, LargeValues)
{
    BigInt a("999999999999999999");
    const BigInt one("1");
    const BigInt large("1000000000000000000");
    const BigInt huge("123456789012345678901234567890");
    const BigInt larger("123456789012345678901234567891");

    a += one;
    EXPECT_TRUE(a == large);

    a = large;
    a -= one;
    EXPECT_TRUE(a == BigInt("999999999999999999"));

    a = huge;
    a += one;
    EXPECT_TRUE(a == larger);

    a = larger;
    a -= huge;
    EXPECT_TRUE(a == BigInt("1"));

    a = BigInt("-123456789012345678901234567890");
    a *= BigInt("2");
    EXPECT_TRUE(a == BigInt("-246913578024691357802469135780"));

    a = large;
    a /= BigInt("2");
    EXPECT_TRUE(a == BigInt("500000000000000000"));
}

TEST(BigIntArithmeticAssignment, MixedSignsAndRepeatedAssignments)
{
    BigInt a("123");
    const BigInt ten("10");
    const BigInt negativeSeven("-7");

    a += negativeSeven;
    EXPECT_TRUE(a == BigInt("116"));

    a -= ten;
    EXPECT_TRUE(a == BigInt("106"));

    a *= BigInt("-2");
    EXPECT_TRUE(a == BigInt("-212"));

    a /= BigInt("-2");
    EXPECT_TRUE(a == BigInt("106"));

    a = BigInt("123");
    a %= ten;
    EXPECT_TRUE(a == BigInt("3"));

    a = BigInt("17");
    a %= BigInt("-3");
    EXPECT_TRUE(a == BigInt("2"));

    BigInt repeated("7");
    repeated += repeated;
    EXPECT_TRUE(repeated == BigInt("14"));

    repeated *= repeated;
    EXPECT_TRUE(repeated == BigInt("196"));
}

TEST(BigIntArithmeticAssignment, DivisionByZeroThrows)
{
    BigInt value("10");
    const BigInt zero(0);

    EXPECT_THROW(value /= zero, std::runtime_error);

    value = BigInt("10");
    EXPECT_THROW(value %= zero, std::runtime_error);
}
