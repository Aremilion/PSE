//
// Created by jules on 4/03/2026.
//

#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"

#include <chrono>
#include <string>

#include "../IsWhitespaceOnly.h"

class RoomTest: public ::testing::Test {
protected:
    // You should make the members protected s.t. they can be
    // accessed from sub-classes.

    // virtual void SetUp() will be called before each test is run.  You
    // should define it if you need to initialize the variables.
    // Otherwise, this can be skipped.
    virtual void SetUp() {
    }

    // virtual void TearDown() will be called after each test is run.
    // You should define it if there is cleanup work to do.  Otherwise,
    // you don't have to provide it.
    virtual void TearDown() {
    }
};


//happy day
TEST_F(RoomTest, Happyday) {
    const Room r = Room("NAME", "ID", 120);
    EXPECT_EQ(r.getCapacity(), 120);
    EXPECT_EQ(r.getIdentifier(), "ID");
    EXPECT_EQ(r.getName(), "NAME");
    // maybe equals all?
    EXPECT_NE(r.getCapacity(), 0); //IK WEET NIET OF 0 IN DEZE CONTEXT JUIST IS
    EXPECT_NE(r.getIdentifier(), " ");
    EXPECT_NE(r.getName(), " ");
}

//empty id
TEST_F(RoomTest, EmptyId) {
    const Room r = Room("NAME", "", 120);
    EXPECT_EQ(r.getIdentifier(), "");
    EXPECT_NE(r.getName(),"NAME");
    EXPECT_NE(r.getCapacity(),120);
}

//empty name
TEST_F(RoomTest, EmptyName) {
    const Room r = Room("", "ID", 120);
    EXPECT_EQ(r.getIdentifier(), "ID");
    EXPECT_NE(r.getName(),"");
    EXPECT_NE(r.getCapacity(),120);
}

//empty capacity
TEST_F(RoomTest, NoCapacity) {
    const Room r = Room("NAME", "ID", 0);
    EXPECT_EQ(r.getIdentifier(), "ID");
    EXPECT_NE(r.getName(),"NAME");
    EXPECT_NE(r.getCapacity(),0);
}

TEST_F(RoomTest, WhitespaceOnly) {
    const Room r = Room (" ", " ", 120);
    EXPECT_TRUE(isWhitespaceOnly(r.getName()));
    EXPECT_TRUE(isWhitespaceOnly(r.getIdentifier()));
    EXPECT_NE(r.getCapacity(),120);

}