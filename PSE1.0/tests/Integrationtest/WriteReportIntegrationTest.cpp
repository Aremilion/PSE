#include <gtest/gtest.h>
#include "../../WriteReport.h"
#include "../../Meeting.h"
#include "../../Room.h"

#include <fstream>
#include <sstream>
#include <filesystem>

class WriteReportIntegrationTest : public ::testing::Test {
protected:
    WriteReport writer;

    std::string readFile(const std::string& path) {
        std::ifstream f(path);
        std::stringstream s;
        s << f.rdbuf();
        return s.str();
    }

    void SetUp() override {
        std::filesystem::create_directories("actualOutput");
    }
};


TEST_F(WriteReportIntegrationTest, StatusReportMatchesExpected) {
    std::vector<Meeting> meetings;
    std::vector<Room> rooms;
    std::vector<CO2Record> co2;

    std::string out = "actualOutput/status_report.txt";

    writer.writeStatusReport(out, meetings, rooms, co2);

    EXPECT_EQ(
        readFile(out),
        readFile("expectedOutput/status_report.txt")
    );
}


TEST_F(WriteReportIntegrationTest, CO2ReportMatchesExpected) {
    std::vector<CO2Record> co2;

    std::string out = "actualOutput/co2_report.txt";

    writer.writeCO2Report(out, co2);

    EXPECT_EQ(
        readFile(out),
        readFile("expectedOutput/co2_report.txt")
    );
}


TEST_F(WriteReportIntegrationTest, CateringReportMatchesExpected) {
    std::vector<CateringRecord> cat;

    std::string out = "actualOutput/catering_report.txt";

    writer.writeCateringReport(out, cat);

    EXPECT_EQ(
        readFile(out),
        readFile("expectedOutput/catering_report.txt")
    );
}

TEST_F(WriteReportIntegrationTest, EmptyFilenameFails) {
    EXPECT_FALSE(writer.isValid(""));
}