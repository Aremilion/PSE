#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <chrono>
#include <string>

class MeetingTest: public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// happy day

TEST_F(MeetingTest, ValidMeetingIsValid) {
    Meeting m("Team Meeting", "M001", "Room1", createValidDate(), 5, false , false);
    EXPECT_TRUE(m.isValid());
}

// label

TEST_F(MeetingTest, EmptyLabel) {
    EXPECT_DEATH(Meeting("", "M001", "Room1", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, WhitespaceOnlyLabel) {
    EXPECT_DEATH(Meeting("   ", "M001", "Room1", createValidDate(), 5, false, false), ".*");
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

// id

TEST_F(MeetingTest, EmptyID) {
    EXPECT_DEATH(Meeting("Label", "", "Room1", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, WhitespaceOnlyID) {
    EXPECT_DEATH(Meeting("Label", "   ", "Room1", createValidDate(), 5, false, false), ".*");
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

// roomID

TEST_F(MeetingTest, EmptyRoomID) {
    EXPECT_DEATH(Meeting("Label", "M001", "", createValidDate(), 5, false, false), ".*");
}

TEST_F(MeetingTest, WhitespaceOnlyRoomID) {
    EXPECT_DEATH(Meeting("Label", "M001", "  ", createValidDate(), 5, false, false), ".*");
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

// participation count

TEST_F(MeetingTest, ParticipationCountNegative) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createValidDate(), -1, false, false), ".*");
}

TEST_F(MeetingTest, ParticipationCountLargeNegative) {
    EXPECT_DEATH(Meeting("Label", "M001", "Room1", createValidDate(), -1000, false, false), ".*");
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

// date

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

// getters

TEST_F(MeetingTest, GetterTests) {
    auto date = createValidDate();
    Meeting m("Label", "ID", "roomID", date, 2, false, false);

    EXPECT_EQ(m.getParticipationCount(), 2);
    EXPECT_NE(m.getParticipationCount(), 3);
    EXPECT_EQ(m.getLabel(), "Label");
    EXPECT_NE(m.getLabel(), "notlabel");
    EXPECT_EQ(m.getRoomId(), "roomID");
    EXPECT_NE(m.getRoomId(), "notaroomID");
    EXPECT_EQ(m.getIdentifier(), "ID");
    EXPECT_NE(m.getIdentifier(), "notanID");
    EXPECT_EQ(m.getDate(), date);
    EXPECT_NE(m.getDate(), createDate(2025, 6, 20));
}

//externals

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