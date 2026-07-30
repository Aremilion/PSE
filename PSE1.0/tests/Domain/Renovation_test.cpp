#include <gtest/gtest.h>
#include "../../Code/Renovation.h"
#include "../../Code/HelperFunctie.h"

#include <string>
#include <chrono>

class RenovationUnitTest : public ::testing::Test {
protected:
    chrono::year_month_day start = chrono::year{2026}/7/6;
    chrono::year_month_day end   = chrono::year{2026}/7/14;

    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(RenovationUnitTest, ValidRenovationIsValid) {
    Renovation r("R001", start, end);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RenovationUnitTest, EmptyRoomIdDies) {
    EXPECT_DEATH(Renovation("", start, end), ".*");
}

TEST_F(RenovationUnitTest, StartEqualsEndIsValid) {
    Renovation r("R001", start, start);
    EXPECT_TRUE(r.isValid());
}

TEST_F(RenovationUnitTest, EndBeforeStartDies) {
    EXPECT_DEATH(Renovation("R001", end, start), ".*");
}

TEST_F(RenovationUnitTest, GetRoomId) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getRoomId(), "R001");
}

TEST_F(RenovationUnitTest, GetStartDate) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getStartDate(), start);
}

TEST_F(RenovationUnitTest, GetEndDate) {
    Renovation r("R001", start, end);
    EXPECT_EQ(r.getEndDate(), end);
}

// Tests: RoomIdWithLeadingWhitespaceIsTrimmed, RoomIdWithTrailingWhitespaceIsTrimmed, RoomIdWithBothWhitespaceIsTrimmed
TEST_F(RenovationUnitTest, RoomIdWhitespaceIsTrimmed) {
    const std::vector<std::string> inputs = {"  R001", "R001  ", "  R001  "};

    int counter = 1;
    for (const auto& input : inputs) {
        Renovation r(input, start, end);
        EXPECT_EQ(r.getRoomId(), "R001") << "Case " << counter << ": untrimmed input \"" << input << "\"";
        counter++;
    }
    EXPECT_EQ(counter - 1, 3);
}