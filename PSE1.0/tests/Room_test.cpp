//
// Created by jules on 4/03/2026.
//

#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"

#include <chrono>
#include <string>

// happy day
TEST(RoomTests, ValidRoomIsValid) {
    Room r("Team Meeting", "M001", 120);

    ENSURE(r.isValid(), "A valid meeting should be valid");
}

// lege label
TEST(RoomTests, EmptyLabelInvalid) {
    Room r("", "M001", 120);

    ENSURE(!r.isValid(), "Empty label should be invalid");
}

// lege id
TEST(RoomTests, EmptyIdentifierInvalid) {
    Room r("Label", "",100);

    ENSURE(!r.isValid(), "Empty identifier should be invalid");
}

// lege roomID
TEST(RoomTests, EmptyRoomIdInvalid) {
    Room r("Label", "M001", 100);

    ENSURE(!r.isValid(), "Empty roomId should be invalid");
}

// getter test
TEST(RoomTests, GettersReturnCorrectValues) {
    Room r("Room1", "M001", 120);

    REQUIRE(r.isValid(), "Precondition: meeting must be valid before checking getters");

    ENSURE(r.getCapacity() == 120, "getLabel should return the label passed in the constructor");
    ENSURE(r.getIdentifier() == "M001", "getIdentifier should return the identifier passed in the constructor");
    ENSURE(r.getName() == "Room1", "getRoomId should return the roomId passed in the constructor");
}

// label is not empty but only whitespace
TEST(RoomTests, WhitespaceLabelInvalid) {
    Room r("   ", "M001", 120);

    ENSURE(!r.isValid(), "Whitespace-only label should be invalid");
}

// ID is not empty but only whitespace
TEST(RoomTests, WhitespaceIDInvalid) {
    Room r("Team Meeting", "    ", 120);

    ENSURE(!r.isValid(), "Whitespace-only identifier should be invalid");
}

// roomID is not empty but only whitespace
TEST(RoomTests, WhitespaceRoomIDInvalid) {
    Room r("Team Meeting", "M001",120);

    ENSURE(!r.isValid(), "Whitespace-only roomId should be invalid");
}

// very long label
TEST(RoomTests, VeryLongLabelStillValid) {
    std::string longLabel(1000, 'A');
    Room r(longLabel, "M001", 120);

    ENSURE(r.isValid(), "Very long (but non-empty) label should still be valid");
}