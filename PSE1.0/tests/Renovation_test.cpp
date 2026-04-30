#include <gtest/gtest.h>
#include "../Renovation.h"
#include "../SystemData.h"
#include "../Campus.h"
#include "../Building.h"
#include "../Room.h"
#include "../Meeting.h"
#include "../Helperfunctie.h"

#include <string>
#include <chrono>

class RenovationTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;
    chrono::year_month_day start = chrono::year{2026}/7/6;
    chrono::year_month_day end   = chrono::year{2026}/7/14;

    void SetUp() override {
        campus   = new Campus("Campus Middelheim", "Campus_CMI");
        building = new Building("Gebouw M", "CMI_M", campus);
        sys.addCampus(*campus);
        sys.addBuilding(*building);
        sys.addRoom(Room("Room1", "R001", 10, building, campus));
    }

    void TearDown() override {
        delete building;
        delete campus;
    }
};

TEST_F(RenovationTest, ValidRenovationIsValid) {
    Renovation r("R001", start, end);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RenovationTest, EmptyRoomIdDies) {
    EXPECT_DEATH(Renovation("", start, end), ".*");
}

TEST_F(RenovationTest, StartEqualsEndIsValid) {
    Renovation r("R001", start, start);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RenovationTest, EndBeforeStartDies) {
    EXPECT_DEATH(Renovation("R001", end, start), ".*");
}

TEST_F(RenovationTest, GetRoomId) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getRoomId(), "R001");
}

TEST_F(RenovationTest, GetStartDate) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getStartDate(), start);
}

TEST_F(RenovationTest, GetEndDate) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getEndDate(), end);
}

TEST_F(RenovationTest, AddRenovationHappyDay) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_TRUE(sys.isUnderRenovation("R001", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, NotUnderRenovationBeforeStart) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/5));
}

TEST_F(RenovationTest, NotUnderRenovationAfterEnd) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/15));
}

TEST_F(RenovationTest, UnderRenovationOnStartDate) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_TRUE(sys.isUnderRenovation("R001", start));
}

TEST_F(RenovationTest, UnderRenovationOnEndDate) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_TRUE(sys.isUnderRenovation("R001", end));
}

TEST_F(RenovationTest, DifferentRoomNotAffected) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_FALSE(sys.isUnderRenovation("R002", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, RoomNeverAddedToSystemNotUnderRenovation) {
    sys.addRenovation(Renovation("R001", start, end));
    EXPECT_FALSE(sys.isUnderRenovation("UNKNOWN_ROOM", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, NoRenovationsReturnsFalse) {
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, MultipleRenovationsSameRoom) {
    sys.addRenovation(Renovation("R001", chrono::year{2026}/7/1,  chrono::year{2026}/7/10));
    sys.addRenovation(Renovation("R001", chrono::year{2026}/8/1,  chrono::year{2026}/8/31));
    EXPECT_TRUE(sys.isUnderRenovation("R001",  chrono::year{2026}/7/5));
    EXPECT_TRUE(sys.isUnderRenovation("R001",  chrono::year{2026}/8/15));
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/15));
}

TEST_F(RenovationTest, MeetingDuringRenovationIsCancelled) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", chrono::year{2026}/7/10, 0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingOutsideRenovationProceeds) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", chrono::year{2026}/7/20, 0, false, false));
    sys.processMeetings();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingOnRenovationStartDateIsCancelled) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", start, 0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingOnRenovationEndDateIsCancelled) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", end, 0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingInDifferentRoomNotAffectedByRenovation) {
    sys.addRoom(Room("Room2", "R002", 10, building, campus));
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R002", chrono::year{2026}/7/10, 0, false, false));
    sys.processMeetings();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, NoRenovationMeetingProceeds) {
    sys.addMeeting(Meeting("Team", "M001", "R001", chrono::year{2026}/7/10, 0, false, false));
    sys.processMeetings();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MultipleMeetingsSameRoomSomeCancelledSomeNot) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("During", "M001", "R001", chrono::year{2026}/7/10, 0, false, false));
    sys.addMeeting(Meeting("After",  "M002", "R001", chrono::year{2026}/7/20, 0, false, false));
    sys.addMeeting(Meeting("Before", "M003", "R001", chrono::year{2026}/7/1,  0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
    EXPECT_NE(sys.findMeetingById("M003"), nullptr);
}