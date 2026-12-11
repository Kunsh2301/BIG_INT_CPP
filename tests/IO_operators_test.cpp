#include "BigInt.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <gtest/gtest.h>
#include <sstream>
#include <string>

using boost::multiprecision::cpp_int;

namespace
{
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

    std::string toString(const BigInt &value)
    {
        std::ostringstream output;
        output << value;
        return output.str();
    }
}

TEST(BigInt_IO, Output_Basic_Values)
{
    std::ostringstream out;

    out << BigInt(0);
    EXPECT_EQ(out.str(), "0");

    out.str("");
    out.clear();
    out << BigInt(7);
    EXPECT_EQ(out.str(), "7");

    out.str("");
    out.clear();
    out << BigInt(-7);
    EXPECT_EQ(out.str(), "-7");

    out.str("");
    out.clear();
    out << BigInt("123456789");
    EXPECT_EQ(out.str(), "123456789");

    out.str("");
    out.clear();
    out << BigInt("-123456789");
    EXPECT_EQ(out.str(), "-123456789");
}

TEST(BigInt_IO, Output_Normalization)
{
    std::ostringstream out;

    out << BigInt("0000");
    EXPECT_EQ(out.str(), "0");

    out.str("");
    out.clear();
    out << BigInt("000123");
    EXPECT_EQ(out.str(), "123");

    out.str("");
    out.clear();
    out << BigInt("-000123");
    EXPECT_EQ(out.str(), "-123");
}

TEST(BigInt_IO, Input_Basic_Values)
{
    std::istringstream in("123");
    BigInt value(0);
    in >> value;
    EXPECT_TRUE(value == BigInt("123"));

    std::istringstream in2("-42");
    BigInt value2(0);
    in2 >> value2;
    EXPECT_TRUE(value2 == BigInt("-42"));

    std::istringstream in3("000987");
    BigInt value3(0);
    in3 >> value3;
    EXPECT_TRUE(value3 == BigInt("987"));

    std::istringstream in4("-000987");
    BigInt value4(0);
    in4 >> value4;
    EXPECT_TRUE(value4 == BigInt("-987"));
}

TEST(BigInt_IO, Input_Large_Values)
{
    std::istringstream in("98765432101234567890");
    BigInt value(0);
    in >> value;
    EXPECT_TRUE(value == BigInt("98765432101234567890"));

    std::istringstream in2("-98765432101234567890");
    BigInt value2(0);
    in2 >> value2;
    EXPECT_TRUE(value2 == BigInt("-98765432101234567890"));
}

TEST(BigInt_IO, Input_Whitespace)
{
    std::istringstream in("   123   -456   789");
    BigInt a(0), b(0), c(0);

    in >> a;
    in >> b;
    in >> c;

    EXPECT_TRUE(a == BigInt("123"));
    EXPECT_TRUE(b == BigInt("-456"));
    EXPECT_TRUE(c == BigInt("789"));
}

TEST(BigInt_IO, Invalid_Input_Sets_Failbit_Without_Changing_Value)
{
    std::istringstream invalidInput("12x3");
    BigInt value("456");
    invalidInput >> value;
    EXPECT_TRUE(invalidInput.fail());
    EXPECT_TRUE(value == BigInt("456"));

    std::istringstream signOnlyInput("-");
    signOnlyInput >> value;
    EXPECT_TRUE(signOnlyInput.fail());
    EXPECT_TRUE(value == BigInt("456"));

    std::istringstream emptyInput;
    BigInt emptyValue("789");
    emptyInput >> emptyValue;
    EXPECT_TRUE(emptyInput.fail());
    EXPECT_TRUE(emptyValue == BigInt("789"));
}

TEST(BigInt_IO, Round_Trip_Consistency)
{
    const BigInt original("12345678901234567890");
    std::ostringstream out;
    out << original;

    std::istringstream in(out.str());
    BigInt copy(0);
    in >> copy;
    EXPECT_TRUE(copy == original);

    const BigInt negativeOriginal("-12345678901234567890");
    std::ostringstream negOut;
    negOut << negativeOriginal;

    std::istringstream negIn(negOut.str());
    BigInt negCopy(0);
    negIn >> negCopy;
    EXPECT_TRUE(negCopy == negativeOriginal);
}

TEST(BigInt_IO, Differential_Boost_Multiprecision)
{
    const std::string values[] = {
        "0",
        "-0",
        "000123",
        "-000123",
        "123456789012345678901234567890",
        "-987654321098765432109876543210"};

    for (const std::string &value : values)
    {
        const cpp_int boostValue = parseDecimal(value);
        std::ostringstream boostOutput;
        boostOutput << boostValue;

        std::ostringstream bigIntOutput;
        bigIntOutput << BigInt(value);

        SCOPED_TRACE("value: " + value);
        EXPECT_EQ(bigIntOutput.str(), boostOutput.str());

        std::istringstream bigIntInput(bigIntOutput.str());
        BigInt parsed(0);
        bigIntInput >> parsed;
        EXPECT_EQ(toString(parsed), boostOutput.str());
    }
}
