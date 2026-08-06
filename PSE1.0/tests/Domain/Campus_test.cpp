#include <gtest/gtest.h>
#include "../../Code/Campus.h"

class CampusTest : public ::testing::Test {};

TEST_F(CampusTest, ValidCampusIsValid) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, EmptyNameDies) {
    EXPECT_DEATH(Campus("", "Campus_CDE"), "Campus should have valid data\\.");
}

TEST_F(CampusTest, WhitespaceOnlyNameDies) {
    EXPECT_DEATH(Campus("   ", "Campus_CDE"), "Campus should have valid data\\.");
}


TEST_F(CampusTest, SingleCharName) {
    Campus c("A", "Campus_CDE");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, NameWithLeadingWhitespaceIsTrimmed) {
    Campus c("  Campus Drie Eiken", "Campus_CDE");
    EXPECT_EQ(c.getName(), "Campus Drie Eiken");
}

TEST_F(CampusTest, NameWithTrailingWhitespaceIsTrimmed) {
    Campus c("Campus Drie Eiken  ", "Campus_CDE");
    EXPECT_EQ(c.getName(), "Campus Drie Eiken");
}

TEST_F(CampusTest, EmptyIdentifierDies) {
    EXPECT_DEATH(Campus("Campus Drie Eiken", ""), "Campus should have valid data\\.");
}

TEST_F(CampusTest, WhitespaceOnlyIdentifierDies) {
    EXPECT_DEATH(Campus("Campus Drie Eiken", "   "), "Campus should have valid data\\.");
}

TEST_F(CampusTest, SingleCharIdentifier) {
    Campus c("Campus Drie Eiken", "X");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, IdentifierWithLeadingWhitespaceIsTrimmed) {
    Campus c("Campus Drie Eiken", "  Campus_CDE");
    EXPECT_EQ(c.getIdentifier(), "Campus_CDE");
}

TEST_F(CampusTest, IdentifierWithTrailingWhitespaceIsTrimmed) {
    Campus c("Campus Drie Eiken", "Campus_CDE  ");
    EXPECT_EQ(c.getIdentifier(), "Campus_CDE");
}

TEST_F(CampusTest, GetName) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_EQ(c.getName(), "Campus Drie Eiken");
}

TEST_F(CampusTest, GetIdentifier) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_EQ(c.getIdentifier(), "Campus_CDE");
}

TEST_F(CampusTest, CateringDefaultIsFalse) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_FALSE(c.getCampusHasCatering());
}

TEST_F(CampusTest, SetCateringTrueReflectedByGetter) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    c.setCampusHasCatering(true);
    EXPECT_TRUE(c.getCampusHasCatering());
}

TEST_F(CampusTest, SetCateringFalseAfterTrue) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    c.setCampusHasCatering(true);
    c.setCampusHasCatering(false);
    EXPECT_FALSE(c.getCampusHasCatering());
}

TEST_F(CampusTest, SetCateringDefaultParameterSetsTrue) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    c.setCampusHasCatering();
    EXPECT_TRUE(c.getCampusHasCatering());
}