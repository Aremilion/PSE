#include <gtest/gtest.h>
#include "../SystemData.h"
#include "../Room.h"
#include "../Meeting.h"
#include "../Participation.h"
#include "Meeting_test.cpp"
#include <chrono>
#include <fstream>

class SystemDataTest : public ::testing::Test {
protected:
    SystemData data;



    void SetUp() override {

    }

    void TearDown() override {}
};



TEST_F(SystemDataTest, AddRoomHappyDay) {
    Room r("Room A", "R1", 10);
    data.addRoom(r);

    Room* result = data.findRoomById("R1");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->getCapacity(), 10);
}

TEST_F(SystemDataTest, AddRoomEdgeCaseZeroCapacity) {
    Room r("Room B", "R2", 0);
    data.addRoom(r);

    Room* result = data.findRoomById("R2");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->getCapacity(), 0);
}

TEST_F(SystemDataTest, AddMeetingHappyDay) {
    Room r("Room A", "R1", 10);
    data.addRoom(r);
    auto date = createValidDate() ;

    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    Meeting* result = data.findMeetingById("M1");
    EXPECT_NE(result, nullptr);
    EXPECT_TRUE(data.isConsistent());
}

TEST_F(SystemDataTest, AddMeetingEdgeCaseNonExistingRoom) {
    auto date = createValidDate() ;
    Meeting m("Daily", "M2", "NON_EXIST", date, 0);
    data.addMeeting(m);

    Meeting* result = data.findMeetingById("M2");
    EXPECT_NE(result, nullptr);
    EXPECT_FALSE(data.isConsistent()); // meeting in room that doesn't exist
}

TEST_F(SystemDataTest, AddParticipationHappyDay) {
    auto date = createValidDate() ;
    Room r("Room A", "R1", 10);
    data.addRoom(r);

    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    Participation p("M1", "Alice");
    data.addParticipation(p, m);

    EXPECT_EQ(data.countParticipants("M1"), 1);
    EXPECT_TRUE(data.isConsistent());
}

TEST_F(SystemDataTest, AddParticipationEdgeCaseOverCapacity) {
    auto date = createValidDate() ;
    Room r("Room A", "R1", 1);
    data.addRoom(r);

    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    Participation p1("M1", "Alice");
    Participation p2("M1", "Bob");

    data.addParticipation(p1, m);
    data.addParticipation(p2, m);

    EXPECT_EQ(data.countParticipants("M1"), 2);
    EXPECT_FALSE(data.isConsistent()); // over capacity
}


TEST_F(SystemDataTest, ProcessMeetingsHappyDay) {
    auto date = createValidDate() ;
    auto date2 = std::chrono::year{2026}/3/10;
    Room r("Room A", "R1", 10);
    data.addRoom(r);

    Meeting m1("Daily", "M1", "R1", date, 0);
    Meeting m2("Weekly", "M2", "R1", date2, 0);
    data.addMeeting(m1);
    data.addMeeting(m2);

    data.processMeetings();

    // meetings should still exist
    EXPECT_NE(data.findMeetingById("M1"), nullptr);
    EXPECT_NE(data.findMeetingById("M2"), nullptr);
}

TEST_F(SystemDataTest, ProcessMeetingsEdgeCaseConflict) {
    auto date = createValidDate() ;
    auto date2 = std::chrono::year{2026}/3/10;
    Room r("Room A", "R1", 10);
    data.addRoom(r);

    Meeting m1("Daily", "M1", "R1", date, 0);
    Meeting m2("Conflict", "M2", "R1", date, 0);
    data.addMeeting(m1);
    data.addMeeting(m2);

    data.processMeetings();

    // one meeting should have been erased due to conflict
    EXPECT_NE(data.findMeetingById("M1"), nullptr);
    EXPECT_EQ(data.findMeetingById("M2"), nullptr);
}

TEST_F(SystemDataTest, FindRoomAndMeetingHappyDay) {
    auto date = createValidDate() ;
    Room r("Room A", "R1", 10);
    data.addRoom(r);
    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    EXPECT_EQ(data.findRoomById("R1")->getIdentifier(), "R1");
    EXPECT_EQ(data.findMeetingById("M1")->getIdentifier(), "M1");
}

TEST_F(SystemDataTest, FindRoomAndMeetingEdgeCaseNotFound) {
    EXPECT_EQ(data.findRoomById("NO_ROOM"), nullptr);
    EXPECT_EQ(data.findMeetingById("NO_MEETING"), nullptr);
}

TEST_F(SystemDataTest, CountParticipantsHappyDay) {
    auto date = createValidDate() ;
    Room r("Room A", "R1", 10);
    data.addRoom(r);
    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    Participation p1("M1", "Alice");
    Participation p2("M1", "Bob");
    data.addParticipation(p1, m);
    data.addParticipation(p2, m);

    EXPECT_EQ(data.countParticipants("M1"), 2);
}

TEST_F(SystemDataTest, WriteStatusReportHappyDay) {
    auto date = createValidDate() ;
    Room r("Room A", "R1", 10);
    data.addRoom(r);
    Meeting m("Daily", "M1", "R1", date, 0);
    data.addMeeting(m);

    Participation p("M1", "Alice");
    data.addParticipation(p, m);

    std::string filename = "test_report.txt";
    EXPECT_TRUE(data.writeStatusReport(filename));

    // file should exist
    std::ifstream f(filename);
    EXPECT_TRUE(f.is_open());
    f.close();
}

TEST_F(SystemDataTest, YmdToDmyFormat) {
    auto date = createValidDate() ;
    string result = SystemData::ymd_to_dmy(date);
    EXPECT_EQ(result, "10/03/2026");
}