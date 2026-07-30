#include <gtest/gtest.h>
#include "../../Code/output/OutputManager.h"
#include "../../Code/output/ConsoleOutputDestination.h"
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
    EXPECT_NE(output.find("[INFO]"), std::string::npos);
    EXPECT_NE(output.find("hello"), std::string::npos);
}

// ===================== WARNING =====================

TEST_F(OutputManagerUnitTest, WarningOutputContainsPrefix) {
    testing::internal::CaptureStderr();

    om.print(OutputLevel::WARNING, "warn");

    std::string output = testing::internal::GetCapturedStderr();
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
