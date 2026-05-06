#include <gtest/gtest.h>
#include "../../SystemData.h"
#include "../../Room.h"
#include "../../Meeting.h"
#include "../../Participation.h"
#include "../../DesignByContract.h"
#include "../../HelperFunctie.h"
#include "../../Campus.h"
#include "../../Building.h"
#include "../../Catering.h"
#include "../../CO2Record.h"
#include "../../CateringRecord.h"

#include <string>
#include <chrono>
#include <fstream>
#include <sstream>
#include <filesystem>

class SystemDataIntegrationTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;
    HelperFunctie hf;

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
        std::filesystem::create_directories("test_output");
        std::filesystem::create_directories("test_expected");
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

    Meeting addBasicMeeting(const std::string& meetingId = "M001",
                            const std::string& roomId = "R001",
                            std::chrono::year_month_day date = std::chrono::year_month_day{},
                            MeetingType type = MeetingType::Physical) {

        if (date == std::chrono::year_month_day{}) {
            date = hf.createValidDate();
        }

        Room* roomPtr = getRoom(roomId);
        Meeting m("Team Meeting", meetingId, roomPtr, date, type);
        sys.addMeeting(m);
        return m;
    }

    std::string readFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return "";
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }
};

// ===================== STATUS =====================

TEST_F(SystemDataIntegrationTest, WriteStatusReportHappyDay) {
    addBasicRoom();
    addBasicMeeting();
    EXPECT_TRUE(sys.writeStatusReport("test_output/status.txt"));
}

// ===================== CATERING =====================

TEST_F(SystemDataIntegrationTest, WriteCateringFileHappyDay) {
    sys.addCampus(*campus);

    Catering c("C001", 50);
    sys.addCatering(c, campus);

    CateringRecord rec{
        "M001",          // meetingId
        "R001",          // roomId
        "Campus_CDE",    // campusId
        hf.createValidDate(), // date
        10,              // participants
        50.0,            // cost
        50               // co2
    };

    sys.addCateringRecord(rec);

    EXPECT_TRUE(sys.writeCateringFile("test_output/catering.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCateringFileCreatesFile) {
    sys.addCampus(*campus);

    Catering c("C001", 50);
    sys.addCatering(c, campus);

    CateringRecord rec{
        "M001", "R001", "Campus_CDE",
        hf.createValidDate(),
        10, 50.0, 50
    };

    sys.addCateringRecord(rec);

    std::string filename = "test_output/catering_exists.txt";
    sys.writeCateringFile(filename);

    std::ifstream f(filename);
    EXPECT_TRUE(f.is_open());
}

TEST_F(SystemDataIntegrationTest, WriteCateringFileMatchesExpected) {
    sys.addCampus(*campus);

    Catering c("C001", 50);
    sys.addCatering(c, campus);

    CateringRecord rec{
        "M001", "R001", "Campus_CDE",
        hf.createValidDate(),
        10, 50.0, 50
    };

    sys.addCateringRecord(rec);

    sys.writeCateringFile("test_output/catering_compare.txt");

    std::string expected = readFile("test_expected/catering_expected.txt");
    std::string actual = readFile("test_output/catering_compare.txt");

    EXPECT_EQ(actual, expected);
}

TEST_F(SystemDataIntegrationTest, WriteCateringFileEmptyRecords) {
    EXPECT_TRUE(sys.writeCateringFile("test_output/catering_empty.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileHappyDay) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001",                 // meetingId
        "R001",                 // roomId
        false,                  // isOnline
        10,                     // participants
        100,                    // meetingCO2
        0,                      // cateringCO2
        100,                    // totalCO2
        hf.createValidDate()    // date
    };

    sys.addCO2Record(rec);

    EXPECT_TRUE(sys.writeCO2File("test_output/co2.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileCreatesFile) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001",
        "R001",
        false,
        10,
        100,
        0,
        100,
        hf.createValidDate()
    };

    sys.addCO2Record(rec);

    std::string filename = "test_output/co2_exists.txt";
    sys.writeCO2File(filename);

    std::ifstream f(filename);
    EXPECT_TRUE(f.is_open());
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileMatchesExpected) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001",
        "R001",
        false,
        10,
        100,
        0,
        100,
        hf.createValidDate()
    };

    sys.addCO2Record(rec);

    sys.writeCO2File("test_output/co2_compare.txt");

    std::string expected = readFile("test_expected/co2_expected.txt");
    std::string actual = readFile("test_output/co2_compare.txt");

    EXPECT_EQ(actual, expected);
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileEmptyRecords) {
    EXPECT_TRUE(sys.writeCO2File("test_output/co2_empty.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileMultipleRecords) {
    sys.addCampus(*campus);

    CO2Record rec1{
        "M001", "R001", false, 10, 100, 0, 100,
        hf.createValidDate()
    };

    CO2Record rec2{
        "M002", "R002", false, 20, 150, 0, 150,
        hf.createValidDate()
    };

    CO2Record rec3{
        "M003", "R003", true, 5, 75, 0, 75,
        hf.createValidDate()
    };

    sys.addCO2Record(rec1);
    sys.addCO2Record(rec2);
    sys.addCO2Record(rec3);

    sys.writeCO2File("test_output/co2_multiple.txt");

    std::string expected = readFile("test_expected/co2_multiple_expected.txt");
    std::string actual = readFile("test_output/co2_multiple.txt");

    EXPECT_EQ(actual, expected);
}