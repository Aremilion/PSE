#include "Meeting.h"

#include <iostream>

#include "Room.h"
#include "SystemData.h"
#include "DesignByContract.h"

using namespace std;

Meeting::Meeting(const string& label,
                 const string& id,
                 Room* room,
                 chrono::year_month_day date,
                 MeetingType type )
    : label(label),
      identifier(id),
      room(room),
      roomIdBackup(room ? room->getIdentifier() : ""),
      date(date),
      type(type),
      hasCatering(false)

{
    ENSURE(isValid(), "Meeting must be valid after construction");
}

bool Meeting::isValid() const {
    if (identifier.empty() || label.empty() || !date.ok()) {
        return false;
    }

    if (type != MeetingType::Online && room == nullptr) {
        return false;
    }

    if (type == MeetingType::Online && hasCatering) {
        return false;
    }

    if (type != MeetingType::PhysicalWithExternals && !externalParticipants.empty()) {
        return false;
    }

    return true;
}

string Meeting::getLabel() const { return label; }

string Meeting::getIdentifier() const { return identifier; }

Room* Meeting::getRoom() const { return room; }

string Meeting::getRoomId() const {
    return room ? room->getIdentifier() : roomIdBackup;
}

chrono::year_month_day Meeting::getDate() const { return date; }

MeetingType Meeting::getType() const { return type; }

bool Meeting::getIsOnline() const {
    return type == MeetingType::Online;
}

string Meeting::getLocationLabel() const {
    if (getIsOnline()) return "online";
    return room ? room->getIdentifier() : "unknown";
}

bool Meeting::conflictsWith(const Meeting& other) const {
    if (getIsOnline() || other.getIsOnline()) return false;
    if (!room || !other.room) return false;
    return room->getIdentifier() == other.room->getIdentifier() && date == other.date;
}

bool Meeting::getAllowsExternals() const {
    return type == MeetingType::PhysicalWithExternals;
}

bool Meeting::getHasCatering() const {
    return hasCatering;
}

int Meeting::getInternalCount() const {
    return (int)internalParticipants.size();
}

int Meeting::getExternalCount() const {
    return (int)externalParticipants.size();
}

int Meeting::getTotalParticipants() const {
    return getInternalCount() + getExternalCount();
}

const vector<Participation>& Meeting::getInternalParticipants() const {
    return internalParticipants;
}

const vector<Participation>& Meeting::getExternalParticipants() const {
    return externalParticipants;
}

int Meeting::getParticipationCount() const {
    return getTotalParticipants();
}

void Meeting::setCateringTrue() {
    REQUIRE(type != MeetingType::Online, "Online meetings cannot have catering");

    hasCatering = true;

    ENSURE(isValid(), "Meeting must remain valid");
}

void Meeting::addParticipant(const Participation& p) {
    REQUIRE(isValid(), "Meeting must be valid");

    if (p.getIsExternal()) {
        REQUIRE(type == MeetingType::PhysicalWithExternals,
                "External participants not allowed");
        externalParticipants.push_back(p);
    } else {
        internalParticipants.push_back(p);
    }

    ENSURE(isValid(), "Meeting must remain valid");
}

int Meeting::calculateMeetingCO2() const {
    if (type == MeetingType::Online) {
        return getTotalParticipants() * Participation::CO2_ONLINE;
    }

    return getInternalCount() * Participation::CO2_INTERNAL +
           getExternalCount() * Participation::CO2_EXTERNAL;
}

int Meeting::calculateCateringCO2(const Catering* catering) const {
    if (type == MeetingType::Online || !hasCatering || !catering) {
        return 0;
    }

    return catering->getCO2() * getTotalParticipants();
}

double Meeting::calculateCateringCost() const {
    if (type == MeetingType::Online || !hasCatering) {
        return 0.0;
    }

    return getInternalCount() * Participation::CATERING_COST_INTERNAL +
           getExternalCount() * Participation::CATERING_COST_EXTERNAL;
}

CO2Record Meeting::createCO2Record(const Catering* catering) const {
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

Meeting::ProcessResult Meeting::process(
    SystemData* systemData,
    std::unordered_set<std::string>& occupied,
    OutputWriter* out)
{
    ProcessResult result;

    if (type == MeetingType::Online) {
        int totalCO2 = calculateMeetingCO2();
        systemData->addCO2Record(createCO2Record(nullptr));
        out->printOnlineMeetingProcessed(identifier, totalCO2);
        return result;
    }

    if (!room) {
        result.shouldRemove = true;
        out->print(OutputLevel::WARNING,
                   "Meeting '" + identifier + "' has no valid room assigned.");
        return result;
    }

    std::string roomId = room->getIdentifier();
    if (room->isOccupied(occupied)) {
        result.shouldRemove = true;
        out->printMeetingCannotBeScheduled(identifier, roomId);
        return result;
    }

    room->markOccupied(occupied);
    systemData->addOccupancyRecord(
        OccupancyRecord{ identifier, roomId, date, getTotalParticipants() }
    );

    Catering* catering = systemData->findCateringByRoom(roomId);
    int meetingCO2  = calculateMeetingCO2();
    int cateringCO2 = calculateCateringCO2(catering);
    int totalCO2    = meetingCO2 + cateringCO2;

    systemData->addCO2Record(createCO2Record(catering));

    double cateringCost = 0.0;
    if (hasCatering && catering != nullptr) {
        cateringCost = calculateCateringCost();
        systemData->addCateringRecord(
            CateringRecord{
                identifier,
                roomId,
                room->getCampus() ? room->getCampus()->getIdentifier() : "",
                date,
                getTotalParticipants(),
                cateringCost
            }
        );
    }

    out->printPhysicalMeetingScheduled(
        identifier, roomId,
        getTotalParticipants(), getInternalCount(), getExternalCount(),
        meetingCO2, cateringCost, totalCO2
    );

    return result;
}