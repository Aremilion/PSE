#include <gtest/gtest.h>
#include "../../Code/WriteReport.h"

class WriteReportUnitTest : public ::testing::Test {
protected:
    WriteReport writer;

    void SetUp() override {}
};

TEST_F(WriteReportUnitTest, EmptyFilenameInvalid) {
    EXPECT_FALSE(writer.isValid(""));
}

TEST_F(WriteReportUnitTest, NonEmptyFilenameValid) {
    EXPECT_TRUE(writer.isValid("report.txt"));
}