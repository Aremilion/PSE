#include "gtest/gtest.h"
#include "../Code/output/OutputManager.h"
#include <filesystem>

class SuppressOutputListener : public ::testing::EmptyTestEventListener {
public:
    void OnTestStart(const ::testing::TestInfo&) override {
        OutputManager::getInstance().setDestination(OutputDestination::FILE, "/dev/null");
    }
};

// Clear actualOutput once before all tests so every suite accumulates its files.
class ActualOutputCleaner : public ::testing::Environment {
public:
    void SetUp() override {
        std::filesystem::create_directories("../tests/actualOutput");
        for (const auto& entry : std::filesystem::directory_iterator("../tests/actualOutput")) {
            if (entry.is_regular_file())
                std::filesystem::remove(entry.path());
        }
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::AddGlobalTestEnvironment(new ActualOutputCleaner());
    ::testing::UnitTest::GetInstance()->listeners().Append(new SuppressOutputListener());
    return RUN_ALL_TESTS();
}
