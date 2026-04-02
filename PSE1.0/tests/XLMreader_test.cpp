//
// Created by jules on 2/04/2026.
//

#include <gtest/gtest.h>
#include "../XMLReader.h"
#include "../SystemData.h"
#include "../Helperfunctie.h"

#include <string>

class XMLReaderTest : public ::testing::Test {
protected:
    SystemData sys;
    virtual void SetUp() {}
    virtual void TearDown() {}

    const std::string path = "XML-testfiles/";
};

// happy day

TEST_F(XMLReaderTest, HappyDayReturnsTrue) {
    EXPECT_TRUE(XMLReader::parseFile("happy_day.xml", sys));
}

TEST_F(XMLReaderTest, HappyDayRoomsLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findRoomById("M.G.025"), nullptr);
    EXPECT_NE(sys.findRoomById("Room98732"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayMeetingLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findMeetingById("Meeting_478463"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayParticipationLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.countParticipants("Meeting_478463"), 1);
}

TEST_F(XMLReaderTest, HappyDayRoomCapacityCorrect) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.findRoomById("M.G.025")->getCapacity(), 55);
    EXPECT_EQ(sys.findRoomById("Room98732")->getCapacity(), 10);
}

// file handling

TEST_F(XMLReaderTest, FileNotFoundReturnsFalse) {
    EXPECT_FALSE(XMLReader::parseFile(path + "doesnotexist.xml", sys));
}

TEST_F(XMLReaderTest, NoRootElementReturnsFalse) {
    EXPECT_FALSE(XMLReader::parseFile(path + "no_root.xml", sys));
}

// empty system

TEST_F(XMLReaderTest, EmptySystemReturnsTrue) {
    EXPECT_TRUE(XMLReader::parseFile(path + "empty_system.xml", sys));
}

TEST_F(XMLReaderTest, EmptySystemNoRooms) {
    XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_EQ(sys.findRoomById("anything"), nullptr);
}

// rooms

TEST_F(XMLReaderTest, InvalidRoomSkipped) {
    XMLReader::parseFile(path + "invalid_room.xml", sys);
    EXPECT_EQ(sys.findRoomById(""), nullptr);
}

TEST_F(XMLReaderTest, MissingRoomFieldsSkipped) {
    XMLReader::parseFile(path + "missing_room_fields.xml", sys);
    EXPECT_EQ(sys.findRoomById("Room1"), nullptr);
}

// meetings

TEST_F(XMLReaderTest, InvalidDateMeetingSkipped) {
    XMLReader::parseFile(path + "invalid_date.xml", sys);
    EXPECT_EQ(sys.findMeetingById("M001"), nullptr);
}

TEST_F(XMLReaderTest, DuplicateRoomSameDateDies) {
    EXPECT_DEATH(XMLReader::parseFile(path + "duplicate_room.xml", sys), ".*");
}

// participations

TEST_F(XMLReaderTest, UnknownMeetingInParticipationSkipped) {
    XMLReader::parseFile(path + "unknown_meeting_in_participation.xml", sys);
    EXPECT_EQ(sys.countParticipants("doesnotexist"), 0);
}
