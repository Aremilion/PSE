#include <gtest/gtest.h>
#include "../../Code/output/WriteReport.h"
#include "../../Code/output/ConsoleOutputWriter.h"
#include "../../Code/Meeting.h"
#include "../../Code/Room.h"

class WriteReportUnitTest : public ::testing::Test {
protected:
    WriteReport report;
    ConsoleOutputWriter writer;

    void SetUp() override {}
};

TEST_F(WriteReportUnitTest, NullWriterStatusAsserts) {
    EXPECT_DEATH(report.writeStatusReport({}, {}, {}, nullptr), ".*");
}

TEST_F(WriteReportUnitTest, NullWriterCO2Asserts) {
    EXPECT_DEATH(report.writeCO2Report({}, nullptr), ".*");
}

TEST_F(WriteReportUnitTest, NullWriterCateringAsserts) {
    EXPECT_DEATH(report.writeCateringReport({}, nullptr), ".*");
}

TEST_F(WriteReportUnitTest, ValidWriterStatusReturnsTrue) {
    EXPECT_TRUE(report.writeStatusReport({}, {}, {}, &writer));
}

TEST_F(WriteReportUnitTest, ValidWriterCO2ReturnsTrue) {
    EXPECT_TRUE(report.writeCO2Report({}, &writer));
}

TEST_F(WriteReportUnitTest, ValidWriterCateringReturnsTrue) {
    EXPECT_TRUE(report.writeCateringReport({}, &writer));
}
