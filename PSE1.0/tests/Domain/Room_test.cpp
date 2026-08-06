#include <gtest/gtest.h>
#include "../../Code/Room.h"
#include "../../Code/Building.h"
#include "../../Code/Campus.h"
#include "../../Code/HelperFunctie.h"
#include <unordered_set>
#include <string>

class RoomUnitTest : public ::testing::Test {
protected:
    Campus* campus;
    Building* building;

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
    }

    void TearDown() override {
        delete building;
        delete campus;
    }
};

TEST_F(RoomUnitTest, ValidRoomIsValid) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, EmptyNameDies) {
    EXPECT_DEATH(Room("", "R001", 10, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, WhitespaceOnlyNameDies) {
    EXPECT_DEATH(Room("   ", "R001", 10, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, SingleCharName) {
    Room r("A", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, VeryLongName) {
    std::string longName(1000, 'A');
    Room r(longName, "R001", 10, building, campus);
    EXPECT_EQ(r.getName(), longName);
}

TEST_F(RoomUnitTest, NameWithLeadingWhitespaceIsTrimmed) {
    Room r("  Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getName(), "Room1");
}

TEST_F(RoomUnitTest, NameWithTrailingWhitespaceIsTrimmed) {
    Room r("Room1  ", "R001", 10, building, campus);
    EXPECT_EQ(r.getName(), "Room1");
}

TEST_F(RoomUnitTest, EmptyIdentifierDies) {
    EXPECT_DEATH(Room("Room1", "", 10, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, WhitespaceOnlyIdentifierDies) {
    EXPECT_DEATH(Room("Room1", "   ", 10, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, SingleCharIdentifier) {
    Room r("Room1", "X", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, VeryLongIdentifier) {
    std::string longId(1000, 'X');
    Room r("Room1", longId, 10, building, campus);
    EXPECT_EQ(r.getIdentifier(), longId);
}

TEST_F(RoomUnitTest, IdentifierWithLeadingWhitespaceIsTrimmed) {
    Room r("Room1", "  R001", 10, building, campus);
    EXPECT_EQ(r.getIdentifier(), "R001");
}

TEST_F(RoomUnitTest, IdentifierWithTrailingWhitespaceIsTrimmed) {
    Room r("Room1", "R001  ", 10, building, campus);
    EXPECT_EQ(r.getIdentifier(), "R001");
}

TEST_F(RoomUnitTest, CapacityNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, CapacityLargeNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1000, building, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, CapacityZero) {
    Room r("Room1", "R001", 0, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, CapacityOne) {
    Room r("Room1", "R001", 1, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, CapacityTypical) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, CapacityLarge) {
    Room r("Room1", "R001", 1000, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomUnitTest, NullBuildingDies) {
    EXPECT_DEATH(Room("Room1", "R001", 10, nullptr, campus), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, NullCampusDies) {
    EXPECT_DEATH(Room("Room1", "R001", 10, building, nullptr), "All rooms should have valid data\\.");
}

TEST_F(RoomUnitTest, GetName) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getName(), "Room1");
}

TEST_F(RoomUnitTest, GetIdentifier) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getIdentifier(), "R001");
}

TEST_F(RoomUnitTest, GetCapacity) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getCapacity(), 10);
}

TEST_F(RoomUnitTest, GetBuilding) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getBuilding(), building);
}

TEST_F(RoomUnitTest, GetCampus) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getCampus(), campus);
}

TEST_F(RoomUnitTest, OccupiedOnOneDateNotOccupiedOnAnother) {
    Room r("Room1", "R001", 10, building, campus);
    std::unordered_set<std::string> occupied;
    std::chrono::year_month_day dateA = HelperFunctie::createDate(2026, 2, 10);
    std::chrono::year_month_day dateB = HelperFunctie::createDate(2026, 7, 1);

    r.markOccupied(occupied, dateA);

    EXPECT_TRUE(r.isOccupied(occupied, dateA));
    EXPECT_FALSE(r.isOccupied(occupied, dateB));
}

TEST_F(RoomUnitTest, OccupiedOnSameDateStaysOccupied) {
    Room r("Room1", "R001", 10, building, campus);
    std::unordered_set<std::string> occupied;
    std::chrono::year_month_day dateA = HelperFunctie::createDate(2026, 2, 10);

    r.markOccupied(occupied, dateA);

    EXPECT_TRUE(r.isOccupied(occupied, dateA));
}