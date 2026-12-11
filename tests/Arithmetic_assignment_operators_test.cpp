#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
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

TEST(BigInt_Arithmetic_Assignment, Zero_Identity_And_Self_Assignment)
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

TEST(BigInt_Arithmetic_Assignment, Small_Positive_And_Negative_Values)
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

TEST(BigInt_Arithmetic_Assignment, Large_Values)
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

TEST(BigInt_Arithmetic_Assignment, Mixed_Signs_And_Repeated_Assignments)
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

TEST(BigInt_Arithmetic_Assignment, Division_By_Zero_Throws)
{
    BigInt value("10");
    const BigInt zero(0);

    EXPECT_THROW(value /= zero, std::runtime_error);

    value = BigInt("10");
    EXPECT_THROW(value %= zero, std::runtime_error);
}

TEST(BigInt_Arithmetic_Assignment, Differential_Boost_Multiprecision)
{
    const std::string values[] = {
        "0",
        "1",
        "-1",
        "12345678901234567890",
        "-98765432109876543210"};
    const std::string operands[] = {
        "1", "-1", "7", "-7", "9999999999999999999"};

    for (const std::string &value : values)
    {
        for (const std::string &operand : operands)
        {
            const BigInt other(operand);
            const cpp_int boostOther(operand);

            SCOPED_TRACE(value + " and " + operand);

            BigInt addition(value);
            cpp_int boostAddition(value);
            addition += other;
            boostAddition += boostOther;
            EXPECT_EQ(toString(addition), toString(boostAddition));

            BigInt subtraction(value);
            cpp_int boostSubtraction(value);
            subtraction -= other;
            boostSubtraction -= boostOther;
            EXPECT_EQ(toString(subtraction), toString(boostSubtraction));

            BigInt multiplication(value);
            cpp_int boostMultiplication(value);
            multiplication *= other;
            boostMultiplication *= boostOther;
            EXPECT_EQ(toString(multiplication), toString(boostMultiplication));

            BigInt division(value);
            cpp_int boostDivision(value);
            division /= other;
            boostDivision /= boostOther;
            EXPECT_EQ(toString(division), toString(boostDivision));

            BigInt remainder(value);
            cpp_int boostRemainder(value);
            remainder %= other;
            boostRemainder %= boostOther;
            EXPECT_EQ(toString(remainder), toString(boostRemainder));
        }
    }
}
