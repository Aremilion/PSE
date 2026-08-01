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
     * @post ENSURE(properlyConstructed(), "PhysicalMeeting::PhysicalMeeting must leave the object properly constructed")
     * @post ENSURE(isValid(), "Meeting must be valid after construction.")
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
     * @pre REQUIRE(properlyConstructed(), "PhysicalMeeting::calculateMeetingCO2 requires a properly constructed object")
     * @pre REQUIRE(isValid(), "PhysicalMeeting must be valid to calculate its meeting CO2")
     */
    [[nodiscard]] int calculateMeetingCO2() const override;

    /**
     * @brief Verwerkt de meeting in het systeem.
     * @param systemData Pointer naar het systeem.
     * @param occupied   Set van reeds bezette ruimtes.
     * @param out        OutputWriter voor proceslogging.
     * @return ProcessResult met info of meeting verwijderd moet worden.
     * @pre properlyConstructed() moet waar zijn.
     * @pre isValid() moet waar zijn.
     * @pre systemData mag niet nullptr zijn.
     * @pre out mag niet nullptr zijn.
     * @post De postconditie hangt af van het exit-pad: 'this' blijft steeds
     *       properlyConstructed(); zonder toegewezen room wordt result.shouldRemove op
     *       true gezet (isValid() wordt hier niet geëist, want die is per definitie false
     *       zonder room); als de room al bezet is blijft 'this' valid en wordt
     *       result.shouldRemove op true gezet; bij volledige verwerking blijft 'this' valid,
     *       blijft de room bezet voor deze datum, blijft systemData valid en wordt
     *       result.shouldRemove niet gezet.
     */
    ProcessResult process(SystemData* systemData,
                          std::unordered_set<std::string>& occupied,
                          OutputWriter* out) override;
};
