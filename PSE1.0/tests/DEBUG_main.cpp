#include "gtest/gtest.h"
#include "../OutputManager.h"

// Redirect OutputManager to /dev/null before each test so business-logic
// INFO/WARNING/ERROR messages don't pollute the test runner output.
// Tests that explicitly need console output (OutputManagerUnitTest) override
// this in their own SetUp().
class SuppressOutputListener : public ::testing::EmptyTestEventListener {
public:
    void OnTestStart(const ::testing::TestInfo&) override {
        OutputManager::getInstance().setDestination(OutputDestination::FILE, "/dev/null");
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::UnitTest::GetInstance()->listeners().Append(new SuppressOutputListener());
    return RUN_ALL_TESTS();
}
