#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <chrono>
#include <string>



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
    auto date = createValidDate();
    Meeting m("Team Meeting", "M001", "Room1", date, 5);
    EXPECT_EQ(m.getIdentifier(), "MOO1");
    EXPECT_EQ(m.getRoomId(), "Room1");
    EXPECT_EQ(m.getDate(), date);
    EXPECT_EQ(m.getLabel(), "Team Meeting");

}

// lege label
TEST(MeetingTests, EmptyLabel) {
    auto date = createValidDate();
    Meeting m("", "M001", "Room1", date, 5);
    EXPECT_EQ(m.getLabel(), "");
    EXPECT_NE(m.getLabel(), " ");

}

// lege id
TEST(MeetingTests, EmptyId) {
    auto date = createValidDate();
    Meeting m("Team Meeting", "", "Room1", date, 5);
    EXPECT_EQ(m.getIdentifier(), "");
    EXPECT_NE(m.getIdentifier(), " ");

}

// lege roomID
TEST(MeetingTests, EmptyRoomId) {
    auto date = createValidDate();
    Meeting m("Team Meeting", "M001", "", date, 5);
    EXPECT_EQ(m.getRoomId(), "");
    EXPECT_NE(m.getRoomId(), " ");


}


// invalid date
TEST(MeetingTests, InvalidDateIsInvalid) {

    auto d = createInvalidDate();

    Meeting m("Label", "M001", "Room1", d, 5);
    EXPECT_FALSE(d.ok());  //dit is eigenlijk al meer een contract test
}

// very long label
TEST(MeetingTests, VeryLongLabelStillValid) {
    std::string longLabel(1000, 'A');
    std::string longRoomId(1000, 'A');
    std::string longId(1000, 'A');

    Meeting m(longLabel, longId, longRoomId, createValidDate(), 5);
    EXPECT_EQ(m.getLabel(), longLabel);
    EXPECT_EQ(m.getRoomId(), longRoomId);
    EXPECT_EQ(m.getIdentifier(), longId);




}

