#include <gtest/gtest.h>
#include "../../Code/SystemData.h"
#include "../../Code/Room.h"
#include "../../Code/Meeting.h"
#include "../../Code/PhysicalMeeting.h"
#include "../../Code/Participation.h"
#include "../../Code/DesignByContract.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/output/CategorizedOutputWriter.h"
#include "../../Code/output/OutputPaths.h"

#include <string>
#include <chrono>
#include <memory>
#include <utility>

class SystemDataUnitTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;
    HelperFunctie hf;
    CategorizedOutputWriter consoleOut{OutputPaths::LATEST_MESSAGES_DIR, "meetings", false};

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);

    }

    void TearDown() override {
        delete building;
        delete campus;
    }

    void addBasicRoom(const std::string& id = "R001", int capacity = 10) {
        sys.addRoom(Room("Room1", id, capacity, building, campus));
    }

    Room* getRoom(const std::string& id) {
        Room* r = sys.findRoomById(id);
        EXPECT_NE(r, nullptr);
        return r;
    }

    Meeting* addBasicMeeting(const std::string& meetingId = "M001",
                            const std::string& roomId    = "R001",
                            std::chrono::year_month_day date = std::chrono::year{2025}/5/20) {

        if (date == std::chrono::year_month_day{}) {
            date = hf.createValidDate();
        }

        Room* roomPtr = getRoom(roomId);
        sys.addMeeting(std::make_unique<PhysicalMeeting>("Team Meeting", meetingId, roomPtr, date));
        return sys.findMeetingById(meetingId);
    }
};

TEST_F(SystemDataUnitTest, EmptySystemIsValid) {
    EXPECT_TRUE(sys.isValid());
}

TEST(SystemDataTest, MoveAssignmentUpdatesProperlyConstructedSentinel) {
    SystemData a;
    SystemData b;
    b = std::move(a);
    EXPECT_TRUE(b.properlyConstructed());
    EXPECT_FALSE(a.properlyConstructed());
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
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 0);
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
    auto date1 = hf.createValidDate();
    auto date2 = std::chrono::year{2027}/1/1;

    sys.addMeeting(std::make_unique<PhysicalMeeting>("A", "M001", getRoom("R001"), date1));
    sys.addMeeting(std::make_unique<PhysicalMeeting>("B", "M002", getRoom("R001"), date2));

    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(SystemDataUnitTest, AddMeetingDuplicateRoomAndDateDies) {
    addBasicRoom("R001", 10);

    sys.addMeeting(std::make_unique<PhysicalMeeting>("A", "M001", getRoom("R001"), hf.createValidDate()));

    EXPECT_DEATH(
        sys.addMeeting(std::make_unique<PhysicalMeeting>("B", "M002", getRoom("R001"), hf.createValidDate())),
        "Room is already booked on this date"
    );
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

TEST_F(SystemDataUnitTest, AddParticipationHappyDay) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");

    Meeting* mp = sys.findMeetingById("M001");

    sys.addParticipation(Participation("M001", "Alice", ParticipationType::Internal), *mp);

    EXPECT_EQ(mp->getParticipationCount(), 1);
}

TEST_F(SystemDataUnitTest, AddMultipleParticipantsWithinCapacity) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");

    Meeting* mp = sys.findMeetingById("M001");

    sys.addParticipation(Participation("M001", "Alice", ParticipationType::Internal), *mp);
    sys.addParticipation(Participation("M001", "Bob", ParticipationType::Internal), *mp);
    sys.addParticipation(Participation("M001", "Carol", ParticipationType::Internal), *mp);

    EXPECT_EQ(mp->getParticipationCount(), 3);
}

TEST_F(SystemDataUnitTest, AddParticipationOverCapacityDies) {
    addBasicRoom("R001", 1);
    addBasicMeeting("M001", "R001");

    Meeting* mp = sys.findMeetingById("M001");

    sys.addParticipation(Participation("M001", "Alice", ParticipationType::Internal), *mp);

    EXPECT_DEATH(
        sys.addParticipation(Participation("M001", "Bob", ParticipationType::Internal), *mp),
        "Room capacity exceeded"
    );
}

TEST_F(SystemDataUnitTest, YmdToDmyHappyDay) {

    std::chrono::year_month_day date = hf.createDate(2026, 3, 10);
    EXPECT_EQ(hf.ymd_to_dmy(date), "10/03/2026");
}

TEST_F(SystemDataUnitTest, OccupancyRecordedAfterProcessing) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");

    sys.processMeetings(&consoleOut);

    EXPECT_EQ(sys.getOccupancyRecords().size(), 1u);
}

TEST_F(SystemDataUnitTest, OccupancyRateCorrect) {
    addBasicRoom("R001", 10);
    addBasicMeeting("M001", "R001");

    Meeting* mp = sys.findMeetingById("M001");

    sys.addParticipation(Participation("M001", "Alice", ParticipationType::Internal), *mp);
    sys.addParticipation(Participation("M001", "Bob", ParticipationType::Internal), *mp);

    sys.processMeetings(&consoleOut);

    EXPECT_DOUBLE_EQ(sys.getOccupancyRate(*mp), 20.0);
}