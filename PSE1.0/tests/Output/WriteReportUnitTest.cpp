#include <gtest/gtest.h>
#include "../../Code/output/WriteReport.h"
#include "../../Code/Meeting.h"
#include "../../Code/Room.h"

class WriteReportUnitTest : public ::testing::Test {
protected:
    WriteReport report;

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
