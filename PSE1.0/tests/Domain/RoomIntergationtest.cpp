#include <gtest/gtest.h>
#include "../../Code/Room.h"
#include "../../Code/Building.h"
#include "../../Code/Campus.h"
#include "../../Code/Renovation.h"

#include <chrono>

class RoomIntegrationTest : public ::testing::Test {
protected:
    Campus* campus;
    Building* building;
    chrono::year_month_day start = chrono::year{2026}/7/6;
    chrono::year_month_day end   = chrono::year{2026}/7/14;

    void SetUp() override {
        campus   = new Campus("Campus Drie Eiken", "Campus_CDE");
        building = new Building("Gebouw R", "CDE_R", campus);
    }

    void TearDown() override {
        delete building;
        delete campus;
    }
};

TEST_F(RoomIntegrationTest, AddRenovationHappyDay) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_TRUE(r.isUnderRenovation(start));
}

TEST_F(RoomIntegrationTest, AddRenovationWithInvalidRoom) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R002", start, end);
    EXPECT_DEATH(r.addRenovation(ren), "Renovation must belong to this room\\.");
}

TEST_F(RoomIntegrationTest, IsUnderRenovationDuringRenovation) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_TRUE(r.isUnderRenovation(chrono::year{2026}/7/10));
}

TEST_F(RoomIntegrationTest, IsNotUnderRenovationBeforeStart) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_FALSE(r.isUnderRenovation(chrono::year{2026}/7/5));
}

TEST_F(RoomIntegrationTest, IsNotUnderRenovationAfterEnd) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_FALSE(r.isUnderRenovation(chrono::year{2026}/7/15));
}

TEST_F(RoomIntegrationTest, IsUnderRenovationOnStartDate) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_TRUE(r.isUnderRenovation(start));
}

TEST_F(RoomIntegrationTest, IsUnderRenovationOnEndDate) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren("R001", start, end);
    r.addRenovation(ren);
    EXPECT_TRUE(r.isUnderRenovation(end));
}

TEST_F(RoomIntegrationTest, MultipleRenovationsSameRoom) {
    Room r("Room1", "R001", 10, building, campus);
    Renovation ren1("R001", chrono::year{2026}/7/1, chrono::year{2026}/7/10);
    Renovation ren2("R001", chrono::year{2026}/8/1, chrono::year{2026}/8/31);
    r.addRenovation(ren1);
    r.addRenovation(ren2);
    EXPECT_TRUE(r.isUnderRenovation(chrono::year{2026}/7/5));
    EXPECT_TRUE(r.isUnderRenovation(chrono::year{2026}/8/15));
    EXPECT_FALSE(r.isUnderRenovation(chrono::year{2026}/7/15));
}

TEST_F(RoomIntegrationTest, NoRenovationsReturnsFalse) {
    Room r("Room1", "R001", 10, building, campus);
    EXPECT_FALSE(r.isUnderRenovation(chrono::year{2026}/7/10));
}