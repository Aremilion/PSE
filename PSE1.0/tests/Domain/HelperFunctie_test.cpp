#include <gtest/gtest.h>
#include "../../Code/HelperFunctie.h"
#include "../../Code/Meeting.h"
#include "../../Code/PhysicalMeeting.h"
#include "../../Code/Room.h"

class HelperFunctieTest : public ::testing::Test {
protected:
    HelperFunctie hf ;
    Room* room = nullptr;
    Campus c = Campus("zever" , "zever") ;
    Building b = Building("zever" , "zever" , &c) ;

    void SetUp() override {
        room = new Room("Room1", "R001", 10, &b, &c);
    }

    void TearDown() override {
        delete room;
    }
};

TEST_F(HelperFunctieTest, IsWhitespaceOnlyEmptyString) {
    EXPECT_TRUE(hf.isWhitespaceOnly(""));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleSpace) {
    EXPECT_TRUE(hf.isWhitespaceOnly(" "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMultipleSpaces) {
    EXPECT_TRUE(hf.isWhitespaceOnly("     "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleTab) {
    EXPECT_TRUE(hf.isWhitespaceOnly("\t"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleNewline) {
    EXPECT_TRUE(hf.isWhitespaceOnly("\n"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleCarriageReturn) {
    EXPECT_TRUE(hf.isWhitespaceOnly("\r"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMixedWhitespace) {
    EXPECT_TRUE(hf.isWhitespaceOnly(" \t\n "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMixedWithCarriageReturn) {
    EXPECT_TRUE(hf.isWhitespaceOnly(" \r\n\t"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleChar) {
    EXPECT_FALSE(hf.isWhitespaceOnly("a"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyLeadingSpaceThenText) {
    EXPECT_FALSE(hf.isWhitespaceOnly(" test"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyTextThenTrailingSpace) {
    EXPECT_FALSE(hf.isWhitespaceOnly("test "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyTextWithInternalSpaces) {
    EXPECT_FALSE(hf.isWhitespaceOnly("test spatie test"));
}

TEST_F(HelperFunctieTest, CreateValidDateIsOk) {
    EXPECT_TRUE(hf.createValidDate().ok());
}

TEST_F(HelperFunctieTest, CreateValidDateMonthInRange) {
    auto d = hf.createValidDate();
    EXPECT_TRUE((unsigned)d.month() >= 1 && (unsigned)d.month() <= 12);
}

TEST_F(HelperFunctieTest, CreateValidDateDayInRange) {
    auto d = hf.createValidDate();
    EXPECT_TRUE((unsigned)d.day() >= 1 && (unsigned)d.day() <= 31);
}

TEST_F(HelperFunctieTest, CreateValidDateUsableInMeeting) {
    EXPECT_NO_FATAL_FAILURE(PhysicalMeeting("Label", "M001", room, hf.createValidDate()));
}

TEST_F(HelperFunctieTest, CreateInvalidDateHasOutOfRangeField) {
    auto d = hf.createInvalidDate();
    EXPECT_FALSE(d.ok());
}

TEST_F(HelperFunctieTest, CreateInvalidDateCrashesInMeeting) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", room, hf.createInvalidDate()), "Meeting must be valid after construction");
}

TEST_F(HelperFunctieTest, CreateDateValidReturnsOk) {
    EXPECT_TRUE(hf.createDate(2025, 6, 15).ok());
}

TEST_F(HelperFunctieTest, CreateDateCorrectYear) {
    EXPECT_EQ((int)hf.createDate(2025, 6, 15).year(), 2025);
}

TEST_F(HelperFunctieTest, CreateDateCorrectMonth) {
    EXPECT_EQ((unsigned)hf.createDate(2025, 6, 15).month(), 6u);
}

TEST_F(HelperFunctieTest, CreateDateCorrectDay) {
    EXPECT_EQ((unsigned)hf.createDate(2025, 6, 15).day(), 15u);
}

TEST_F(HelperFunctieTest, CreateDateFirstDayOfYear) {
    EXPECT_TRUE(hf.createDate(2025, 1, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateLastDayOfYear) {
    EXPECT_TRUE(hf.createDate(2025, 12, 31).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb28NonLeapIsOk) {
    EXPECT_TRUE(hf.createDate(2025, 2, 28).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb29NonLeapIsNotOk) {
    EXPECT_FALSE(hf.createDate(2025, 2, 29).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb29LeapIsOk) {
    EXPECT_TRUE(hf.createDate(2024, 2, 29).ok());
}

TEST_F(HelperFunctieTest, CreateDateMonthZeroIsNotOk) {
    EXPECT_FALSE(hf.createDate(2025, 0, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateMonthThirteenIsNotOk) {
    EXPECT_FALSE(hf.createDate(2025, 13, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateDayZeroIsNotOk) {
    EXPECT_FALSE(hf.createDate(2025, 1, 0).ok());
}

TEST_F(HelperFunctieTest, CreateDateDayThirtyTwoIsNotOk) {
    EXPECT_FALSE(hf.createDate(2025, 1, 32).ok());
}

TEST_F(HelperFunctieTest, TrimEmptyString) {
    EXPECT_EQ(hf.trim(""), "");
}

TEST_F(HelperFunctieTest, TrimNoWhitespace) {
    EXPECT_EQ(hf.trim("hello"), "hello");
}

TEST_F(HelperFunctieTest, TrimLeadingSpace) {
    EXPECT_EQ(hf.trim("  hello"), "hello");
}

TEST_F(HelperFunctieTest, TrimTrailingSpace) {
    EXPECT_EQ(hf.trim("hello  "), "hello");
}

TEST_F(HelperFunctieTest, TrimBothSides) {
    EXPECT_EQ(hf.trim("  hello world  "), "hello world");
}

TEST_F(HelperFunctieTest, TrimTab) {
    EXPECT_EQ(hf.trim("\thello\t"), "hello");
}

TEST_F(HelperFunctieTest, TrimNewline) {
    EXPECT_EQ(hf.trim("\nhello\n"), "hello");
}

TEST_F(HelperFunctieTest, TrimMixedWhitespace) {
    EXPECT_EQ(hf.trim(" \t\n hello \r\n\t "), "hello");
}

TEST_F(HelperFunctieTest, TrimWhitespaceOnlyReturnsEmpty) {
    EXPECT_EQ(hf.trim("   "), "");
}

TEST_F(HelperFunctieTest, TrimInternalSpacesPreserved) {
    EXPECT_EQ(hf.trim("  hello  world  "), "hello  world");
}

TEST_F(HelperFunctieTest, YmdToDmySingleDigitMonth) {
    auto d = hf.createDate(2025, 5, 8);
    EXPECT_EQ(hf.ymd_to_dmy(d), "08/05/2025");
}

TEST_F(HelperFunctieTest, YmdToDmyDoubleDigitMonth) {
    auto d = hf.createDate(2025, 12, 25);
    EXPECT_EQ(hf.ymd_to_dmy(d), "25/12/2025");
}

TEST_F(HelperFunctieTest, YmdToDmyFormatting) {
    auto d = hf.createDate(2024, 1, 1);
    EXPECT_EQ(hf.ymd_to_dmy(d), "01/01/2024");
}

TEST_F(HelperFunctieTest, YmdToDmyLeadingZeros) {
    auto d = hf.createDate(2025, 3, 7);
    EXPECT_EQ(hf.ymd_to_dmy(d), "07/03/2025");
}