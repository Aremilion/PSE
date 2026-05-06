#include <gtest/gtest.h>
#include "../../XMLReader.h"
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

TEST_F(XMLReaderUnitTest, ParseDateBasic) {
    auto d = XMLReader::parseDate("2026-07-10");

    EXPECT_EQ(int(d.year()), 2026);
    EXPECT_EQ(unsigned(d.month()), 7);
    EXPECT_EQ(unsigned(d.day()), 10);
}

TEST_F(XMLReaderUnitTest, ParseDateDifferentDate) {
    auto d = XMLReader::parseDate("2001-12-31");

    EXPECT_EQ(int(d.year()), 2001);
    EXPECT_EQ(unsigned(d.month()), 12);
    EXPECT_EQ(unsigned(d.day()), 31);
}

TEST_F(XMLReaderUnitTest, ParseDateSingleDigits) {
    auto d = XMLReader::parseDate("2020-1-5");

    EXPECT_EQ(int(d.year()), 2020);
    EXPECT_EQ(unsigned(d.month()), 1);
    EXPECT_EQ(unsigned(d.day()), 5);
}

TEST_F(XMLReaderUnitTest, ParseDateInvalidInputDoesNotCrash) {
    auto d = XMLReader::parseDate("invalid");
    SUCCEED();
}