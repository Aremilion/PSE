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
#include <functional>

class OutputManagerTest: public ::testing::Test {
protected:
    friend class OutputManager;

    virtual void SetUp() {
    }

    virtual void TearDown() {
    }

    OutputManager& om = OutputManager::getInstance();

    void runOutputTest(const std::string& actualFilename,
                        const std::string& expectedFilename,
                        const std::function<void()>& action) {
        om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + actualFilename));
        action();

        EXPECT_TRUE(HelperFunctie::FileExists(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + actualFilename));
        EXPECT_FALSE(HelperFunctie::FileIsEmpty(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + actualFilename));
        EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + actualFilename, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + expectedFilename));
    }
};

/**
 * Tests the basic INFO message output
 */
TEST_F(OutputManagerTest, InfoMessageLoggedCorrectly) {
    runOutputTest("info_actual.txt", "output_1_log_info.txt",
                  [this] { om.print(OutputLevel::INFO, "Hello"); });
}

/**
 * Tests the basic WARNING message output
 */
TEST_F(OutputManagerTest, WarningMessageLoggedCorrectly) {
    runOutputTest("warning_actual.txt", "output_2_log_warning.txt",
                  [this] { om.print(OutputLevel::WARNING, "Be careful"); });
}

/**
 * Tests the basic ERROR message output
 */
TEST_F(OutputManagerTest, ErrorMessageLoggedCorrectly) {
    runOutputTest("error_actual.txt", "output_3_log_error.txt",
                  [this] { om.print(OutputLevel::ERROR, "Something failed"); });
}

/**
 * Tests the online meeting processed message
 */
TEST_F(OutputManagerTest, OnlineMeetingLoggedCorrectly) {
    runOutputTest("onlineMeeting_actual.txt", "output_4_log_online_meeting.txt",
                  [this] { om.printOnlineMeetingProcessed("M1", 120); });
}

/**
 * Tests the physical meeting scheduled message
 */
TEST_F(OutputManagerTest, PhysicalMeetingLoggedCorrectly) {
    runOutputTest("physicalMeeting_actual.txt", "output_5_log_physical_meeting.txt",
                  [this] { om.printPhysicalMeetingScheduled("M1", "R1", 10, 8, 2, 50, 12.5, 80); });
}

/**
 * Tests the meeting cannot be scheduled message
 */
TEST_F(OutputManagerTest, CannotBeScheduledLoggedCorrectly) {
    runOutputTest("cannotSchedule_actual.txt", "output_6_log_cannot_schedule.txt",
                  [this] { om.printMeetingCannotBeScheduled("M1", "R1"); });
}