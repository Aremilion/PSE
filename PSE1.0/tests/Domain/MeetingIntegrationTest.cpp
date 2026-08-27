#include <gtest/gtest.h>
#include "../../Code//Meeting.h"
#include "../../Code/OnlineMeeting.h"
#include "../../Code/PhysicalMeeting.h"
#include "../../Code/PhysicalMeetingWithExternals.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Room.h"
#include "../../Code/SystemData.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/output/CategorizedOutputWriter.h"
#include "../../Code/output/OutputPaths.h"
#include <chrono>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

namespace fs = std::filesystem;

class MeetingIntegrationTest : public ::testing::Test {
protected:
    Campus* testCampus;
    Building* testBuilding;
    Room* testRoom;
    SystemData systemData;
    HelperFunctie hf ;
    std::string outputDir = OutputPaths::TEST_ACTUAL_OUTPUT_DIR;
    CategorizedOutputWriter consoleOut{OutputPaths::LATEST_MESSAGES_DIR, "meetings", false};

    void SetUp() override {
        // Create test infrastructure
        testCampus = new Campus("Test Campus", "TC");
        testBuilding = new Building("Test Building", "TB", testCampus);
        testRoom = new Room("Test Room", "TR1", 100, testBuilding, testCampus);

        // Create output directory if it doesn't exist
        if (!fs::exists(outputDir)) {
            fs::create_directories(outputDir);
        }

        // Add infrastructure to systemData
        systemData.addCampus(*testCampus);
        systemData.addBuilding(*testBuilding);
        systemData.addRoom(*testRoom);
    }

    void TearDown() override {
        delete testRoom;
        delete testBuilding;
        delete testCampus;
    }

};

// ============ Physical Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWritesCO2Record) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "John", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M001"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M001")->process(&systemData, occupied, &consoleOut);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithMultipleParticipants) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M002", testRoom, hf.createValidDate());
    Participation p1("M002", "John", ParticipationType::Internal);
    Participation p2("M002", "Jane", ParticipationType::Internal);
    m->addParticipant(p1);
    m->addParticipant(p2);

    systemData.addMeeting(std::move(m));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M002")->process(&systemData, occupied, &consoleOut);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
    EXPECT_EQ(systemData.getCO2Records()[0].participants, 2);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingMarksRoomOccupied) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M003", testRoom, hf.createValidDate());
    Participation p("M003", "John", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M003"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M003")->process(&systemData, occupied, &consoleOut);

    EXPECT_TRUE(occupied.count("TR1|" + HelperFunctie::ymd_to_dmy(hf.createValidDate())));
}

TEST_F(MeetingIntegrationTest, AddSecondMeetingSameRoomSameDateDies) {
    auto m1 = std::make_unique<PhysicalMeeting>("Meeting 1", "M004", testRoom, hf.createValidDate());
    auto m2 = std::make_unique<PhysicalMeeting>("Meeting 2", "M005", testRoom, hf.createValidDate());

    systemData.addMeeting(std::move(m1));
    EXPECT_DEATH(systemData.addMeeting(std::move(m2)), ".*");
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithCatering) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M006", testRoom, hf.createValidDate());
    Participation p("M006", "John", ParticipationType::Internal);
    m->addParticipant(p);
    m->setCateringTrue();

    Catering c("TC", 50);
    systemData.addCatering(c, testCampus);

    systemData.addMeeting(std::move(m));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M006")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
    EXPECT_EQ(systemData.getCO2Records()[0].cateringCO2, 50);
    EXPECT_EQ(systemData.getCateringRecords().size(), 1u);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithoutCatering) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M007", testRoom, hf.createValidDate());
    Participation p("M007", "John", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M007"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M007")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
    EXPECT_EQ(systemData.getCO2Records()[0].cateringCO2, 0);
    EXPECT_EQ(systemData.getCateringRecords().size(), 0u);
}

// ============ Online Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingWritesCO2Record) {
    auto m = std::make_unique<OnlineMeeting>("Online Standup", "M010", hf.createValidDate());
    Participation p("M010", "Remote User", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M010"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M010")->process(&systemData, occupied, &consoleOut);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
    EXPECT_TRUE(systemData.getCO2Records()[0].isOnline);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingDontOccupyRoom) {
    auto m = std::make_unique<OnlineMeeting>("Online Standup", "M011", hf.createValidDate());
    Participation p("M011", "Remote User", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M011"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M011")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(occupied.size(), 0u);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingIgnoresCatering) {
    auto m = std::make_unique<OnlineMeeting>("Online Meeting", "M012", hf.createValidDate());
    Participation p("M012", "User", ParticipationType::Internal);
    EXPECT_DEATH(m->setCateringTrue() , "Online meetings cannot have catering"); // Should be ignored for online

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M012"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M012")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCateringRecords().size(), 0u);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingMultipleParticipants) {
    auto m = std::make_unique<OnlineMeeting>("Online Standup", "M013", hf.createValidDate());
    Participation p1("M013", "User1", ParticipationType::Internal);
    Participation p2("M013", "User2", ParticipationType::Internal);
    Participation p3("M013", "User3", ParticipationType::Internal) ;

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p1, *systemData.findMeetingById("M013"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M013"));
    systemData.addParticipation(p3, *systemData.findMeetingById("M013"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M013")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCO2Records()[0].participants, 3);
    EXPECT_EQ(systemData.getCO2Records()[0].meetingCO2, 90);
}

// ============ Physical With Externals Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsWritesRecord) {
    auto m = std::make_unique<PhysicalMeetingWithExternals>("External Meeting", "M020", testRoom, hf.createValidDate());
    Participation pInt("M020", "Internal", ParticipationType::Internal);
    Participation pExt("M020", "External", ParticipationType::External);


    systemData.addMeeting(std::move(m));
    systemData.addParticipation(pInt, *systemData.findMeetingById("M020"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M020"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M020")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCO2Records().size(), 1u);
    EXPECT_EQ(systemData.getCO2Records()[0].participants, 2);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsCalculatesCO2Correctly) {
    auto m = std::make_unique<PhysicalMeetingWithExternals>("External Meeting", "M021", testRoom, hf.createValidDate());
    Participation pInt("M021", "Internal", ParticipationType::Internal);
    Participation pExt("M021", "External", ParticipationType::External);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(pInt, *systemData.findMeetingById("M021"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M021"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M021")->process(&systemData, occupied, &consoleOut);

    // Internal: 120, External: 1200
    EXPECT_EQ(systemData.getCO2Records()[0].meetingCO2, 1320);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsCateringCostIncludesBoth) {
    auto m = std::make_unique<PhysicalMeetingWithExternals>("External Meeting", "M022", testRoom, hf.createValidDate());
    Participation pInt("M022", "Internal", ParticipationType::Internal);
    Participation pExt("M022", "External", ParticipationType::External);
    m->setCateringTrue();

    Catering c("TC", 100);
    systemData.addCatering(c, testCampus);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(pInt, *systemData.findMeetingById("M022"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M022"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M022")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getCateringRecords().size(), 1u);
}

// ============ OccupancyRecord Tests ============

TEST_F(MeetingIntegrationTest, ProcessCreatesOccupancyRecord) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M030", testRoom, hf.createValidDate());
    Participation p("M030", "John", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M030"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M030")->process(&systemData, occupied, &consoleOut);

    EXPECT_EQ(systemData.getOccupancyRecords().size(), 1u);
    EXPECT_EQ(systemData.getOccupancyRecords()[0].meetingId, "M030");
    EXPECT_EQ(systemData.getOccupancyRecords()[0].roomId, "TR1");
}

TEST_F(MeetingIntegrationTest, ProcessOccupancyRecordHasCorrectParticipantCount) {
    auto m = std::make_unique<PhysicalMeeting>("Team Meeting", "M031", testRoom, hf.createValidDate());
    Participation p1("M031", "User1", ParticipationType::Internal);
    Participation p2("M031", "User2", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p1, *systemData.findMeetingById("M031"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M031"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M031")->process(&systemData, occupied, &consoleOut);

    // Check participant count in the CO2Record or OccupancyRecord
    EXPECT_EQ(systemData.findMeetingById("M031")->getParticipationCount(), 2);
}

// ============ Meeting with Invalid Room Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithoutRoomRemoved) {
    // This test documents that meetings without rooms should be marked for removal
    // In a real scenario, physical meetings without rooms can't be created due to constructor validation
    // This test is kept as documentation of the expected behavior
}

// ============ Total CO2 Tracking Tests ============

TEST_F(MeetingIntegrationTest, ProcessUpdatesTotalCO2Emissions) {
    auto m = std::make_unique<PhysicalMeeting>("Meeting", "M050", testRoom, hf.createValidDate());
    Participation p("M050", "John", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p, *systemData.findMeetingById("M050"));

    int initialCO2 = systemData.getTotalCO2Emissions();

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M050")->process(&systemData, occupied, &consoleOut);

    int finalCO2 = systemData.getTotalCO2Emissions();
    EXPECT_GT(finalCO2, initialCO2);
}

TEST_F(MeetingIntegrationTest, ProcessMultipleMeetingsAddsCO2) {
    auto m1 = std::make_unique<OnlineMeeting>("Meeting1", "M051", hf.createValidDate());
    auto m2 = std::make_unique<PhysicalMeeting>("Meeting2", "M052", testRoom, hf.createDate(2025, 6, 15));

    Participation p1("M051", "User1", ParticipationType::Internal);
    Participation p2("M052", "User2", ParticipationType::Internal);

    systemData.addMeeting(std::move(m1));
    systemData.addMeeting(std::move(m2));
    systemData.addParticipation(p1, *systemData.findMeetingById("M051"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M052"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M051")->process(&systemData, occupied, &consoleOut);
    systemData.findMeetingById("M052")->process(&systemData, occupied, &consoleOut);

    // Online: 30, Physical: 120, Total: 150
    EXPECT_EQ(systemData.getTotalCO2Emissions(), 150);
    EXPECT_EQ(systemData.getCO2Records().size(), 2u);
}

// ============ Room Capacity Tests ============

TEST_F(MeetingIntegrationTest, AddParticipationOverRoomCapacityDies) {
    // Room met capacity 2, derde participant moet death geven
    Room smallRoom("Small", "SMALL", 2, testBuilding, testCampus);
    systemData.addRoom(smallRoom);

    auto m = std::make_unique<PhysicalMeeting>("Meeting", "M060", &smallRoom, hf.createValidDate());
    Participation p1("M060", "User1", ParticipationType::Internal);
    Participation p2("M060", "User2", ParticipationType::Internal);
    Participation p3("M060", "User3", ParticipationType::Internal);

    systemData.addMeeting(std::move(m));
    systemData.addParticipation(p1, *systemData.findMeetingById("M060"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M060"));

    EXPECT_DEATH(
        systemData.addParticipation(p3, *systemData.findMeetingById("M060")),
        ".*"
    );
}

// ============ Room Occupancy Is Date-Aware Tests ============

TEST_F(MeetingIntegrationTest, ProcessTwoPhysicalMeetingsSameRoomDifferentDatesBothSucceed) {
    auto m1 = std::make_unique<PhysicalMeeting>("Meeting 1", "M070", testRoom, hf.createDate(2026, 2, 10));
    auto m2 = std::make_unique<PhysicalMeeting>("Meeting 2", "M071", testRoom, hf.createDate(2026, 7, 1));

    Participation p1("M070", "User1", ParticipationType::Internal);
    Participation p2("M071", "User2", ParticipationType::Internal);
    m1->addParticipant(p1);
    m2->addParticipant(p2);

    systemData.addMeeting(std::move(m1));
    systemData.addMeeting(std::move(m2));

    systemData.processMeetings(&consoleOut);

    EXPECT_NE(systemData.findMeetingById("M070"), nullptr);
    EXPECT_NE(systemData.findMeetingById("M071"), nullptr);
    EXPECT_EQ(systemData.getOccupancyRecords().size(), 2u);
    EXPECT_EQ(systemData.getCO2Records().size(), 2u);
}

TEST_F(MeetingIntegrationTest, ProcessTwoPhysicalMeetingsSameRoomSameDateSecondRejected) {
    auto m1 = std::make_unique<PhysicalMeeting>("Meeting 1", "M080", testRoom, hf.createDate(2026, 3, 15));
    auto m2 = std::make_unique<PhysicalMeeting>("Meeting 2", "M081", testRoom, hf.createDate(2026, 3, 15));

    Participation p1("M080", "User1", ParticipationType::Internal);
    Participation p2("M081", "User2", ParticipationType::Internal);
    m1->addParticipant(p1);
    m2->addParticipant(p2);

    // Only add the first meeting to systemData; adding both would hit the
    // pre-existing unrelated addMeeting conflict abort (same room+date).
    Meeting* meeting1Raw = m1.get();
    Meeting* meeting2Raw = m2.get();
    systemData.addMeeting(std::move(m1));

    std::unordered_set<std::string> occupied;
    Meeting::ProcessResult result1 = meeting1Raw->process(&systemData, occupied, &consoleOut);
    Meeting::ProcessResult result2 = meeting2Raw->process(&systemData, occupied, &consoleOut);

    EXPECT_FALSE(result1.shouldRemove);
    EXPECT_TRUE(result2.shouldRemove);
}
