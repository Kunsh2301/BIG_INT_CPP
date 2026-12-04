#include "BigInt.hpp"
#include <gtest/gtest.h>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
    std::string toString(const BigInt &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }
}

TEST(BigIntConstructors, DefaultConstructsZero)
{
    const BigInt value;
    EXPECT_EQ(value, BigInt(0));
}

TEST(BigIntConstructors, ConstructsSmallNumericValues)
{
    EXPECT_EQ(BigInt(0), BigInt("0"));
    EXPECT_EQ(BigInt(7), BigInt("7"));
    EXPECT_EQ(BigInt(-7), BigInt("-7"));
    EXPECT_EQ(BigInt(12345), BigInt("12345"));
    EXPECT_EQ(BigInt(-12345), BigInt("-12345"));
}

TEST(BigIntConstructors, PreservesNumericBoundaryValues)
{
    EXPECT_EQ(BigInt(1234567890123456789LL), BigInt("1234567890123456789"));
    EXPECT_EQ(BigInt(-1234567890123456789LL), BigInt("-1234567890123456789"));
    EXPECT_EQ(BigInt((std::numeric_limits<long long>::max)()),
              BigInt("9223372036854775807"));
    EXPECT_EQ(BigInt((std::numeric_limits<long long>::min)()),
              BigInt("-9223372036854775808"));
}

TEST(BigIntConstructors, ConstructsValuesFromStrings)
{
    EXPECT_EQ("0", toString(BigInt("0")));
    EXPECT_EQ("9", toString(BigInt("9")));
    EXPECT_EQ("-9", toString(BigInt("-9")));
    EXPECT_EQ("123456789012345678901234567890",
              toString(BigInt("123456789012345678901234567890")));
    EXPECT_EQ("-987654321098765432109876543210",
              toString(BigInt("-987654321098765432109876543210")));
}

TEST(BigIntConstructors, NormalizesLeadingAndNegativeZeros)
{
    EXPECT_EQ(BigInt("000123"), BigInt("123"));
    EXPECT_EQ(BigInt("-000123"), BigInt("-123"));
    EXPECT_EQ(BigInt("000000"), BigInt(0));
    EXPECT_EQ(BigInt("-0"), BigInt(0));
    EXPECT_EQ(BigInt("-000000"), BigInt(0));
}

TEST(BigIntConstructors, RejectsInvalidStrings)
{
    EXPECT_THROW((void)BigInt(""), std::invalid_argument);
    EXPECT_THROW((void)BigInt("-"), std::invalid_argument);
    EXPECT_THROW((void)BigInt("12a3"), std::invalid_argument);
    EXPECT_THROW((void)BigInt("+123"), std::invalid_argument);
}
