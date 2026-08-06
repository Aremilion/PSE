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
    // Deze branch is defensief maar in de praktijk onbereikbaar: de constructor's
    // ENSURE(isValid()) garandeert dat een levend PhysicalMeeting-object nooit een
    // null room kan hebben (isValid() vereist expliciet room != nullptr), dus dit
    // object zou hier nooit aankomen met room == nullptr. Bewust behouden als
    // defensieve check, niet verwijderd.
    if (!room) {
        result.shouldRemove = true;
        out->print(OutputLevel::WARNING,
                   "Meeting '" + getIdentifier() + "' has no valid room assigned.");

        // isValid() is intentionally NOT asserted here: PhysicalMeeting::isValid()
        // requires a non-null room, so it is false by definition on this branch.
        // Asserting it would be self-contradictory. See @post in PhysicalMeeting.h.
        ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed even when no room is assigned");
        ENSURE(result.shouldRemove, "PhysicalMeeting::process must flag a room-less meeting for removal");

        return result;
    }

    std::string roomId = room->getIdentifier();
    if (room->isOccupied(occupied, getDate())) {
        result.shouldRemove = true;
        out->printMeetingCannotBeScheduled(getIdentifier(), roomId);

        ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed when its room is already occupied");
        ENSURE(isValid(), "PhysicalMeeting must remain valid when rejected because its room is already occupied");
        ENSURE(result.shouldRemove, "PhysicalMeeting::process must flag a meeting for removal when its room is already occupied");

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

    // room->isOccupied(occupied, getDate()) is not re-checked here: room->markOccupied()
    // above already ENSUREs this same fact as its own postcondition, and nothing between
    // that call and here can modify 'occupied', so re-asserting it would be redundant.
    ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed after full processing");
    ENSURE(isValid(), "PhysicalMeeting must remain valid after full processing");
    ENSURE(systemData->isValid(), "SystemData must remain valid after a physical meeting has been fully processed");
    ENSURE(!result.shouldRemove, "PhysicalMeeting::process must not flag a fully processed meeting for removal");

    return result;
}
