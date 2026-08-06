#include <gtest/gtest.h>
#include "../../Code/output/OutputManager.h"
#include "../../Code/output/ConsoleOutputDestination.h"
#include "../../Code/output/OutputPaths.h"
#include "../../Code/HelperFunctie.h"
#include <string>
#include <fstream>
#include <memory>

class OutputManagerUnitTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    void SetUp() override {
        // reset naar default om tests onafhankelijk te houden
        om.setDestination(std::make_unique<ConsoleOutputDestination>());
    }
};

// ===================== INFO =====================

TEST_F(OutputManagerUnitTest, InfoOutputContainsPrefix) {
    testing::internal::CaptureStdout();

    om.print(OutputLevel::INFO, "hello");

    std::string output = testing::internal::GetCapturedStdout();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_unit_actual_log.txt");
    actualLog << output;
    actualLog.close();

    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "info_unit_actual_log.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "info_unit_expected_log.txt"));
}

// ===================== WARNING =====================

TEST_F(OutputManagerUnitTest, WarningOutputContainsPrefix) {
    testing::internal::CaptureStderr();

    om.print(OutputLevel::WARNING, "warn");

    std::string output = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_unit_actual_log.txt");
    actualLog << output;
    actualLog.close();

    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "warning_unit_actual_log.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "warning_unit_expected_log.txt"));
}

// ===================== ERROR =====================

TEST_F(OutputManagerUnitTest, ErrorOutputContainsPrefix) {
    testing::internal::CaptureStderr();

    om.print(OutputLevel::ERROR, "error");

    std::string output = testing::internal::GetCapturedStderr();

    std::ofstream actualLog(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_unit_actual_log.txt");
    actualLog << output;
    actualLog.close();

    EXPECT_TRUE(HelperFunctie::FileCompare(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "error_unit_actual_log.txt", OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "error_unit_expected_log.txt"));
}
