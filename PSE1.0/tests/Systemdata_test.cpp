#include <gtest/gtest.h>
#include "../SystemData.h"
#include "../Room.h"
#include "../Meeting.h"
#include "../Participation.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"
#include "../Campus.h"
#include "../Building.h"

#include <string>
#include <chrono>
#include <cstdio>
#include <fstream>

class SystemDataTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
    }

    void TearDown() override {
        std::remove("test_report.txt");
        std::remove("test_report_exists.txt");
        std::remove("test_report_empty.txt");
        delete building;
        delete campus;
    }

    void addBasicRoom(const string& id = "R001", int capacity = 10) {
        sys.addRoom(Room("Room1", id, capacity, building, campus));
    }

    Meeting addBasicMeeting(const string& meetingId = "M001",
                            const string& roomId    = "R001",
                            std::chrono::year_month_day date = createValidDate(),
                            int participationCount = 0) {
        Meeting m("Team Meeting", meetingId, roomId, date, participationCount, false , false);
        sys.addMeeting(m);
        return m;
    }
};

// happy day

TEST_F(SystemDataTest, EmptySystemIsValid) {
    EXPECT_TRUE(sys.isValid());
}

TEST_F(SystemDataTest, SystemWithRoomAndMeetingIsValid) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_TRUE(sys.isValid());
}

// addRoom

TEST_F(SystemDataTest, AddRoomHappyDay) {
    addBasicRoom();
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
}

TEST_F(SystemDataTest, AddRoomZeroCapacity) {
    sys.addRoom(Room("Room B", "R002", 0, building, campus));
    Room* result = sys.findRoomById("R002");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->getCapacity(), 0);
}

TEST_F(SystemDataTest, AddRoomCapacityOne) {
    sys.addRoom(Room("Room A", "R001", 1, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 1);
}

TEST_F(SystemDataTest, AddRoomCorrectCapacityStored) {
    sys.addRoom(Room("Room A", "R001", 42, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 42);
}

TEST_F(SystemDataTest, AddRoomLargeCapacity) {
    sys.addRoom(Room("Room A", "R001", 1000, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 1000);
}

TEST_F(SystemDataTest, AddMultipleRooms) {
    sys.addRoom(Room("Room A", "R001", 5,  building, campus));
    sys.addRoom(Room("Room B", "R002", 10, building, campus));
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
}

// addMeeting

TEST_F(SystemDataTest, AddMeetingHappyDay) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(SystemDataTest, AddMultipleMeetingsDifferentDates) {
    addBasicRoom();
    auto date1 = createValidDate();
    auto date2 = std::chrono::year{2027}/1/1;
    sys.addMeeting(Meeting("A", "M001", "R001", date1, 0, false , false));
    sys.addMeeting(Meeting("B", "M002", "R001", date2, 0, false, false));
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(SystemDataTest, AddMeetingDuplicateRoomAndDateDies) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    EXPECT_DEATH(sys.addMeeting(Meeting("B", "M002", "R001", createValidDate(), 0, false, false)), ".*");
}

// findRoomById

TEST_F(SystemDataTest, FindRoomByIdHappyDay) {
    addBasicRoom("R001");
    EXPECT_EQ(sys.findRoomById("R001")->getIdentifier(), "R001");
}

TEST_F(SystemDataTest, FindRoomByIdNotFound) {
    EXPECT_EQ(sys.findRoomById("nonexistent"), nullptr);
}

TEST_F(SystemDataTest, FindRoomByIdEmptySystem) {
    EXPECT_EQ(sys.findRoomById("R001"), nullptr);
}

TEST_F(SystemDataTest, FindRoomByIdCorrectRoomReturned) {
    sys.addRoom(Room("Room A", "R001", 5,  building, campus));
    sys.addRoom(Room("Room B", "R002", 10, building, campus));
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 10);
    EXPECT_NE(sys.findRoomById("R002")->getCapacity(), 5);
}

// findMeetingById

TEST_F(SystemDataTest, FindMeetingByIdHappyDay) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.findMeetingById("M001")->getIdentifier(), "M001");
}

TEST_F(SystemDataTest, FindMeetingByIdNotFound) {
    EXPECT_EQ(sys.findMeetingById("nonexistent"), nullptr);
}

TEST_F(SystemDataTest, FindMeetingByIdEmptySystem) {
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(SystemDataTest, FindMeetingByIdCorrectMeetingReturned) {
    addBasicRoom();
    sys.addMeeting(Meeting("Alpha", "M001", "R001", createValidDate(), 0, false, false));
    sys.addMeeting(Meeting("Beta",  "M002", "R001", std::chrono::year{2027}/1/1, 0, false, false));
    EXPECT_EQ(sys.findMeetingById("M002")->getLabel(), "Beta");
    EXPECT_NE(sys.findMeetingById("M002")->getLabel(), "Alpha");
}

// addParticipation / countParticipants

TEST_F(SystemDataTest, AddParticipationHappyDay) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 1);
}

TEST_F(SystemDataTest, AddMultipleParticipantsWithinCapacity) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.addParticipation(Participation("M001", "Carol", false), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 3);
}

TEST_F(SystemDataTest, AddParticipationExactlyAtCapacity) {
    addBasicRoom("R001", 2);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 2);
}

TEST_F(SystemDataTest, AddParticipationOverCapacityDies) {
    addBasicRoom("R001", 1);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob", false), *mp), ".*");
}

TEST_F(SystemDataTest, AddDuplicateParticipantDies) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Bob", false), *mp);
    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob", false), *mp), ".*");
}

TEST_F(SystemDataTest, CountParticipantsNoParticipations) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.countParticipants("M001"), 0);
}

// writeStatusReport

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

TEST_F(SystemDataTest, WriteStatusReportEmptySystem) {
    EXPECT_TRUE(sys.writeStatusReport("test_report_empty.txt"));
}

TEST_F(SystemDataTest, WriteStatusReportInvalidPathReturnsFalse) {
    EXPECT_FALSE(sys.writeStatusReport("/nonexistent_dir/report.txt"));
}

// ymd_to_dmy

TEST_F(SystemDataTest, YmdToDmyHappyDay) {
    auto date = createDate(2026, 3, 10);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "10/03/2026");
}

TEST_F(SystemDataTest, YmdToDmyLeadingZeroes) {
    auto date = createDate(2025, 1, 5);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "05/01/2025");
}

TEST_F(SystemDataTest, YmdToDmyFirstDayOfYear) {
    auto date = createDate(2025, 1, 1);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "01/01/2025");
}

TEST_F(SystemDataTest, YmdToDmyLastDayOfYear) {
    auto date = createDate(2024, 12, 31);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "31/12/2024");
}

TEST_F(SystemDataTest, YmdToDmyEndOfYearNotAmericanFormat) {
    auto date = createDate(2024, 12, 31);
    EXPECT_NE(SystemData::ymd_to_dmy(date), "12/31/2024");
}


TEST_F(SystemDataTest, OccupancyRecordedAfterProcessing) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords().size(), 1u);  //1u is gwn unsigned, anders error
}

TEST_F(SystemDataTest, OccupancyParticipantsCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].participants, 2);
}

TEST_F(SystemDataTest, OccupancyCapacityCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].capacity, 10);
}

TEST_F(SystemDataTest, OccupancyRateCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 20.0);
}

TEST_F(SystemDataTest, OccupancyRateFullRoom) {
    addBasicRoom("R001", 2);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 100.0);
}

TEST_F(SystemDataTest, OccupancyRateEmptyMeeting) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 0.0);
}

TEST_F(SystemDataTest, OccupancyNotRecordedForRenovatedMeeting) {
    addBasicRoom("R001", 10);
    sys.addCampus(*campus);
    sys.addBuilding(*building);
    addBasicMeeting("M001", "R001");
    sys.addRenovation(Renovation("R001",
        chrono::year_month_day(createValidDate()),
        chrono::year_month_day(createValidDate())));
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords().size(), 0u);
}

TEST_F(SystemDataTest, MultipleOccupancyRecordsMultipleMeetings) {
    addBasicRoom("R001", 10);
    sys.addRoom(Room("Room2", "R002", 20, building, campus));
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    sys.addMeeting(Meeting("B", "M002", "R002", chrono::year{2027}/1/1,0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords().size(), 2u);
}

TEST_F(SystemDataTest, OccupancyRoomIdCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].roomId, "R001");
}