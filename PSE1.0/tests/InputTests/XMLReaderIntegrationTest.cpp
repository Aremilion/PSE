#include <gtest/gtest.h>
#include "../../Code/XMLReader.h"
#include "../../Code/SystemData.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Room.h"
#include "../../Code/Catering.h"
#include "../../Code/output/OutputManager.h"
#include "../../Code/output/ConsoleOutputDestination.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/output/OutputPaths.h"
#include <chrono>
#include <fstream>
#include <memory>
#include <string>

class XMLReaderIntegrationTest : public ::testing::Test {
protected:
    SystemData sys;
    const std::string path = TEST_XML_PATH;

    void SetUp() override {
        sys = SystemData();

        // DEBUG_main.cpp's global test listener redirects OutputManager's destination
        // to a suppressed sink before every test — reset it to the console here so
        // testing::internal::CaptureStderr()/CaptureStdout() actually captures something
        // (same idiom as OutputManagerUnitTest.cpp's SetUp()).
        OutputManager::getInstance().setDestination(std::make_unique<ConsoleOutputDestination>());
    }

    void TearDown() override {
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
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "catering_missing_fields.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_missing_fields_are_skipped_with_specific_messages_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_missing_fields_are_skipped_with_specific_messages_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "catering_missing_fields_are_skipped_with_specific_messages_expected_log.txt"));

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
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "catering_unknown_campus.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_unknown_campus_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_unknown_campus_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "catering_unknown_campus_is_skipped_with_message_expected_log.txt"));

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(sys.findCateringByCampus(*c), nullptr);
}

TEST_F(XMLReaderIntegrationTest, DuplicateRoomBookingRejectedWithSpecificMessage) {
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "duplicate_room.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "duplicate_room_booking_rejected_with_specific_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_FALSE(success);
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_EQ(sys.findMeetingById("M002"), nullptr);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "duplicate_room_booking_rejected_with_specific_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "duplicate_room_booking_rejected_with_specific_message_expected_log.txt"));
}

TEST_F(XMLReaderIntegrationTest, EmptySystemParsesSuccessfully) {
    bool success = XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_TRUE(success);
}

TEST_F(XMLReaderIntegrationTest, InvalidMeetingDateIsSkippedWithMessage) {
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "invalid_date.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "invalid_meeting_date_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "invalid_meeting_date_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "invalid_meeting_date_is_skipped_with_message_expected_log.txt"));
}

TEST_F(XMLReaderIntegrationTest, RenovationEndBeforeStartIsSkippedWithMessage) {
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "renovation_end_before_start.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_end_before_start_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);

    Room* r = sys.findRoomById("R001");
    ASSERT_NE(r, nullptr);
    EXPECT_FALSE(r->isUnderRenovation(std::chrono::year{2026}/7/10));

    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_end_before_start_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "renovation_end_before_start_is_skipped_with_message_expected_log.txt"));
}

TEST_F(XMLReaderIntegrationTest, RenovationMissingEndIsSkippedWithMessage) {
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "renovation_missing_fields.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_missing_end_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_missing_end_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "renovation_missing_end_is_skipped_with_message_expected_log.txt"));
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
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "renovation_unknown_room.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_unknown_room_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "renovation_unknown_room_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "renovation_unknown_room_is_skipped_with_message_expected_log.txt"));
}

TEST_F(XMLReaderIntegrationTest, ParticipationForUnknownMeetingIsSkippedWithMessage) {
    testing::internal::CaptureStderr();
    bool success = XMLReader::parseFile(path + "unknown_meeting_in_participation.xml", sys);
    std::string captured = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "participation_for_unknown_meeting_is_skipped_with_message_actual_log.txt");
    actualLog << captured;
    actualLog.close();

    EXPECT_TRUE(success);
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_TRUE(HelperFunctie::FileCompare(
        OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "participation_for_unknown_meeting_is_skipped_with_message_actual_log.txt",
        OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "participation_for_unknown_meeting_is_skipped_with_message_expected_log.txt"));
}
