#include <gtest/gtest.h>
#include "../../Code/Meeting.h"
#include "../../Code/Campus.h"
#include "../../Code/Building.h"
#include "../../Code/Room.h"
#include "../../Code/HelperFunctie.h"
#include "../../Code/CO2Record.h"
#include <chrono>
#include <string>

class MeetingUnitTest : public ::testing::Test {
protected:
    Campus* testCampus;
    Building* testBuilding;
    Room* testRoom;
    HelperFunctie hf ;

    void SetUp() override {
        testCampus = new Campus("Test Campus", "TC");
        testBuilding = new Building("Test Building", "TB", testCampus);
        testRoom = new Room("Test Room", "TR1", 100, testBuilding, testCampus);
    }

    void TearDown() override {
        delete testRoom;
        delete testBuilding;
        delete testCampus;
    }
};

// ============ Constructor & Validation Tests ============

TEST_F(MeetingUnitTest, ValidPhysicalMeetingIsValid) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, ValidOnlineMeetingIsValid) {
    Meeting m("Online Standup", "M002", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, ValidPhysicalWithExternalsMeetingIsValid) {
    Meeting m("External Meeting", "M003", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, EmptyLabelDies) {
    EXPECT_DEATH(Meeting("", "M001", testRoom, hf.createValidDate(), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, SingleCharLabel) {
    Meeting m("A", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, VeryLongLabel) {
    std::string longLabel(1000, 'A');
    Meeting m(longLabel, "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getLabel(), longLabel);
}

TEST_F(MeetingUnitTest, EmptyIdentifierDies) {
    EXPECT_DEATH(Meeting("Label", "", testRoom, hf.createValidDate(), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, SingleCharIdentifier) {
    Meeting m("Label", "X", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, VeryLongIdentifier) {
    std::string longId(1000, 'A');
    Meeting m("Label", longId, testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getIdentifier(), longId);
}

TEST_F(MeetingUnitTest, PhysicalMeetingWithoutRoomDies) {
    EXPECT_DEATH(Meeting("Label", "M001", nullptr, hf.createValidDate(), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, PhysicalWithExternalsMeetingWithoutRoomDies) {
    EXPECT_DEATH(Meeting("Label", "M001", nullptr, hf.createValidDate(), MeetingType::PhysicalWithExternals), ".*");
}

TEST_F(MeetingUnitTest, OnlineMeetingWithNullRoomIsValid) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, InvalidDateDies) {
    EXPECT_DEATH(Meeting("Label", "M001", testRoom, hf.createInvalidDate(), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, DateFirstDayOfYear) {
    Meeting m("Label", "M001", testRoom, hf.createDate(2025, 1, 1), MeetingType::Physical);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, DateLastDayOfYear) {
    Meeting m("Label", "M001", testRoom, hf.createDate(2025, 12, 31), MeetingType::Physical);
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, InvalidDateMonthTooHigh) {
    EXPECT_DEATH(Meeting("Label", "M001", testRoom, hf.createDate(2025, 13, 1), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, InvalidDateDayZero) {
    EXPECT_DEATH(Meeting("Label", "M001", testRoom, hf.createDate(2025, 1, 0), MeetingType::Physical), ".*");
}

TEST_F(MeetingUnitTest, InvalidDateDayTooHigh) {
    EXPECT_DEATH(Meeting("Label", "M001", testRoom, hf.createDate(2025, 1, 32), MeetingType::Physical), ".*");
}

// ============ Getter Tests ============

TEST_F(MeetingUnitTest, GetLabel) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getLabel(), "Team Meeting");
}

TEST_F(MeetingUnitTest, GetIdentifier) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getIdentifier(), "M001");
}

TEST_F(MeetingUnitTest, GetRoom) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getRoom(), testRoom);
}

TEST_F(MeetingUnitTest, GetRoomIdFromRoom) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getRoomId(), "TR1");
}

TEST_F(MeetingUnitTest, GetDate) {
    auto date = hf.createValidDate();
    Meeting m("Team Meeting", "M001", testRoom, date, MeetingType::Physical);
    EXPECT_EQ(m.getDate(), date);
}

TEST_F(MeetingUnitTest, GetType) {
    Meeting m("Team Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getType(), MeetingType::Physical);
}

TEST_F(MeetingUnitTest, GetTypeOnline) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_EQ(m.getType(), MeetingType::Online);
}

TEST_F(MeetingUnitTest, GetTypePhysicalWithExternals) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    EXPECT_EQ(m.getType(), MeetingType::PhysicalWithExternals);
}

// ============ Online/External Flag Tests ============

TEST_F(MeetingUnitTest, GetIsOnlineTrue) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_TRUE(m.getIsOnline());
}

TEST_F(MeetingUnitTest, GetIsOnlineFalse) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_FALSE(m.getIsOnline());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsTrue) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    EXPECT_TRUE(m.getAllowsExternals());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsFalse) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_FALSE(m.getAllowsExternals());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsFalseOnline) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_FALSE(m.getAllowsExternals());
}

// ============ Catering Tests ============

TEST_F(MeetingUnitTest, CateringDefaultIsFalse) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_FALSE(m.getHasCatering());
}

TEST_F(MeetingUnitTest, SetCateringTrueReflectedByGetter) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    m.setCateringTrue();
    EXPECT_TRUE(m.getHasCatering());
}

TEST_F(MeetingUnitTest, OnlineMeetingCannotHaveCateringDies) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_DEATH(m.setCateringTrue(), ".*");
}

TEST_F(MeetingUnitTest, SetCateringOnPhysicalWithExternalsWorks) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    m.setCateringTrue();
    EXPECT_TRUE(m.getHasCatering());
}

// ============ Participant Tests ============

TEST_F(MeetingUnitTest, GetInternalCountInitiallyZero) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getInternalCount(), 0);
}

TEST_F(MeetingUnitTest, GetExternalCountInitiallyZero) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getExternalCount(), 0);
}

TEST_F(MeetingUnitTest, GetTotalParticipantsInitiallyZero) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    EXPECT_EQ(m.getTotalParticipants(), 0);
}

TEST_F(MeetingUnitTest, AddInternalParticipant) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "John", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.getInternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 1);
}

TEST_F(MeetingUnitTest, AddMultipleInternalParticipants) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p1("M001", "John", ParticipationType::Internal);
    Participation p2("M001", "Jane", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.getInternalCount(), 2);
    EXPECT_EQ(m.getTotalParticipants(), 2);
}

TEST_F(MeetingUnitTest, AddExternalParticipantOnlyToPhysicalWithExternals) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    Participation p("M001", "External", ParticipationType::External);
    m.addParticipant(p);
    EXPECT_EQ(m.getExternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 1);
}

TEST_F(MeetingUnitTest, AddExternalToPhysicalWithoutExternalsDies) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "External", ParticipationType::External);
    EXPECT_DEATH(m.addParticipant(p), ".*");
}

TEST_F(MeetingUnitTest, MixedInternalAndExternalParticipants) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    Participation p1("M001", "John", ParticipationType::Internal);
    Participation p2("M001", "External", ParticipationType::External);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.getInternalCount(), 1);
    EXPECT_EQ(m.getExternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 2);
}

TEST_F(MeetingUnitTest, GetInternalParticipantsVector) {
    Meeting m("Label", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "John", ParticipationType::Internal);
    m.addParticipant(p);
    const auto& internals = m.getInternalParticipants();
    EXPECT_EQ(internals.size(), 1u);
    EXPECT_EQ(internals[0].getUserName(), "John");
}

TEST_F(MeetingUnitTest, GetExternalParticipantsVector) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    Participation p("M001", "External", ParticipationType::External);
    m.addParticipant(p);
    const auto& externals = m.getExternalParticipants();
    EXPECT_EQ(externals.size(), 1u);
    EXPECT_EQ(externals[0].getUserName(), "External");
}

// ============ CO2 Calculation Tests ============

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineNoParticipants) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_EQ(m.calculateMeetingCO2(), 0);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineOneParticipant) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateMeetingCO2(), 30);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineMultipleParticipants) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.calculateMeetingCO2(), 60);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalInternalOnly) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateMeetingCO2(), 120);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalMultipleInternal) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.calculateMeetingCO2(), 240);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalWithExternals) {
    Meeting m("External Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::PhysicalWithExternals);
    Participation p1("M001", "Internal", ParticipationType::Internal);
    Participation p2("M001", "External", ParticipationType::External);
    m.addParticipant(p1);
    m.addParticipant(p2);
    // Internal: 120, External: 1200
    EXPECT_EQ(m.calculateMeetingCO2(), 1320);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2NoParticipants) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2NoHasCateringFlag) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2WithCatering) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    m.setCateringTrue();
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 50);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2MultipleParticipants) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    m.setCateringTrue();
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 100);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2OnlineMeetingReturnsZero) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostNoParticipants) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    m.setCateringTrue();
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostNoHasCateringFlag) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostOnlineMeetingReturnsZero) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

// ============ CO2Record Creation Tests ============

TEST_F(MeetingUnitTest, CreateCO2RecordFields) {
    Meeting m("Physical Meeting", "M001", testRoom, hf.createValidDate(), MeetingType::Physical);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    m.setCateringTrue();
    Catering c("TC", 50);

    CO2Record rec = m.createCO2Record(&c);
    EXPECT_EQ(rec.meetingId, "M001");
    EXPECT_EQ(rec.roomId, "TR1");
    EXPECT_FALSE(rec.isOnline);
    EXPECT_EQ(rec.participants, 1);
    EXPECT_EQ(rec.meetingCO2, 120);
    EXPECT_EQ(rec.cateringCO2, 50);
    EXPECT_EQ(rec.totalCO2, 170);
}

TEST_F(MeetingUnitTest, CreateCO2RecordOnline) {
    Meeting m("Online Meeting", "M001", nullptr, hf.createValidDate(), MeetingType::Online);
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);

    CO2Record rec = m.createCO2Record(nullptr);
    EXPECT_EQ(rec.meetingId, "M001");
    EXPECT_TRUE(rec.isOnline);
    EXPECT_EQ(rec.participants, 1);
    EXPECT_EQ(rec.meetingCO2, 30);
    EXPECT_EQ(rec.cateringCO2, 0);
    EXPECT_EQ(rec.totalCO2, 30);
}