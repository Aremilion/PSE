#include <gtest/gtest.h>
#include "../Room.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <string>

class RoomTest: public ::testing::Test {
protected:
    virtual void SetUp() {}
    virtual void TearDown() {}
};

// happy day

TEST_F(RoomTest, ValidRoomIsValid) {
    Room r("Room1", "R001", 10);
    EXPECT_TRUE(r.isValid());
}

// name

TEST_F(RoomTest, EmptyName) {
    EXPECT_DEATH(Room("", "R001", 10), ".*");
}

TEST_F(RoomTest, WhitespaceOnlyName) {
    EXPECT_DEATH(Room("   ", "R001", 10), ".*");
}

TEST_F(RoomTest, SingleCharName) {
    Room r("A", "R001", 10);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, VeryLongName) {
    std::string longName(1000, 'A');
    Room r(longName, "R001", 10);
    EXPECT_EQ(r.getName(), longName);
}

// identifier

TEST_F(RoomTest, EmptyIdentifier) {
    EXPECT_DEATH(Room("Room1", "", 10), ".*");
}

TEST_F(RoomTest, WhitespaceOnlyIdentifier) {
    EXPECT_DEATH(Room("Room1", "   ", 10), ".*");
}

TEST_F(RoomTest, SingleCharIdentifier) {
    Room r("Room1", "X", 10);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, VeryLongIdentifier) {
    std::string longId(1000, 'B');
    Room r("Room1", longId, 10);
    EXPECT_EQ(r.getIdentifier(), longId);
}

// capacity

TEST_F(RoomTest, CapacityNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1), ".*");
}

TEST_F(RoomTest, CapacityLargeNegative) {
    EXPECT_DEATH(Room("Room1", "R001", -1000), ".*");
}

TEST_F(RoomTest, CapacityZero) {
    Room r("Room1", "R001", 0);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RoomTest, CapacityOne) {
    Room r("Room1", "R001", 1);
    EXPECT_EQ(r.getCapacity(), 1);
}

TEST_F(RoomTest, CapacityTypical) {
    Room r("Room1", "R001", 10);
    EXPECT_EQ(r.getCapacity(), 10);
}

TEST_F(RoomTest, CapacityLarge) {
    Room r("Room1", "R001", 1000);
    EXPECT_EQ(r.getCapacity(), 1000);
}

// getters

TEST_F(RoomTest, GetterTests) {
    Room r("Room1", "R001", 10);
    EXPECT_EQ(r.getName(), "Room1");
    EXPECT_NE(r.getName(), "notaroom");
    EXPECT_EQ(r.getIdentifier(), "R001");
    EXPECT_NE(r.getIdentifier(), "notanID");
    EXPECT_EQ(r.getCapacity(), 10);
    EXPECT_NE(r.getCapacity(), 99);
}