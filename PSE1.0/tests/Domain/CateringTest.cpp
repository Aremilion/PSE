#include <gtest/gtest.h>
#include "../../Code/Catering.h"

class CateringUnitTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST_F(CateringUnitTest, ValidConstructorWorks) {
    Catering c("Campus_CDE", 20);

    EXPECT_TRUE(c.isValid());
}

TEST_F(CateringUnitTest, EmptyCampusIdDies) {
    EXPECT_DEATH(Catering("", 20), "Catering must have a non-empty campus ID and a positive CO2 value after construction\\.");
}

TEST_F(CateringUnitTest, ZeroCO2Dies) {
    EXPECT_DEATH(Catering("Campus_CDE", 0), "Catering must have a non-empty campus ID and a positive CO2 value after construction\\.");
}

TEST_F(CateringUnitTest, NegativeCO2Dies) {
    EXPECT_DEATH(Catering("Campus_CDE", -5), "Catering must have a non-empty campus ID and a positive CO2 value after construction\\.");
}

TEST_F(CateringUnitTest, GetCampusIdReturnsCorrectValue) {
    Catering c("Campus_CMI", 15);

    EXPECT_EQ(c.getCampusId(), "Campus_CMI");
}

TEST_F(CateringUnitTest, GetCO2ReturnsCorrectValue) {
    Catering c("Campus_CDE", 25);

    EXPECT_EQ(c.getCO2(), 25);
}