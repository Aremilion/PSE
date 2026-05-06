#include <gtest/gtest.h>
#include "../../XMLReader.h"
#include "../../SystemData.h"
#include "../../Campus.h"
#include "../../Building.h"
#include "../../Room.h"
#include "../../Catering.h"
#include <chrono>

class XMLReaderIntegrationTest : public ::testing::Test {
protected:
    SystemData sys;
    const std::string path = TEST_XML_PATH;

    void SetUp() override {
        sys = SystemData();
    }

    void TearDown() override {
    }
};

TEST_F(XMLReaderIntegrationTest, HappyDayLoadsCorrectly) {
    EXPECT_TRUE(XMLReader::parseFile(path + "happy_day.xml", sys));
}

TEST_F(XMLReaderIntegrationTest, FileNotFoundFails) {
    EXPECT_FALSE(XMLReader::parseFile(path + "doesnotexist.xml", sys));
}

TEST_F(XMLReaderIntegrationTest, MissingRootFails) {
    EXPECT_FALSE(XMLReader::parseFile(path + "no_root.xml", sys));
}

TEST_F(XMLReaderIntegrationTest, CampusesAreLoaded) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);
    EXPECT_NE(sys.findCampusById("Campus_CDE"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, BuildingsLinkedToCampus) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);

    Building* b = sys.findBuildingById("CDE_R");
    ASSERT_NE(b, nullptr);

    EXPECT_EQ(b->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderIntegrationTest, RoomsLinkedCorrectly) {
    XMLReader::parseFile(path + "valid_campus.xml", sys);

    Room* r = sys.findRoomById("Room_001");
    ASSERT_NE(r, nullptr);

    EXPECT_EQ(r->getBuilding(), sys.findBuildingById("CDE_R"));
    EXPECT_EQ(r->getCampus(), sys.findCampusById("Campus_CDE"));
}

TEST_F(XMLReaderIntegrationTest, BadBuildingIsSkipped) {
    XMLReader::parseFile(path + "bad_building.xml", sys);
    EXPECT_EQ(sys.findBuildingById("CDE_R"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, BadRoomIsSkipped) {
    XMLReader::parseFile(path + "bad_room.xml", sys);
    EXPECT_EQ(sys.findRoomById("Room_001"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, MissingRoomFieldsSkipped) {
    XMLReader::parseFile(path + "missing_room_fields.xml", sys);
    EXPECT_EQ(sys.findRoomById("R001"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, MeetingIsLoaded) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    EXPECT_NE(sys.findMeetingById("Meeting_478463"), nullptr);
}

TEST_F(XMLReaderIntegrationTest, ParticipationCountCorrect) {
    XMLReader::parseFile(path + "happy_day.xml", sys);
    Meeting* mt  = sys.findMeetingById("Meeting_478463") ;
    EXPECT_EQ(mt->getParticipationCount(), 2);
}

TEST_F(XMLReaderIntegrationTest, OnlineMeetingHasNoRoom) {
    XMLReader::parseFile(path + "online_meeting.xml", sys);

    auto* m = sys.findMeetingById("M1");
    ASSERT_NE(m, nullptr);

    EXPECT_EQ(m->getRoom(), nullptr);
}

TEST_F(XMLReaderIntegrationTest, ExternalNotAllowedIsSkipped) {
    XMLReader::parseFile(path + "external_not_allowed.xml", sys);
    Meeting* mt  = sys.findMeetingById("M1");
    EXPECT_EQ(mt->getParticipationCount(), 0);
}

TEST_F(XMLReaderIntegrationTest, RenovationIsAppliedCorrectly) {
    XMLReader::parseFile(path + "renovation_happy_day.xml", sys);
    Room* r = sys.findRoomById("R001");
    bool result  = r->isUnderRenovation(std::chrono::year{2026}/7/10)  ;
    bool result2  = r->isUnderRenovation(std::chrono::year{2026}/7/1) ;

    EXPECT_TRUE(result);
    EXPECT_FALSE(result2);
}

TEST_F(XMLReaderIntegrationTest, CateringIsLoaded) {
    XMLReader::parseFile(path + "catering_happy_day.xml", sys);

    Campus* c = sys.findCampusById("Campus_CDE");
    ASSERT_NE(c, nullptr);

    Catering* cat = sys.findCateringByCampus(*c);
    ASSERT_NE(cat, nullptr);

    EXPECT_EQ(cat->getCO2(), 20);
}

TEST_F(XMLReaderIntegrationTest, InvalidSystemReturnsFalse) {
    EXPECT_FALSE(XMLReader::parseFile(path + "invalid_system.xml", sys));
}