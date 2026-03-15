//
// Created by jules on 4/03/2026.
//

#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"
#include "../Participation.h"

#include <chrono>
#include <string>
class ParticipationTest: public ::testing::Test {
protected:
    virtual void SetUp() {
    }

    virtual void TearDown() {
    }
};

// happy day
TEST_F(ParticipationTest, ValidParticipationIsValid) {
    Participation p("M001", "JohnDoe");
    EXPECT_TRUE(p.isValid());
}

// lege meetingId
TEST_F(ParticipationTest, EmptyMeetingId) {
    EXPECT_DEATH(
        Participation("", "JohnDoe"),
        ".*"
    );
}


// lege userName
TEST_F(ParticipationTest, EmptyUserName) {
    EXPECT_DEATH(
        Participation("M001", ""),
        ".*"
    );
}


// getter tests
TEST_F(ParticipationTest, GetterTests) {
    Participation p("M001", "JohnDoe");
    EXPECT_EQ(p.getMeetingId(), "M001");
    EXPECT_NE(p.getMeetingId(), "notanID");
    EXPECT_EQ(p.getUserName(), "JohnDoe");
    EXPECT_NE(p.getUserName(), "notauser");
}

// very long strings still valid
TEST_F(ParticipationTest, VeryLongStringsStillValid) {
    std::string longMeetingId(1000, 'A');
    std::string longUserName(1000, 'B');

    Participation p(longMeetingId, longUserName);
    EXPECT_EQ(p.getMeetingId(), longMeetingId);
    EXPECT_EQ(p.getUserName(), longUserName);
}