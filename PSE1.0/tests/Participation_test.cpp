#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"
#include "../Participation.h"

#include <chrono>
#include <string>

class ParticipationTest: public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// happy day

TEST_F(ParticipationTest, ValidParticipationIsValid) {
    Participation p("M001", "JohnDoe");
    EXPECT_TRUE(p.isValid());
}

// meetingId

TEST_F(ParticipationTest, EmptyMeetingId) {
    EXPECT_DEATH(Participation("", "JohnDoe"), ".*");
}

TEST_F(ParticipationTest, WhitespaceOnlyMeetingId) {
    EXPECT_DEATH(Participation("   ", "JohnDoe"), ".*");
}

TEST_F(ParticipationTest, SingleCharMeetingId) {
    Participation p("X", "JohnDoe");
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongMeetingId) {
    std::string longMeetingId(1000, 'A');
    Participation p(longMeetingId, "JohnDoe");
    EXPECT_EQ(p.getMeetingId(), longMeetingId);
}

// userName

TEST_F(ParticipationTest, EmptyUserName) {
    EXPECT_DEATH(Participation("M001", ""), ".*");
}

TEST_F(ParticipationTest, WhitespaceOnlyUserName) {
    EXPECT_DEATH(Participation("M001", "   "), ".*");
}

TEST_F(ParticipationTest, SingleCharUserName) {
    Participation p("M001", "A");
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongUserName) {
    std::string longUserName(1000, 'B');
    Participation p("M001", longUserName);
    EXPECT_EQ(p.getUserName(), longUserName);
}

// getters

TEST_F(ParticipationTest, GetterTests) {
    Participation p("M001", "JohnDoe");
    EXPECT_EQ(p.getMeetingId(), "M001");
    EXPECT_NE(p.getMeetingId(), "notanID");
    EXPECT_EQ(p.getUserName(), "JohnDoe");
    EXPECT_NE(p.getUserName(), "notauser");
}