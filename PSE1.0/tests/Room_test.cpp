// Room_test.cpp
#include <gtest/gtest.h>
#include "../Room.h"
#include "../Building.h"
#include "../Campus.h"

class RoomTest : public ::testing::Test {
protected:
    Campus* campus;
    Building* building;

    void SetUp() override {
        campus = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
    }

    void TearDown() override {
        delete building;
        delete campus;
    }
};

TEST_F(RoomTest, ValidRoomIsValid) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, EmptyName) {
    EXPECT_DEATH(Room("", "R001", 10, building, campus), ".*");
}

TEST_F(RoomTest, WhitespaceOnlyName) {
    EXPECT_DEATH(Room("   ", "R001", 10, building, campus), ".*");
}

TEST_F(RoomTest, SingleCharName) {
    Room r("A", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, VeryLongName) {
    string longName(1000, 'A');
    Room r(longName, "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, EmptyIdentifier) {
    EXPECT_DEATH(Room("Room1", "", 10, building, campus), ".*");
}

TEST_F(RoomTest, WhitespaceOnlyIdentifier) {
    EXPECT_DEATH(Room("Room1", "   ", 10, building, campus), ".*");
}

TEST_F(RoomTest, SingleCharIdentifier) {
    Room r("Room1", "X", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, VeryLongIdentifier) {
    string longId(1000, 'X');
    Room r("Room1", longId, 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, CapacityNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1, building, campus), ".*");
}

TEST_F(RoomTest, CapacityLargeNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1000, building, campus), ".*");
}

TEST_F(RoomTest, CapacityZero) {
    Room r("Room1", "R001", 0, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, CapacityOne) {
    Room r("Room1", "R001", 1, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, CapacityTypical) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, CapacityLarge) {
    Room r("Room1", "R001", 1000, building, campus);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, GetterTests) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_EQ(r.getName(), "Room1");
    EXPECT_EQ(r.getIdentifier(), "R001");
    EXPECT_EQ(r.getCapacity(), 10);
    EXPECT_EQ(r.getBuilding(), building);
    EXPECT_EQ(r.getCampus(), campus);
}