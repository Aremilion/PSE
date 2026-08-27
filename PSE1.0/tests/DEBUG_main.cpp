#include "gtest/gtest.h"
#include "../Code/output/OutputManager.h"
#include "../Code/output/OutputPaths.h"
#include "../Code/output/CategorizedFileOutputDestination.h"
#include "../Code/output/CategorizedMessageLogger.h"
#include <filesystem>
#include <memory>

// Zorgt ervoor dat OutputManager (gebruikt door XMLReader) vóór elke test terug op de
// categorized-file destination staat, ook nadat een test (OutputManagerUnitTest,
// OutputManagerIntegrationTest, XMLReaderIntegrationTest, ...) hem bewust op Console
// heeft gezet om CaptureStdout()/CaptureStderr() te kunnen testen. De constructor van
// CategorizedFileOutputDestination maakt de bestanden niet leeg (dat gebeurt één keer
// in main(), zie onder), dus dit voegt enkel toe, het overschrijft niets.
class SuppressOutputListener : public ::testing::EmptyTestEventListener {
public:
    void OnTestStart(const ::testing::TestInfo&) override {
        OutputManager::getInstance().setDestination(
            std::make_unique<CategorizedFileOutputDestination>(OutputPaths::LATEST_MESSAGES_DIR, "xmlreader"));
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
    // Eén keer per run leegmaken: enkel de berichten van deze (laatste) run blijven over.
    CategorizedMessageLogger::resetFiles(OutputPaths::LATEST_MESSAGES_DIR, "xmlreader");
    CategorizedMessageLogger::resetFiles(OutputPaths::LATEST_MESSAGES_DIR, "meetings");

    ::testing::InitGoogleTest(&argc, argv);
    ::testing::AddGlobalTestEnvironment(new ActualOutputCleaner());
    ::testing::UnitTest::GetInstance()->listeners().Append(new SuppressOutputListener());
    return RUN_ALL_TESTS();
}
