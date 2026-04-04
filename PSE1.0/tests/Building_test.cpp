//
// Created by jules on 4/04/2026.
//


// =====================
// UNIT TESTS: Building
// =====================


#include "../Building.h"
#include <gtest/gtest.h>


class BuildingTest : public ::testing::Test {
protected:
    Campus* campus;

    void SetUp() override {
        campus = new Campus("Campus Drie Eiken", "Campus_CDE");
    }
    void TearDown() override {
        delete campus;
    }
};

TEST_F(BuildingTest, ValidBuildingIsValid) {
    Building b("Gebouw R", "CDE_R", campus);
    EXPECT_TRUE(b.isValid());
}

TEST_F(BuildingTest, EmptyNameDies) {
    EXPECT_DEATH(Building("", "CDE_R", campus), ".*");
}

TEST_F(BuildingTest, WhitespaceOnlyNameDies) {
    EXPECT_DEATH(Building("   ", "CDE_R", campus), ".*");
}

TEST_F(BuildingTest, EmptyIdentifierDies) {
    EXPECT_DEATH(Building("Gebouw R", "", campus), ".*");
}

TEST_F(BuildingTest, WhitespaceOnlyIdentifierDies) {
    EXPECT_DEATH(Building("Gebouw R", "   ", campus), ".*");
}

TEST_F(BuildingTest, NullCampusDies) {
    EXPECT_DEATH(Building("Gebouw R", "CDE_R", nullptr), ".*");
}

TEST_F(BuildingTest, SingleCharName) {
    Building b("A", "CDE_R", campus);
    EXPECT_TRUE(b.isValid());
}

TEST_F(BuildingTest, SingleCharIdentifier) {
    Building b("Gebouw R", "X", campus);
    EXPECT_TRUE(b.isValid());
}

TEST_F(BuildingTest, GetName) {
    Building b("Gebouw R", "CDE_R", campus);
    EXPECT_EQ(b.getName(), "Gebouw R");
}

TEST_F(BuildingTest, GetIdentifier) {
    Building b("Gebouw R", "CDE_R", campus);
    EXPECT_EQ(b.getIdentifier(), "CDE_R");
}

TEST_F(BuildingTest, GetCampus) {
    Building b("Gebouw R", "CDE_R", campus);
    EXPECT_EQ(b.getCampus(), campus);
}

TEST_F(BuildingTest, GetCampusIdentifier) {
    Building b("Gebouw R", "CDE_R", campus);
    EXPECT_EQ(b.getCampus()->getIdentifier(), "Campus_CDE");
}
