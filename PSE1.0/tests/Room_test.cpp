#include <gtest/gtest.h>
#include "../Room.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"

#include <string>

class RoomTest: public ::testing::Test {
protected:
    virtual void SetUp() {
    }

    virtual void TearDown() {
    }
};

// happy day
TEST_F(RoomTest, ValidRoomIsValid) {
    Room r("Room1", "R001", 10);
    EXPECT_TRUE(r.isValid());
}

// lege name
TEST_F(RoomTest, EmptyName) {
    EXPECT_DEATH(
        Room("", "R001", 10),
        ".*"
    );
}

// lege identifier
TEST_F(RoomTest, EmptyIdentifier) {
    EXPECT_DEATH(
        Room("Room1", "", 10),
        ".*"
    );
}

// negatieve capaciteit
TEST_F(RoomTest, NegativeCapacity) {
    EXPECT_DEATH(
        Room("Room1", "R001", -1),
        ".*"
    );
}

// nul capaciteit
TEST_F(RoomTest, ZeroCapacity) {
    Room r("Room1", "R001", 0);
    EXPECT_TRUE(r.isValid());
}

// getter tests
TEST_F(RoomTest, GetterTests) {
    Room r("Room1", "R001", 10);
    EXPECT_EQ(r.getName(), "Room1");
    EXPECT_NE(r.getName(), "notaroom");
    EXPECT_EQ(r.getIdentifier(), "R001");
    EXPECT_NE(r.getIdentifier(), "notanID");
    EXPECT_EQ(r.getCapacity(), 10);
    EXPECT_NE(r.getCapacity(), 99);
}

// very long strings still valid
TEST_F(RoomTest, VeryLongStringsStillValid) {
    std::string longName(1000, 'A');
    std::string longId(1000, 'B');

    Room r(longName, longId, 10);
    EXPECT_EQ(r.getName(), longName);
    EXPECT_EQ(r.getIdentifier(), longId);
}