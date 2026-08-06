#pragma once

#include "Meeting.h"

/**
 * @class PhysicalMeeting
 * @brief Meeting die fysiek plaatsvindt in een zaal, zonder externe deelnemers.
 */
class PhysicalMeeting : public Meeting {
public:

    /**
     * @brief Constructor voor een PhysicalMeeting.
     * @param label De naam van de meeting.
     * @param id De unieke identifier van de meeting.
     * @param room Pointer naar de bijhorende zaal.
     * @param date Datum van de meeting.
     * @post ENSURE(properlyConstructed(), "PhysicalMeeting::PhysicalMeeting must leave the object properly constructed");
     * @post ENSURE(isValid(), "Meeting must be valid after construction");
     */
    PhysicalMeeting(const std::string& label,
                    const std::string& id,
                    Room* room,
                    std::chrono::year_month_day date);

    /**
     * @brief Controleert of het object geldig is volgens de businessregels.
     * @return true indien geldig (Meeting::isValid() en een geldige room), anders false.
     */
    [[nodiscard]] bool isValid() const override;

    /**
     * @brief Berekent CO2-uitstoot van de meeting zelf.
     * @return CO2 in gram.
     * @pre REQUIRE(properlyConstructed(), "PhysicalMeeting::calculateMeetingCO2 requires a properly constructed object");
     * @pre REQUIRE(isValid(), "PhysicalMeeting must be valid to calculate its meeting CO2");
     */
    [[nodiscard]] int calculateMeetingCO2() const override;

    /**
     * @brief Verwerkt de meeting in het systeem.
     * @param systemData Pointer naar het systeem.
     * @param occupied   Set van reeds bezette ruimtes.
     * @param out        OutputWriter voor proceslogging.
     * @return ProcessResult met info of meeting verwijderd moet worden.
     * @note De "geen room"-branch in de implementatie is defensief maar onbereikbaar in de praktijk (zie constructor-contract).
     * @pre     REQUIRE(properlyConstructed(), "PhysicalMeeting::process requires a properly constructed object");
     * @pre     REQUIRE(isValid(), "PhysicalMeeting must be valid to be processed");
     * @pre     REQUIRE(systemData != nullptr, "PhysicalMeeting::process requires a non-null SystemData pointer");
     * @pre     REQUIRE(out != nullptr, "PhysicalMeeting::process requires a non-null OutputWriter pointer");
     * @post    (No room assigned branch) ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed even when no room is assigned"); ENSURE(result.shouldRemove, "PhysicalMeeting::process must flag a room-less meeting for removal");
     * @post    (Room already occupied branch) ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed when its room is already occupied"); ENSURE(isValid(), "PhysicalMeeting must remain valid when rejected because its room is already occupied"); ENSURE(result.shouldRemove, "PhysicalMeeting::process must flag a meeting for removal when its room is already occupied");
     * @post    (Successful processing branch) ENSURE(properlyConstructed(), "PhysicalMeeting::process must leave 'this' properly constructed after full processing"); ENSURE(isValid(), "PhysicalMeeting must remain valid after full processing"); ENSURE(systemData->isValid(), "SystemData must remain valid after a physical meeting has been fully processed"); ENSURE(!result.shouldRemove, "PhysicalMeeting::process must not flag a fully processed meeting for removal");
     */
    ProcessResult process(SystemData* systemData,
                          std::unordered_set<std::string>& occupied,
                          OutputWriter* out) override;
};
