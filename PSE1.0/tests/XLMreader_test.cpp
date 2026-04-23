#include <gtest/gtest.h>
#include "../XMLReader.h"
#include "../SystemData.h"
#include "../Helperfunctie.h"
#include "../Campus.h"
#include "../Building.h"
#include "../Room.h"
#include "../Renovation.h"
#include "../Catering.h"

#include <string>
#include <chrono>

class XMLReaderTest : public ::testing::Test {
protected:
    SystemData sys;
    const std::string path = TEST_XML_PATH;

    void SetUp() override {}
    void TearDown() override {}
};


TEST_F(XMLReaderTest, HappyDayReturnsTrue) {
    EXPECT_TRUE(XMLReader::parseFile(path + "happy_day.xml", sys));
}

TEST_F(XMLReaderTest, HappyDayRoomsLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findRoomById("M.G.025"), nullptr);
    EXPECT_NE(sys.findRoomById("Room98732"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayRoomCapacityCorrect) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.findRoomById("M.G.025")->getCapacity(), 55);
    EXPECT_EQ(sys.findRoomById("Room98732")->getCapacity(), 10);
}

TEST_F(XMLReaderTest, HappyDayCampusLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findCampusById("Campus_CMI"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayBuildingLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findBuildingById("CMI_M"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayRoomLinkedToBuilding) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    Room* r = sys.findRoomById("M.G.025");
    EXPECT_NE(r, nullptr);
    EXPECT_EQ(r->getBuilding(), sys.findBuildingById("CMI_M"));
}

TEST_F(XMLReaderTest, HappyDayRoomLinkedToCampus) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    Room* r = sys.findRoomById("M.G.025");
    EXPECT_NE(r, nullptr);
    EXPECT_EQ(r->getCampus(), sys.findCampusById("Campus_CMI"));
}

TEST_F(XMLReaderTest, HappyDayBuildingLinkedToCampus) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    Building* b = sys.findBuildingById("CMI_M");
    EXPECT_NE(b, nullptr);
    EXPECT_EQ(b->getCampus(), sys.findCampusById("Campus_CMI"));
}

TEST_F(XMLReaderTest, HappyDayMeetingLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findMeetingById("Meeting_478463"), nullptr);
}

TEST_F(XMLReaderTest, HappyDayParticipationLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_EQ(sys.countParticipants("Meeting_478463"), 2);
}

TEST_F(XMLReaderTest, FileNotFoundReturnsFalse) {
    EXPECT_FALSE(XMLReader::parseFile(path + "doesnotexist.xml", sys));
}

TEST_F(XMLReaderTest, NoRootElementReturnsFalse) {
    EXPECT_FALSE(XMLReader::parseFile(path + "no_root.xml", sys));
}

TEST_F(XMLReaderTest, EmptySystemReturnsTrue) {
    EXPECT_TRUE(XMLReader::parseFile(path + "empty_system.xml", sys));
}

TEST_F(XMLReaderTest, EmptySystemNoRooms) {
    XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_EQ(sys.findRoomById("anything"), nullptr);
}

TEST_F(XMLReaderTest, EmptySystemNoCampuses) {
    XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_EQ(sys.findCampusById("anything"), nullptr);
}

TEST_F(XMLReaderTest, EmptySystemNoBuildings) {
    XMLReader::parseFile(path + "empty_system.xml", sys);
    EXPECT_EQ(sys.findBuildingById("anything"), nullptr);
}

TEST_F(XMLReaderTest, CampusIsLoaded) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    EXPECT_NE(sys.findCampusById("Campus_CDE"), nullptr);
}

TEST_F(XMLReaderTest, CampusNameCorrect) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->getName(), "Campus Drie Eiken");
}

TEST_F(XMLReaderTest, BuildingIsLoaded) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    EXPECT_NE(sys.findBuildingById("CDE_R"), nullptr);
}

TEST_F(XMLReaderTest, BuildingNameCorrect) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    Building* b = sys.findBuildingById("CDE_R");
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(b->getName(), "Gebouw R");
}

TEST_F(XMLReaderTest, BuildingLinkedToCampus) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    Building* b = sys.findBuildingById("CDE_R");
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(b->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderTest, BuildingWithUnknownCampusIsSkipped) {
    XMLReader::parseFile(path + "bad_building.xml", sys);
    EXPECT_EQ(sys.findBuildingById("CDE_R"), nullptr);
}

TEST_F(XMLReaderTest, RoomIsLoaded) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    EXPECT_NE(sys.findRoomById("Room_001"), nullptr);
}

TEST_F(XMLReaderTest, RoomLinkedToBuilding) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    Room* r = sys.findRoomById("Room_001");
    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->getBuilding(), sys.findBuildingById("CDE_R"));
}

TEST_F(XMLReaderTest, RoomLinkedToCampus) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    Room* r = sys.findRoomById("Room_001");
    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderTest, RoomWithUnknownBuildingIsSkipped) {
    XMLReader::parseFile(path + "bad_room.xml", sys);
    EXPECT_EQ(sys.findRoomById("Room_001"), nullptr);
}

TEST_F(XMLReaderTest, MissingRoomFieldsSkipped) {
    XMLReader::parseFile(path + "missing_room_fields.xml", sys);
    EXPECT_EQ(sys.findRoomById("R001"), nullptr);
}

TEST_F(XMLReaderTest, DuplicateRoomSameDateDies) {
    EXPECT_DEATH(XMLReader::parseFile(path + "duplicate_room.xml", sys), ".*");
}

TEST_F(XMLReaderTest, UnknownMeetingInParticipationSkipped) {
    XMLReader::parseFile(path + "unknown_meeting_in_participation.xml", sys);
    EXPECT_EQ(sys.countParticipants("doesnotexist"), 0);
}

TEST_F(XMLReaderTest, HappyDayRenovationLoaded) {
    XMLReader::parseFile(path + "renovation_happy_day.xml", sys);
    EXPECT_TRUE(sys.isUnderRenovation("R001", std::chrono::year{2026}/7/10));
}

TEST_F(XMLReaderTest, HappyDayNotUnderRenovationOutsideRange) {
    XMLReader::parseFile(path + "renovation_happy_day.xml", sys);
    EXPECT_FALSE(sys.isUnderRenovation("R001", std::chrono::year{2026}/7/1));
}

TEST_F(XMLReaderTest, RenovationUnknownRoomSkipped) {
    XMLReader::parseFile(path + "renovation_unknown_room.xml", sys);
    EXPECT_FALSE(sys.isUnderRenovation("DOES_NOT_EXIST", std::chrono::year{2026}/7/10));
}

TEST_F(XMLReaderTest, RenovationEndBeforeStartSkipped) {
    XMLReader::parseFile(path + "renovation_end_before_start.xml", sys);
    EXPECT_FALSE(sys.isUnderRenovation("R001", std::chrono::year{2026}/7/10));
}

TEST_F(XMLReaderTest, RenovationMissingFieldsSkipped) {
    XMLReader::parseFile(path + "renovation_missing_fields.xml", sys);
    EXPECT_FALSE(sys.isUnderRenovation("R001", std::chrono::year{2026}/7/10));
}

TEST_F(XMLReaderTest, MultipleRenovationsLoaded) {
    XMLReader::parseFile(path + "renovation_multiple.xml", sys);
    EXPECT_TRUE(sys.isUnderRenovation("R001", std::chrono::year{2026}/7/5));
    EXPECT_TRUE(sys.isUnderRenovation("R002", std::chrono::year{2026}/8/15));
    EXPECT_FALSE(sys.isUnderRenovation("R001", std::chrono::year{2026}/8/15));
    EXPECT_FALSE(sys.isUnderRenovation("R002", std::chrono::year{2026}/7/5));
}

TEST_F(XMLReaderTest, CateringLoaded) {
    XMLReader::parseFile(path + "catering_happy_day.xml", sys);
    Campus* campus = sys.findCampusById("Campus_CDE");
    ASSERT_NE(campus, nullptr);
    EXPECT_NE(sys.findCateringByCampus(*campus), nullptr);
}

TEST_F(XMLReaderTest, CateringCO2Correct) {
    XMLReader::parseFile(path + "catering_happy_day.xml", sys);
    Campus* campus = sys.findCampusById("Campus_CDE");
    ASSERT_NE(campus, nullptr);

    Catering* cat = sys.findCateringByCampus(*campus);
    ASSERT_NE(cat, nullptr);
    EXPECT_EQ(cat->getCO2(), 20);
}

TEST_F(XMLReaderTest, CateringUnknownCampusSkipped) {
    XMLReader::parseFile(path + "catering_unknown_campus.xml", sys);
    Campus dummy("x", "y");
    EXPECT_EQ(sys.findCateringByCampus(dummy), nullptr);
}

TEST_F(XMLReaderTest, CateringMissingFieldsSkipped) {
    XMLReader::parseFile(path + "catering_missing_fields.xml", sys);
    Campus dummy("x", "y");
    EXPECT_EQ(sys.findCateringByCampus(dummy), nullptr);
}

TEST_F(XMLReaderTest, MultipleCateringEntriesLoaded) {
    XMLReader::parseFile(path + "catering_multiple.xml", sys);

    Campus* c1_campus = sys.findCampusById("Campus_CDE");
    Campus* c2_campus = sys.findCampusById("Campus_CMI");

    ASSERT_NE(c1_campus, nullptr);
    ASSERT_NE(c2_campus, nullptr);

    Catering* c1 = sys.findCateringByCampus(*c1_campus);
    Catering* c2 = sys.findCateringByCampus(*c2_campus);

    ASSERT_NE(c1, nullptr);
    ASSERT_NE(c2, nullptr);

    EXPECT_EQ(c1->getCO2(), 20);
    EXPECT_EQ(c2->getCO2(), 35);
}