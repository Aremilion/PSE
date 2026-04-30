#include <gtest/gtest.h>
#include "../Helperfunctie.h"
#include "../Meeting.h"

class HelperFunctieTest : public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

TEST_F(HelperFunctieTest, IsWhitespaceOnlyEmptyString) {
    EXPECT_TRUE(isWhitespaceOnly(""));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleSpace) {
    EXPECT_TRUE(isWhitespaceOnly(" "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMultipleSpaces) {
    EXPECT_TRUE(isWhitespaceOnly("     "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleTab) {
    EXPECT_TRUE(isWhitespaceOnly("\t"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleNewline) {
    EXPECT_TRUE(isWhitespaceOnly("\n"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleCarriageReturn) {
    EXPECT_TRUE(isWhitespaceOnly("\r"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMixedWhitespace) {
    EXPECT_TRUE(isWhitespaceOnly(" \t\n "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMixedWithCarriageReturn) {
    EXPECT_TRUE(isWhitespaceOnly(" \r\n\t"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlySingleChar) {
    EXPECT_FALSE(isWhitespaceOnly("a"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyLeadingSpaceThenText) {
    EXPECT_FALSE(isWhitespaceOnly(" test"));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyTextThenTrailingSpace) {
    EXPECT_FALSE(isWhitespaceOnly("test "));
}

TEST_F(HelperFunctieTest, IsWhitespaceOnlyTextWithInternalSpaces) {
    EXPECT_FALSE(isWhitespaceOnly("test spatie test"));
}

TEST_F(HelperFunctieTest, CreateValidDateIsOk) {
    EXPECT_TRUE(createValidDate().ok());
}

TEST_F(HelperFunctieTest, CreateValidDateMonthInRange) {
    auto d = createValidDate();
    EXPECT_TRUE((unsigned)d.month() >= 1 && (unsigned)d.month() <= 12);
}

TEST_F(HelperFunctieTest, CreateValidDateDayInRange) {
    auto d = createValidDate();
    EXPECT_TRUE((unsigned)d.day() >= 1 && (unsigned)d.day() <= 31);
}

TEST_F(HelperFunctieTest, CreateValidDateUsableInMeeting) {
    EXPECT_NO_FATAL_FAILURE(Meeting("Label", "M001", "Room1", createValidDate(), 1, false, false));
}

TEST_F(HelperFunctieTest, CreateInvalidDateHasOutOfRangeField) {
    auto d = createInvalidDate();
    EXPECT_FALSE(d.ok());
}

TEST_F(HelperFunctieTest, CreateInvalidDateCrashesInMeeting) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createInvalidDate(), 1, false, false), ".*");
}

TEST_F(HelperFunctieTest, CreateDateValidReturnsOk) {
    EXPECT_TRUE(createDate(2025, 6, 15).ok());
}

TEST_F(HelperFunctieTest, CreateDateCorrectYear) {
    EXPECT_EQ((int)createDate(2025, 6, 15).year(), 2025);
}

TEST_F(HelperFunctieTest, CreateDateCorrectMonth) {
    EXPECT_EQ((unsigned)createDate(2025, 6, 15).month(), 6u);
}

TEST_F(HelperFunctieTest, CreateDateCorrectDay) {
    EXPECT_EQ((unsigned)createDate(2025, 6, 15).day(), 15u);
}

TEST_F(HelperFunctieTest, CreateDateFirstDayOfYear) {
    EXPECT_TRUE(createDate(2025, 1, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateLastDayOfYear) {
    EXPECT_TRUE(createDate(2025, 12, 31).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb28NonLeapIsOk) {
    EXPECT_TRUE(createDate(2025, 2, 28).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb29NonLeapIsNotOk) {
    EXPECT_FALSE(createDate(2025, 2, 29).ok());
}

TEST_F(HelperFunctieTest, CreateDateFeb29LeapIsOk) {
    EXPECT_TRUE(createDate(2024, 2, 29).ok());
}

TEST_F(HelperFunctieTest, CreateDateMonthZeroIsNotOk) {
    EXPECT_FALSE(createDate(2025, 0, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateMonthThirteenIsNotOk) {
    EXPECT_FALSE(createDate(2025, 13, 1).ok());
}

TEST_F(HelperFunctieTest, CreateDateDayZeroIsNotOk) {
    EXPECT_FALSE(createDate(2025, 1, 0).ok());
}

TEST_F(HelperFunctieTest, CreateDateDayThirtyTwoIsNotOk) {
    EXPECT_FALSE(createDate(2025, 1, 32).ok());
}