#include <gtest/gtest.h>
#include "../../Code/output/OutputManager.h"
#include <functional>

class OutputManagerIntegrationTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    void SetUp() override {
        om.setDestination(OutputDestination::CONSOLE);
    }
};

TEST_F(OutputManagerIntegrationTest, SetDestinationFileDoesNotCrash) {
    EXPECT_NO_THROW(om.setDestination(OutputDestination::FILE, "../tests/actualOutput/log.txt"));
}

TEST_F(OutputManagerIntegrationTest, SetDestinationBothWorks) {
    EXPECT_NO_THROW(om.setDestination(OutputDestination::BOTH, "../tests/actualOutput/log.txt"));
}

// Tests: PrintDoesNotCrash, OnlineMeetingMessageDoesNotCrash,
//        PhysicalMeetingMessageDoesNotCrash, MeetingCannotBeScheduledDoesNotCrash
TEST_F(OutputManagerIntegrationTest, AllPrintMethodsDoNotCrash) {
    om.setDestination(OutputDestination::FILE, "/dev/null");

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
