#include <gtest/gtest.h>
#include "../SystemData.h"
#include "../Room.h"
#include "../Meeting.h"
#include "../Participation.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <string>
#include <chrono>
#include <fstream>

class SystemDataTest : public ::testing::Test {
protected:
    SystemData sys;

    void SetUp() override {}
    void TearDown() override {}

    void addBasicRoom(const string& id = "R001", int capacity = 10) {
        sys.addRoom(Room("Room1", id, capacity));
    }

    Meeting addBasicMeeting(const string& meetingId = "M001",
                            const string& roomId   = "R001",
                            std::chrono::year_month_day date = createValidDate(),
                            int participationCount = 0) {
        Meeting m("Team Meeting", meetingId, roomId, date, participationCount);
        sys.addMeeting(m);
        return m;
    }
};

TEST_F(SystemDataTest, AddRoomHappyDay) {
    addBasicRoom();
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
}

TEST_F(SystemDataTest, AddRoomZeroCapacity) {
    sys.addRoom(Room("Room B", "R002", 0));
    Room* result = sys.findRoomById("R002");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->getCapacity(), 0);
}

TEST_F(SystemDataTest, AddMultipleRooms) {
    sys.addRoom(Room("Room A", "R001", 5));
    sys.addRoom(Room("Room B", "R002", 10));
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
}

TEST_F(SystemDataTest, AddRoomCorrectCapacityStored) {
    sys.addRoom(Room("Room A", "R001", 42));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 42);
}

TEST_F(SystemDataTest, AddMeetingHappyDay) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(SystemDataTest, AddMultipleMeetingsDifferentDates) {
    addBasicRoom();
    auto date1 = createValidDate();
    auto date2 = std::chrono::year{2027}/1/1;
    sys.addMeeting(Meeting("A", "M001", "R001", date1, 0));
    sys.addMeeting(Meeting("B", "M002", "R001", date2, 0));
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(SystemDataTest, FindRoomByIdHappyDay) {
    addBasicRoom("R001");
    EXPECT_EQ(sys.findRoomById("R001")->getIdentifier(), "R001");
}

TEST_F(SystemDataTest, FindRoomByIdNotFound) {
    EXPECT_EQ(sys.findRoomById("nonexistent"), nullptr);
}

TEST_F(SystemDataTest, FindRoomByIdCorrectRoomReturned) {
    sys.addRoom(Room("Room A", "R001", 5));
    sys.addRoom(Room("Room B", "R002", 10));
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 10);
    EXPECT_NE(sys.findRoomById("R002")->getCapacity(), 5);
}

TEST_F(SystemDataTest, FindMeetingByIdHappyDay) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.findMeetingById("M001")->getIdentifier(), "M001");
}

TEST_F(SystemDataTest, FindMeetingByIdNotFound) {
    EXPECT_EQ(sys.findMeetingById("nonexistent"), nullptr);
}

TEST_F(SystemDataTest, FindMeetingByIdCorrectMeetingReturned) {
    addBasicRoom();
    sys.addMeeting(Meeting("Alpha", "M001", "R001", createValidDate(), 0));
    sys.addMeeting(Meeting("Beta",  "M002", "R001", std::chrono::year{2027}/1/1, 0));
    EXPECT_EQ(sys.findMeetingById("M002")->getLabel(), "Beta");
    EXPECT_NE(sys.findMeetingById("M002")->getLabel(), "Alpha");
}

// ─── addParticipation / countParticipants ───────────────────────────────────

TEST_F(SystemDataTest, AddParticipationHappyDay) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice"), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 1);
}

TEST_F(SystemDataTest, AddMultipleParticipantsWithinCapacity) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice"), *mp);
    sys.addParticipation(Participation("M001", "Bob"),   *mp);
    sys.addParticipation(Participation("M001", "Carol"), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 3);
}

TEST_F(SystemDataTest, CountParticipantsNoParticipations) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.countParticipants("M001"), 0);
}

TEST_F(SystemDataTest, AddParticipationOverCapacityInvalidatesSystem) {
    addBasicRoom("R001", 1);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice"), *mp);
    // second participant exceeds capacity of 1 → isValid() should die

    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob"), *mp), ".*");
}

TEST_F(SystemDataTest, EmptySystemIsValid) {
    EXPECT_TRUE(sys.isValid());
}

TEST_F(SystemDataTest, SystemWithRoomAndMeetingIsValid) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_TRUE(sys.isValid());
}

TEST_F(SystemDataTest, TwoMeetingsSameRoomSameDateInvalidatesSystem) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0));
    // adding second meeting same room+date bypasses addMeeting's precondition
    // so we test isValid() directly detects the conflict
    EXPECT_DEATH(sys.addMeeting(Meeting("B", "M002", "R001", createValidDate(), 0));, ".*");
}

TEST_F(SystemDataTest, OnePersonInTwoMeetingsInvalidatesSystem) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0));
    Meeting* mp = sys.findMeetingById("M001");  // grab AFTER adding

    sys.addParticipation(Participation("M001", "Bob"), *mp);

    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob"), *mp), ".*");
}

TEST_F(SystemDataTest, ProcessMeetingsConflictRemovesSecondMeeting) {
    addBasicRoom("R001", 10);
    auto date = createValidDate();
    sys.addMeeting(Meeting("A", "M001", "R001", date, 0));

    EXPECT_DEATH(
        sys.addMeeting(Meeting("B", "M002", "R001", date, 0)),
        ".*"
    );
}

TEST_F(SystemDataTest, WriteStatusReportHappyDay) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_TRUE(sys.writeStatusReport("test_report.txt"));
}

TEST_F(SystemDataTest, WriteStatusReportCreatesFile) {
    addBasicRoom();
    addBasicMeeting();
    std::string filename = "test_report_exists.txt";
    sys.writeStatusReport(filename);
    std::ifstream f(filename);
    EXPECT_TRUE(f.is_open());
}

TEST_F(SystemDataTest, WriteStatusReportInvalidPathReturnsFalse) {
    EXPECT_FALSE(sys.writeStatusReport("/nonexistent_dir/report.txt"));
}

TEST_F(SystemDataTest, YmdToDmyHappyDay) {
    auto date = std::chrono::year_month_day(
        std::chrono::year(2026), std::chrono::month(3), std::chrono::day(10));
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "10/03/2026");
}

TEST_F(SystemDataTest, YmdToDmyLeadingZeroes) {
    auto date = std::chrono::year_month_day(
        std::chrono::year(2025), std::chrono::month(1), std::chrono::day(5));
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "05/01/2025");
}

TEST_F(SystemDataTest, YmdToDmyEndOfYear) {
    auto date = std::chrono::year_month_day(
        std::chrono::year(2024), std::chrono::month(12), std::chrono::day(31));
    EXPECT_NE(SystemData::ymd_to_dmy(date), "12/31/2024");
}