#include "gtest/gtest.h"
#include "../Code/output/OutputManager.h"
#include "../Code/output/OutputPaths.h"
#include "../Code/output/FileOutputDestination.h"
#include <filesystem>
#include <memory>

class SuppressOutputListener : public ::testing::EmptyTestEventListener {
public:
    void OnTestStart(const ::testing::TestInfo&) override {
        OutputManager::getInstance().setDestination(std::make_unique<FileOutputDestination>("/dev/null"));
    }
};

// Clear actualOutput once before all tests so every suite accumulates its files.
class ActualOutputCleaner : public ::testing::Environment {
public:
    void SetUp() override {
        std::filesystem::create_directories(OutputPaths::TEST_ACTUAL_OUTPUT_DIR);
        for (const auto& entry : std::filesystem::directory_iterator(OutputPaths::TEST_ACTUAL_OUTPUT_DIR)) {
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
