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
    Participation p("M001", "JohnDoe", false);
    EXPECT_TRUE(p.isValid());
}

// meetingId

TEST_F(ParticipationTest, EmptyMeetingId) {
    EXPECT_DEATH(Participation("", "JohnDoe", false), ".*");
}

TEST_F(ParticipationTest, WhitespaceOnlyMeetingId) {
    EXPECT_DEATH(Participation("   ", "JohnDoe", false), ".*");
}

TEST_F(ParticipationTest, SingleCharMeetingId) {
    Participation p("X", "JohnDoe", false);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongMeetingId) {
    std::string longMeetingId(1000, 'A');
    Participation p(longMeetingId, "JohnDoe", false);
    EXPECT_EQ(p.getMeetingId(), longMeetingId);
}

// userName

TEST_F(ParticipationTest, EmptyUserName) {
    EXPECT_DEATH(Participation("M001", "", false), ".*");
}

TEST_F(ParticipationTest, WhitespaceOnlyUserName) {
    EXPECT_DEATH(Participation("M001", "   ", false), ".*");
}

TEST_F(ParticipationTest, SingleCharUserName) {
    Participation p("M001", "A", false);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongUserName) {
    std::string longUserName(1000, 'B');
    Participation p("M001", longUserName, false);
    EXPECT_EQ(p.getUserName(), longUserName);
}

// getters

TEST_F(ParticipationTest, GetterTests) {
    Participation p("M001", "JohnDoe", false);
    EXPECT_EQ(p.getMeetingId(), "M001");
    EXPECT_NE(p.getMeetingId(), "notanID");
    EXPECT_EQ(p.getUserName(), "JohnDoe");
    EXPECT_NE(p.getUserName(), "notauser");
    EXPECT_EQ(p.getIsExternal(), false);
}

//externals

TEST_F(ParticipationTest, ExternalParticipant) {
    Participation p("M005", "Alice", true);
    EXPECT_TRUE(p.isValid());
    EXPECT_TRUE(p.getIsExternal());
}

TEST_F(ParticipationTest, InternalParticipant) {
    Participation p("M006", "Bob", false);
    EXPECT_TRUE(p.isValid());
    EXPECT_FALSE(p.getIsExternal());
}

TEST_F(ParticipationTest, ExternalWithLongUserName) {
    std::string longUserName(1000, 'X');
    Participation p("M007", longUserName, true);
    EXPECT_TRUE(p.isValid());
    EXPECT_EQ(p.getUserName(), longUserName);
    EXPECT_TRUE(p.getIsExternal());
}