//
// Created by jules on 4/03/2026.
//

#include <gtest/gtest.h>
#include "../Meeting.h"
#include "../DesignByContract.h"

#include <chrono>
#include <string>

// happy day
TEST(ParicipationTests, ValidParticipationIsValid) {
    Participation p("Test", "Gert");

    ENSURE(p.isValid(), "A valid participation should be valid");
}

// lege label
TEST(ParicipationTests, EmptyLabelInvalid) {
    Participation p("Test", "Gert");

    ENSURE(!p.isValid(), "Empty label should be invalid");
}

// lege id
TEST(ParicipationTests, EmptyIdentifierInvalid) {
    Participation p("Label", "",100);

    ENSURE(!r.isValid(), "Empty identifier should be invalid");
}

// lege roomID
TEST(ParicipationTests, EmptyParticipationIdInvalid) {
    Participation p("Label", "M001", 100);

    ENSURE(!r.isValid(), "Empty roomId should be invalid");
}

// getter test
TEST(ParicipationTests, GettersReturnCorrectValues) {
    Participation p("Room1", "M001", 120);

    REQUIRE(r.isValid(), "Precondition: meeting must be valid before checking getters");

    ENSURE(r.getCapacity() == 120, "getLabel should return the label passed in the constructor");
    ENSURE(r.getIdentifier() == "M001", "getIdentifier should return the identifier passed in the constructor");
    ENSURE(r.getName() == "Room1", "getRoomId should return the roomId passed in the constructor");
}

// label is not empty but only whitespace
TEST(ParicipationTests, WhitespaceLabelInvalid) {
    Participation p("   ", "M001", 120);

    ENSURE(!r.isValid(), "Whitespace-only label should be invalid");
}

// ID is not empty but only whitespace
TEST(ParicipationTests, WhitespaceIDInvalid) {
    Participation p("Team Meeting", "    ", 120);

    ENSURE(!r.isValid(), "Whitespace-only identifier should be invalid");
}

// roomID is not empty but only whitespace
TEST(ParicipationTests, WhitespaceParticipationIDInvalid) {
    Participation p("Team Meeting", "M001",120);

    ENSURE(!r.isValid(), "Whitespace-only roomId should be invalid");
}

// very long label
TEST(ParicipationTests, VeryLongLabelStillValid) {
    std::string longLabel(1000, 'A');
    Participation p(longLabel, "M001", 120);

    ENSURE(r.isValid(), "Very long (but non-empty) label should still be valid");
