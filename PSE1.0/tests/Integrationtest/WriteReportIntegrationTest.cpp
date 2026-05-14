#include <gtest/gtest.h>
#include "../../WriteReport.h"
#include "../../Meeting.h"
#include "../../Room.h"
#include "../../HelperFunctie.h"

#include <fstream>
#include <sstream>
#include <filesystem>

class WriteReportIntegrationTest : public ::testing::Test {
protected:
    WriteReport writer;

    static void SetUpTestSuite() {
        // Create test directories ONCE before all tests run
        std::filesystem::create_directories("../tests/expectedOutput");
        std::filesystem::create_directories("../tests/actualOutput");

        // Clear ALL output files from previous test runs
        std::string actualOutputDir = "../tests/actualOutput";
        if (std::filesystem::exists(actualOutputDir)) {
            for (const auto& entry : std::filesystem::directory_iterator(actualOutputDir)) {
                if (entry.is_regular_file()) {
                    std::filesystem::remove(entry.path());
                }
            }
        }
    }

    void SetUp() override {
    }

    void TearDown() override {
    }

    std::string readFile(const std::string& path) {
        std::ifstream f(path);
        if (!f.is_open()) return "";
        std::stringstream s;
        s << f.rdbuf();
        return s.str();
    }
};

/**
 * Tests that the status report matches the expected output
 */
TEST_F(WriteReportIntegrationTest, StatusReportMatchesExpected) {
    std::vector<Meeting> meetings;
    std::vector<Room> rooms;
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/status_report_actual.txt";

    writer.writeStatusReport(out, meetings, rooms, co2);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.txt"));
}

/**
 * Tests that the CO2 report matches the expected output
 */
TEST_F(WriteReportIntegrationTest, CO2ReportMatchesExpected) {
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/co2_report_actual.txt";

    writer.writeCO2Report(out, co2);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.txt"));
}

/**
 * Tests that the catering report matches the expected output
 */
TEST_F(WriteReportIntegrationTest, CateringReportMatchesExpected) {
    std::vector<CateringRecord> cat;

    std::string out = "../tests/actualOutput/catering_report_actual.txt";

    writer.writeCateringReport(out, cat);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.txt"));
}

/* ─── HTML ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportHTMLMatchesExpected) {
    std::vector<Meeting> meetings;
    std::vector<Room> rooms;
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/status_report_actual.html";
    writer.writeStatusReport(out, meetings, rooms, co2, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.html"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportHTMLMatchesExpected) {
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/co2_report_actual.html";
    writer.writeCO2Report(out, co2, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.html"));
}

TEST_F(WriteReportIntegrationTest, CateringReportHTMLMatchesExpected) {
    std::vector<CateringRecord> cat;

    std::string out = "../tests/actualOutput/catering_report_actual.html";
    writer.writeCateringReport(out, cat, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.html"));
}

/* ─── JSON ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportJSONMatchesExpected) {
    std::vector<Meeting> meetings;
    std::vector<Room> rooms;
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/status_report_actual.json";
    writer.writeStatusReport(out, meetings, rooms, co2, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.json"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportJSONMatchesExpected) {
    std::vector<CO2Record> co2;

    std::string out = "../tests/actualOutput/co2_report_actual.json";
    writer.writeCO2Report(out, co2, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.json"));
}

TEST_F(WriteReportIntegrationTest, CateringReportJSONMatchesExpected) {
    std::vector<CateringRecord> cat;

    std::string out = "../tests/actualOutput/catering_report_actual.json";
    writer.writeCateringReport(out, cat, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.json"));
}

/* ─────────────────────────────────────────────────────────────────────────── */

/**
 * Tests that empty filename validation fails
 */
TEST_F(WriteReportIntegrationTest, EmptyFilenameFails) {
    EXPECT_FALSE(writer.isValid(""));
}