#include <gtest/gtest.h>
#include "../../Code/output/WriteReport.h"
#include "../../Code/output/TxtOutputWriter.h"
#include "../../Code/output/HtmlOutputWriter.h"
#include "../../Code/output/JsonOutputWriter.h"
#include "../../Code/Meeting.h"
#include "../../Code/OnlineMeeting.h"
#include "../../Code/PhysicalMeeting.h"
#include "../../Code/Room.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Participation.h"
#include "../../Code/CO2Record.h"
#include "../../Code/CateringRecord.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/output/OutputPaths.h"

#include <fstream>
#include <sstream>
#include <filesystem>

class WriteReportIntegrationTest : public ::testing::Test {
protected:
    WriteReport report;

    Campus   campus  {"Test Campus", "GB"};
    Building building{"Test Building", "B1", &campus};
    Room     room1   {"Room 1", "R001", 10, &building, &campus};

    static std::chrono::year_month_day d1() {
        return std::chrono::year_month_day{std::chrono::year{2026}, std::chrono::January, std::chrono::day{15}};
    }
    static std::chrono::year_month_day d2() {
        return std::chrono::year_month_day{std::chrono::year{2026}, std::chrono::January, std::chrono::day{16}};
    }

    std::vector<CO2Record> buildCO2() const {
        return {
            {"M001", "R001", false, 3, 360, 50, 410, d1()},
            {"M002", "",     true,  2,  60,  0,  60, d2()}
        };
    }

    std::vector<CateringRecord> buildCatering() const {
        return {
            {"M001", "R001", "GB", d1(), 3, 31.77, 0}
        };
    }

    void SetUp() override {}
    void TearDown() override {}
};

/* ─── TXT ────────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportMatchesExpected) {
    OnlineMeeting m1("Meeting A", "M001", d1());
    m1.addParticipant(Participation("M001", "Alice", ParticipationType::Internal));
    m1.addParticipant(Participation("M001", "Bob",   ParticipationType::Internal));

    PhysicalMeeting m2("Meeting B", "M002", &room1, d2());
    m2.addParticipant(Participation("M002", "Carol", ParticipationType::Internal));

    std::vector<Meeting*>  meetings = {&m1, &m2};
    std::vector<Room>      rooms    = {room1};
    std::vector<CO2Record> co2      = buildCO2();

    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "status_report_actual.txt";
    { TxtOutputWriter w(out); report.writeStatusReport(meetings, rooms, co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_1_statusReport.txt"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_report_actual.txt";
    { TxtOutputWriter w(out); report.writeCO2Report(co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_2_co2Report.txt"));
}

TEST_F(WriteReportIntegrationTest, CateringReportMatchesExpected) {
    auto cat = buildCatering();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_report_actual.txt";
    { TxtOutputWriter w(out); report.writeCateringReport(cat, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_3_cateringReport.txt"));
}

/* ─── HTML ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportHTMLMatchesExpected) {
    OnlineMeeting m1("Meeting A", "M001", d1());
    m1.addParticipant(Participation("M001", "Alice", ParticipationType::Internal));
    m1.addParticipant(Participation("M001", "Bob",   ParticipationType::Internal));

    PhysicalMeeting m2("Meeting B", "M002", &room1, d2());
    m2.addParticipant(Participation("M002", "Carol", ParticipationType::Internal));

    std::vector<Meeting*>  meetings = {&m1, &m2};
    std::vector<Room>      rooms    = {room1};
    std::vector<CO2Record> co2      = buildCO2();

    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "status_report_actual.html";
    { HtmlOutputWriter w(out); report.writeStatusReport(meetings, rooms, co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_1_statusReport.html"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportHTMLMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_report_actual.html";
    { HtmlOutputWriter w(out); report.writeCO2Report(co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_2_co2Report.html"));
}

TEST_F(WriteReportIntegrationTest, CateringReportHTMLMatchesExpected) {
    auto cat = buildCatering();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_report_actual.html";
    { HtmlOutputWriter w(out); report.writeCateringReport(cat, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_3_cateringReport.html"));
}

/* ─── JSON ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportJSONMatchesExpected) {
    OnlineMeeting m1("Meeting A", "M001", d1());
    m1.addParticipant(Participation("M001", "Alice", ParticipationType::Internal));
    m1.addParticipant(Participation("M001", "Bob",   ParticipationType::Internal));

    PhysicalMeeting m2("Meeting B", "M002", &room1, d2());
    m2.addParticipant(Participation("M002", "Carol", ParticipationType::Internal));

    std::vector<Meeting*>  meetings = {&m1, &m2};
    std::vector<Room>      rooms    = {room1};
    std::vector<CO2Record> co2      = buildCO2();

    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "status_report_actual.json";
    { JsonOutputWriter w(out); report.writeStatusReport(meetings, rooms, co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_1_statusReport.json"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportJSONMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "co2_report_actual.json";
    { JsonOutputWriter w(out); report.writeCO2Report(co2, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_2_co2Report.json"));
}

TEST_F(WriteReportIntegrationTest, CateringReportJSONMatchesExpected) {
    auto cat = buildCatering();
    std::string out = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "catering_report_actual.json";
    { JsonOutputWriter w(out); report.writeCateringReport(cat, &w); }

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, OutputPaths::TEST_EXPECTED_OUTPUT_DIR + "output_3_cateringReport.json"));
}

/* ─────────────────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, NullWriterAsserts) {
    EXPECT_DEATH(report.writeStatusReport({}, {}, {}, nullptr), ".*");
}
