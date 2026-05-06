#include <gtest/gtest.h>
#include "../../OutputManager.h"
#include <string>
#include <fstream>

class OutputManagerUnitTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    void SetUp() override {
        // reset naar default om tests onafhankelijk te houden
        om.setDestination(OutputDestination::CONSOLE);
    }
};

// ===================== INFO =====================

TEST_F(OutputManagerUnitTest, InfoOutputContainsPrefix) {
    testing::internal::CaptureStdout();

    om.print(OutputLevel::INFO, "hello");

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("[INFO]"), std::string::npos);
    EXPECT_NE(output.find("hello"), std::string::npos);
}

// ===================== WARNING =====================

TEST_F(OutputManagerUnitTest, WarningOutputContainsPrefix) {
    testing::internal::CaptureStdout();

    om.print(OutputLevel::WARNING, "warn");

    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_NE(output.find("[WARNING]"), std::string::npos);
    EXPECT_NE(output.find("warn"), std::string::npos);
}

// ===================== ERROR =====================

TEST_F(OutputManagerUnitTest, ErrorOutputContainsPrefix) {
    testing::internal::CaptureStderr();

    om.print(OutputLevel::ERROR, "error");

    std::string output = testing::internal::GetCapturedStderr();
    EXPECT_NE(output.find("[ERROR]"), std::string::npos);
    EXPECT_NE(output.find("error"), std::string::npos);
}

// ===================== DESTINATION =====================

TEST_F(OutputManagerUnitTest, CanSwitchToFileDestination) {
    std::string file = "test_output/log.txt";

    om.setDestination(OutputDestination::FILE, file);
    om.print(OutputLevel::INFO, "file_test");

    std::ifstream f(file);
    EXPECT_TRUE(f.is_open());
}