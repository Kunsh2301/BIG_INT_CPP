#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>
#include <limits>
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

    cpp_int parseDecimal(const std::string &value)
    {
        const bool negative = value.front() == '-';
        const std::string digits = negative ? value.substr(1) : value;
        const std::string::size_type firstNonZero = digits.find_first_not_of('0');
        if (firstNonZero == std::string::npos)
        {
            return cpp_int(0);
        }

        return cpp_int((negative ? "-" : "") + digits.substr(firstNonZero));
    }
}

TEST(BigInt_Constructors, Default_Constructs_Zero)
{
    const BigInt value;
    EXPECT_EQ(value, BigInt(0));
}

TEST(BigInt_Constructors, Constructs_Small_Numeric_Values)
{
    EXPECT_EQ(BigInt(0), BigInt("0"));
    EXPECT_EQ(BigInt(7), BigInt("7"));
    EXPECT_EQ(BigInt(-7), BigInt("-7"));
    EXPECT_EQ(BigInt(12345), BigInt("12345"));
    EXPECT_EQ(BigInt(-12345), BigInt("-12345"));
}

TEST(BigInt_Constructors, Preserves_Numeric_Boundary_Values)
{
    EXPECT_EQ(BigInt(1234567890123456789LL), BigInt("1234567890123456789"));
    EXPECT_EQ(BigInt(-1234567890123456789LL), BigInt("-1234567890123456789"));
    EXPECT_EQ(BigInt((std::numeric_limits<long long>::max)()),
              BigInt("9223372036854775807"));
    EXPECT_EQ(BigInt((std::numeric_limits<long long>::min)()),
              BigInt("-9223372036854775808"));
}

TEST(BigInt_Constructors, Constructs_Values_From_Strings)
{
    EXPECT_EQ("0", toString(BigInt("0")));
    EXPECT_EQ("9", toString(BigInt("9")));
    EXPECT_EQ("-9", toString(BigInt("-9")));
    EXPECT_EQ("123456789012345678901234567890",
              toString(BigInt("123456789012345678901234567890")));
    EXPECT_EQ("-987654321098765432109876543210",
              toString(BigInt("-987654321098765432109876543210")));
}

TEST(BigInt_Constructors, Normalizes_Leading_And_Negative_Zeros)
{
    EXPECT_EQ(BigInt("000123"), BigInt("123"));
    EXPECT_EQ(BigInt("-000123"), BigInt("-123"));
    EXPECT_EQ(BigInt("000000"), BigInt(0));
    EXPECT_EQ(BigInt("-0"), BigInt(0));
    EXPECT_EQ(BigInt("-000000"), BigInt(0));
}

TEST(BigInt_Constructors, Rejects_Invalid_Strings)
{
    EXPECT_THROW((void)BigInt(""), std::invalid_argument);
    EXPECT_THROW((void)BigInt("-"), std::invalid_argument);
    EXPECT_THROW((void)BigInt("12a3"), std::invalid_argument);
    EXPECT_THROW((void)BigInt("+123"), std::invalid_argument);
}

TEST(BigInt_Constructors, Differential_Boost_Multiprecision)
{
    const std::string values[] = {
        "0",
        "-0",
        "000123",
        "-000123",
        "9223372036854775807",
        "-9223372036854775808",
        "1234567890123456789012345678901234567890",
        "-9876543210987654321098765432109876543210"};

    for (const std::string &value : values)
    {
        SCOPED_TRACE("value: " + value);
        EXPECT_EQ(toString(BigInt(value)), parseDecimal(value).str());
    }
}
