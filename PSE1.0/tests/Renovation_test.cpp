#include <gtest/gtest.h>
#include "../Renovation.h"
#include "../SystemData.h"
#include "../XMLReader.h"
#include "../Campus.h"
#include "../Building.h"
#include "../Room.h"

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
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_TRUE(sys.isUnderRenovation("R001", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, NotUnderRenovationBeforeStart) {
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/5));
}

TEST_F(RenovationTest, NotUnderRenovationAfterEnd) {
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/15));
}

TEST_F(RenovationTest, UnderRenovationOnStartDate) {
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_TRUE(sys.isUnderRenovation("R001", start));
}

TEST_F(RenovationTest, UnderRenovationOnEndDate) {
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_TRUE(sys.isUnderRenovation("R001", end));
}

TEST_F(RenovationTest, DifferentRoomNotAffected) {
    Renovation r("R001", start, end);
    sys.addRenovation(r);
    EXPECT_FALSE(sys.isUnderRenovation("R002", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, NoRenovationsReturnsFalse) {
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/10));
}

TEST_F(RenovationTest, MultipleRenovationsSameRoom) {
    Renovation r1("R001", chrono::year{2026}/7/1,  chrono::year{2026}/7/10);
    Renovation r2("R001", chrono::year{2026}/8/1,  chrono::year{2026}/8/31);
    sys.addRenovation(r1);
    sys.addRenovation(r2);
    EXPECT_TRUE(sys.isUnderRenovation("R001",  chrono::year{2026}/7/5));
    EXPECT_TRUE(sys.isUnderRenovation("R001",  chrono::year{2026}/8/15));
    EXPECT_FALSE(sys.isUnderRenovation("R001", chrono::year{2026}/7/15));
}



// systemdata::procesmeeting tests
// staan hier wegens gemak.... zo hoef ik niet opnieuw data aan te maken


TEST_F(RenovationTest, MeetingDuringRenovationIsCancelled) {
    // renovation covers 2026-07-06 to 2026-07-14
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", chrono::year{2026}/7/10, 0 , false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingOutsideRenovationProceeds) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", chrono::year{2026}/7/20, 0 , false, false));
    sys.processMeetings();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(RenovationTest, MeetingOnRenovationStartDateIsCancelled) {
    sys.addRenovation(Renovation("R001", start, end));
    sys.addMeeting(Meeting("Team", "M001", "R001", start, 0 , false, false));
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
    // R001 is under renovation, but R002 is not — need to add R002 first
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