//
// Created by jules on 5/03/2026.
//
#include "gtest/gtest.h"
#include "../Helperfunctie.h"
#include "../Participation.h"
#include "../Meeting.h"
#include "../Room.h"
#include "../SystemData.h"
#include "../XMLReader.h"



class HelperFunctieTest: public ::testing::Test {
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

/*
-----------------------------------
meeting
-----------------------------------
 */

TEST_F(HelperFunctieTest , isWhitespaceOnlyTests) {
    EXPECT_FALSE(isWhitespaceOnly(" test"));
    EXPECT_FALSE(isWhitespaceOnly("test spatie test"));
    EXPECT_TRUE(isWhitespaceOnly("     " ));
}
/*
-----------------------------------
create (in)valid date test
-----------------------------------
 */
TEST_F(HelperFunctieTest, createValidDateTest) {
    auto d = createValidDate();
    EXPECT_TRUE(d.ok());
    EXPECT_FALSE(!d.ok());
}
TEST_F(HelperFunctieTest, createInvalidDateTest) {
    auto d = createInvalidDate();
    EXPECT_FALSE(d.ok());
    EXPECT_TRUE(!d.ok());
}