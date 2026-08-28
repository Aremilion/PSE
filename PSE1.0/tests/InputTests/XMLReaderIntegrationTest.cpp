#include <gtest/gtest.h>
#include "../../Code/XMLReader.h"
#include "../../Code/SystemData.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Room.h"
#include "../../Code/Catering.h"
#include "../../Code/output/OutputManager.h"
#include "../../Code/output/ConsoleOutputDestination.h"
#include <chrono>
#include <functional>
#include <memory>
#include <string>

class XMLReaderIntegrationTest : public ::testing::Test {
protected:
    SystemData sys;
    const std::string path = TEST_XML_PATH;

    void SetUp() override {
        sys = SystemData();
        // Geen setDestination hier: DEBUG_main.cpp's globale listener zet OutputManager
        // vóór elke test op de categorized-file destination (xmlreader_*.txt), dus de
        // meeste tests hieronder loggen stil naar bestand. Enkel de tests die de exacte
        // tekst van een bericht verifiëren, schakelen zelf tijdelijk naar Console
        // (zie captureStderrDuringParse hieronder).
    }

    void TearDown() override {
    }

    // Zet OutputManager tijdelijk op Console, voert `action` uit, en vangt zowel stdout
    // (weggegooid) als stderr (teruggegeven) volledig op — zodat CaptureStderr() hier iets
    // te vangen heeft zonder dat er iets op de echte terminal verschijnt.
    std::string captureStderrDuringParse(const std::function<void()>& action) {
        OutputManager::getInstance().setDestination(std::make_unique<ConsoleOutputDestination>());
        testing::internal::CaptureStdout();
        testing::internal::CaptureStderr();
        action();
        testing::internal::GetCapturedStdout();
        return testing::internal::GetCapturedStderr();
    }
};

// Tests: HappyDayLoadsCorrectly, CampusesAreLoaded (basic), OnlineMeetingHasNoRoom (basic),
//        RenovationIsAppliedCorrectly (basic), CateringIsLoaded (basic)
TEST_F(XMLReaderIntegrationTest, ValidFilesLoadCorrectly) {
    const std::vector<std::string> validFiles = {
        "input_1_happy_day.xml",
        "input_2_valid_campus.xml",
        "input_3_online_meeting.xml",
        "input_4_renovation_happy_day.xml",
        "input_5_catering_happy_day.xml"
    };

    int fileCounter = 1;
    for (const auto& filename : validFiles) {
        SystemData s;
        bool success = XMLReader::parseFile(path + filename, s);
        EXPECT_TRUE(success) << "File " << fileCounter << " (" << filename << ") should load";
        fileCounter++;
    }
    EXPECT_EQ(fileCounter - 1, 5);
}

TEST_F(XMLReaderIntegrationTest, InvalidSystemReturnsFalse) {
    SystemData s;
    EXPECT_FALSE(XMLReader::parseFile(path + "input_10_invalid_system.xml", s));
}

TEST_F(XMLReaderIntegrationTest, BadBuildingIsSkipped) {
    XMLReader::parseFile(path + "input_6_bad_building.xml", sys);
    EXPECT_EQ(sys.findBuildingById("CDE_R"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, BadRoomIsSkipped) {
    XMLReader::parseFile(path + "input_7_bad_room.xml", sys);
    EXPECT_EQ(sys.findRoomById("Room_001"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, FileNotFoundFails) {
    EXPECT_FALSE(XMLReader::parseFile(path + "doesnotexist.xml", sys));
}

TEST_F(XMLReaderIntegrationTest, MissingRootFails) {
    EXPECT_FALSE(XMLReader::parseFile(path + "no_root.xml", sys));
}

TEST_F(XMLReaderIntegrationTest, CampusesAreLoaded) {
    XMLReader::parseFile(path + "input_2_valid_campus.xml", sys);
    EXPECT_NE(sys.findCampusById("Campus_CDE"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, BuildingsLinkedToCampus) {
    XMLReader::parseFile(path + "input_2_valid_campus.xml", sys);

    Building* b = sys.findBuildingById("CDE_R");
    ASSERT_NE(b, nullptr);

    EXPECT_EQ(b->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderIntegrationTest, RoomsLinkedCorrectly) {
    XMLReader::parseFile(path + "input_2_valid_campus.xml", sys);

    Room* r = sys.findRoomById("Room_001");
    ASSERT_NE(r, nullptr);

    EXPECT_EQ(r->getBuilding(), sys.findBuildingById("CDE_R"));
    EXPECT_EQ(r->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderIntegrationTest, MissingRoomFieldsSkipped) {
    XMLReader::parseFile(path + "input_8_missing_room_fields.xml", sys);
    EXPECT_EQ(sys.findRoomById("R001"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, MeetingIsLoaded) {
    XMLReader::parseFile(path + "input_1_happy_day.xml", sys);
    EXPECT_NE(sys.findMeetingById("Meeting_478463"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, ParticipationCountCorrect) {
    XMLReader::parseFile(path + "input_1_happy_day.xml", sys);
    Meeting* mt  = sys.findMeetingById("Meeting_478463") ;
    EXPECT_EQ(mt->getParticipationCount(), 2);
}

TEST_F(XMLReaderIntegrationTest, OnlineMeetingHasNoRoom) {
    XMLReader::parseFile(path + "input_3_online_meeting.xml", sys);

    auto* m = sys.findMeetingById("M1");
    ASSERT_NE(m, nullptr);

    EXPECT_EQ(m->getRoom(), nullptr);
}

TEST_F(XMLReaderIntegrationTest, ExternalNotAllowedIsSkipped) {
    XMLReader::parseFile(path + "input_9_external_not_allowed.xml", sys);
    Meeting* mt  = sys.findMeetingById("M1");
    EXPECT_EQ(mt->getParticipationCount(), 0);
}

TEST_F(XMLReaderIntegrationTest, RenovationIsAppliedCorrectly) {
    XMLReader::parseFile(path + "input_4_renovation_happy_day.xml", sys);
    Room* r = sys.findRoomById("R001");
    bool result  = r->isUnderRenovation(std::chrono::year{2026}/7/10)  ;
    bool result2  = r->isUnderRenovation(std::chrono::year{2026}/7/1) ;

    EXPECT_TRUE(result);
    EXPECT_FALSE(result2);
}

TEST_F(XMLReaderIntegrationTest, CateringIsLoaded) {
    XMLReader::parseFile(path + "input_5_catering_happy_day.xml", sys);

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);

    Catering* cat = sys.findCateringByCampus(*c);
    ASSERT_NE(cat, nullptr);

    EXPECT_EQ(cat->getCO2(), 20);
}

TEST_F(XMLReaderIntegrationTest, InvalidCateringCO2IsSkipped) {
    bool success = XMLReader::parseFile(path + "catering_invalid_co2.xml", sys);
    EXPECT_TRUE(success);

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);

    Catering* cat = sys.findCateringByCampus(*c);
    EXPECT_EQ(cat, nullptr);
}

TEST_F(XMLReaderIntegrationTest, CateringMissingFieldsAreSkippedWithSpecificMessages) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "catering_missing_fields.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_NE(captured.find("CATERING for campus 'Campus_CDE' missing CO2 — skipping."), std::string::npos);
    EXPECT_NE(captured.find("CATERING missing CAMPUS — skipping."), std::string::npos);

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(sys.findCateringByCampus(*c), nullptr);
}

TEST_F(XMLReaderIntegrationTest, MultipleCateringEntriesAllLoaded) {
    bool success = XMLReader::parseFile(path + "catering_multiple.xml", sys);
    EXPECT_TRUE(success);

    Campus* cde = sys.findCampusById("Campus_CDE");
    Campus* cmi = sys.findCampusById("Campus_CMI");
    ASSERT_NE(cde, nullptr);
    ASSERT_NE(cmi, nullptr);

    Catering* catCde = sys.findCateringByCampus(*cde);
    Catering* catCmi = sys.findCateringByCampus(*cmi);
    ASSERT_NE(catCde, nullptr);
    ASSERT_NE(catCmi, nullptr);

    EXPECT_EQ(catCde->getCO2(), 20);
    EXPECT_EQ(catCmi->getCO2(), 35);
}

TEST_F(XMLReaderIntegrationTest, CateringUnknownCampusIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "catering_unknown_campus.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_NE(captured.find("Unknown campus 'DOES_NOT_EXIST' for catering — skipping."), std::string::npos);

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(sys.findCateringByCampus(*c), nullptr);
}

TEST_F(XMLReaderIntegrationTest, DuplicateRoomBookingRejectedWithSpecificMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "duplicate_room.xml", sys);
    });

    EXPECT_FALSE(success);
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_EQ(sys.findMeetingById("M002"), nullptr);
    EXPECT_NE(captured.find("Meeting 'M002' conflicts with an existing meeting in room 'R001' on '2026-05-22' — skipping."), std::string::npos);
}

TEST_F(XMLReaderIntegrationTest, EmptySystemParsesSuccessfully) {
    bool success = XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_TRUE(success);
}

TEST_F(XMLReaderIntegrationTest, InvalidMeetingDateIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "invalid_date.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(captured.find("Invalid date '2025-13-01' for meeting 'M001' — skipping."), std::string::npos);
}

TEST_F(XMLReaderIntegrationTest, RenovationEndBeforeStartIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "renovation_end_before_start.xml", sys);
    });

    EXPECT_TRUE(success);

    Room* r = sys.findRoomById("R001");
    ASSERT_NE(r, nullptr);
    EXPECT_FALSE(r->isUnderRenovation(std::chrono::year{2026}/7/10));

    EXPECT_NE(captured.find("RENOVATION for room 'R001' has END ('2026-07-06') before START ('2026-07-14') — skipping."), std::string::npos);
}

TEST_F(XMLReaderIntegrationTest, RenovationMissingEndIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "renovation_missing_fields.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_NE(captured.find("RENOVATION for room 'R001' missing END date — skipping."), std::string::npos);
}

TEST_F(XMLReaderIntegrationTest, MultipleRenovationsAllApplied) {
    bool success = XMLReader::parseFile(path + "renovation_multiple.xml", sys);
    EXPECT_TRUE(success);

    Room* r1 = sys.findRoomById("R001");
    Room* r2 = sys.findRoomById("R002");
    ASSERT_NE(r1, nullptr);
    ASSERT_NE(r2, nullptr);

    EXPECT_TRUE(r1->isUnderRenovation(std::chrono::year{2026}/7/5));
    EXPECT_TRUE(r2->isUnderRenovation(std::chrono::year{2026}/8/15));
}

TEST_F(XMLReaderIntegrationTest, RenovationUnknownRoomIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "renovation_unknown_room.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_NE(captured.find("RENOVATION references unknown room 'DOES_NOT_EXIST' — skipping."), std::string::npos);
}

TEST_F(XMLReaderIntegrationTest, ParticipationForUnknownMeetingIsSkippedWithMessage) {
    bool success = false;
    std::string captured = captureStderrDuringParse([&] {
        success = XMLReader::parseFile(path + "unknown_meeting_in_participation.xml", sys);
    });

    EXPECT_TRUE(success);
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(captured.find("Unknown meeting 'doesnotexist' for participation of user 'Alice' — skipping."), std::string::npos);
}
