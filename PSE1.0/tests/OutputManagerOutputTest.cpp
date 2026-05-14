#include <filesystem>
#include <iostream>
#include <fstream>
#include <gtest/gtest.h>

using namespace std;

#include "../OutputManager.h"
#include "../HelperFunctie.h"

class OutputManagerTest: public ::testing::Test {
protected:
    friend class OutputManager;

    virtual void SetUp() {
        // Ensure directories exist
        ASSERT_TRUE(HelperFunctie::DirectoryExists("../tests/expectedOutput"));
        ASSERT_TRUE(HelperFunctie::DirectoryExists("../tests/actualOutput"));

        // Clear ALL output files from previous test runs
        std::string actualOutputDir = "../tests/actualOutput";
        for (const auto& entry : std::filesystem::directory_iterator(actualOutputDir)) {
            if (entry.is_regular_file()) {
                std::filesystem::remove(entry.path());
            }
        }
    }

    virtual void TearDown() {
    }

    OutputManager& om = OutputManager::getInstance();
};

/**
 * Tests the basic INFO message output
 */
TEST_F(OutputManagerTest, InfoMessageLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/info_actual.txt");
    om.print(OutputLevel::INFO, "Hello");

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/info_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/info_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/info_actual.txt", "../tests/expectedOutput/output_1_log_info.txt"));
}

/**
 * Tests the basic WARNING message output
 */
TEST_F(OutputManagerTest, WarningMessageLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/warning_actual.txt");
    om.print(OutputLevel::WARNING, "Be careful");

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/warning_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/warning_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/warning_actual.txt", "../tests/expectedOutput/output_2_log_warning.txt"));
}

/**
 * Tests the basic ERROR message output
 */
TEST_F(OutputManagerTest, ErrorMessageLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/error_actual.txt");
    om.print(OutputLevel::ERROR, "Something failed");

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/error_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/error_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/error_actual.txt", "../tests/expectedOutput/output_3_log_error.txt"));
}

/**
 * Tests the online meeting processed message
 */
TEST_F(OutputManagerTest, OnlineMeetingLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/onlineMeeting_actual.txt");
    om.printOnlineMeetingProcessed("M1", 120);

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/onlineMeeting_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/onlineMeeting_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/onlineMeeting_actual.txt", "../tests/expectedOutput/output_4_log_online_meeting.txt"));
}

/**
 * Tests the physical meeting scheduled message
 */
TEST_F(OutputManagerTest, PhysicalMeetingLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/physicalMeeting_actual.txt");
    om.printPhysicalMeetingScheduled("M1", "R1", 10, 8, 2, 50, 12.5, 80);

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/physicalMeeting_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/physicalMeeting_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/physicalMeeting_actual.txt", "../tests/expectedOutput/output_5_log_physical_meeting.txt"));
}

/**
 * Tests the meeting cannot be scheduled message
 */
TEST_F(OutputManagerTest, CannotBeScheduledLoggedCorrectly) {
    om.setDestination(OutputDestination::FILE, "../tests/actualOutput/cannotSchedule_actual.txt");
    om.printMeetingCannotBeScheduled("M1", "R1");

    EXPECT_TRUE(HelperFunctie::FileExists("../tests/actualOutput/cannotSchedule_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty("../tests/actualOutput/cannotSchedule_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare("../tests/actualOutput/cannotSchedule_actual.txt", "../tests/expectedOutput/output_6_log_cannot_schedule.txt"));
}