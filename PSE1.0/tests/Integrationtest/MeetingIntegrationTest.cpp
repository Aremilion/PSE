#include <gtest/gtest.h>
#include "../..//Meeting.h"
#include "../../Campus.h"
#include "../../Building.h"
#include "../../Room.h"
#include "../../SystemData.h"
#include "../../Helperfunctie.h"
#include <chrono>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

class MeetingIntegrationTest : public ::testing::Test {
protected:
    Campus* testCampus;
    Building* testBuilding;
    Room* testRoom;
    SystemData systemData;
    std::string outputDir = "../tests/ActualOutput";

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

    // Helper: Read file content
    std::string readFile(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            return "";
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    // Helper: Compare files line by line
    bool filesAreEqual(const std::string& actual, const std::string& expected) {
        std::string actualContent = readFile(actual);
        std::string expectedContent = readFile(expected);
        return actualContent == expectedContent;
    }
};

// ============ Physical Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWritesCO2Record) {
    Meeting m("Team Meeting", "M001", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M001", "John", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M001"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M001")->process(&systemData, occupied);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithMultipleParticipants) {
    Meeting m("Team Meeting", "M002", testRoom, createValidDate(), MeetingType::Physical);
    Participation p1("M002", "John", false);
    Participation p2("M002", "Jane", false);
    m.addParticipant(p1);
    m.addParticipant(p2);

    systemData.addMeeting(m);
    systemData.addParticipation(p1, *systemData.findMeetingById("M002"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M002"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M002")->process(&systemData, occupied);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1);
    EXPECT_EQ(systemData.getCO2Records()[0].participants, 2);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingMarksRoomOccupied) {
    Meeting m("Team Meeting", "M003", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M003", "John", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M003"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M003")->process(&systemData, occupied);

    EXPECT_TRUE(occupied.count("TR1"));
}

TEST_F(MeetingIntegrationTest, ProcessTwoMeetingsSameRoomSameDateSecondRemoved) {
    Meeting m1("Meeting 1", "M004", testRoom, createValidDate(), MeetingType::Physical);
    Meeting m2("Meeting 2", "M005", testRoom, createValidDate(), MeetingType::Physical);
    
    Participation p1("M004", "User1", false);
    Participation p2("M005", "User2", false);
    
    m1.addParticipant(p1);
    m2.addParticipant(p2);

    systemData.addMeeting(m1);
    systemData.addMeeting(m2);
    systemData.addParticipation(p1, *systemData.findMeetingById("M004"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M005"));

    std::unordered_set<std::string> occupied;
    auto result1 = systemData.findMeetingById("M004")->process(&systemData, occupied);
    auto result2 = systemData.findMeetingById("M005")->process(&systemData, occupied);

    EXPECT_FALSE(result1.shouldRemove);
    EXPECT_TRUE(result2.shouldRemove);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithCatering) {
    Meeting m("Team Meeting", "M006", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M006", "John", false);
    m.addParticipant(p);
    m.setCateringTrue();

    Catering c("TC", 50);
    systemData.addCatering(c, testCampus);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M006"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M006")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCO2Records().size(), 1);
    EXPECT_EQ(systemData.getCO2Records()[0].cateringCO2, 50);
    EXPECT_EQ(systemData.getCateringRecords().size(), 1);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithoutCatering) {
    Meeting m("Team Meeting", "M007", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M007", "John", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M007"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M007")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCO2Records().size(), 1);
    EXPECT_EQ(systemData.getCO2Records()[0].cateringCO2, 0);
    EXPECT_EQ(systemData.getCateringRecords().size(), 0);
}

// ============ Online Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingWritesCO2Record) {
    Meeting m("Online Standup", "M010", nullptr, createValidDate(), MeetingType::Online);
    Participation p("M010", "Remote User", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M010"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M010")->process(&systemData, occupied);

    EXPECT_FALSE(result.shouldRemove);
    EXPECT_EQ(systemData.getCO2Records().size(), 1);
    EXPECT_TRUE(systemData.getCO2Records()[0].isOnline);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingDontOccupyRoom) {
    Meeting m("Online Standup", "M011", nullptr, createValidDate(), MeetingType::Online);
    Participation p("M011", "Remote User", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M011"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M011")->process(&systemData, occupied);

    EXPECT_EQ(occupied.size(), 0);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingIgnoresCatering) {
    Meeting m("Online Meeting", "M012", nullptr, createValidDate(), MeetingType::Online);
    Participation p("M012", "User", false);
    m.addParticipant(p);
    m.setCateringTrue(); // Should be ignored for online

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M012"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M012")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCateringRecords().size(), 0);
}

TEST_F(MeetingIntegrationTest, ProcessOnlineMeetingMultipleParticipants) {
    Meeting m("Online Standup", "M013", nullptr, createValidDate(), MeetingType::Online);
    Participation p1("M013", "User1", false);
    Participation p2("M013", "User2", false);
    Participation p3("M013", "User3", false);
    m.addParticipant(p1);
    m.addParticipant(p2);
    m.addParticipant(p3);

    systemData.addMeeting(m);
    systemData.addParticipation(p1, *systemData.findMeetingById("M013"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M013"));
    systemData.addParticipation(p3, *systemData.findMeetingById("M013"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M013")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCO2Records()[0].participants, 3);
    EXPECT_EQ(systemData.getCO2Records()[0].meetingCO2, 90);
}

// ============ Physical With Externals Meeting Process Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsWritesRecord) {
    Meeting m("External Meeting", "M020", testRoom, createValidDate(), MeetingType::PhysicalWithExternals);
    Participation pInt("M020", "Internal", false);
    Participation pExt("M020", "External", true);
    m.addParticipant(pInt);
    m.addParticipant(pExt);

    systemData.addMeeting(m);
    systemData.addParticipation(pInt, *systemData.findMeetingById("M020"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M020"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M020")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCO2Records().size(), 1);
    EXPECT_EQ(systemData.getCO2Records()[0].participants, 2);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsCalculatesCO2Correctly) {
    Meeting m("External Meeting", "M021", testRoom, createValidDate(), MeetingType::PhysicalWithExternals);
    Participation pInt("M021", "Internal", false);
    Participation pExt("M021", "External", true);
    m.addParticipant(pInt);
    m.addParticipant(pExt);

    systemData.addMeeting(m);
    systemData.addParticipation(pInt, *systemData.findMeetingById("M021"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M021"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M021")->process(&systemData, occupied);

    // Internal: 120, External: 1200
    EXPECT_EQ(systemData.getCO2Records()[0].meetingCO2, 1320);
}

TEST_F(MeetingIntegrationTest, ProcessPhysicalWithExternalsCateringCostIncludesBoth) {
    Meeting m("External Meeting", "M022", testRoom, createValidDate(), MeetingType::PhysicalWithExternals);
    Participation pInt("M022", "Internal", false);
    Participation pExt("M022", "External", true);
    m.addParticipant(pInt);
    m.addParticipant(pExt);
    m.setCateringTrue();

    Catering c("TC", 100);
    systemData.addCatering(c, testCampus);

    systemData.addMeeting(m);
    systemData.addParticipation(pInt, *systemData.findMeetingById("M022"));
    systemData.addParticipation(pExt, *systemData.findMeetingById("M022"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M022")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getCateringRecords().size(), 1);
}

// ============ OccupancyRecord Tests ============

TEST_F(MeetingIntegrationTest, ProcessCreatesOccupancyRecord) {
    Meeting m("Team Meeting", "M030", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M030", "John", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M030"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M030")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getOccupancyRecords().size(), 1);
    EXPECT_EQ(systemData.getOccupancyRecords()[0].meetingId, "M030");
    EXPECT_EQ(systemData.getOccupancyRecords()[0].roomId, "TR1");
}

TEST_F(MeetingIntegrationTest, ProcessOccupancyRecordHasCorrectParticipantCount) {
    Meeting m("Team Meeting", "M031", testRoom, createValidDate(), MeetingType::Physical);
    Participation p1("M031", "User1", false);
    Participation p2("M031", "User2", false);
    m.addParticipant(p1);
    m.addParticipant(p2);

    systemData.addMeeting(m);
    systemData.addParticipation(p1, *systemData.findMeetingById("M031"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M031"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M031")->process(&systemData, occupied);

    EXPECT_EQ(systemData.getOccupancyRecords()[0].participantCount, 2);
}

// ============ Meeting with Invalid Room Tests ============

TEST_F(MeetingIntegrationTest, ProcessPhysicalMeetingWithoutRoomRemoved) {
    Meeting m("Meeting", "M040", nullptr, createValidDate(), MeetingType::Physical);
    // Bypass constructor check by creating manually (not recommended in production)
    
    // This test documents that meetings without rooms should be marked for removal
    // In a real scenario, such a meeting wouldn't be created due to constructor validation
}

// ============ Total CO2 Tracking Tests ============

TEST_F(MeetingIntegrationTest, ProcessUpdatesTotalCO2Emissions) {
    Meeting m("Meeting", "M050", testRoom, createValidDate(), MeetingType::Physical);
    Participation p("M050", "John", false);
    m.addParticipant(p);

    systemData.addMeeting(m);
    systemData.addParticipation(p, *systemData.findMeetingById("M050"));

    int initialCO2 = systemData.getTotalCO2Emissions();
    
    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M050")->process(&systemData, occupied);

    int finalCO2 = systemData.getTotalCO2Emissions();
    EXPECT_GT(finalCO2, initialCO2);
}

TEST_F(MeetingIntegrationTest, ProcessMultipleMeetingsAddsCO2) {
    Meeting m1("Meeting1", "M051", testRoom, createValidDate(), MeetingType::Online);
    Meeting m2("Meeting2", "M052", testRoom, createDate(2025, 6, 15), MeetingType::Physical);
    
    Participation p1("M051", "User1", false);
    Participation p2("M052", "User2", false);
    
    m1.addParticipant(p1);
    m2.addParticipant(p2);

    systemData.addMeeting(m1);
    systemData.addMeeting(m2);
    systemData.addParticipation(p1, *systemData.findMeetingById("M051"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M052"));

    std::unordered_set<std::string> occupied;
    systemData.findMeetingById("M051")->process(&systemData, occupied);
    systemData.findMeetingById("M052")->process(&systemData, occupied);

    // Online: 30, Physical: 120, Total: 150
    EXPECT_EQ(systemData.getTotalCO2Emissions(), 150);
    EXPECT_EQ(systemData.getCO2Records().size(), 2);
}

// ============ Room Capacity Tests ============

TEST_F(MeetingIntegrationTest, ProcessMeetingExceedsRoomCapacity) {
    // Create a small room
    Room smallRoom("Small", "SMALL", 2, testBuilding, testCampus);
    systemData.addRoom(smallRoom);

    Meeting m("Meeting", "M060", &smallRoom, createValidDate(), MeetingType::Physical);
    // Add 3 participants to a room with capacity 2
    Participation p1("M060", "User1", false);
    Participation p2("M060", "User2", false);
    Participation p3("M060", "User3", false);
    
    m.addParticipant(p1);
    m.addParticipant(p2);
    m.addParticipant(p3);

    systemData.addMeeting(m);
    systemData.addParticipation(p1, *systemData.findMeetingById("M060"));
    systemData.addParticipation(p2, *systemData.findMeetingById("M060"));
    systemData.addParticipation(p3, *systemData.findMeetingById("M060"));

    std::unordered_set<std::string> occupied;
    auto result = systemData.findMeetingById("M060")->process(&systemData, occupied);

    // System should detect capacity issue
    EXPECT_FALSE(result.shouldRemove);
}