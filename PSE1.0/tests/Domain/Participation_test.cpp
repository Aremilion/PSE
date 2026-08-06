#include <gtest/gtest.h>
#include "../../Code/Participation.h"
#include "../../Code/HelperFunctie.h"

#include <string>

class ParticipationTest : public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

TEST_F(ParticipationTest, ValidParticipationIsValid) {
    Participation p("M001", "JohnDoe", ParticipationType::Internal);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, EmptyMeetingId) {
    EXPECT_DEATH(Participation("", "JohnDoe", ParticipationType::Internal), "All data for participation object should be valid\\.");
}


TEST_F(ParticipationTest, TabMeetingIdDies) {
    EXPECT_DEATH(Participation("\t", "JohnDoe", ParticipationType::Internal), "All data for participation object should be valid\\.");
}

TEST_F(ParticipationTest, NewlineMeetingIdDies) {
    EXPECT_DEATH(Participation("\n", "JohnDoe", ParticipationType::Internal), "All data for participation object should be valid\\.");
}

TEST_F(ParticipationTest, SingleCharMeetingId) {
    Participation p("X", "JohnDoe", ParticipationType::Internal);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongMeetingId) {
    std::string longMeetingId(1000, 'A');
    Participation p(longMeetingId, "JohnDoe", ParticipationType::Internal);
    EXPECT_EQ(p.getMeetingId(), longMeetingId);
}

TEST_F(ParticipationTest, EmptyUserName) {
    EXPECT_DEATH(Participation("M001", "", ParticipationType::Internal), "All data for participation object should be valid\\.");
}

TEST_F(ParticipationTest, TabUserNameDies) {
    EXPECT_DEATH(Participation("M001", "\t", ParticipationType::Internal), "All data for participation object should be valid\\.");
}

TEST_F(ParticipationTest, NewlineUserNameDies) {
    EXPECT_DEATH(Participation("M001", "\n", ParticipationType::Internal), "All data for participation object should be valid\\.");
}

TEST_F(ParticipationTest, SingleCharUserName) {
    Participation p("M001", "A", ParticipationType::Internal);
    EXPECT_TRUE(p.isValid());
}

TEST_F(ParticipationTest, VeryLongUserName) {
    std::string longUserName(1000, 'B');
    Participation p("M001", longUserName, ParticipationType::Internal);
    EXPECT_EQ(p.getUserName(), longUserName);
}

TEST_F(ParticipationTest, DefaultConstructorDies) {
    EXPECT_DEATH(Participation p;, "Participation default constructor was called without being followed by valid data; this is never expected in production and is treated as a contract violation\\.");
}

TEST_F(ParticipationTest, GetMeetingId) {
    Participation p("M001", "JohnDoe", ParticipationType::Internal);
    EXPECT_EQ(p.getMeetingId(), "M001");
}

TEST_F(ParticipationTest, GetUserName) {
    Participation p("M001", "JohnDoe", ParticipationType::Internal);
    EXPECT_EQ(p.getUserName(), "JohnDoe");
}

TEST_F(ParticipationTest, GetIsExternalFalse) {
    Participation p("M001", "JohnDoe", ParticipationType::Internal);
    EXPECT_FALSE(p.getIsExternal());
}

TEST_F(ParticipationTest, ExternalParticipant) {
    Participation p("M005", "Alice", ParticipationType::External);
    EXPECT_TRUE(p.isValid());
    EXPECT_TRUE(p.getIsExternal());
}

TEST_F(ParticipationTest, InternalParticipant) {
    Participation p("M006", "Bob", ParticipationType::Internal);
    EXPECT_TRUE(p.isValid());
    EXPECT_FALSE(p.getIsExternal());
}

TEST_F(ParticipationTest, ExternalFlagIndependentOfOtherFields) {
    Participation pInt("M007", "Charlie", ParticipationType::Internal);
    Participation pExt("M007", "Charlie", ParticipationType::External);
    EXPECT_FALSE(pInt.getIsExternal());
    EXPECT_TRUE(pExt.getIsExternal());
}

TEST_F(ParticipationTest, ExternalWithLongUserName) {
    std::string longUserName(1000, 'X');
    Participation p("M007", longUserName, ParticipationType::External);
    EXPECT_TRUE(p.isValid());
    EXPECT_EQ(p.getUserName(), longUserName);
    EXPECT_TRUE(p.getIsExternal());
}