//
// Created by jules on 4/03/2026.
//

#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"
#include "../Helperfunctie.h"
#include "../Participation.h"

#include <chrono>
#include <string>

class ParticipationTest: public ::testing::Test {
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
TEST_F(ParticipationTest, Happyday) {
    const Participation p = Participation("ID", "NAME");

    EXPECT_EQ(p.getUserName(), "NAME");
    EXPECT_EQ(p.getMeetingId(), "ID");
    // maybe equals all?
    EXPECT_NE(p.getUserName(), " ");
    EXPECT_NE(p.getMeetingId(), " ");
}


//empty id
TEST_F(ParticipationTest, EmptyId) {
    const Participation p = Participation("", "NAME");
    EXPECT_EQ(p.getMeetingId(), "");
    EXPECT_EQ(p.getUserName(),"NAME");
}

TEST_F(ParticipationTest , EmptyName) {
    const Participation p  = Participation("ID", "");
    EXPECT_EQ(p.getUserName(),"");
    EXPECT_EQ(p.getMeetingId(), "ID");
}

TEST_F(ParticipationTest, WhitespaceOnly) {
    const Participation p = Participation (" ", " ");
    EXPECT_TRUE(isWhitespaceOnly(p.getUserName()));
    EXPECT_TRUE((isWhitespaceOnly(p.getMeetingId())));

}