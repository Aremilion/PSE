#include <gtest/gtest.h>
#include "../../Code/WriteReport.h"
#include "../../Code/Meeting.h"
#include "../../Code/Room.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Participation.h"
#include "../../Code/CO2Record.h"
#include "../../Code/CateringRecord.h"
#include "../../Code/HelperFunctie.h"

#include <fstream>
#include <sstream>
#include <filesystem>

class WriteReportIntegrationTest : public ::testing::Test {
protected:
    WriteReport writer;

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

    void buildStatusData(std::vector<Meeting>& meetings,
                         std::vector<Room>& rooms,
                         std::vector<CO2Record>& co2) {
        Meeting m1("Meeting A", "M001", nullptr, d1(), MeetingType::Online);
        m1.addParticipant(Participation("M001", "Alice", ParticipationType::Internal));
        m1.addParticipant(Participation("M001", "Bob",   ParticipationType::Internal));

        Meeting m2("Meeting B", "M002", &room1, d2(), MeetingType::Physical);
        m2.addParticipant(Participation("M002", "Carol", ParticipationType::Internal));

        meetings = {m1, m2};
        rooms    = {room1};
        co2      = buildCO2();
    }

    void SetUp() override {}
    void TearDown() override {}

    std::string readFile(const std::string& path) {
        std::ifstream f(path);
        if (!f.is_open()) return "";
        std::stringstream s;
        s << f.rdbuf();
        return s.str();
    }
};

/* ─── TXT ────────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportMatchesExpected) {
    std::vector<Meeting>       meetings;
    std::vector<Room>          rooms;
    std::vector<CO2Record>     co2;
    buildStatusData(meetings, rooms, co2);

    std::string out = "../tests/actualOutput/status_report_actual.txt";
    writer.writeStatusReport(out, meetings, rooms, co2);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.txt"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = "../tests/actualOutput/co2_report_actual.txt";
    writer.writeCO2Report(out, co2);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.txt"));
}

TEST_F(WriteReportIntegrationTest, CateringReportMatchesExpected) {
    auto cat = buildCatering();
    std::string out = "../tests/actualOutput/catering_report_actual.txt";
    writer.writeCateringReport(out, cat);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.txt"));
}

/* ─── HTML ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportHTMLMatchesExpected) {
    std::vector<Meeting>       meetings;
    std::vector<Room>          rooms;
    std::vector<CO2Record>     co2;
    buildStatusData(meetings, rooms, co2);

    std::string out = "../tests/actualOutput/status_report_actual.html";
    writer.writeStatusReport(out, meetings, rooms, co2, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.html"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportHTMLMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = "../tests/actualOutput/co2_report_actual.html";
    writer.writeCO2Report(out, co2, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.html"));
}

TEST_F(WriteReportIntegrationTest, CateringReportHTMLMatchesExpected) {
    auto cat = buildCatering();
    std::string out = "../tests/actualOutput/catering_report_actual.html";
    writer.writeCateringReport(out, cat, OutputFormat::HTML);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.html"));
}

/* ─── JSON ──────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, StatusReportJSONMatchesExpected) {
    std::vector<Meeting>       meetings;
    std::vector<Room>          rooms;
    std::vector<CO2Record>     co2;
    buildStatusData(meetings, rooms, co2);

    std::string out = "../tests/actualOutput/status_report_actual.json";
    writer.writeStatusReport(out, meetings, rooms, co2, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_1_statusReport.json"));
}

TEST_F(WriteReportIntegrationTest, CO2ReportJSONMatchesExpected) {
    auto co2 = buildCO2();
    std::string out = "../tests/actualOutput/co2_report_actual.json";
    writer.writeCO2Report(out, co2, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_2_co2Report.json"));
}

TEST_F(WriteReportIntegrationTest, CateringReportJSONMatchesExpected) {
    auto cat = buildCatering();
    std::string out = "../tests/actualOutput/catering_report_actual.json";
    writer.writeCateringReport(out, cat, OutputFormat::JSON);

    EXPECT_TRUE(HelperFunctie::FileExists(out));
    EXPECT_FALSE(HelperFunctie::FileIsEmpty(out));
    EXPECT_TRUE(HelperFunctie::FileCompare(out, "../tests/expectedOutput/output_3_cateringReport.json"));
}

/* ─────────────────────────────────────────────────────────────────────────── */

TEST_F(WriteReportIntegrationTest, EmptyFilenameFails) {
    EXPECT_FALSE(writer.isValid(""));
}
