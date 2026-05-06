#include <gtest/gtest.h>
#include "../../OutputManager.h"

class OutputManagerIntegrationTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    void SetUp() override {
        om.setDestination(OutputDestination::CONSOLE);
    }
};

TEST_F(OutputManagerIntegrationTest, SetDestinationFileDoesNotCrash) {
    EXPECT_NO_THROW(om.setDestination(OutputDestination::FILE, "log.txt"));
}

TEST_F(OutputManagerIntegrationTest, SetDestinationBothWorks) {
    EXPECT_NO_THROW(om.setDestination(OutputDestination::BOTH, "log.txt"));
}

TEST_F(OutputManagerIntegrationTest, PrintDoesNotCrash) {
    EXPECT_NO_THROW(om.print(OutputLevel::INFO, "test message"));
}

TEST_F(OutputManagerIntegrationTest, OnlineMeetingMessageDoesNotCrash) {
    EXPECT_NO_THROW(om.printOnlineMeetingProcessed("M1", 100));
}

TEST_F(OutputManagerIntegrationTest, PhysicalMeetingMessageDoesNotCrash) {
    EXPECT_NO_THROW(
        om.printPhysicalMeetingScheduled(
            "M1", "R1", 10, 8, 2, 50, 12.5, 80
        )
    );
}

TEST_F(OutputManagerIntegrationTest, MeetingCannotBeScheduledDoesNotCrash) {
    EXPECT_NO_THROW(
        om.printMeetingCannotBeScheduled("M1", "R1")
    );
}