#include "gtest/gtest.h"
#include "../Helperfunctie.h"
#include "../Participation.h"
#include "../Meeting.h"
#include "../Room.h"
#include "../SystemData.h"
#include "../XMLReader.h"

class HelperFunctieTest: public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// isWhitespaceOnly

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

TEST_F(HelperFunctieTest, IsWhitespaceOnlyMixedWhitespace) {
    EXPECT_TRUE(isWhitespaceOnly(" \t\n "));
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

// createValidDate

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
    EXPECT_NO_FATAL_FAILURE(Meeting("Label", "M001", "Room1", createValidDate(), 1 , false, false));
}

// createInvalidDate

TEST_F(HelperFunctieTest, CreateInvalidDateHasOutOfRangeField) {
    auto d = createInvalidDate();
    EXPECT_FALSE(d.ok());
}

TEST_F(HelperFunctieTest, CreateInvalidDateCrashesInMeeting) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createInvalidDate(), 1,  false, false), ".*");
}