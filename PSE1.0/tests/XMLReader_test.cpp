//
// Created by jules on 4/03/2026.
//


#include <gtest/gtest.h>
#include "../XMLReader.h"
#include "../SystemData.h"
#include "../Helperfunctie.h"

class XMLReaderTest : public ::testing::Test {
protected:
    SystemData sys;
    XMLReader reader;

    void SetUp() override {}
    void TearDown() override {}
};

TEST_F(XMLReaderTest, ParseFileNonExistentFileReturnsFalse) {
    EXPECT_FALSE(reader.parseFile("nonexistent.xml", sys));
}

TEST_F(XMLReaderTest, DebugParseFileStepByStep) {
    reader.parseFile("clean-example.XML", sys);

    // check what actually got loaded
    EXPECT_NE(sys.findRoomById("R001"), nullptr);      // did rooms load?
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);   // did meetings load?
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
    EXPECT_EQ(sys.countParticipants("M001"), 2);       // did participations load?
    EXPECT_EQ(sys.countParticipants("M002"), 1);
}

TEST_F(XMLReaderTest, ParseFileHappyDay) {
    EXPECT_TRUE(XMLReader::parseFile("clean-example.XML", sys));
}

TEST_F(XMLReaderTest, ParseFileBothRoomsLoaded) {
    XMLReader::parseFile("clean-example.XML", sys);
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileRoomCorrectName) {
    XMLReader::parseFile("clean-example.XML", sys);
    EXPECT_EQ(sys.findRoomById("R001")->getName(), "Conference Room A");
    EXPECT_EQ(sys.findRoomById("R002")->getName(), "Meeting Room B");
}

TEST_F(XMLReaderTest, ParseFileRoomCorrectCapacity) {
    XMLReader::parseFile("clean-example.XML", sys);
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 500);
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 300);
}

TEST_F(XMLReaderTest, ParseFileUnknownRoomNotFound) {
    XMLReader::parseFile("clean-example.XML", sys);
    EXPECT_EQ(sys.findRoomById("R999"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileBothMeetingsLoaded) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectLabel) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M001")->getLabel(), "Weekly Sync");
    EXPECT_EQ(sys.findMeetingById("M002")->getLabel(), "Project Kickoff");
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectRoom) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M001")->getRoomId(), "R001");
    EXPECT_EQ(sys.findMeetingById("M002")->getRoomId(), "R002");
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectDate) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    auto expectedM001 = std::chrono::year{2026}/5/22;
    auto expectedM002 = std::chrono::year{2026}/5/23;
    EXPECT_EQ(sys.findMeetingById("M001")->getDate(), expectedM001);
    EXPECT_EQ(sys.findMeetingById("M002")->getDate(), expectedM002);
}

TEST_F(XMLReaderTest, ParseFileUnknownMeetingNotFound) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M999"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileDuplicateMeetingIdReturnsFalse) {
    EXPECT_FALSE(reader.parseFile("test_system.xml", sys));
}

TEST_F(XMLReaderTest, ParseFileM001HasTwoParticipants) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_EQ(sys.countParticipants("M001"), 2);
}

TEST_F(XMLReaderTest, ParseFileParticipationUnknownMeetingSkipped) {
    XMLReader::parseFile("test_system_clean.xml", sys);
    EXPECT_EQ(sys.countParticipants("GHOST"), 0);
}
