#include <filesystem>
#include <iostream>
#include <fstream>
#include <gtest/gtest.h>

using namespace std;

#include "../../Code/output/OutputManager.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/output/OutputPaths.h"
#include "../../Code/output/FileOutputDestination.h"
#include <memory>

class OutputManagerTest: public ::testing::Test {
protected:
    friend class OutputManager;

    virtual void SetUp() {
    }

    virtual void TearDown() {
    }

    OutputManager& om = OutputManager::getInstance();
};

/**
 * Tests the basic INFO message output
 */
TEST_F(OutputManagerTest, InfoMessageLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_actual.txt"));
    om.print(OutputLevel::INFO, "Hello");

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_1_log_info.txt"));
}

/**
 * Tests the basic WARNING message output
 */
TEST_F(OutputManagerTest, WarningMessageLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_actual.txt"));
    om.print(OutputLevel::WARNING, "Be careful");

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_2_log_warning.txt"));
}

/**
 * Tests the basic ERROR message output
 */
TEST_F(OutputManagerTest, ErrorMessageLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_actual.txt"));
    om.print(OutputLevel::ERROR, "Something failed");

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_3_log_error.txt"));
}

/**
 * Tests the online meeting processed message
 */
TEST_F(OutputManagerTest, OnlineMeetingLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "onlineMeeting_actual.txt"));
    om.printOnlineMeetingProcessed("M1", 120);

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "onlineMeeting_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "onlineMeeting_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "onlineMeeting_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_4_log_online_meeting.txt"));
}

/**
 * Tests the physical meeting scheduled message
 */
TEST_F(OutputManagerTest, PhysicalMeetingLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "physicalMeeting_actual.txt"));
    om.printPhysicalMeetingScheduled("M1", "R1", 10, 8, 2, 50, 12.5, 80);

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "physicalMeeting_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "physicalMeeting_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "physicalMeeting_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_5_log_physical_meeting.txt"));
}

/**
 * Tests the meeting cannot be scheduled message
 */
TEST_F(OutputManagerTest, CannotBeScheduledLoggedCorrectly) {
    om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "cannotSchedule_actual.txt"));
    om.printMeetingCannotBeScheduled("M1", "R1");

    EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "cannotSchedule_actual.txt"));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "cannotSchedule_actual.txt"));
    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "cannotSchedule_actual.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_6_log_cannot_schedule.txt"));
}