#include <gtest/gtest.h>
#include "../../Code/Catering.h"

class CateringUnitTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(CateringUnitTest, DefaultConstructorIsInvalid) {
    Catering c;

    EXPECT_FALSE(c.isValid());
}

TEST_F(CateringUnitTest, ValidConstructorWorks) {
    Catering c("Campus_CDE", 20);

    EXPECT_TRUE(c.isValid());
}

TEST_F(CateringUnitTest, EmptyCampusIdIsInvalid) {
    Catering c("", 20);

    EXPECT_FALSE(c.isValid());
}

TEST_F(CateringUnitTest, ZeroCO2IsInvalid) {
    Catering c("Campus_CDE", 0);

    EXPECT_FALSE(c.isValid());
}

TEST_F(CateringUnitTest, NegativeCO2IsInvalid) {
    Catering c("Campus_CDE", -5);

    EXPECT_FALSE(c.isValid());
}

TEST_F(CateringUnitTest, GetCampusIdReturnsCorrectValue) {
    Catering c("Campus_CMI", 15);

    EXPECT_EQ(c.getCampusId(), "Campus_CMI");
}

TEST_F(CateringUnitTest, GetCO2ReturnsCorrectValue) {
    Catering c("Campus_CDE", 25);

    EXPECT_EQ(c.getCO2(), 25);
}