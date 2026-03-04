#include <gtest/gtest.h>
#include "../Meeting.h"
#include <chrono>


std::chrono::year_month_day createValidDate() {
    return std::chrono::year_month_day{
        std::chrono::year{2025},
        std::chrono::month{5},
        std::chrono::day{20}
    };
}
//happy day
TEST(MeetingTests, ValidMeetingIsValid) {
    Meeting m(
        "Team Meeting",
        "M001",
        "Room1",
        createValidDate()
    );
    EXPECT_TRUE(m.isValid());
}
//lege label
TEST(MeetingTests, EmptyLabelInvalid) {

    Meeting m(
        "",
        "M001",
        "Room1",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}
//lege id
TEST(MeetingTests, EmptyIdentifierInvalid) {

    Meeting m(
        "Label",
        "",
        "Room1",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}
//lege roomID
TEST(MeetingTests, EmptyRoomIdInvalid) {

    Meeting m(
        "Label",
        "M001",
        "",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}

TEST(MeetingTests, InvalidDateIsInvalid) {

    std::chrono::year_month_day invalidDate{
        std::chrono::year{2025},
        std::chrono::month{2},
        std::chrono::day{30}
    };
//invalid date
    Meeting m(
        "Label",
        "M001",
        "Room1",
        invalidDate
    );

    EXPECT_FALSE(m.isValid());
}

// leap year date
TEST(MeetingTests, LeapYearDateValid) {

    std::chrono::year_month_day leapDate{
        std::chrono::year{2024},
        std::chrono::month{2},
        std::chrono::day{29}
    };

    Meeting m(
        "Leap Meeting",
        "M002",
        "Room1",
        leapDate
    );

    EXPECT_TRUE(m.isValid());
}

//getter test
TEST(MeetingTests, GettersReturnCorrectValues) {

    auto date = createValidDate();

    Meeting m(
        "Team Meeting",
        "M001",
        "Room1",
        date
    );

    EXPECT_EQ(m.getLabel(), "Team Meeting");
    EXPECT_EQ(m.getIdentifier(), "M001");
    EXPECT_EQ(m.getRoomId(), "Room1");
}
//label is not empty but only whitespace
TEST(MeetingTests, WhitespaceLabelInvalid) {

    Meeting m(
        "   ",
        "M001",
        "Room1",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}

//ID is not empty but only whitespace
TEST(MeetingTests, WhitespaceIDInvalid) {

    Meeting m(
        "Team Meeting",
        "    ",
        "Room1",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}

//ID is not empty but only whitespace
TEST(MeetingTests, WhitespaceRoomIDInvalid) {

    Meeting m(
        "Team Meeting",
        "M001",
        "   ",
        createValidDate()
    );

    EXPECT_FALSE(m.isValid());
}

// very long label
TEST(MeetingTests, VeryLongLabelStillValid) {

    string longLabel(1000, 'A');

    Meeting m(
        longLabel,
        "M001",
        "Room1",
        createValidDate()
    );

    EXPECT_TRUE(m.isValid());
}