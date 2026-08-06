#include "PhysicalMeetingWithExternals.h"

#include "DesignByContract.h"

using namespace std;

PhysicalMeetingWithExternals::PhysicalMeetingWithExternals(const string& label,
                                                            const string& id,
                                                            Room* room,
                                                            chrono::year_month_day date)
    : PhysicalMeeting(label, id, room, date)
{
    ENSURE(properlyConstructed(), "PhysicalMeetingWithExternals::PhysicalMeetingWithExternals must leave the object properly constructed");
    ENSURE(isValid(), "Meeting must be valid after construction");
}

int PhysicalMeetingWithExternals::getExternalCount() const {
    REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::getExternalCount requires a properly constructed object");
    REQUIRE(isValid(), "PhysicalMeetingWithExternals must be valid to get its external count");
    return (int)externalParticipants.size();
}

const vector<Participation>& PhysicalMeetingWithExternals::getExternalParticipants() const {
    REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::getExternalParticipants requires a properly constructed object");
    REQUIRE(isValid(), "PhysicalMeetingWithExternals must be valid to get its external participants");
    return externalParticipants;
}

void PhysicalMeetingWithExternals::addParticipant(const Participation& p) {
    REQUIRE(properlyConstructed(), "PhysicalMeetingWithExternals::addParticipant requires a properly constructed object");
    REQUIRE(isValid(), "Meeting must be valid");

    if (p.getIsExternal()) {
        externalParticipants.push_back(p);
    } else {
        addInternalParticipant(p);
    }

    ENSURE(properlyConstructed(), "PhysicalMeetingWithExternals::addParticipant must leave the object properly constructed");
    ENSURE(isValid(), "Meeting must remain valid");
    ENSURE(hasParticipantNamed(p.getUserName()), "PhysicalMeetingWithExternals::addParticipant must result in the participant being findable via hasParticipantNamed");
}
