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
TEST_F(MeetingTest, ValidMeetingIsValid) {
    auto date = createValidDate();
    Meeting m("Team Meeting", "M001", "Room1", date, 5);
    EXPECT_TRUE(m.isValid());

}

// lege label
TEST_F(MeetingTest, EmptyLabel) {
    auto date = createValidDate();

    EXPECT_DEATH(
        Meeting("", "M001", "Room1", date, 5),
        ".*"
    );
}

// lege id
TEST_F(MeetingTest, EmptyID) {
    auto date = createValidDate();

    EXPECT_DEATH(
        Meeting("Label", "   ", "Room1", date, 5),
        ".*"
    );
}
// lege roomID
TEST_F(MeetingTest, EmptyRoomID) {
    auto date = createValidDate();

    EXPECT_DEATH(
        Meeting("Label", "M001", "  ", date, 5),
        ".*"
    );
}
//getter tests

TEST_F(MeetingTest , GetterTests) {
    auto date = createValidDate();
    auto date2 = std::chrono::year_month_day(std::chrono::year(2025) , std::chrono::month(16) , std::chrono::day(16));
    Meeting m = Meeting("Label", "ID" , "roomID" , date , 2);
    EXPECT_EQ(m.getParticipationCount() , 2) ;
    EXPECT_NE(m.getParticipationCount() , 3) ;
    EXPECT_EQ(m.getLabel() , "Label") ;
    EXPECT_NE(m.getLabel() , "notalable") ;
    EXPECT_EQ(m.getRoomId() , "roomID") ;
    EXPECT_NE(m.getRoomId() , "notaroomID") ;
    EXPECT_EQ(m.getIdentifier() , "ID") ;
    EXPECT_NE(m.getIdentifier() , "notanID") ;
    EXPECT_EQ(m.getDate() , date) ;
    EXPECT_NE(m.getDate() , date2 );
}





// very long label
TEST_F(MeetingTest, VeryLongLabelStillValid) {
    std::string longLabel(1000, 'A');
    std::string longRoomId(1000, 'A');
    std::string longId(1000, 'A');

    Meeting m(longLabel, longId, longRoomId, createValidDate(), 5);
    EXPECT_EQ(m.getLabel(), longLabel);
    EXPECT_EQ(m.getRoomId(), longRoomId);
    EXPECT_EQ(m.getIdentifier(), longId);
}

