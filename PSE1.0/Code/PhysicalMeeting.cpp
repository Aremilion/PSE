#include "PhysicalMeeting.h"

#include "Room.h"
#include "SystemData.h"
#include "DesignByContract.h"

using namespace std;

PhysicalMeeting::PhysicalMeeting(const string& label,
                                 const string& id,
                                 Room* room,
                                 chrono::year_month_day date)
    : Meeting(label, id, room, date)
{
    ENSURE(properlyConstructed(), "PhysicalMeeting::PhysicalMeeting must leave the object properly constructed");
    ENSURE(isValid(), "Meeting must be valid after construction");
}

bool PhysicalMeeting::isValid() const {
    return Meeting::isValid() && getRoomRaw() != nullptr;
}

int PhysicalMeeting::calculateMeetingCO2() const {
    REQUIRE(properlyConstructed(), "PhysicalMeeting::calculateMeetingCO2 requires a properly constructed object");
    REQUIRE(isValid(), "PhysicalMeeting must be valid to calculate its meeting CO2");
    return getInternalCount() * Participation::CO2_INTERNAL +
           getExternalCount() * Participation::CO2_EXTERNAL;
}

Meeting::ProcessResult PhysicalMeeting::process(
    SystemData* systemData,
    std::unordered_set<std::string>& occupied,
    OutputWriter* out)
{
    REQUIRE(properlyConstructed(), "PhysicalMeeting::process requires a properly constructed object");
    REQUIRE(isValid(), "PhysicalMeeting must be valid to be processed");
    REQUIRE(systemData != nullptr, "PhysicalMeeting::process requires a non-null SystemData pointer");
    REQUIRE(out != nullptr, "PhysicalMeeting::process requires a non-null OutputWriter pointer");

    ProcessResult result;

    Room* room = getRoom();
    if (!room) {
        result.shouldRemove = true;
        out->print(OutputLevel::WARNING,
                   "Meeting '" + getIdentifier() + "' has no valid room assigned.");
        return result;
    }

    std::string roomId = room->getIdentifier();
    if (room->isOccupied(occupied, getDate())) {
        result.shouldRemove = true;
        out->printMeetingCannotBeScheduled(getIdentifier(), roomId);
        return result;
    }
    room->markOccupied(occupied, getDate());
    systemData->addOccupancyRecord(
        OccupancyRecord{ getIdentifier(), roomId, getDate(), getTotalParticipants() }
    );

    Catering* catering = systemData->findCateringByRoom(roomId);
    int meetingCO2  = calculateMeetingCO2();
    int cateringCO2 = calculateCateringCO2(catering);
    int totalCO2    = meetingCO2 + cateringCO2;


    systemData->addCO2Record(createCO2Record(catering));

    double cateringCost = 0.0;
    if (getHasCatering() && catering != nullptr) {
        cateringCost = calculateCateringCost();
        systemData->addCateringRecord(
            CateringRecord{
                getIdentifier(),
                roomId,
                room->getCampus() ? room->getCampus()->getIdentifier() : "",
                getDate(),
                getTotalParticipants(),
                cateringCost
            }
        );
    }

    out->printPhysicalMeetingScheduled(
        getIdentifier(), roomId,
        getTotalParticipants(), getInternalCount(), getExternalCount(),
        meetingCO2, cateringCost, totalCO2
    );

    return result;
}
