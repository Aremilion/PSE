#include <gtest/gtest.h>
#include "../../Code/output/OutputManager.h"
#include "../../Code/output/OutputPaths.h"
#include "../../Code/output/ConsoleOutputDestination.h"
#include "../../Code/output/FileOutputDestination.h"
#include "../../Code/output/BothOutputDestination.h"
#include "../../Code/HelperFunctie.h"
#include <functional>
#include <memory>
#include <fstream>
#include <sstream>

class OutputManagerIntegrationTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    void SetUp() override {
        om.setDestination(std::make_unique<ConsoleOutputDestination>());
    }
};

TEST_F(OutputManagerIntegrationTest, SetDestinationFileDoesNotCrash) {
    EXPECT_NO_THROW(om.setDestination(std::make_unique<FileOutputDestination>(OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "log.txt")));
}

TEST_F(OutputManagerIntegrationTest, SetDestinationBothWorks) {
    const std::string logPath = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "both_log.txt";
    const std::string distinctiveMessage = "SetDestinationBothWorks-marker-8f2c";

    EXPECT_NO_THROW(om.setDestination(std::make_unique<BothOutputDestination>(logPath)));

    testing::internal::CaptureStdout();
    om.print(OutputLevel::INFO, distinctiveMessage);
    std::string consoleOutput = testing::internal::GetCapturedStdout();

    const std::string consoleActualPath = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "both_console_actual_log.txt";
    std::ofstream consoleActualLog(consoleActualPath);
    consoleActualLog << consoleOutput;
    consoleActualLog.close();

    EXPECT_TRUE(HelperFunctie::FileCompare(consoleActualPath, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "both_console_expected_log.txt"))
        << "Console output should match the expected log written via BothOutputDestination";

    std::ifstream logFile(logPath);
    std::stringstream fileContents;
    fileContents << logFile.rdbuf();
    EXPECT_NE(fileContents.str().find(distinctiveMessage), std::string::npos)
        << "Log file should contain the distinctive message written via BothOutputDestination";
}

// Tests: PrintDoesNotCrash, OnlineMeetingMessageDoesNotCrash,
//        PhysicalMeetingMessageDoesNotCrash, MeetingCannotBeScheduledDoesNotCrash
TEST_F(OutputManagerIntegrationTest, AllPrintMethodsDoNotCrash) {
    om.setDestination(std::make_unique<FileOutputDestination>("/dev/null"));

    using PrintAction = std::function<void(OutputManager&)>;
    const std::vector<PrintAction> printActions = {
        [](OutputManager& o) { o.print(OutputLevel::INFO, "test message"); },
        [](OutputManager& o) { o.printOnlineMeetingProcessed("M1", 100); },
        [](OutputManager& o) { o.printPhysicalMeetingScheduled("M1", "R1", 10, 8, 2, 50, 12.5, 80); },
        [](OutputManager& o) { o.printMeetingCannotBeScheduled("M1", "R1"); }
    };

    int counter = 1;
    for (const auto& action : printActions) {
        EXPECT_NO_THROW(action(om)) << "Print action " << counter << " should not throw";
        counter++;
    }
    EXPECT_EQ(counter - 1, 4);
}
