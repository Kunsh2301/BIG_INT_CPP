#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>

using boost::multiprecision::cpp_int;

TEST(BigInt_Comparison, Zero_And_Basic_Sign_Cases)
{
    const BigInt zero(0);
    const BigInt positiveOne("1");
    const BigInt positiveTen("10");
    const BigInt negativeOne("-1");
    const BigInt negativeTen("-10");

    EXPECT_TRUE(zero == zero);
    EXPECT_TRUE(zero != positiveOne);
    EXPECT_TRUE(zero < positiveOne);
    EXPECT_TRUE(positiveOne > zero);
    EXPECT_TRUE(negativeOne < zero);
    EXPECT_TRUE(zero > negativeOne);
    EXPECT_TRUE(negativeTen < negativeOne);
    EXPECT_TRUE(negativeOne > negativeTen);
    EXPECT_TRUE(positiveTen > positiveOne);
}

TEST(BigInt_Comparison, Equal_And_Not_Equal_Values)
{
    const BigInt a("123456789");
    const BigInt b("123456789");
    const BigInt c("123456780");
    const BigInt d("-123456789");
    const BigInt e("-123456789");

    EXPECT_TRUE(a == b);
    EXPECT_TRUE(a != c);
    EXPECT_TRUE(d == e);
    EXPECT_TRUE(a != d);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(b >= a);
    EXPECT_TRUE(c < a);
    EXPECT_TRUE(a > c);
}

TEST(BigInt_Comparison, Large_Values)
{
    const BigInt small("999999999999999999");
    const BigInt large("1000000000000000000");
    const BigInt huge("123456789012345678901234567890");
    const BigInt larger("123456789012345678901234567891");
    const BigInt hugeNegative("-123456789012345678901234567890");

    EXPECT_TRUE(small < large);
    EXPECT_TRUE(large > small);
    EXPECT_TRUE(huge < larger);
    EXPECT_TRUE(larger > huge);
    EXPECT_TRUE(hugeNegative < large);
    EXPECT_TRUE(large > hugeNegative);
}

TEST(BigInt_Comparison, Zero_Edge_Cases)
{
    const BigInt zero(0);
    const BigInt zeroString("0");
    const BigInt positiveZeroPad("000000");
    const BigInt negativeZero("-0");

    EXPECT_TRUE(zero == zeroString);
    EXPECT_TRUE(zero == positiveZeroPad);
    EXPECT_TRUE(negativeZero == zero);
    EXPECT_TRUE(negativeZero <= zero);
    EXPECT_TRUE(zero >= negativeZero);
}

TEST(BigInt_Comparison, Negative_Magnitude_Ordering)
{
    const BigInt negA("-123456");
    const BigInt negB("-123457");
    const BigInt negC("-100000");
    const BigInt negD("-200000");

    EXPECT_TRUE(negA > negB);
    EXPECT_TRUE(negD < negC);
    EXPECT_TRUE(negA >= negA);
    EXPECT_TRUE(negB <= negB);
}

TEST(BigInt_Comparison, Same_Length_Digit_Ordering)
{
    const BigInt left("987654321");
    const BigInt right("987654320");
    const BigInt leftTwin("987654321");

    EXPECT_TRUE(left > right);
    EXPECT_TRUE(left == leftTwin);
    EXPECT_TRUE(left >= right);
    EXPECT_TRUE(right <= left);
}

TEST(BigInt_Comparison, Sign_Boundaries)
{
    const BigInt maxPositive("999999999999999999999999999999");
    const BigInt minNegative("-999999999999999999999999999999");
    const BigInt zero(0);

    EXPECT_TRUE(maxPositive > zero);
    EXPECT_TRUE(zero > minNegative);
    EXPECT_TRUE(minNegative < zero);
    EXPECT_TRUE(minNegative < maxPositive);
}

TEST(BigInt_Comparison, Differential_Boost_Multiprecision)
{
    const std::string values[] = {
        "-999999999999999999999999999999",
        "-123456789",
        "-1",
        "0",
        "1",
        "123456789",
        "999999999999999999999999999999"};

    for (const std::string &leftValue : values)
    {
        for (const std::string &rightValue : values)
        {
            const BigInt left(leftValue);
            const BigInt right(rightValue);
            const cpp_int boostLeft(leftValue);
            const cpp_int boostRight(rightValue);

            SCOPED_TRACE(leftValue + " and " + rightValue);
            EXPECT_EQ(left == right, boostLeft == boostRight);
            EXPECT_EQ(left != right, boostLeft != boostRight);
            EXPECT_EQ(left < right, boostLeft < boostRight);
            EXPECT_EQ(left > right, boostLeft > boostRight);
            EXPECT_EQ(left <= right, boostLeft <= boostRight);
            EXPECT_EQ(left >= right, boostLeft >= boostRight);
        }
    }
}
