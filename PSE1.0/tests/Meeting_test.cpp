#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"

#include <chrono>
#include <string>
/*
static std::chrono::year_month_day createValidDate() {
    auto m= std::chrono::year_month_day{
        std::chrono::year{2025},
        std::chrono::month{5},
        std::chrono::day{20}
    };
}

class MeetingTest: public ::testing::Test {
protected:
    // You should make the members protected s.t. they can be
    // accessed from sub-classes.

    // virtual void SetUp() will be called before each test is run.  You
    // should define it if you need to initialize the variables.
    // Otherwise, this can be skipped.
    virtual void SetUp() {
    }

    // virtual void TearDown() will be called after each test is run.
    // You should define it if there is cleanup work to do.  Otherwise,
    // you don't have to provide it.
    virtual void TearDown() {
    }
};

// happy day
TEST(MeetingTests, ValidMeetingIsValid) {
    Meeting m("Team Meeting", "M001", "Room1",);
    EXPECT_EQ(m.getDate(), )

}

// lege label
TEST(MeetingTests, EmptyLabelInvalid) {
    Meeting m("", "M001", "Room1", createValidDate());

    ENSURE(!m.isValid(), "Empty label should be invalid");
}

// lege id
TEST(MeetingTests, EmptyIdentifierInvalid) {
    Meeting m("Label", "", "Room1", createValidDate());

    ENSURE(!m.isValid(), "Empty identifier should be invalid");
}

// lege roomID
TEST(MeetingTests, EmptyRoomIdInvalid) {
    Meeting m("Label", "M001", "", createValidDate());

    ENSURE(!m.isValid(), "Empty roomId should be invalid");
}

// invalid date
TEST(MeetingTests, InvalidDateIsInvalid) {
    std::chrono::year_month_day invalidDate{
        std::chrono::year{2025},
        std::chrono::month{2},
        std::chrono::day{30}
    };

    Meeting m("Label", "M001", "Room1", invalidDate);

    ENSURE(!m.isValid(), "Invalid calendar date should be invalid");
}

// leap year date
TEST(MeetingTests, LeapYearDateValid) {
    std::chrono::year_month_day leapDate{
        std::chrono::year{2024},
        std::chrono::month{2},
        std::chrono::day{29}
    };

    Meeting m("Leap Meeting", "M002", "Room1", leapDate);

    ENSURE(m.isValid(), "Leap day (29/02/2024) should be valid");
}

// getter test
TEST(MeetingTests, GettersReturnCorrectValues) {
    auto date = createValidDate();
    Meeting m("Team Meeting", "M001", "Room1", date);

    REQUIRE(m.isValid(), "Precondition: meeting must be valid before checking getters");

    ENSURE(m.getLabel() == "Team Meeting", "getLabel should return the label passed in the constructor");
    ENSURE(m.getIdentifier() == "M001", "getIdentifier should return the identifier passed in the constructor");
    ENSURE(m.getRoomId() == "Room1", "getRoomId should return the roomId passed in the constructor");
}

// label is not empty but only whitespace
TEST(MeetingTests, WhitespaceLabelInvalid) {
    Meeting m("   ", "M001", "Room1", createValidDate());

    ENSURE(!m.isValid(), "Whitespace-only label should be invalid");
}

// ID is not empty but only whitespace
TEST(MeetingTests, WhitespaceIDInvalid) {
    Meeting m("Team Meeting", "    ", "Room1", createValidDate());

    ENSURE(!m.isValid(), "Whitespace-only identifier should be invalid");
}

// roomID is not empty but only whitespace
TEST(MeetingTests, WhitespaceRoomIDInvalid) {
    Meeting m("Team Meeting", "M001", "   ", createValidDate());

    ENSURE(!m.isValid(), "Whitespace-only roomId should be invalid");
}

// very long label
TEST(MeetingTests, VeryLongLabelStillValid) {
    std::string longLabel(1000, 'A');
    Meeting m(longLabel, "M001", "Room1", createValidDate());

    ENSURE(m.isValid(), "Very long (but non-empty) label should still be valid");
}

*/