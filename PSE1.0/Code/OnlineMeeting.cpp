#include "OnlineMeeting.h"

#include "SystemData.h"
#include "DesignByContract.h"

using namespace std;

OnlineMeeting::OnlineMeeting(const string& label,
                             const string& id,
                             chrono::year_month_day date)
    : Meeting(label, id, nullptr, date)
{
    ENSURE(properlyConstructed(), "OnlineMeeting::OnlineMeeting must leave the object properly constructed");
    ENSURE(isValid(), "Meeting must be valid after construction");
}

bool OnlineMeeting::isValid() const {
    return Meeting::isValid() && !getHasCateringRaw();
}

int OnlineMeeting::calculateMeetingCO2() const {
    REQUIRE(properlyConstructed(), "OnlineMeeting::calculateMeetingCO2 requires a properly constructed object");
    REQUIRE(isValid(), "OnlineMeeting must be valid to calculate its meeting CO2");
    return getTotalParticipants() * Participation::CO2_ONLINE;
}

// OnlineMeeting::process() gebruikt de gedeelde 'occupied'-set uit SystemData::processMeetings
// bewust NIET: online meetings bezetten nooit een fysieke ruimte, dus er is ook geen afwijzingspad:
// result.shouldRemove blijft altijd op zijn default (false) staan en er wordt altijd
// exact één CO2Record toegevoegd — in tegenstelling tot PhysicalMeeting::process(), waar
// een geweigerde meeting (geen room, room al bezet) juist NUL CO2Records oplevert.
Meeting::ProcessResult OnlineMeeting::process(
    SystemData* systemData,
    std::unordered_set<std::string>&,
    OutputWriter* out)
{
    REQUIRE(properlyConstructed(), "OnlineMeeting::process requires a properly constructed object");
    REQUIRE(isValid(), "OnlineMeeting must be valid to be processed");
    REQUIRE(systemData != nullptr, "OnlineMeeting::process requires a non-null SystemData pointer");
    REQUIRE(out != nullptr, "OnlineMeeting::process requires a non-null OutputWriter pointer");

    ProcessResult result;

    int totalCO2 = calculateMeetingCO2();
    systemData->addCO2Record(createCO2Record(nullptr));
    out->printOnlineMeetingProcessed(getIdentifier(), totalCO2);

    ENSURE(properlyConstructed(), "OnlineMeeting::process must leave the object properly constructed");
    ENSURE(isValid(), "OnlineMeeting must remain valid after being processed");
    ENSURE(!result.shouldRemove, "OnlineMeeting::process must never mark an online meeting for removal");
    ENSURE(systemData->isValid(), "SystemData must remain valid after an online meeting has been fully processed");

    return result;
}
