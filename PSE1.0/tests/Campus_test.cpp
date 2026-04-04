//
// Created by jules on 4/04/2026.
//


// Campus_Building_test.cpp
#include <gtest/gtest.h>
#include "../Campus.h"

class CampusTest : public ::testing::Test {};

TEST_F(CampusTest, ValidCampusIsValid) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, EmptyNameDies) {
    EXPECT_DEATH(Campus("", "Campus_CDE"), ".*");
}

TEST_F(CampusTest, WhitespaceOnlyNameDies) {
    EXPECT_DEATH(Campus("   ", "Campus_CDE"), ".*");
}

TEST_F(CampusTest, EmptyIdentifierDies) {
    EXPECT_DEATH(Campus("Campus Drie Eiken", ""), ".*");
}

TEST_F(CampusTest, WhitespaceOnlyIdentifierDies) {
    EXPECT_DEATH(Campus("Campus Drie Eiken", "   "), ".*");
}

TEST_F(CampusTest, SingleCharName) {
    Campus c("A", "Campus_CDE");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, SingleCharIdentifier) {
    Campus c("Campus Drie Eiken", "X");
    EXPECT_TRUE(c.isValid());
}

TEST_F(CampusTest, GetName) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_EQ(c.getName(), "Campus Drie Eiken");
}

TEST_F(CampusTest, GetIdentifier) {
    Campus c("Campus Drie Eiken", "Campus_CDE");
    EXPECT_EQ(c.getIdentifier(), "Campus_CDE");
}
