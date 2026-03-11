//
// Created by jules on 5/03/2026.
//
#include "gtest/gtest.h"
#include "../Helperfunctie.h"
#include "../Participation.h"
#include "../Meeting.h"
#include "../Room.h"
#include "../SystemData.h"
#include "../XMLReader.h"



class HelperFunctieTest: public ::testing::Test {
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

//hier komen alle iswhitespaceonly tests
//ga van elke klasse alle dingen uit de constructor af
//test of ze iswhitespaceonly zijn


/*
-----------------------------------
meeting
-----------------------------------
 */
TEST_F(HelperFunctieTest, MeetingLabel) {
    Meeting m = Meeting(" " , "ID", "ROOMID", createValidDate(), 5);
    EXPECT_TRUE(isWhitespaceOnly(m.getLabel()));
    EXPECT_FALSE(isWhitespaceOnly(m.getIdentifier()));
    EXPECT_FALSE(isWhitespaceOnly(m.getRoomId()));
}
TEST_F(HelperFunctieTest, MeetingID) {
    Meeting m = Meeting("LABEL" , "  ", "ROOMID", createValidDate(), 5);
    EXPECT_TRUE(isWhitespaceOnly(m.getIdentifier()));
    EXPECT_FALSE(isWhitespaceOnly(m.getLabel()));
    EXPECT_FALSE(isWhitespaceOnly(m.getRoomId()));
    }
TEST_F(HelperFunctieTest, MeetingRoomID) {
    Meeting m = Meeting(" " , "ID", "ROOMID", createValidDate(), 5);
    EXPECT_TRUE(isWhitespaceOnly(m.getRoomId()));
    EXPECT_FALSE(isWhitespaceOnly(m.getIdentifier()));
    EXPECT_FALSE(isWhitespaceOnly(m.getLabel()));
}

/*
-----------------------------------
Participation
-----------------------------------
 */
TEST_F(HelperFunctieTest, ParticipationUsername) {
    Participation p = Participation("ID", "   ");
    EXPECT_TRUE(isWhitespaceOnly(p.getUserName()));
    EXPECT_FALSE(isWhitespaceOnly(p.getMeetingId()));
}

TEST_F(HelperFunctieTest, ParticipationMeetingId) {
    Participation p = Participation("ID", "   ");
    EXPECT_TRUE(isWhitespaceOnly(p.getMeetingId()));
    EXPECT_FALSE(isWhitespaceOnly(p.getUserName()));
}

/*
-----------------------------------
Room
-----------------------------------
 */

TEST_F(HelperFunctieTest, RoomName) {
    Room r = Room(" ", "ID",1);
    EXPECT_TRUE(isWhitespaceOnly(r.getName()));
    EXPECT_FALSE(isWhitespaceOnly(r.getIdentifier()));
}

TEST_F(HelperFunctieTest, RoomID) {
    Room r = Room("NAME", "  \n", 1);
    EXPECT_TRUE(isWhitespaceOnly((r.getIdentifier())));
    EXPECT_FALSE(isWhitespaceOnly(r.getName()));
}
/*
-----------------------------------
create (in)valid date test
-----------------------------------
 */
TEST_F(HelperFunctieTest, createValidDateTest) {
    auto d = createValidDate();
    EXPECT_TRUE(d.ok());
    EXPECT_FALSE(!d.ok());
}
TEST_F(HelperFunctieTest, createInvalidDateTest) {
    auto d = createInvalidDate();
    EXPECT_FALSE(d.ok());
    EXPECT_TRUE(!d.ok());
}