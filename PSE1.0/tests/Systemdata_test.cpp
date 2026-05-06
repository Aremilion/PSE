#include <gtest/gtest.h>
#include "../../SystemData.h"
#include "../../Room.h"
#include "../../Meeting.h"
#include "../../Participation.h"
#include "../../DesignByContract.h"
#include "../../Helperfunctie.h"
#include "../../Campus.h"
#include "../../Building.h"

#include <string>
#include <chrono>

class SystemDataUnitTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
    }

    void TearDown() override {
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

TEST_F(SystemDataUnitTest, EmptySystemIsValid) {
    EXPECT_TRUE(sys.isValid());
}

TEST_F(SystemDataUnitTest, SystemWithRoomAndMeetingIsValid) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_TRUE(sys.isValid());
}

TEST_F(SystemDataUnitTest, AddRoomHappyDay) {
    addBasicRoom();
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
}

TEST_F(SystemDataUnitTest, AddRoomZeroCapacity) {
    sys.addRoom(Room("Room B", "R002", 0, building, campus));
    Room* result = sys.findRoomById("R002");
    EXPECT_NE(result, nullptr);
    EXPECT_EQ(result->getCapacity(), 0);
}

TEST_F(SystemDataUnitTest, AddRoomCapacityOne) {
    sys.addRoom(Room("Room A", "R001", 1, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 1);
}

TEST_F(SystemDataUnitTest, AddRoomCorrectCapacityStored) {
    sys.addRoom(Room("Room A", "R001", 42, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 42);
}

TEST_F(SystemDataUnitTest, AddRoomLargeCapacity) {
    sys.addRoom(Room("Room A", "R001", 1000, building, campus));
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 1000);
}

TEST_F(SystemDataUnitTest, AddMultipleRooms) {
    sys.addRoom(Room("Room A", "R001", 5,  building, campus));
    sys.addRoom(Room("Room B", "R002", 10, building, campus));
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
}

TEST_F(SystemDataUnitTest, AddMeetingHappyDay) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
}

TEST_F(SystemDataUnitTest, AddMultipleMeetingsDifferentDates) {
    addBasicRoom();
    auto date1 = createValidDate();
    auto date2 = std::chrono::year{2027}/1/1;
    sys.addMeeting(Meeting("A", "M001", "R001", date1, 0, false , false));
    sys.addMeeting(Meeting("B", "M002", "R001", date2, 0, false, false));
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(SystemDataUnitTest, AddMeetingDuplicateRoomAndDateDies) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    EXPECT_DEATH(sys.addMeeting(Meeting("B", "M002", "R001", createValidDate(), 0, false, false)), ".*");
}

TEST_F(SystemDataUnitTest, FindRoomByIdHappyDay) {
    addBasicRoom("R001");
    EXPECT_EQ(sys.findRoomById("R001")->getIdentifier(), "R001");
}

TEST_F(SystemDataUnitTest, FindRoomByIdNotFound) {
    EXPECT_EQ(sys.findRoomById("nonexistent"), nullptr);
}

TEST_F(SystemDataUnitTest, FindRoomByIdEmptySystem) {
    EXPECT_EQ(sys.findRoomById("R001"), nullptr);
}

TEST_F(SystemDataUnitTest, FindRoomByIdCorrectRoomReturned) {
    sys.addRoom(Room("Room A", "R001", 5,  building, campus));
    sys.addRoom(Room("Room B", "R002", 10, building, campus));
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 10);
    EXPECT_NE(sys.findRoomById("R002")->getCapacity(), 5);
}

TEST_F(SystemDataUnitTest, FindMeetingByIdHappyDay) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.findMeetingById("M001")->getIdentifier(), "M001");
}

TEST_F(SystemDataUnitTest, FindMeetingByIdNotFound) {
    EXPECT_EQ(sys.findMeetingById("nonexistent"), nullptr);
}

TEST_F(SystemDataUnitTest, FindMeetingByIdEmptySystem) {
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(SystemDataUnitTest, FindMeetingByIdCorrectMeetingReturned) {
    addBasicRoom();
    sys.addMeeting(Meeting("Alpha", "M001", "R001", createValidDate(), 0, false, false));
    sys.addMeeting(Meeting("Beta",  "M002", "R001", std::chrono::year{2027}/1/1, 0, false, false));
    EXPECT_EQ(sys.findMeetingById("M002")->getLabel(), "Beta");
    EXPECT_NE(sys.findMeetingById("M002")->getLabel(), "Alpha");
}

TEST_F(SystemDataUnitTest, AddParticipationHappyDay) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 1);
}

TEST_F(SystemDataUnitTest, AddMultipleParticipantsWithinCapacity) {
    addBasicRoom("R001", 10);
    Meeting m = addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.addParticipation(Participation("M001", "Carol", false), *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 3);
}

TEST_F(SystemDataUnitTest, AddParticipationExactlyAtCapacity) {
    addBasicRoom("R001", 2);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    EXPECT_EQ(sys.countParticipants("M001"), 2);
}

TEST_F(SystemDataUnitTest, AddParticipationOverCapacityDies) {
    addBasicRoom("R001", 1);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob", false), *mp), ".*");
}

TEST_F(SystemDataUnitTest, AddDuplicateParticipantDies) {
    addBasicRoom("R001", 10);
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Bob", false), *mp);
    EXPECT_DEATH(sys.addParticipation(Participation("M001", "Bob", false), *mp), ".*");
}

TEST_F(SystemDataUnitTest, CountParticipantsNoParticipations) {
    addBasicRoom();
    addBasicMeeting("M001");
    EXPECT_EQ(sys.countParticipants("M001"), 0);
}

TEST_F(SystemDataUnitTest, YmdToDmyHappyDay) {
    auto date = createDate(2026, 3, 10);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "10/03/2026");
}

TEST_F(SystemDataUnitTest, YmdToDmyLeadingZeroes) {
    auto date = createDate(2025, 1, 5);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "05/01/2025");
}

TEST_F(SystemDataUnitTest, YmdToDmyFirstDayOfYear) {
    auto date = createDate(2025, 1, 1);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "01/01/2025");
}

TEST_F(SystemDataUnitTest, YmdToDmyLastDayOfYear) {
    auto date = createDate(2024, 12, 31);
    EXPECT_EQ(SystemData::ymd_to_dmy(date), "31/12/2024");
}

TEST_F(SystemDataUnitTest, YmdToDmyEndOfYearNotAmericanFormat) {
    auto date = createDate(2024, 12, 31);
    EXPECT_NE(SystemData::ymd_to_dmy(date), "12/31/2024");
}

TEST_F(SystemDataUnitTest, OccupancyRecordedAfterProcessing) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords().size(), 1u);
}

TEST_F(SystemDataUnitTest, OccupancyParticipantsCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].participants, 2);
}

TEST_F(SystemDataUnitTest, OccupancyCapacityCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].capacity, 10);
}

TEST_F(SystemDataUnitTest, OccupancyRateCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 20.0);
}

TEST_F(SystemDataUnitTest, OccupancyRateFullRoom) {
    addBasicRoom("R001", 2);
    addBasicMeeting("M001", "R001");
    Meeting* mp = sys.findMeetingById("M001");
    sys.addParticipation(Participation("M001", "Alice", false), *mp);
    sys.addParticipation(Participation("M001", "Bob", false),   *mp);
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 100.0);
}

TEST_F(SystemDataUnitTest, OccupancyRateEmptyMeeting) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_DOUBLE_EQ(sys.getOccupancyRecords()[0].occupancyRate(), 0.0);
}

TEST_F(SystemDataUnitTest, OccupancyNotRecordedForRenovatedMeeting) {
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

TEST_F(SystemDataUnitTest, MultipleOccupancyRecordsMultipleMeetings) {
    addBasicRoom("R001", 10);
    sys.addRoom(Room("Room2", "R002", 20, building, campus));
    sys.addMeeting(Meeting("A", "M001", "R001", createValidDate(), 0, false, false));
    sys.addMeeting(Meeting("B", "M002", "R002", chrono::year{2027}/1/1,0, false, false));
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords().size(), 2u);
}

TEST_F(SystemDataUnitTest, OccupancyRoomIdCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");
    sys.processMeetings();
    EXPECT_EQ(sys.getOccupancyRecords()[0].roomId, "R001");
}