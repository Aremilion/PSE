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
#include "../../Code/Catering.h"
#include "../../Code/CO2Record.h"
#include "../../Code/CateringRecord.h"
#include "../../Code/output/TxtOutputWriter.h"
#include "../../Code/output/OutputPaths.h"

#include <string>
#include <chrono>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <memory>

class SystemDataIntegrationTest : public ::testing::Test {
protected:
    SystemData sys;
    Campus* campus;
    Building* building;
    HelperFunctie hf;

    void SetUp() override {
        campus = new Campus("Campus Drie Eiken", "Campus_CDE");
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
                            const std::string& roomId = "R001",
                            std::chrono::year_month_day date = std::chrono::year_month_day{}) {

        if (date == std::chrono::year_month_day{}) {
            date = hf.createValidDate();
        }

        Room* roomPtr = getRoom(roomId);
        sys.addMeeting(std::make_unique<PhysicalMeeting>("Team Meeting", meetingId, roomPtr, date));
        return sys.findMeetingById(meetingId);
    }
};

// ===================== STATUS =====================

TEST_F(SystemDataIntegrationTest, WriteStatusReportHappyDay) {
    addBasicRoom();
    addBasicMeeting();

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "status_actual.txt";
    { TxtOutputWriter w(path); sys.writeStatusReport(&w); }

    EXPECT_TRUE(HelperFunctie::FileExists(path));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(path));
}

// ===================== CATERING =====================

TEST_F(SystemDataIntegrationTest, WriteCateringFileHappyDay) {
    sys.addCampus(*campus);

    Catering c("C001", 50);
    sys.addCatering(c, campus);

    CateringRecord rec{
        "M001", "R001", "Campus_CDE",
        hf.createValidDate(),
        10, 50.0, 50
    };
    sys.addCateringRecord(rec);

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_happyDay.txt";
    { TxtOutputWriter w(path); EXPECT_TRUE(sys.writeCateringFile(&w)); }

    EXPECT_TRUE(HelperFunctie::FileExists(path));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(path));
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

    std::string filename = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_creates.txt";
    { TxtOutputWriter w(filename); sys.writeCateringFile(&w); }

    EXPECT_TRUE(HelperFunctie::FileExists(filename));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(filename));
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

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_compare.txt";
    { TxtOutputWriter w(path); sys.writeCateringFile(&w); }

    EXPECT_TRUE(HelperFunctie::FileCompare(path,
                                           OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "catering_expected.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCateringFileEmptyRecords) {
    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_empty.txt";
    bool result;
    { TxtOutputWriter w(path); result = sys.writeCateringFile(&w); }

    EXPECT_TRUE(result);
    EXPECT_TRUE(HelperFunctie::FileExists(path));
}

// ===================== CO2 =====================

TEST_F(SystemDataIntegrationTest, WriteCO2FileHappyDay) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001", "R001", false, 10, 100, 0, 100,
        hf.createValidDate()
    };
    sys.addCO2Record(rec);

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_happyDay.txt";
    { TxtOutputWriter w(path); EXPECT_TRUE(sys.writeCO2File(&w)); }

    EXPECT_TRUE(HelperFunctie::FileExists(path));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(path));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileCreatesFile) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001", "R001", false, 10, 100, 0, 100,
        hf.createValidDate()
    };
    sys.addCO2Record(rec);

    std::string filename = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_creates.txt";
    { TxtOutputWriter w(filename); sys.writeCO2File(&w); }

    EXPECT_TRUE(HelperFunctie::FileExists(filename));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(filename));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileMatchesExpected) {
    sys.addCampus(*campus);

    CO2Record rec{
        "M001", "R001", false, 10, 100, 0, 100,
        hf.createValidDate()
    };
    sys.addCO2Record(rec);

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_compare.txt";
    { TxtOutputWriter w(path); sys.writeCO2File(&w); }

    EXPECT_TRUE(HelperFunctie::FileCompare(path,
                                           OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "co2_expected.txt"));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileEmptyRecords) {
    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_empty.txt";
    bool result;
    { TxtOutputWriter w(path); result = sys.writeCO2File(&w); }

    EXPECT_TRUE(result);
    EXPECT_TRUE(HelperFunctie::FileExists(path));
}

TEST_F(SystemDataIntegrationTest, WriteCO2FileMultipleRecords) {
    sys.addCampus(*campus);

    CO2Record rec1{"M001", "R001", false, 10, 100, 0, 100, hf.createValidDate()};
    CO2Record rec2{"M002", "R002", false, 20, 150, 0, 150, hf.createValidDate()};
    CO2Record rec3{"M003", "R003", true,   5,  75, 0,  75, hf.createValidDate()};

    sys.addCO2Record(rec1);
    sys.addCO2Record(rec2);
    sys.addCO2Record(rec3);

    std::string path = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_multiple.txt";
    { TxtOutputWriter w(path); sys.writeCO2File(&w); }

    EXPECT_TRUE(HelperFunctie::FileCompare(path,
                                           OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "co2_multiple_expected.txt"));
}
