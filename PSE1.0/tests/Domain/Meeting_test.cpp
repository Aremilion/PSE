#include <gtest/gtest.h>
#include "../../Code/Meeting.h"
#include "../../Code/OnlineMeeting.h"
#include "../../Code/PhysicalMeeting.h"
#include "../../Code/PhysicalMeetingWithExternals.h"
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
    PhysicalMeeting m("Team Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_TRUE(m.isValid());
    EXPECT_TRUE(m.properlyConstructed());
}

TEST_F(MeetingUnitTest, ValidOnlineMeetingIsValid) {
    OnlineMeeting m("Online Standup", "M002", hf.createValidDate());
    EXPECT_TRUE(m.isValid());
    EXPECT_TRUE(m.properlyConstructed());
}

TEST_F(MeetingUnitTest, ValidPhysicalWithExternalsMeetingIsValid) {
    PhysicalMeetingWithExternals m("External Meeting", "M003", testRoom, hf.createValidDate());
    EXPECT_TRUE(m.isValid());
    EXPECT_TRUE(m.properlyConstructed());
}

TEST_F(MeetingUnitTest, EmptyLabelDies) {
    EXPECT_DEATH(PhysicalMeeting("", "M001", testRoom, hf.createValidDate()), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, SingleCharLabel) {
    PhysicalMeeting m("A", "M001", testRoom, hf.createValidDate());
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, VeryLongLabel) {
    std::string longLabel(1000, 'A');
    PhysicalMeeting m(longLabel, "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getLabel(), longLabel);
}

TEST_F(MeetingUnitTest, EmptyIdentifierDies) {
    EXPECT_DEATH(PhysicalMeeting("Label", "", testRoom, hf.createValidDate()), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, SingleCharIdentifier) {
    PhysicalMeeting m("Label", "X", testRoom, hf.createValidDate());
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, VeryLongIdentifier) {
    std::string longId(1000, 'A');
    PhysicalMeeting m("Label", longId, testRoom, hf.createValidDate());
    EXPECT_EQ(m.getIdentifier(), longId);
}

TEST_F(MeetingUnitTest, PhysicalMeetingWithoutRoomDies) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", nullptr, hf.createValidDate()), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, PhysicalWithExternalsMeetingWithoutRoomDies) {
    EXPECT_DEATH(PhysicalMeetingWithExternals("Label", "M001", nullptr, hf.createValidDate()), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, OnlineMeetingWithNullRoomIsValid) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, InvalidDateDies) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", testRoom, hf.createInvalidDate()), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, DateFirstDayOfYear) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createDate(2025, 1, 1));
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, DateLastDayOfYear) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createDate(2025, 12, 31));
    EXPECT_TRUE(m.isValid());
}

TEST_F(MeetingUnitTest, InvalidDateMonthTooHigh) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", testRoom, hf.createDate(2025, 13, 1)), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, InvalidDateDayZero) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", testRoom, hf.createDate(2025, 1, 0)), "Meeting must be valid after construction");
}

TEST_F(MeetingUnitTest, InvalidDateDayTooHigh) {
    EXPECT_DEATH(PhysicalMeeting("Label", "M001", testRoom, hf.createDate(2025, 1, 32)), "Meeting must be valid after construction");
}

// ============ Getter Tests ============

TEST_F(MeetingUnitTest, GetLabel) {
    PhysicalMeeting m("Team Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getLabel(), "Team Meeting");
}

TEST_F(MeetingUnitTest, GetIdentifier) {
    PhysicalMeeting m("Team Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getIdentifier(), "M001");
}

TEST_F(MeetingUnitTest, GetRoom) {
    PhysicalMeeting m("Team Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getRoom(), testRoom);
}

TEST_F(MeetingUnitTest, GetRoomIdFromRoom) {
    PhysicalMeeting m("Team Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getRoomId(), "TR1");
}

TEST_F(MeetingUnitTest, GetDate) {
    auto date = hf.createValidDate();
    PhysicalMeeting m("Team Meeting", "M001", testRoom, date);
    EXPECT_EQ(m.getDate(), date);
}

// ============ Online/External Flag Tests ============

TEST_F(MeetingUnitTest, GetIsOnlineTrue) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_TRUE(m.getIsOnline());
}

TEST_F(MeetingUnitTest, GetIsOnlineFalse) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_FALSE(m.getIsOnline());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsTrue) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_TRUE(m.getAllowsExternals());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsFalse) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    EXPECT_FALSE(m.getAllowsExternals());
}

TEST_F(MeetingUnitTest, GetAllowsExternalsFalseOnline) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_FALSE(m.getAllowsExternals());
}

// ============ Catering Tests ============

TEST_F(MeetingUnitTest, CateringDefaultIsFalse) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    EXPECT_FALSE(m.getHasCatering());
}

TEST_F(MeetingUnitTest, SetCateringTrueReflectedByGetter) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    m.setCateringTrue();
    EXPECT_TRUE(m.getHasCatering());
}

TEST_F(MeetingUnitTest, OnlineMeetingCannotHaveCateringDies) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_DEATH(m.setCateringTrue(), "Online meetings cannot have catering");
}

TEST_F(MeetingUnitTest, SetCateringOnPhysicalWithExternalsWorks) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    m.setCateringTrue();
    EXPECT_TRUE(m.getHasCatering());
}

// ============ Participant Tests ============

TEST_F(MeetingUnitTest, GetInternalCountInitiallyZero) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getInternalCount(), 0);
}

TEST_F(MeetingUnitTest, GetExternalCountInitiallyZero) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getExternalCount(), 0);
}

TEST_F(MeetingUnitTest, GetTotalParticipantsInitiallyZero) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    EXPECT_EQ(m.getTotalParticipants(), 0);
}

TEST_F(MeetingUnitTest, AddInternalParticipant) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "John", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.getInternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 1);
}

TEST_F(MeetingUnitTest, AddMultipleInternalParticipants) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    Participation p1("M001", "John", ParticipationType::Internal);
    Participation p2("M001", "Jane", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.getInternalCount(), 2);
    EXPECT_EQ(m.getTotalParticipants(), 2);
}

TEST_F(MeetingUnitTest, AddExternalParticipantOnlyToPhysicalWithExternals) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "External", ParticipationType::External);
    m.addParticipant(p);
    EXPECT_EQ(m.getExternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 1);
}

TEST_F(MeetingUnitTest, AddExternalToPhysicalWithoutExternalsDies) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "External", ParticipationType::External);
    EXPECT_DEATH(m.addParticipant(p), "External participants not allowed for this meeting type");
}

TEST_F(MeetingUnitTest, MixedInternalAndExternalParticipants) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    Participation p1("M001", "John", ParticipationType::Internal);
    Participation p2("M001", "External", ParticipationType::External);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.getInternalCount(), 1);
    EXPECT_EQ(m.getExternalCount(), 1);
    EXPECT_EQ(m.getTotalParticipants(), 2);
}

TEST_F(MeetingUnitTest, GetInternalParticipantsVector) {
    PhysicalMeeting m("Label", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "John", ParticipationType::Internal);
    m.addParticipant(p);
    const auto& internals = m.getInternalParticipants();
    EXPECT_EQ(internals.size(), 1u);
    EXPECT_EQ(internals[0].getUserName(), "John");
}

TEST_F(MeetingUnitTest, GetExternalParticipantsVector) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "External", ParticipationType::External);
    m.addParticipant(p);
    const auto& externals = m.getExternalParticipants();
    EXPECT_EQ(externals.size(), 1u);
    EXPECT_EQ(externals[0].getUserName(), "External");
}

// ============ CO2 Calculation Tests ============

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineNoParticipants) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_EQ(m.calculateMeetingCO2(), 0);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineOneParticipant) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateMeetingCO2(), 30);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2OnlineMultipleParticipants) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.calculateMeetingCO2(), 60);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalInternalOnly) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateMeetingCO2(), 120);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalMultipleInternal) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    EXPECT_EQ(m.calculateMeetingCO2(), 240);
}

TEST_F(MeetingUnitTest, CalculateMeetingCO2PhysicalWithExternals) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    Participation p1("M001", "Internal", ParticipationType::Internal);
    Participation p2("M001", "External", ParticipationType::External);
    m.addParticipant(p1);
    m.addParticipant(p2);
    // Internal: 120, External: 1200
    EXPECT_EQ(m.calculateMeetingCO2(), 1320);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2NoParticipants) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2NoHasCateringFlag) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2WithCatering) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    m.setCateringTrue();
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 50);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2MultipleParticipants) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    m.addParticipant(p1);
    m.addParticipant(p2);
    m.setCateringTrue();
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 100);
}

TEST_F(MeetingUnitTest, CalculateCateringCO2OnlineMeetingReturnsZero) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    Catering c("TC", 50);
    EXPECT_EQ(m.calculateCateringCO2(&c), 0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostNoParticipants) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    m.setCateringTrue();
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostNoHasCateringFlag) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
    Participation p("M001", "User1", ParticipationType::Internal);
    m.addParticipant(p);
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostOnlineMeetingReturnsZero) {
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
    EXPECT_EQ(m.calculateCateringCost(), 0.0);
}

TEST_F(MeetingUnitTest, CalculateCateringCostWithMixedParticipantsMatchesRealConstants) {
    PhysicalMeetingWithExternals m("External Meeting", "M001", testRoom, hf.createValidDate());
    m.setCateringTrue();
    Participation p1("M001", "User1", ParticipationType::Internal);
    Participation p2("M001", "User2", ParticipationType::Internal);
    Participation p3("M001", "Guest1", ParticipationType::External);
    m.addParticipant(p1);
    m.addParticipant(p2);
    m.addParticipant(p3);
    // 2 internal * 10.59 + 1 external * 20.79 = 21.18 + 20.79 = 41.97
    EXPECT_DOUBLE_EQ(m.calculateCateringCost(), 41.97);
}

// ============ CO2Record Creation Tests ============

TEST_F(MeetingUnitTest, CreateCO2RecordFields) {
    PhysicalMeeting m("Physical Meeting", "M001", testRoom, hf.createValidDate());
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
    OnlineMeeting m("Online Meeting", "M001", hf.createValidDate());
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
