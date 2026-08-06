#include <gtest/gtest.h>
#include "../../Code/XMLReader.h"
#include <chrono>

class XMLReaderUnitTest : public ::testing::Test {
protected:
    void SetUp() override {
        // voorlopig niets nodig (geen state)
    }

    void TearDown() override {
        // cleanup indien later nodig
    }
};

// Tests: ParseDateBasic, ParseDateDifferentDate, ParseDateSingleDigits
TEST_F(XMLReaderUnitTest, ParseDateVariousDates) {
    const std::vector<std::tuple<std::string, int, unsigned, unsigned>> cases = {
        {"2026-07-10", 2026, 7,  10},
        {"2001-12-31", 2001, 12, 31},
        {"2020-1-5",   2020, 1,  5 }
    };

    int counter = 1;
    for (const auto& [input, year, month, day] : cases) {
        auto d = XMLReader::parseDate(input);
        EXPECT_EQ(int(d.year()),      year)  << "Case " << counter << ": year mismatch";
        EXPECT_EQ(unsigned(d.month()), month) << "Case " << counter << ": month mismatch";
        EXPECT_EQ(unsigned(d.day()),   day)   << "Case " << counter << ": day mismatch";
        counter++;
    }
    EXPECT_EQ(counter - 1, 3);
}

TEST_F(XMLReaderUnitTest, ParseDateInvalidInputDoesNotCrash) {
    std::chrono::year_month_day result = XMLReader::parseDate("invalid");
    EXPECT_FALSE(result.ok());
}