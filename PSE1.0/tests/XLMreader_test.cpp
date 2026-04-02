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
const std::string path = TEST_XML_PATH;};


// happy day

TEST_F(XMLReaderTest, HappyDayReturnsTrue) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    EXPECT_TRUE(XMLReader::parseFile(path + "happy_day.xml", sys));
}

TEST_F(XMLReaderTest, HappyDayRoomsLoaded) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findRoomById("M.G.025"), nullptr);
    EXPECT_NE(sys.findRoomById("Room98732"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayMeetingLoaded) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findMeetingById("Meeting_478463"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayParticipationLoaded) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.countParticipants("Meeting_478463"), 1);
}

TEST_F(XMLReaderTest, HappyDayRoomCapacityCorrect) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.findRoomById("M.G.025")->getCapacity(), 55);
    EXPECT_EQ(sys.findRoomById("Room98732")->getCapacity(), 10);
}

// file handling

TEST_F(XMLReaderTest, FileNotFoundReturnsFalse) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    EXPECT_FALSE(XMLReader::parseFile(path + "doesnotexist.xml", sys));
}

TEST_F(XMLReaderTest, NoRootElementReturnsFalse) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    EXPECT_FALSE(XMLReader::parseFile(path + "no_root.xml", sys));
}

// empty system

TEST_F(XMLReaderTest, EmptySystemReturnsTrue) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    EXPECT_TRUE(XMLReader::parseFile(path + "empty_system.xml", sys));
}

TEST_F(XMLReaderTest, EmptySystemNoRooms) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_EQ(sys.findRoomById("anything"), nullptr);
}

// rooms


TEST_F(XMLReaderTest, MissingRoomFieldsSkipped) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "missing_room_fields.xml", sys);
    EXPECT_EQ(sys.findRoomById("Room1"), nullptr);
}

// meetings


TEST_F(XMLReaderTest, DuplicateRoomSameDateDies) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    EXPECT_DEATH(XMLReader::parseFile(path + "duplicate_room.xml", sys), ".*");
}

// participations

TEST_F(XMLReaderTest, UnknownMeetingInParticipationSkipped) {
    std::cout << "PATH = [" << path << "]" << std::endl;
    XMLReader::parseFile(path + "unknown_meeting_in_participation.xml", sys);
    EXPECT_EQ(sys.countParticipants("doesnotexist"), 0);
}
