#include "Meeting.h"

#include <iostream>

#include "Room.h"
#include "SystemData.h"
#include "DesignByContract.h"
#include "OnlineMeeting.h"
#include "PhysicalMeeting.h"
#include "PhysicalMeetingWithExternals.h"

using namespace std;

// Waarom properlyConstructed() los van isValid()?
// isValid() test de business-regels (is de huidige data correct?),
// properlyConstructed() test enkel of de constructor al volledig is doorlopen.
// Nodig omdat objecten in een std::vector bij herallocatie verplaatst worden (move);
// een net-verplaatst object kan isValid() laten falen zonder een echte logicafout.
// Zonder dit onderscheid toont een falende check niet aan of de oorzaak constructie of mutatie is.
Meeting::Meeting(const string& label,
                 const string& id,
                 Room* room,
                 chrono::year_month_day date)
    : label(label),
      identifier(id),
      room(room),
      roomIdBackup(room ? room->getIdentifier() : ""),
      date(date),
      hasCatering(false)

{

// Elke leaf-klasse roept ENSURE zelf aan.
    initCheck = this;
}

void Meeting::addInternalParticipant(const Participation& p) {
    internalParticipants.push_back(p);
}
//vr isValid
Room* Meeting::getRoomRaw() const { return room; }
bool Meeting::getHasCateringRaw() const { return hasCatering; }

// No REQUIRE added here: it would be redundant with the ENSURE(isValid()) each concrete
// leaf constructor below already runs, so an invalid label/id/date already aborts there.
std::unique_ptr<Meeting> Meeting::create(const std::string& label,
                                          const std::string& id,
                                          Room* room,
                                          std::chrono::year_month_day date,
                                          bool isOnline,
                                          bool allowsExternals) {
    if (isOnline) {
        return std::make_unique<OnlineMeeting>(label, id, date);
    }
    if (allowsExternals) {
        return std::make_unique<PhysicalMeetingWithExternals>(label, id, room, date);
    }
    return std::make_unique<PhysicalMeeting>(label, id, room, date);
}

bool Meeting::isValid() const {
    return !label.empty() && !identifier.empty() && date.ok();
}

bool Meeting::properlyConstructed() const {
    return initCheck == this;
}

string Meeting::getLabel() const {
    REQUIRE(properlyConstructed(), "Meeting::getLabel requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its label");
    return label;
}

string Meeting::getIdentifier() const {
    REQUIRE(properlyConstructed(), "Meeting::getIdentifier requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its identifier");
    return identifier;
}

Room* Meeting::getRoom() const {
    REQUIRE(properlyConstructed(), "Meeting::getRoom requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its room");
    return room;
}

string Meeting::getRoomId() const {
    REQUIRE(properlyConstructed(), "Meeting::getRoomId requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its room ID");
    return room ? room->getIdentifier() : roomIdBackup;
}

chrono::year_month_day Meeting::getDate() const {
    REQUIRE(properlyConstructed(), "Meeting::getDate requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its date");
    return date;
}

string Meeting::getLocationLabel() const {
    REQUIRE(properlyConstructed(), "Meeting::getLocationLabel requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its location label");
    if (getIsOnline()) return "online";
    return room ? room->getIdentifier() : "unknown";
}

bool Meeting::conflictsWith(const Meeting& other) const {
    REQUIRE(properlyConstructed(), "Meeting::conflictsWith requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to check for conflicts");
    REQUIRE(other.properlyConstructed(), "Meeting::conflictsWith requires a properly constructed other Meeting object");
    REQUIRE(other.isValid(), "The other Meeting must be valid to check for conflicts");
    if (getIsOnline() || other.getIsOnline()) return false;
    if (!room || !other.room) return false;
    return room->getIdentifier() == other.room->getIdentifier() && date == other.date;
}

bool Meeting::getHasCatering() const {
    REQUIRE(properlyConstructed(), "Meeting::getHasCatering requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its catering flag");
    return hasCatering;
}

int Meeting::getInternalCount() const {
    REQUIRE(properlyConstructed(), "Meeting::getInternalCount requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its internal participant count");
    return (int)internalParticipants.size();
}

int Meeting::getTotalParticipants() const {
    REQUIRE(properlyConstructed(), "Meeting::getTotalParticipants requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its total participant count");
    return getInternalCount() + getExternalCount();
}

const vector<Participation>& Meeting::getInternalParticipants() const {
    REQUIRE(properlyConstructed(), "Meeting::getInternalParticipants requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its internal participants");
    return internalParticipants;
}

const vector<Participation>& Meeting::getExternalParticipants() const {
    REQUIRE(properlyConstructed(), "Meeting::getExternalParticipants requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its external participants");
    static const vector<Participation> empty; //empty so that only meeting with externals can override
    return empty;
}

int Meeting::getParticipationCount() const {
    REQUIRE(properlyConstructed(), "Meeting::getParticipationCount requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to get its participation count");
    return getTotalParticipants();
}

bool Meeting::hasParticipantNamed(const string& userName) const {
    REQUIRE(properlyConstructed(), "Meeting::hasParticipantNamed requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to check participant names");
    for (const auto& p : getInternalParticipants()) {
        if (p.getUserName() == userName) return true;
    }
    for (const auto& p : getExternalParticipants()) {
        if (p.getUserName() == userName) return true;
    }
    return false;
}

void Meeting::setCateringTrue() {
    REQUIRE(properlyConstructed(), "Meeting::setCateringTrue requires a properly constructed Meeting object");
    REQUIRE(!getIsOnline(), "Online meetings cannot have catering");

    hasCatering = true;

    ENSURE(properlyConstructed(), "Meeting::setCateringTrue must leave the Meeting properly constructed");
    ENSURE(isValid(), "Meeting must remain valid");
    ENSURE(getHasCatering(), "Meeting::setCateringTrue must result in getHasCatering() returning true");
}

void Meeting::addParticipant(const Participation& p) {
    REQUIRE(properlyConstructed(), "Meeting::addParticipant requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid");
    REQUIRE(!p.getIsExternal(), "External participants not allowed for this meeting type");

    addInternalParticipant(p);

    ENSURE(properlyConstructed(), "Meeting::addParticipant must leave the Meeting properly constructed");
    ENSURE(isValid(), "Meeting must remain valid");
    ENSURE(hasParticipantNamed(p.getUserName()), "Meeting::addParticipant must result in the participant being findable via hasParticipantNamed");
}

int Meeting::calculateCateringCO2(const Catering* catering) const {
    REQUIRE(properlyConstructed(), "Meeting::calculateCateringCO2 requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to calculate catering CO2");
    if (getIsOnline() || !hasCatering || !catering) {
        return 0;
    }

    return catering->getCO2() * getTotalParticipants();
}

double Meeting::calculateCateringCost() const {
    REQUIRE(properlyConstructed(), "Meeting::calculateCateringCost requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to calculate catering cost");
    if (getIsOnline() || !hasCatering) {
        return 0.0;
    }

    return getInternalCount() * Participation::CATERING_COST_INTERNAL +
           getExternalCount() * Participation::CATERING_COST_EXTERNAL;
}

CO2Record Meeting::createCO2Record(const Catering* catering) const {
    REQUIRE(properlyConstructed(), "Meeting::createCO2Record requires a properly constructed Meeting object");
    REQUIRE(isValid(), "Meeting must be valid to create a CO2 record");
    CO2Record rec;

    rec.meetingId   = identifier;
    rec.roomId      = getRoomId();
    rec.isOnline    = getIsOnline();
    rec.participants = getTotalParticipants();
    rec.meetingCO2  = calculateMeetingCO2();
    rec.cateringCO2 = calculateCateringCO2(catering);
    rec.totalCO2    = rec.meetingCO2 + rec.cateringCO2;
    rec.date        = date;

    return rec;
}
