#include <gtest/gtest.h>
#include "../../OutputManager.h"
#include <fstream>
#include <sstream>

class OutputManagerOutputTest : public ::testing::Test {
protected:
    OutputManager& om = OutputManager::getInstance();

    std::string readFile(const std::string& path) {
        std::ifstream f(path);
        std::stringstream s;
        s << f.rdbuf();
        return s.str();
    }

    void SetUp() override {
        om.setDestination(OutputDestination::FILE, "actualOutput/log.txt");
    }
};

/* ---------------- BASIC LOGGING ---------------- */

TEST_F(OutputManagerOutputTest, InfoMessageLoggedCorrectly) {
    om.print(OutputLevel::INFO, "Hello");

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_info.txt")
    );
}

/* ---------------- WARNING ---------------- */

TEST_F(OutputManagerOutputTest, WarningMessageLoggedCorrectly) {
    om.print(OutputLevel::WARNING, "Be careful");

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_warning.txt")
    );
}

/* ---------------- ERROR ---------------- */

TEST_F(OutputManagerOutputTest, ErrorMessageLoggedCorrectly) {
    om.print(OutputLevel::ERROR, "Something failed");

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_error.txt")
    );
}

/* ---------------- SPECIAL FUNCTIONS ---------------- */

TEST_F(OutputManagerOutputTest, OnlineMeetingLoggedCorrectly) {
    om.printOnlineMeetingProcessed("M1", 120);

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_online_meeting.txt")
    );
}

TEST_F(OutputManagerOutputTest, PhysicalMeetingLoggedCorrectly) {
    om.printPhysicalMeetingScheduled(
        "M1", "R1", 10, 8, 2, 50, 12.5, 80
    );

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_physical_meeting.txt")
    );
}

TEST_F(OutputManagerOutputTest, CannotBeScheduledLoggedCorrectly) {
    om.printMeetingCannotBeScheduled("M1", "R1");

    EXPECT_EQ(
        readFile("actualOutput/log.txt"),
        readFile("expectedOutput/log_cannot_schedule.txt")
    );
}