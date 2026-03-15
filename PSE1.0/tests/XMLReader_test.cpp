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

// ─── parseFile general ──────────────────────────────────────────────────────

TEST_F(XMLReaderTest, ParseFileHappyDay) {
    EXPECT_TRUE(XMLReader::parseFile("../example.xml", sys));
}

TEST_F(XMLReaderTest, ParseFileNonExistentFileReturnsFalse) {
    EXPECT_FALSE(reader.parseFile("nonexistent.xml", sys));
}

// ─── rooms ──────────────────────────────────────────────────────────────────

TEST_F(XMLReaderTest, ParseFileBothRoomsLoaded) {
    EXPECT_NE(sys.findRoomById("R001"), nullptr);
    EXPECT_NE(sys.findRoomById("R002"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileRoomCorrectName) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findRoomById("R001")->getName(), "Conference Room A");
    EXPECT_EQ(sys.findRoomById("R002")->getName(), "Meeting Room B");
}

TEST_F(XMLReaderTest, ParseFileRoomCorrectCapacity) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findRoomById("R001")->getCapacity(), 500);
    EXPECT_EQ(sys.findRoomById("R002")->getCapacity(), 300);
}

TEST_F(XMLReaderTest, ParseFileUnknownRoomNotFound) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findRoomById("R999"), nullptr);
}

// ─── meetings ───────────────────────────────────────────────────────────────

TEST_F(XMLReaderTest, ParseFileBothMeetingsLoaded) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_NE(sys.findMeetingById("M001"), nullptr);
    EXPECT_NE(sys.findMeetingById("M002"), nullptr);
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectLabel) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M001")->getLabel(), "Weekly Sync");
    EXPECT_EQ(sys.findMeetingById("M002")->getLabel(), "Project Kickoff");
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectRoom) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M001")->getRoomId(), "R001");
    EXPECT_EQ(sys.findMeetingById("M002")->getRoomId(), "R002");
}

TEST_F(XMLReaderTest, ParseFileMeetingCorrectDate) {
    XMLReader::parseFile("../example.xml", sys);
    auto expectedM001 = std::chrono::year{2026}/5/22;
    auto expectedM002 = std::chrono::year{2026}/5/23;
    EXPECT_EQ(sys.findMeetingById("M001")->getDate(), expectedM001);
    EXPECT_EQ(sys.findMeetingById("M002")->getDate(), expectedM002);
}

TEST_F(XMLReaderTest, ParseFileUnknownMeetingNotFound) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M999"), nullptr);
}

// ─── participations ─────────────────────────────────────────────────────────

TEST_F(XMLReaderTest, ParseFileM001HasTwoParticipants) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.countParticipants("M001"), 2);
}

TEST_F(XMLReaderTest, ParseFileM002HasOneParticipant) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.countParticipants("M002"), 1);
}

TEST_F(XMLReaderTest, ParseFileParticipationUnknownMeetingSkipped) {
    XMLReader::parseFile("../example.xml", sys);
    EXPECT_EQ(sys.countParticipants("GHOST"), 0);
}