#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <chrono>
#include <string>

class MeetingTest : public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

TEST_F(MeetingTest, ValidMeetingIsValid) {
    Meeting m("Team Meeting", "M001", "Room1", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, EmptyLabel) {
    EXPECT_DEATH(Meeting("", "M001", "Room1", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, SingleCharLabel) {
    Meeting m("A", "M001", "Room1", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, VeryLongLabel) {
    std::string longLabel(1000, 'A');
    Meeting m(longLabel, "M001", "Room1", createValidDate(), 5, false, false);
    EXPECT_EQ(m.getLabel(), longLabel);
}

TEST_F(MeetingTest, EmptyID) {
    EXPECT_DEATH(Meeting("Label", "", "Room1", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, SingleCharID) {
    Meeting m("Label", "X", "Room1", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, VeryLongID) {
    std::string longId(1000, 'A');
    Meeting m("Label", longId, "Room1", createValidDate(), 5, false, false);
    EXPECT_EQ(m.getIdentifier(), longId);
}

TEST_F(MeetingTest, EmptyRoomID) {
    EXPECT_DEATH(Meeting("Label", "M001", "", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, SingleCharRoomID) {
    Meeting m("Label", "M001", "R", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, VeryLongRoomID) {
    std::string longRoomId(1000, 'A');
    Meeting m("Label", "M001", longRoomId, createValidDate(), 5, false, false);
    EXPECT_EQ(m.getRoomId(), longRoomId);
}

TEST_F(MeetingTest, ParticipationCountNegative) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createValidDate(), -1, false, false), ".*");
}

TEST_F(MeetingTest, ParticipationCountLargeNegative) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createValidDate(), -1000, false, false), ".*");
}

TEST_F(MeetingTest, ParticipationCountZeroIsValid) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 0, false, false);
    EXPECT_TRUE(m.isValid());
    EXPECT_EQ(m.getParticipationCount(), 0);
}

TEST_F(MeetingTest, ParticipationCountOne) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 1, false, false);
    EXPECT_EQ(m.getParticipationCount(), 1);
}

TEST_F(MeetingTest, ParticipationCountTypical) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 50, false, false);
    EXPECT_EQ(m.getParticipationCount(), 50);
}

TEST_F(MeetingTest, ParticipationCountLarge) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 1000, false, false);
    EXPECT_EQ(m.getParticipationCount(), 1000);
}

TEST_F(MeetingTest, SetParticipationCountUpdates) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 0, false, false);
    m.setParticipationCount(5);
    EXPECT_EQ(m.getParticipationCount(), 5);
}

TEST_F(MeetingTest, SetParticipationCountNegativeDies) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 0, false, false);
    EXPECT_DEATH(m.setParticipationCount(-1), ".*");
}

TEST_F(MeetingTest, ValidDate) {
    Meeting m("Label", "M001", "Room1", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, DateFirstDayOfYear) {
    Meeting m("Label", "M001", "Room1", createDate(2025, 1, 1), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, DateLastDayOfYear) {
    Meeting m("Label", "M001", "Room1", createDate(2025, 12, 31), 5, false, false);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, InvalidDateFeb29NonLeapDies) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createInvalidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, InvalidDateMonthTooHigh) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createDate(2025, 13, 1), 5, false, false), ".*");
}

TEST_F(MeetingTest, InvalidDateMonth16) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createDate(2025, 16, 16), 5, false, false), ".*");
}

TEST_F(MeetingTest, InvalidDateDayTooHigh) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createDate(2025, 1, 32), 5, false, false), ".*");
}

TEST_F(MeetingTest, InvalidDateDayZero) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createDate(2025, 1, 0), 5, false, false), ".*");
}

TEST_F(MeetingTest, GetLabel) {
    Meeting m("Label", "ID", "roomID", createValidDate(), 2, false, false);
    EXPECT_EQ(m.getLabel(), "Label");
}

TEST_F(MeetingTest, GetIdentifier) {
    Meeting m("Label", "ID", "roomID", createValidDate(), 2, false, false);
    EXPECT_EQ(m.getIdentifier(), "ID");
}

TEST_F(MeetingTest, GetRoomId) {
    Meeting m("Label", "ID", "roomID", createValidDate(), 2, false, false);
    EXPECT_EQ(m.getRoomId(), "roomID");
}

TEST_F(MeetingTest, GetParticipationCount) {
    Meeting m("Label", "ID", "roomID", createValidDate(), 2, false, false);
    EXPECT_EQ(m.getParticipationCount(), 2);
}

TEST_F(MeetingTest, GetDate) {
    auto date = createValidDate();
    Meeting m("Label", "ID", "roomID", date, 2, false, false);
    EXPECT_EQ(m.getDate(), date);
    EXPECT_NE(m.getDate(), createDate(2025, 6, 20));
}

TEST_F(MeetingTest, AllowsExternalsTrue) {
    Meeting m("Team Meeting", "M002", "Room2", createValidDate(), 5, true, false);
    EXPECT_TRUE(m.isValid());
    EXPECT_TRUE(m.getAllowsExternals());
}

TEST_F(MeetingTest, AllowsExternalsFalse) {
    Meeting m("Team Meeting", "M003", "Room3", createValidDate(), 5, false, false);
    EXPECT_TRUE(m.isValid());
    EXPECT_FALSE(m.getAllowsExternals());
}

TEST_F(MeetingTest, ParticipationCountWithExternals) {
    Meeting m("Meeting Ext", "M004", "Room4", createValidDate(), 0, true, false);
    EXPECT_EQ(m.getParticipationCount(), 0);
    m.setParticipationCount(3);
    EXPECT_EQ(m.getParticipationCount(), 3);
    EXPECT_TRUE(m.getAllowsExternals());
}

TEST_F(MeetingTest, OnlineMeetingWithEmptyRoomIdIsValid) {
    Meeting m("Online Meeting", "M010", "", createValidDate(), 0, false, true);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingTest, OnlineFlagStoredTrue) {
    Meeting m("Online Meeting", "M011", "", createValidDate(), 0, false, true);
    EXPECT_TRUE(m.get_isOnline());
}

TEST_F(MeetingTest, OnlineFlagStoredFalse) {
    Meeting m("Physical Meeting", "M012", "Room1", createValidDate(), 0, false, false);
    EXPECT_FALSE(m.get_isOnline());
}

TEST_F(MeetingTest, PhysicalMeetingWithEmptyRoomIdDies) {
    EXPECT_DEATH(Meeting("Physical", "M013", "", createValidDate(), 0, false, false), ".*");
}

TEST_F(MeetingTest, CateringDefaultIsFalse) {
    Meeting m("Label", "M020", "Room1", createValidDate(), 0, false, false);
    EXPECT_FALSE(m.get_hasCatering());
}

TEST_F(MeetingTest, SetCateringTrueReflectedByGetter) {
    Meeting m("Label", "M021", "Room1", createValidDate(), 0, false, false);
    m.setCateringTrue();
    EXPECT_TRUE(m.get_hasCatering());
}

TEST_F(MeetingTest, OnlineMeetingCannotHaveCateringDies) {
    Meeting m("Online Meeting", "M022", "", createValidDate(), 0, false, true);
    EXPECT_DEATH(m.setCateringTrue(), ".*");
}