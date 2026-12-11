#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    using boost::multiprecision::cpp_int;

    std::string toString(const cpp_int &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }

    std::string toString(const BigInt &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }
}

TEST(BigInt_Arithmetic, Zero_And_Identity_Cases)
{
    const BigInt zero(0);
    const BigInt positiveOne("1");
    const BigInt positiveTen("10");
    const BigInt negativeOne("-1");

    EXPECT_TRUE((zero + zero) == zero);
    EXPECT_TRUE((zero - zero) == zero);
    EXPECT_TRUE((zero * positiveTen) == zero);
    EXPECT_TRUE((zero / positiveOne) == zero);
    EXPECT_TRUE((positiveOne + zero) == positiveOne);
    EXPECT_TRUE((positiveOne - zero) == positiveOne);
    EXPECT_TRUE((zero + negativeOne) == negativeOne);
}

TEST(BigInt_Arithmetic, Small_Positive_And_Negative_Operations)
{
    const BigInt a("12");
    const BigInt b("7");
    const BigInt c("-5");
    const BigInt d("-3");

    EXPECT_TRUE((a + b) == BigInt("19"));
    EXPECT_TRUE((a - b) == BigInt("5"));
    EXPECT_TRUE((a * b) == BigInt("84"));
    EXPECT_TRUE((a / b) == BigInt("1"));
    EXPECT_TRUE((a % b) == BigInt("5"));

    EXPECT_TRUE((c + d) == BigInt("-8"));
    EXPECT_TRUE((c - d) == BigInt("-2"));
    EXPECT_TRUE((c * BigInt("3")) == BigInt("-15"));
    EXPECT_TRUE((BigInt("-15") / BigInt("3")) == BigInt("-5"));
    EXPECT_TRUE((BigInt("-15") % BigInt("4")) == BigInt("-3"));
}

TEST(BigInt_Arithmetic, Large_Addition_And_Subtraction)
{
    const BigInt small("999999999999999999");
    const BigInt large("1000000000000000000");
    const BigInt huge("123456789012345678901234567890");
    const BigInt larger("123456789012345678901234567891");
    const BigInt hugeNegative("-123456789012345678901234567890");

    EXPECT_TRUE((small + BigInt("1")) == large);
    EXPECT_TRUE((large - BigInt("1")) == small);
    EXPECT_TRUE((huge + BigInt("1")) == larger);
    EXPECT_TRUE((larger - huge) == BigInt("1"));
    EXPECT_TRUE((large - hugeNegative) == (large + hugeNegative * BigInt("-1")));
    EXPECT_TRUE((hugeNegative + huge) == BigInt("0"));
}

TEST(BigInt_Arithmetic, Large_Multiplication_And_Division)
{
    const BigInt a("123456789123456789");
    const BigInt b("987654321987654321");
    const BigInt c("1000000000000000000");
    const BigInt d("500000000000000000");

    EXPECT_TRUE((a * BigInt("10")) == BigInt("1234567891234567890"));
    EXPECT_TRUE((c / BigInt("2")) == d);
    EXPECT_TRUE((c % BigInt("3")) == BigInt("1"));
    EXPECT_TRUE((a * BigInt("0")) == BigInt("0"));
    EXPECT_TRUE((a * b) == BigInt("121932631356500531347203169112635269"));
}

TEST(BigInt_Arithmetic, Very_Large_Values)
{
    const BigInt v1("999999999999999999999999999999999999999999999999999");
    const BigInt v2("111111111111111111111111111111111111111111111111111");
    const BigInt v3("888888888888888888888888888888888888888888888888888");
    const BigInt v4("-888888888888888888888888888888888888888888888888888");

    EXPECT_TRUE((v1 + v2) ==
                BigInt("1111111111111111111111111111111111111111111111111110"));
    EXPECT_TRUE((v3 - v2) ==
                BigInt("777777777777777777777777777777777777777777777777777"));
    EXPECT_TRUE((v4 * BigInt("2")) ==
                BigInt("-1777777777777777777777777777777777777777777777777776"));
    EXPECT_TRUE((v1 * BigInt("0")) == BigInt("0"));
}

TEST(BigInt_Arithmetic, Deterministic_Random_Cases)
{
    std::mt19937 generator(0xB16B00B5U);
    std::uniform_int_distribution<int> distribution(-1000000, 1000000);

    for (int i = 0; i < 500; ++i)
    {
        const int left = distribution(generator);
        int right = distribution(generator);
        if (right == 0)
        {
            right = 1;
        }

        const BigInt a(std::to_string(left));
        const BigInt b(std::to_string(right));
        SCOPED_TRACE("random arithmetic case " + std::to_string(i) + " ("
                     + std::to_string(left) + ", " + std::to_string(right) + ")");

        EXPECT_TRUE((a + b) == BigInt(std::to_string(static_cast<long long>(left) + right)));
        EXPECT_TRUE((a - b) == BigInt(std::to_string(static_cast<long long>(left) - right)));
        EXPECT_TRUE((a * b) == BigInt(std::to_string(static_cast<long long>(left) * right)));
        EXPECT_TRUE((a / b) == BigInt(std::to_string(left / right)));
        EXPECT_TRUE((a % b) == BigInt(std::to_string(left % right)));
    }
}

TEST(BigInt_Arithmetic, Division_By_Zero_Throws)
{
    const BigInt zero(0);
    const BigInt one("1");

    EXPECT_THROW((void)(one / zero), std::runtime_error);
    EXPECT_THROW((void)(one % zero), std::runtime_error);
}

TEST(BigInt_Arithmetic, Differential_Boost_Multiprecision)
{
    const std::string leftValues[] = {
        "0",
        "1",
        "-1",
        "123456789",
        "-123456789",
        "999999999999999999999999999999",
        "-999999999999999999999999999999"};
    const std::string rightValues[] = {
        "1",
        "-1",
        "7",
        "-7",
        "987654321",
        "-987654321",
        "1000000000000000000000000000000"};

    for (const std::string &leftValue : leftValues)
    {
        for (const std::string &rightValue : rightValues)
        {
            const BigInt left(leftValue);
            const BigInt right(rightValue);
            const cpp_int boostLeft(leftValue);
            const cpp_int boostRight(rightValue);

            SCOPED_TRACE(leftValue + " and " + rightValue);
            EXPECT_EQ(toString(left + right), toString(boostLeft + boostRight));
            EXPECT_EQ(toString(left - right), toString(boostLeft - boostRight));
            EXPECT_EQ(toString(left * right), toString(boostLeft * boostRight));
            EXPECT_EQ(toString(left / right), toString(boostLeft / boostRight));
            EXPECT_EQ(toString(left % right), toString(boostLeft % boostRight));
        }
    }
}
