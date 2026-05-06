#include <gtest/gtest.h>
#include "../../Participation.h"
#include "../../HelperFunctie.h"

#include <string>

class ParticipationTest : public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

TEST_F(ParticipationTest, ValidParticipationIsValid) {
    Participation p("M001", "JohnDoe", false);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, EmptyMeetingId) {
    EXPECT_DEATH(Participation("", "JohnDoe", false), ".*");
}


TEST_F(ParticipationTest, TabMeetingIdDies) {
    EXPECT_DEATH(Participation("\t", "JohnDoe", false), ".*");
}

TEST_F(ParticipationTest, NewlineMeetingIdDies) {
    EXPECT_DEATH(Participation("\n", "JohnDoe", false), ".*");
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

TEST_F(ParticipationTest, EmptyUserName) {
    EXPECT_DEATH(Participation("M001", "", false), ".*");
}

TEST_F(ParticipationTest, TabUserNameDies) {
    EXPECT_DEATH(Participation("M001", "\t", false), ".*");
}

TEST_F(ParticipationTest, NewlineUserNameDies) {
    EXPECT_DEATH(Participation("M001", "\n", false), ".*");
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

TEST_F(ParticipationTest, DefaultConstructorProducesInvalidObject) {
    Participation p;
    EXPECT_FALSE(p.isValid());
}

TEST_F(ParticipationTest, GetMeetingId) {
    Participation p("M001", "JohnDoe", false);
    EXPECT_EQ(p.getMeetingId(), "M001");
}

TEST_F(ParticipationTest, GetUserName) {
    Participation p("M001", "JohnDoe", false);
    EXPECT_EQ(p.getUserName(), "JohnDoe");
}

TEST_F(ParticipationTest, GetIsExternalFalse) {
    Participation p("M001", "JohnDoe", false);
    EXPECT_FALSE(p.getIsExternal());
}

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

TEST_F(ParticipationTest, ExternalFlagIndependentOfOtherFields) {
    Participation pInt("M007", "Charlie", false);
    Participation pExt("M007", "Charlie", true);
    EXPECT_FALSE(pInt.getIsExternal());
    EXPECT_TRUE(pExt.getIsExternal());
}

TEST_F(ParticipationTest, ExternalWithLongUserName) {
    std::string longUserName(1000, 'X');
    Participation p("M007", longUserName, true);
    EXPECT_TRUE(p.isValid());
    EXPECT_EQ(p.getUserName(), longUserName);
    EXPECT_TRUE(p.getIsExternal());
}