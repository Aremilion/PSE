#include <gtest/gtest.h>
#include "../../Code/output/CategorizedMessageLogger.h"
#include "../../Code/output/CategorizedFileOutputDestination.h"
#include "../../Code/output/CategorizedBothOutputDestination.h"
#include "../../Code/output/CategorizedOutputWriter.h"
#include "../../Code/output/OutputPaths.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/Meeting.h"
#include "../../Code/Room.h"

#include <fstream>
#include <sstream>
#include <string>

// Tests voor het "latest-messages" logging-systeem: CategorizedMessageLogger en de
// destinations/writer die erop steunen (CategorizedFileOutputDestination,
// CategorizedBothOutputDestination, CategorizedOutputWriter).
class CategorizedOutputTest : public ::testing::Test {
protected:
    const std::string dir       = OutputPaths::TEST_ACTUAL_OUTPUT_DIR + "categorized/";
    const std::string component = "unittest";

    std::string infoPath()    const { return dir + component + "_info.txt"; }
    std::string warningPath() const { return dir + component + "_warning.txt"; }
    std::string errorPath()   const { return dir + component + "_error.txt"; }

    static std::string readFile(const std::string& path) {
        std::ifstream in(path);
        std::stringstream ss;
        ss << in.rdbuf();
        return ss.str();
    }

    void SetUp() override {
        // Elke test start met lege bestanden, onafhankelijk van vorige runs/tests.
        CategorizedMessageLogger::resetFiles(dir, component);
    }
};

// ===================== CategorizedMessageLogger =====================

TEST_F(CategorizedOutputTest, Logger_CreatesDirectory) {
    CategorizedMessageLogger logger(dir, component);
    EXPECT_TRUE(HelperFunctie::DirectoryExists(dir));
}

TEST_F(CategorizedOutputTest, Logger_LogInfoWritesToInfoFile) {
    CategorizedMessageLogger logger(dir, component);
    logger.log(OutputLevel::INFO, "hello info");

    EXPECT_NE(readFile(infoPath()).find("hello info"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Logger_LogWarningWritesToWarningFileOnly) {
    CategorizedMessageLogger logger(dir, component);
    logger.log(OutputLevel::WARNING, "careful now");

    EXPECT_NE(readFile(warningPath()).find("careful now"), std::string::npos);
    EXPECT_EQ(readFile(infoPath()).find("careful now"), std::string::npos);
    EXPECT_EQ(readFile(errorPath()).find("careful now"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Logger_LogErrorWritesToErrorFileOnly) {
    CategorizedMessageLogger logger(dir, component);
    logger.log(OutputLevel::ERROR, "something broke");

    EXPECT_NE(readFile(errorPath()).find("something broke"), std::string::npos);
    EXPECT_EQ(readFile(infoPath()).find("something broke"), std::string::npos);
    EXPECT_EQ(readFile(warningPath()).find("something broke"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Logger_LogAppendsAcrossInstances) {
    { CategorizedMessageLogger logger(dir, component); logger.log(OutputLevel::INFO, "first message"); }
    { CategorizedMessageLogger logger(dir, component); logger.log(OutputLevel::INFO, "second message"); }

    std::string content = readFile(infoPath());
    EXPECT_NE(content.find("first message"), std::string::npos);
    EXPECT_NE(content.find("second message"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Logger_ResetFilesClearsPreviousContent) {
    CategorizedMessageLogger logger(dir, component);
    logger.log(OutputLevel::INFO, "will be cleared");

    CategorizedMessageLogger::resetFiles(dir, component);

    EXPECT_EQ(readFile(infoPath()).find("will be cleared"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Logger_EmptyDirDies) {
    EXPECT_DEATH(CategorizedMessageLogger("", component), ".*");
}

TEST_F(CategorizedOutputTest, Logger_EmptyComponentDies) {
    EXPECT_DEATH(CategorizedMessageLogger(dir, ""), ".*");
}

TEST_F(CategorizedOutputTest, ResetFiles_EmptyDirDies) {
    EXPECT_DEATH(CategorizedMessageLogger::resetFiles("", component), ".*");
}

TEST_F(CategorizedOutputTest, ResetFiles_EmptyComponentDies) {
    EXPECT_DEATH(CategorizedMessageLogger::resetFiles(dir, ""), ".*");
}

// ===================== CategorizedFileOutputDestination =====================

TEST_F(CategorizedOutputTest, FileDestination_InfoGoesToFileNotConsole) {
    CategorizedFileOutputDestination destination(dir, component);

    testing::internal::CaptureStdout();
    destination.write(OutputLevel::INFO, "[INFO] file only info");
    std::string consoleOut = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(consoleOut.empty());
    EXPECT_NE(readFile(infoPath()).find("[INFO] file only info"), std::string::npos);
}

TEST_F(CategorizedOutputTest, FileDestination_ErrorGoesToFileNotConsole) {
    CategorizedFileOutputDestination destination(dir, component);

    testing::internal::CaptureStderr();
    destination.write(OutputLevel::ERROR, "[ERROR] file only error");
    std::string consoleErr = testing::internal::GetCapturedStderr();

    EXPECT_TRUE(consoleErr.empty());
    EXPECT_NE(readFile(errorPath()).find("[ERROR] file only error"), std::string::npos);
}

TEST_F(CategorizedOutputTest, FileDestination_EmptyDirDies) {
    EXPECT_DEATH(CategorizedFileOutputDestination("", component), ".*");
}

TEST_F(CategorizedOutputTest, FileDestination_EmptyComponentDies) {
    EXPECT_DEATH(CategorizedFileOutputDestination(dir, ""), ".*");
}

// ===================== CategorizedBothOutputDestination =====================

TEST_F(CategorizedOutputTest, BothDestination_InfoGoesToConsoleAndFile) {
    CategorizedBothOutputDestination destination(dir, component);

    testing::internal::CaptureStdout();
    destination.write(OutputLevel::INFO, "[INFO] both info");
    std::string consoleOut = testing::internal::GetCapturedStdout();

    EXPECT_NE(consoleOut.find("[INFO] both info"), std::string::npos);
    EXPECT_NE(readFile(infoPath()).find("[INFO] both info"), std::string::npos);
}

TEST_F(CategorizedOutputTest, BothDestination_WarningGoesToStderrAndFile) {
    CategorizedBothOutputDestination destination(dir, component);

    testing::internal::CaptureStderr();
    destination.write(OutputLevel::WARNING, "[WARNING] both warning");
    std::string consoleErr = testing::internal::GetCapturedStderr();

    EXPECT_NE(consoleErr.find("[WARNING] both warning"), std::string::npos);
    EXPECT_NE(readFile(warningPath()).find("[WARNING] both warning"), std::string::npos);
}

TEST_F(CategorizedOutputTest, BothDestination_EmptyDirDies) {
    EXPECT_DEATH(CategorizedBothOutputDestination("", component), ".*");
}

TEST_F(CategorizedOutputTest, BothDestination_EmptyComponentDies) {
    EXPECT_DEATH(CategorizedBothOutputDestination(dir, ""), ".*");
}

// ===================== CategorizedOutputWriter =====================

TEST_F(CategorizedOutputTest, Writer_FileOnly_PrintDoesNotReachConsole) {
    CategorizedOutputWriter writer(dir, component, false);

    testing::internal::CaptureStdout();
    writer.print(OutputLevel::INFO, "writer file only");
    std::string consoleOut = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(consoleOut.empty());
    EXPECT_NE(readFile(infoPath()).find("writer file only"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Writer_AlsoConsole_PrintReachesConsoleAndFile) {
    CategorizedOutputWriter writer(dir, component, true);

    testing::internal::CaptureStdout();
    writer.print(OutputLevel::INFO, "writer both");
    std::string consoleOut = testing::internal::GetCapturedStdout();

    EXPECT_NE(consoleOut.find("writer both"), std::string::npos);
    EXPECT_NE(readFile(infoPath()).find("writer both"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Writer_PrintOnlineMeetingProcessedFormatsCorrectly) {
    CategorizedOutputWriter writer(dir, component, false);
    writer.printOnlineMeetingProcessed("M1", 42);

    std::string content = readFile(infoPath());
    EXPECT_NE(content.find("M1"), std::string::npos);
    EXPECT_NE(content.find("42g"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Writer_PrintMeetingCannotBeScheduledGoesToWarningFile) {
    CategorizedOutputWriter writer(dir, component, false);
    writer.printMeetingCannotBeScheduled("M2", "R1");

    std::string content = readFile(warningPath());
    EXPECT_NE(content.find("M2"), std::string::npos);
    EXPECT_NE(content.find("R1"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Writer_PrintPhysicalMeetingScheduledIncludesCateringCost) {
    CategorizedOutputWriter writer(dir, component, false);
    writer.printPhysicalMeetingScheduled("M3", "R2", 5, 4, 1, 100, 12.5, 150);

    std::string content = readFile(infoPath());
    EXPECT_NE(content.find("M3"), std::string::npos);
    EXPECT_NE(content.find("Catering cost"), std::string::npos);
}

TEST_F(CategorizedOutputTest, Writer_ReportMethodsAreNoOps) {
    CategorizedOutputWriter writer(dir, component, false);

    EXPECT_NO_THROW(writer.writeStatus({}, {}, {}));
    EXPECT_NO_THROW(writer.writeCO2({}));
    EXPECT_NO_THROW(writer.writeCatering({}));
}

TEST_F(CategorizedOutputTest, Writer_EmptyDirDies) {
    EXPECT_DEATH(CategorizedOutputWriter("", component, false), ".*");
}

TEST_F(CategorizedOutputTest, Writer_EmptyComponentDies) {
    EXPECT_DEATH(CategorizedOutputWriter(dir, "", true), ".*");
}
